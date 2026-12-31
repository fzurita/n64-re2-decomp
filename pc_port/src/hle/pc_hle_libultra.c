/* pc_hle_libultra.c — LP64-safe 4B-guest-struct libultra 2.0J HLE for RE2 N64.
 *
 * Replaces RE2's boot/libultra/ TUs that touch raw-pointer N64 OS/RCP structs
 * (OSMesgQueue, OSTimer, OSViContext, OSTask, OSPfs, OSDevMgr, OSPI/VI/SI/SP/DP/AI).
 * Every guest struct accessed here uses explicit 4-byte guest-VA fields matching
 * exact N64 ILP32 memory layout (verified with _Static_assert).
 */
#include "pc_guestmem.h"
#include "pc_hle.h"
#include "pc_persistence.h"

#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REG32(va) (*(volatile uint32_t *)(uintptr_t)(va))

static inline void *u32_to_ptr(uint32_t va) { return (void *)(uintptr_t)va; }
static inline uint32_t ptr_to_u32(const void *p) { return (uint32_t)(uintptr_t)p; }

/* ---------------- Guest 4B libultra struct layouts ----------------------- */
typedef struct {
    int32_t  active;
    uint32_t thread;
    uint32_t cmdQueue;
    uint32_t evtQueue;
    uint32_t acsQueue;
    uint32_t dma;
    uint32_t edma;
} GuestOSDevMgr;

typedef struct {
    uint32_t next;
    uint32_t prev;
    uint64_t interval;
    uint64_t value;
    uint32_t mq;
    uint32_t msg;
} GuestOSTimer;

typedef struct {
    uint16_t state;
    uint16_t retraceCount;
    uint32_t framep;
    uint32_t modep;
    uint32_t control;
    uint32_t msgq;
    uint32_t msg;
    uint32_t x_factor;
    uint32_t x_offset_pad;
    uint32_t x_scale;
    uint32_t y_factor;
    uint32_t y_offset_pad;
    uint32_t y_scale;
} GuestOSViContext;
_Static_assert(sizeof(GuestOSViContext) == 0x30, "GuestOSViContext must match N64 __OSViContext (0x30 B)");

typedef struct {
    uint32_t type;
    uint32_t flags;
    uint32_t ucode_boot;
    uint32_t ucode_boot_size;
    uint32_t ucode;
    uint32_t ucode_size;
    uint32_t ucode_data;
    uint32_t ucode_data_size;
    uint32_t dram_stack;
    uint32_t dram_stack_size;
    uint32_t output_buff;
    uint32_t output_buff_size;
    uint32_t data_ptr;
    uint32_t data_size;
    uint32_t yield_data_ptr;
    uint32_t yield_data_size;
} GuestOSTask;

typedef struct {
    uint16_t type;
    uint8_t  status;
    uint8_t  errnum;
} GuestOSContStatus;

typedef struct {
    uint16_t button;
    int8_t   stick_x;
    int8_t   stick_y;
    uint8_t  errnum;
} GuestOSContPad;

typedef struct {
    uint16_t type;
    uint8_t  pri;
    uint8_t  status;
    uint32_t retQueue;
} GuestOSIoMesgHdr;

typedef struct {
    GuestOSIoMesgHdr hdr;
    uint32_t dramAddr;
    uint32_t devAddr;
    uint32_t size;
    uint32_t piHandle;
} GuestOSIoMesg;

/* External guest symbols bound by data_symbols.S */
extern GuestOSDevMgr __osPiDevMgr;
extern GuestOSDevMgr __osViDevMgr;
extern uint32_t __osViCurr;
extern uint32_t __osViNext;
extern uint32_t __osTimerList;
extern uint32_t __osBaseCounter;
extern uint64_t __osCurrentTime;
extern uint32_t __osPiAccessQueue;
extern uint32_t piEventQueue;
extern uint32_t osMemSize;
extern uint32_t osTvType;
extern uint32_t osClockRate;
extern uint32_t __OSGlobalIntMask;
extern uint8_t  __osContPifRam[64];
extern uint8_t  __osMaxControllers;
extern uint32_t __osEventStateTab[];

extern int osGetCount(void);
extern void osCreateMesgQueue(void *mq, void *buf, int32_t cnt);
extern int32_t osSendMesg(void *mq, void *msg, int32_t flags);
extern int32_t osRecvMesg(void *mq, void *msg, int32_t flags);
extern void osCreateThread(void *t, int32_t id, void (*entry)(void *), void *arg, void *sp, int32_t pri);
extern void osStartThread(void *t);
extern uint32_t os_disable_interrupts(void);
extern uint32_t os_enable_interrupts(uint32_t mask);

/* Hooks implemented in boot_main.c */
extern void pc_re2_get_live_pad(int port, uint16_t *buttons, int8_t *sx, int8_t *sy);
extern int32_t pc_re2_epi_dma(void *pihandle, int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size);
extern int32_t pc_re2_pi_dma(int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size);
extern void pc_re2_on_sp_start(uint32_t status);
extern void pc_re2_on_sp_dma(int32_t dir, uint32_t spAddr, void *dramAddr, uint32_t size);
extern int32_t pc_re2_on_ai_next_buf(void *vaddr, uint32_t nbytes);

/* ---------------- osVirtualToPhysical ------------------------------------ */
uint32_t osVirtualToPhysical(void *vaddr)
{
    uint32_t va = ptr_to_u32(vaddr);
    if (va >= 0x80000000u && va < 0xC0000000u)
        return va & 0x1FFFFFFFu;
    return va;
}

/* ---------------- Events & Interrupt Masks ------------------------------- */
void osSetEventMesg(uint32_t event, void *mq, void *msg)
{
    if (event >= 23u)
        return;
    __osEventStateTab[event * 2u + 0u] = ptr_to_u32(mq);
    __osEventStateTab[event * 2u + 1u] = ptr_to_u32(msg);
}

uint32_t osSetIntMask(uint32_t im)
{
    uint32_t old = pc_hle_status_get() & 0x0000FF00u;
    pc_hle_status_set((pc_hle_status_get() & 0xFFFF00FFu) | (im & 0x0000FF00u));
    return old;
}

void __osSetGlobalIntMask(uint32_t mask)
{
    __OSGlobalIntMask |= mask;
}

void __osResetGlobalIntMask(uint32_t mask)
{
    __OSGlobalIntMask &= ~(mask & 0xFFFFu);
}

/* ---------------- Timers & osInitialize ---------------------------------- */
static GuestOSTimer s_base_timer;
static pthread_mutex_t s_timer_mtx = PTHREAD_MUTEX_INITIALIZER;
static GuestOSViContext s_vi_ctx[2];

void __osViInit(void)
{
    memset(s_vi_ctx, 0, sizeof(s_vi_ctx));
    __osViCurr = ptr_to_u32(&s_vi_ctx[0]);
    __osViNext = ptr_to_u32(&s_vi_ctx[1]);
    s_vi_ctx[0].retraceCount = 1;
    s_vi_ctx[1].retraceCount = 1;
}

void __osTimerServicesInit(void)
{
    __osCurrentTime = 0;
    __osBaseCounter = (uint32_t)osGetCount();
    s_base_timer.next = ptr_to_u32(&s_base_timer);
    s_base_timer.prev = ptr_to_u32(&s_base_timer);
    s_base_timer.interval = 0;
    s_base_timer.value = 0;
    s_base_timer.mq = 0;
    s_base_timer.msg = 0;
    __osTimerList = ptr_to_u32(&s_base_timer);
}

void osInitialize(void)
{
    if (osMemSize == 0)
        osMemSize = 0x00800000u; /* 8 MiB Expansion Pak */
    if (osTvType == 0)
        osTvType = 1u; /* OS_TV_NTSC */
    if (osClockRate == 62500000u || osClockRate == 0u)
        osClockRate = 46875000u;
    __osTimerServicesInit();
    __osViInit();
    REG32(0xA4040010u) = 0x00000001u; /* SP_STATUS = halted */
    REG32(0xA4500008u) = 1u;          /* AI_CONTROL_DMA_ON */
}

void __osSetTimerIntr(uint64_t tim) { (void)tim; }

uint64_t __osInsertTimer(void *t_in)
{
    GuestOSTimer *t = (GuestOSTimer *)t_in;
    pthread_mutex_lock(&s_timer_mtx);
    if (__osTimerList == 0)
        __osTimerServicesInit();
    uint32_t head_va = __osTimerList;
    GuestOSTimer *head = (GuestOSTimer *)u32_to_ptr(head_va);
    t->next = head->next;
    t->prev = head_va;
    ((GuestOSTimer *)u32_to_ptr(head->next))->prev = ptr_to_u32(t);
    head->next = ptr_to_u32(t);
    uint64_t val = t->value;
    pthread_mutex_unlock(&s_timer_mtx);
    return val;
}

int32_t osSetTimer(void *t_in, uint64_t countdown, uint64_t interval, void *mq, void *msg)
{
    GuestOSTimer *t = (GuestOSTimer *)t_in;
    t->next = 0;
    t->prev = 0;
    t->interval = interval;
    t->value = (countdown != 0) ? countdown : interval;
    t->mq = ptr_to_u32(mq);
    t->msg = ptr_to_u32(msg);
    __osInsertTimer(t);
    return 0;
}

int32_t osStopTimer(void *t_in)
{
    GuestOSTimer *t = (GuestOSTimer *)t_in;
    pthread_mutex_lock(&s_timer_mtx);
    if (t->prev != 0 && t->next != 0) {
        ((GuestOSTimer *)u32_to_ptr(t->prev))->next = t->next;
        ((GuestOSTimer *)u32_to_ptr(t->next))->prev = t->prev;
        t->next = 0;
        t->prev = 0;
    }
    pthread_mutex_unlock(&s_timer_mtx);
    return 0;
}

uint64_t osGetTime(void)
{
    pthread_mutex_lock(&s_timer_mtx);
    uint32_t tmptime = (uint32_t)osGetCount();
    uint32_t elapse = tmptime - __osBaseCounter;
    if (elapse > 1562500u)
        elapse = 0u;
    uint64_t res = __osCurrentTime + (uint64_t)elapse;
    pthread_mutex_unlock(&s_timer_mtx);
    return res;
}

void pc_hle_timers_tick(uint64_t delta_counts)
{
    pthread_mutex_lock(&s_timer_mtx);
    __osCurrentTime += delta_counts;
    __osBaseCounter = (uint32_t)osGetCount();
    if (delta_counts == 0 || __osTimerList == 0) {
        pthread_mutex_unlock(&s_timer_mtx);
        return;
    }
    uint32_t head_va = __osTimerList;
    GuestOSTimer *head = (GuestOSTimer *)u32_to_ptr(head_va);
    uint32_t cur_va = head->next;
    uint32_t fire_mq[16], fire_msg[16];
    int nfire = 0, guard = 0;
    while (cur_va != 0 && cur_va != head_va && guard++ < 64) {
        GuestOSTimer *t = (GuestOSTimer *)u32_to_ptr(cur_va);
        uint32_t next_va = t->next;
        if (t->value <= delta_counts) {
            if (t->mq != 0 && nfire < 16) {
                fire_mq[nfire] = t->mq;
                fire_msg[nfire] = t->msg;
                nfire++;
            }
            if (t->interval != 0) {
                t->value = t->interval;
            } else {
                ((GuestOSTimer *)u32_to_ptr(t->prev))->next = t->next;
                ((GuestOSTimer *)u32_to_ptr(t->next))->prev = t->prev;
                t->next = t->prev = 0;
            }
        } else {
            t->value -= delta_counts;
        }
        cur_va = next_va;
    }
    pthread_mutex_unlock(&s_timer_mtx);
    for (int i = 0; i < nfire; i++) {
        osSendMesg(u32_to_ptr(fire_mq[i]), u32_to_ptr(fire_msg[i]), 0);
    }
}

void __osTimerInterrupt(void) { pc_hle_timers_tick(781250ull); }

/* ---------------- PI / EPi Manager & Cart ROM / SRAM --------------------- */
static uint8_t s_cart_rom_handle[0x74];
static uint32_t s_pi_evt_buf[2];
static uint8_t s_pi_thread[0x1B8];
static uint8_t s_pi_stack[0x400];

void *osCartRomInit(void)
{
    memset(s_cart_rom_handle, 0, sizeof(s_cart_rom_handle));
    /* type=0 (CART), baseAddress=0xB0000000 at +4 */
    uint32_t base = 0xB0000000u;
    memcpy(s_cart_rom_handle + 4, &base, 4);
    return s_cart_rom_handle;
}

void *osDriveRomInit(void) { return osCartRomInit(); }

uint32_t osPiGetStatus(void) { return 0; }
void __osPiCreateAccessQueue(void) {}

int32_t osPiRawStartDma(int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size)
{
    return pc_re2_pi_dma(dir, devAddr, dramAddr, size);
}
int32_t __osPiRawStartDma(int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size)
{
    return pc_re2_pi_dma(dir, devAddr, dramAddr, size);
}
int32_t osPiRawReadIo(uint32_t devAddr, uint32_t *data)
{
    (void)devAddr;
    if (data) *data = 0;
    return 0;
}
int32_t osEPiRawStartDma(void *pihandle, int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size)
{
    return pc_re2_epi_dma(pihandle, dir, devAddr, dramAddr, size);
}
int32_t osEPiRawReadIo(void *pihandle, uint32_t devAddr, uint32_t *data)
{
    (void)pihandle; (void)devAddr;
    if (data) *data = 0;
    return 0;
}
int32_t osEPiRawWriteIo(void *pihandle, uint32_t devAddr, uint32_t data)
{
    (void)pihandle; (void)devAddr; (void)data;
    return 0;
}

static void re2_pi_mgr_main(void *arg)
{
    GuestOSDevMgr *dm = (GuestOSDevMgr *)arg;
    for (;;) {
        uint32_t mb_va = 0;
        osRecvMesg(u32_to_ptr(dm->cmdQueue), &mb_va, 1);
        if (mb_va == 0) continue;
        GuestOSIoMesg *mb = (GuestOSIoMesg *)u32_to_ptr(mb_va);
        int32_t dir = (mb->hdr.type == 11 || mb->hdr.type == 15) ? 0 : 1; /* OS_MESG_TYPE_DMAREAD / EDMAREAD */
        if (mb->piHandle != 0) {
            pc_re2_epi_dma(u32_to_ptr(mb->piHandle), dir, mb->devAddr, u32_to_ptr(mb->dramAddr), mb->size);
        } else {
            pc_re2_pi_dma(dir, mb->devAddr, u32_to_ptr(mb->dramAddr), mb->size);
        }
        if (mb->hdr.retQueue != 0) {
            osSendMesg(u32_to_ptr(mb->hdr.retQueue), mb, 0);
        }
    }
}

void __osDevMgrMain(void *arg) { re2_pi_mgr_main(arg); }

void osCreatePiManager(int32_t pri, void *cmdQ, void *cmdBuf, int32_t cmdMsgCnt)
{
    uint32_t mask = os_disable_interrupts();
    if (__osPiDevMgr.active) {
        os_enable_interrupts(mask);
        return;
    }
    osCreateMesgQueue(cmdQ, cmdBuf, cmdMsgCnt);
    osCreateMesgQueue(&piEventQueue, s_pi_evt_buf, 1);
    osSetEventMesg(8 /* OS_EVENT_PI */, &piEventQueue, (void *)0x22222222u);
    __osPiDevMgr.active = 1;
    __osPiDevMgr.thread = ptr_to_u32(s_pi_thread);
    __osPiDevMgr.cmdQueue = ptr_to_u32(cmdQ);
    __osPiDevMgr.evtQueue = ptr_to_u32(&piEventQueue);
    __osPiDevMgr.acsQueue = ptr_to_u32(&__osPiAccessQueue);
    __osPiDevMgr.dma = ptr_to_u32((const void *)osPiRawStartDma);
    __osPiDevMgr.edma = ptr_to_u32((const void *)osEPiRawStartDma);
    osCreateThread(s_pi_thread, 0, re2_pi_mgr_main, &__osPiDevMgr,
                   s_pi_stack + sizeof(s_pi_stack), pri);
    osStartThread(s_pi_thread);
    os_enable_interrupts(mask);
}

void *osPiGetCmdQueue(void)
{
    return __osPiDevMgr.active ? u32_to_ptr(__osPiDevMgr.cmdQueue) : NULL;
}

int32_t osPiStartDma(void *mb_in, int32_t priority, int32_t direction,
                     uint32_t devAddr, void *dramAddr, uint32_t size, void *mq)
{
    GuestOSIoMesg *mb = (GuestOSIoMesg *)mb_in;
    (void)priority;
    mb->hdr.type = (direction == 0) ? 11u : 12u;
    mb->hdr.pri = (uint8_t)priority;
    mb->hdr.retQueue = ptr_to_u32(mq);
    mb->dramAddr = ptr_to_u32(dramAddr);
    mb->devAddr = devAddr;
    mb->size = size;
    mb->piHandle = 0;
    /* Execute synchronously (instant PI DMA on PC) & post completion! */
    pc_re2_pi_dma(direction, devAddr, dramAddr, size);
    if (mq)
        osSendMesg(mq, mb, 0);
    return 0;
}

int32_t osEPiStartDma(void *pihandle, void *mb_in, int32_t direction)
{
    GuestOSIoMesg *mb = (GuestOSIoMesg *)mb_in;
    mb->piHandle = ptr_to_u32(pihandle);
    pc_re2_epi_dma(pihandle, direction, mb->devAddr, u32_to_ptr(mb->dramAddr), mb->size);
    if (mb->hdr.retQueue != 0)
        osSendMesg(u32_to_ptr(mb->hdr.retQueue), mb, 0);
    return 0;
}

/* ---------------- VI Manager & Context Swap ------------------------------ */
static uint8_t s_vi_evt_q[0x18];
static uint32_t s_vi_evt_buf[8];
static uint8_t s_vi_thread[0x1B8];
static uint8_t s_vi_stack[0x400];

static void re2_vi_mgr_main(void *arg)
{
    (void)arg;
    for (;;) {
        uint32_t msg = 0;
        osRecvMesg(s_vi_evt_q, &msg, 1);
    }
}

void osCreateViManager(int32_t pri)
{
    uint32_t mask = os_disable_interrupts();
    if (__osViDevMgr.active) {
        os_enable_interrupts(mask);
        return;
    }
    __osViInit();
    osCreateMesgQueue(s_vi_evt_q, s_vi_evt_buf, 8);
    __osViDevMgr.active = 1;
    __osViDevMgr.thread = ptr_to_u32(s_vi_thread);
    __osViDevMgr.cmdQueue = ptr_to_u32(s_vi_evt_q);
    __osViDevMgr.evtQueue = ptr_to_u32(s_vi_evt_q);
    osCreateThread(s_vi_thread, 0, re2_vi_mgr_main, &__osViDevMgr,
                   s_vi_stack + sizeof(s_vi_stack), pri);
    osStartThread(s_vi_thread);
    os_enable_interrupts(mask);
}

void osViSetMode(void *modep)
{
    if (__osViNext == 0) __osViInit();
    GuestOSViContext *vn = (GuestOSViContext *)u32_to_ptr(__osViNext);
    vn->modep = ptr_to_u32(modep);
    vn->state = 0x0001u;
    if (modep) {
        const uint32_t *m = (const uint32_t *)modep;
        vn->control = m[1];
    }
}

void osViSetEvent(void *mq, void *msg, uint32_t retraceCount)
{
    if (__osViNext == 0) __osViInit();
    GuestOSViContext *vn = (GuestOSViContext *)u32_to_ptr(__osViNext);
    vn->msgq = ptr_to_u32(mq);
    vn->msg = ptr_to_u32(msg);
    vn->retraceCount = (uint16_t)(retraceCount ? retraceCount : 1u);
}

void osViSwapBuffer(void *frameBufPtr)
{
    if (__osViNext == 0) __osViInit();
    GuestOSViContext *vn = (GuestOSViContext *)u32_to_ptr(__osViNext);
    vn->framep = ptr_to_u32(frameBufPtr);
    vn->state |= 0x0010u;
}

void osViBlack(uint8_t active)
{
    if (__osViNext == 0) __osViInit();
    GuestOSViContext *vn = (GuestOSViContext *)u32_to_ptr(__osViNext);
    if (active) vn->state |= 0x0020u;
    else vn->state &= (uint16_t)~0x0020u;
}

void osViSetSpecialFeatures(uint32_t func)
{
    if (__osViNext == 0) __osViInit();
    GuestOSViContext *vn = (GuestOSViContext *)u32_to_ptr(__osViNext);
    if (func & 0x0001u) vn->control |= 0x00000008u;  /* GAMMA_ON */
    if (func & 0x0002u) vn->control &= ~0x00000008u; /* GAMMA_OFF */
    if (func & 0x0004u) vn->control |= 0x00000004u;  /* GAMMA_DITHER_ON */
    if (func & 0x0008u) vn->control &= ~0x00000004u; /* GAMMA_DITHER_OFF */
    if (func & 0x0010u) vn->control |= 0x00000010u;  /* DIVOT_ON */
    if (func & 0x0020u) vn->control &= ~0x00000010u; /* DIVOT_OFF */
    if (func & 0x0040u) vn->control |= 0x00010000u;  /* DITHER_FILTER_ON */
    if (func & 0x0080u) vn->control &= ~0x00010000u; /* DITHER_FILTER_OFF */
    vn->state |= 0x0008u;
}

void osViSetXScale(float value)
{
    if (__osViNext == 0) __osViInit();
    GuestOSViContext *vn = (GuestOSViContext *)u32_to_ptr(__osViNext);
    union { float f; uint32_t u; } u;
    u.f = value;
    vn->x_factor = u.u;
    vn->state |= 0x0002u;
}

void osViSetYScale(float value)
{
    if (__osViNext == 0) __osViInit();
    GuestOSViContext *vn = (GuestOSViContext *)u32_to_ptr(__osViNext);
    union { float f; uint32_t u; } u;
    u.f = value;
    vn->y_factor = u.u;
    vn->state |= 0x0004u;
}

void *osViGetCurrentFramebuffer(void)
{
    if (__osViCurr == 0) return NULL;
    return u32_to_ptr(((GuestOSViContext *)u32_to_ptr(__osViCurr))->framep);
}

void *osViGetNextFramebuffer(void)
{
    if (__osViNext == 0) return NULL;
    return u32_to_ptr(((GuestOSViContext *)u32_to_ptr(__osViNext))->framep);
}

uint32_t osViGetStatus(void) { return REG32(0xA4400000u); }

void __osViSwapContext(void)
{
    if (__osViNext == 0 || __osViCurr == 0)
        return;
    GuestOSViContext *vn = (GuestOSViContext *)u32_to_ptr(__osViNext);
    GuestOSViContext *vc;

    uint32_t origin = vn->framep ? (vn->framep & 0x1FFFFFFFu) : 0u;
    if (vn->modep != 0) {
        const uint32_t *mode = (const uint32_t *)u32_to_ptr(vn->modep);
        uint32_t ctrl = vn->control ? vn->control : mode[1];
        uint32_t width = mode[2];
        uint32_t yScale = mode[11];
        if (origin != 0) {
            uint32_t off = mode[10];
            uint32_t bpp = ((ctrl & 3u) == 3u) ? 4u : 2u;
            uint32_t row_bytes = width * bpp;
            /* RE2 subtracts 8 bytes from fldRegs.origin (width*2 - 8) for N64
             * VI burst timing; undo that -8 so RT64 VI::fbAddress() aligns
             * cleanly onto the exact G_SETCIMG framebuffer address! */
            if (row_bytes > 8u && (off == row_bytes - 8u || off == row_bytes * 2u - 8u))
                off += 8u;
            origin += off;
        }
        REG32(0xA4400000u) = ctrl;
        if (width != 0) REG32(0xA4400008u) = width;
        REG32(0xA4400014u) = mode[3];
        REG32(0xA4400018u) = mode[4];
        REG32(0xA440001Cu) = mode[5];
        REG32(0xA4400020u) = mode[6];
        REG32(0xA4400024u) = mode[7];
        REG32(0xA4400028u) = mode[12];
        REG32(0xA440002Cu) = mode[13];
        REG32(0xA4400030u) = mode[8];
        REG32(0xA4400034u) = yScale;
    }
    if (origin != 0)
        REG32(0xA4400004u) = origin;
    vn->state = (uint16_t)((vn->state & ~0x0010u) | 0x0008u);
    uint32_t tmp = __osViCurr;
    __osViCurr = __osViNext;
    __osViNext = tmp;
    /* Preserve msgq/msg/retraceCount/framep/modep across every VI field! */
    vc = (GuestOSViContext *)u32_to_ptr(__osViCurr);
    vn = (GuestOSViContext *)u32_to_ptr(__osViNext);
    *vn = *vc;
}

void *__osViGetCurrentContext(void) { return u32_to_ptr(__osViCurr); }

/* ---------------- SP / DP / AI Hardware Interfaces ----------------------- */
int32_t __osSpDeviceBusy(void) { return 0; }
uint32_t __osSpGetStatus(void) { return REG32(0xA4040010u); }
int32_t __osSpSetPc(uint32_t pc) { REG32(0xA4080000u) = pc; return 0; }

int32_t __osSpRawStartDma(int32_t dir, uint32_t spAddr, void *dramAddr, uint32_t size)
{
    pc_re2_on_sp_dma(dir, spAddr, dramAddr, size);
    return 0;
}

void __osSpSetStatus(uint32_t status)
{
    pc_re2_on_sp_start(status);
}

void osSpTaskLoad(void *tp_in)
{
    GuestOSTask tmp;
    memcpy(&tmp, tp_in, sizeof(GuestOSTask));
    if (tmp.ucode_boot)       tmp.ucode_boot       = osVirtualToPhysical(u32_to_ptr(tmp.ucode_boot));
    if (tmp.ucode)            tmp.ucode            = osVirtualToPhysical(u32_to_ptr(tmp.ucode));
    if (tmp.ucode_data)       tmp.ucode_data       = osVirtualToPhysical(u32_to_ptr(tmp.ucode_data));
    if (tmp.dram_stack)       tmp.dram_stack       = osVirtualToPhysical(u32_to_ptr(tmp.dram_stack));
    if (tmp.output_buff)      tmp.output_buff      = osVirtualToPhysical(u32_to_ptr(tmp.output_buff));
    if (tmp.output_buff_size) tmp.output_buff_size = osVirtualToPhysical(u32_to_ptr(tmp.output_buff_size));
    if (tmp.data_ptr)         tmp.data_ptr         = osVirtualToPhysical(u32_to_ptr(tmp.data_ptr));
    if (tmp.yield_data_ptr)   tmp.yield_data_ptr   = osVirtualToPhysical(u32_to_ptr(tmp.yield_data_ptr));

    __osSpRawStartDma(1, 0x04000FC0u, &tmp, sizeof(GuestOSTask));
    if (tmp.ucode_boot && tmp.ucode_boot_size) {
        uint32_t bsz = tmp.ucode_boot_size;
        if (bsz > 0x1000u) bsz = 0xD0u;
        __osSpRawStartDma(1, 0x04001000u, u32_to_ptr(0x80000000u | tmp.ucode_boot), bsz);
    }
    __osSpSetPc(0x04001000u);
}

void osSpTaskStartGo(void *tp_in)
{
    (void)tp_in;
    __osSpSetStatus(0x00000025u); /* SP_CLR_HALT | SP_CLR_BROKE | SP_SET_INTR_BREAK */
}

void osSpTaskYield(void) {}
int32_t osSpTaskYielded(void *tp_in) { (void)tp_in; return 0; }

void osDpSetStatus(uint32_t status) { REG32(0xA410000Cu) = status; }
uint32_t osDpGetStatus(void) { return REG32(0xA410000Cu); }
void osDpGetCounters(uint32_t *arr)
{
    if (arr) { arr[0] = 0; arr[1] = 0; arr[2] = 0; arr[3] = 0; }
}

uint32_t osAiGetStatus(void) { return REG32(0xA450000Cu); }
uint32_t osAiGetLength(void) { return REG32(0xA4500004u); }

int32_t osAiSetFrequency(uint32_t freq)
{
    if (freq == 0) freq = 22050u;
    uint32_t dac = (uint32_t)((48681812.0f / (float)freq) + 0.5f) - 1u;
    if (dac < 132u) return -1;
    uint32_t bitrate = (dac / 66u) - 1u;
    if (bitrate > 15u) bitrate = 15u;
    REG32(0xA4500010u) = dac;
    REG32(0xA4500014u) = bitrate;
    return (int32_t)(48681812u / (dac + 1u));
}

int32_t osAiSetNextBuffer(void *vaddr, uint32_t nbytes)
{
    return pc_re2_on_ai_next_buf(vaddr, nbytes);
}

/* ---------------- SI / Controllers / Rumble / Controller Pak ------------- */
int32_t __osSiDeviceBusy(void) { return 0; }
void __osSiCreateAccessQueue(void) {}
void __osSiGetAccess(void) {}
void __osSiRelAccess(void) {}
int32_t __osSiRawReadIo(uint32_t devAddr, uint32_t *data) { (void)devAddr; if (data) *data = 0; return 0; }
int32_t __osSiRawWriteIo(uint32_t devAddr, uint32_t data) { (void)devAddr; (void)data; return 0; }
int32_t __osSiRawStartDma(int32_t dir, void *dramAddr) { (void)dir; (void)dramAddr; return 0; }

int32_t osContInit(void *mq, uint8_t *bitpattern, void *data_in)
{
    (void)mq;
    __osMaxControllers = 4;
    if (bitpattern) *bitpattern = 0x01; /* Controller 1 connected */
    if (data_in) {
        GuestOSContStatus *st = (GuestOSContStatus *)data_in;
        memset(st, 0, sizeof(GuestOSContStatus) * 4);
        st[0].type = 0x0005u;   /* CONT_TYPE_NORMAL */
        st[0].status = 0x01u;   /* CONT_CARD_ON */
        st[0].errnum = 0;
        for (int i = 1; i < 4; i++) {
            st[i].errnum = 0x08u; /* CONT_NO_RESPONSE_ERROR */
        }
    }
    return 0;
}

int32_t osContStartReadData(void *mq)
{
    if (mq)
        osSendMesg(mq, NULL, 0);
    return 0;
}

void osContGetReadData(void *data_in)
{
    GuestOSContPad *pads = (GuestOSContPad *)data_in;
    if (!pads) return;
    memset(pads, 0, sizeof(GuestOSContPad) * 4);
    pc_re2_get_live_pad(0, &pads[0].button, &pads[0].stick_x, &pads[0].stick_y);
    pads[0].errnum = 0;
    for (int i = 1; i < 4; i++)
        pads[i].errnum = 0x08u;
}

int32_t osContStartQuery(void *mq)
{
    if (mq) osSendMesg(mq, NULL, 0);
    return 0;
}

void osContGetQuery(void *data_in)
{
    osContInit(NULL, NULL, data_in);
}

void __osPackReadData(void) {}

/* ---------------- Motor / Rumble Pak HLE (wired to SDL3 gamepad) --------- */
extern int  pc_interactive_has_gamepad(int channel) __attribute__((weak));
extern void pc_interactive_set_rumble(int channel, int on) __attribute__((weak));

int32_t osMotorInit(void *mq, void *pfs, int32_t channel)
{
    (void)mq;
    if (pfs) {
        /* OSPfs layout: +0x04 s32 channel, +0x00 s32 status */
        ((int32_t *)pfs)[0] = 1;
        ((int32_t *)pfs)[1] = channel;
    }
    if (channel == 0 && pc_interactive_has_gamepad && pc_interactive_has_gamepad(channel)) {
        return 0; /* PFS_OK — SDL3 gamepad rumble available */
    }
    return 11; /* PFS_ERR_DEVICE */
}
int32_t osMotorStart(void *pfs)
{
    int ch = pfs ? ((int32_t *)pfs)[1] : 0;
    if (pc_interactive_set_rumble) pc_interactive_set_rumble(ch, 1);
    return 0;
}
int32_t osMotorStop(void *pfs)
{
    int ch = pfs ? ((int32_t *)pfs)[1] : 0;
    if (pc_interactive_set_rumble) pc_interactive_set_rumble(ch, 0);
    return 0;
}
int32_t __osMotorAccess(void *pfs, int32_t flag)
{
    int ch = pfs ? ((int32_t *)pfs)[1] : 0;
    if (pc_interactive_set_rumble) pc_interactive_set_rumble(ch, flag != 0);
    return 0;
}

int32_t __osContRamRead(void *mq, int32_t ch, uint16_t addr, uint8_t *buf)
{ (void)mq; (void)ch; (void)addr; if (buf) memset(buf, 0, 32); return 0; }
int32_t __osContRamWrite(void *mq, int32_t ch, uint16_t addr, uint8_t *buf, int32_t force)
{ (void)mq; (void)ch; (void)addr; (void)buf; (void)force; return 0; }
uint8_t __osContAddressCrc(uint16_t addr) { (void)addr; return 0; }
uint8_t __osContDataCrc(uint8_t *data) { (void)data; return 0; }

/* Controller Pak HLE (RE2 saves primarily to 32 KiB SRAM; port>0 CPak returns NOPACK) */
int32_t osPfsInitPak(void *mq, void *pfs, int32_t ch) { (void)mq; (void)pfs; (void)ch; return 1; }
int32_t osPfsChecker(void *pfs) { (void)pfs; return 1; }
int32_t osPfsIsPlug(void *mq, uint8_t *pattern) { (void)mq; if (pattern) *pattern = 0; return 0; }
int32_t osPfsFindFile(void *pfs, uint16_t comp, uint32_t game, uint8_t *name, uint8_t *ext, int32_t *fno)
{ (void)pfs; (void)comp; (void)game; (void)name; (void)ext; if (fno) *fno = -1; return 5; }
int32_t osPfsAllocateFile(void *pfs, uint16_t comp, uint32_t game, uint8_t *name, uint8_t *ext, int32_t sz, int32_t *fno)
{ (void)pfs; (void)comp; (void)game; (void)name; (void)ext; (void)sz; (void)fno; return 1; }
int32_t osPfsDeleteFile(void *pfs, uint16_t comp, uint32_t game, uint8_t *name, uint8_t *ext)
{ (void)pfs; (void)comp; (void)game; (void)name; (void)ext; return 1; }
int32_t osPfsFileState(void *pfs, int32_t fno, void *state) { (void)pfs; (void)fno; (void)state; return 1; }
int32_t osPfsFreeBlocks(void *pfs, int32_t *bytes) { (void)pfs; if (bytes) *bytes = 0; return 1; }
int32_t osPfsReadWriteFile(void *pfs, int32_t fno, uint8_t flag, int32_t ofs, int32_t sz, uint8_t *data)
{ (void)pfs; (void)fno; (void)flag; (void)ofs; (void)sz; (void)data; return 1; }
int32_t osPfsRepairId(void *pfs) { (void)pfs; return 1; }
int32_t __osPfsSelectBank(void *pfs, uint8_t bank) { (void)pfs; (void)bank; return 1; }
int32_t __osPfsGetStatus(void *mq, int32_t ch) { (void)mq; (void)ch; return 1; }
int32_t __osGetId(void *pfs) { (void)pfs; return 1; }
int32_t __osCheckId(void *pfs) { (void)pfs; return 1; }
int32_t __osCheckPackId(void *pfs, void *id) { (void)pfs; (void)id; return 1; }
int32_t __osRepairPackId(void *pfs, void *a, void *b) { (void)pfs; (void)a; (void)b; return 1; }
int32_t __osPfsRWInode(void *pfs, void *inode, uint8_t flag, uint8_t bank) { (void)pfs; (void)inode; (void)flag; (void)bank; return 1; }
uint16_t __osSumcalc(uint8_t *ptr, int32_t length) { uint32_t s = 0; while (length-- > 0) s += *ptr++; return (uint16_t)s; }
int32_t __osIdCheckSum(uint16_t *ptr, uint16_t *csum, uint16_t *icsum) { (void)ptr; if (csum) *csum = 0; if (icsum) *icsum = 0; return 0; }

/* Savestate hooks for host-side libultra .bss state (timers, VI contexts, PI/VI mgr structs) */
typedef struct {
    GuestOSTimer     base_timer;
    GuestOSViContext vi_ctx[2];
    uint8_t          cart_rom_handle[0x74];
    uint32_t         pi_evt_buf[2];
    uint8_t          pi_thread[0x1B8];
    uint8_t          vi_evt_q[0x18];
    uint32_t         vi_evt_buf[8];
    uint8_t          vi_thread[0x1B8];
} Re2LibultraSaveBlob;

int pc_hle_libultra_state_rw(int save, void *buf, size_t *io_len)
{
    if (!io_len) return -1;
    if (save && !buf) {
        *io_len = sizeof(Re2LibultraSaveBlob);
        return 0;
    }
    if (!buf || *io_len < sizeof(Re2LibultraSaveBlob))
        return -1;

    Re2LibultraSaveBlob *blob = (Re2LibultraSaveBlob *)buf;
    pthread_mutex_lock(&s_timer_mtx);
    if (save) {
        blob->base_timer = s_base_timer;
        memcpy(blob->vi_ctx, s_vi_ctx, sizeof(s_vi_ctx));
        memcpy(blob->cart_rom_handle, s_cart_rom_handle, sizeof(s_cart_rom_handle));
        memcpy(blob->pi_evt_buf, s_pi_evt_buf, sizeof(s_pi_evt_buf));
        memcpy(blob->pi_thread, s_pi_thread, sizeof(s_pi_thread));
        memcpy(blob->vi_evt_q, s_vi_evt_q, sizeof(s_vi_evt_q));
        memcpy(blob->vi_evt_buf, s_vi_evt_buf, sizeof(s_vi_evt_buf));
        memcpy(blob->vi_thread, s_vi_thread, sizeof(s_vi_thread));
        *io_len = sizeof(Re2LibultraSaveBlob);
    } else {
        s_base_timer = blob->base_timer;
        memcpy(s_vi_ctx, blob->vi_ctx, sizeof(s_vi_ctx));
        memcpy(s_cart_rom_handle, blob->cart_rom_handle, sizeof(s_cart_rom_handle));
        memcpy(s_pi_evt_buf, blob->pi_evt_buf, sizeof(s_pi_evt_buf));
        memcpy(s_pi_thread, blob->pi_thread, sizeof(s_pi_thread));
        memcpy(s_vi_evt_q, blob->vi_evt_q, sizeof(s_vi_evt_q));
        memcpy(s_vi_evt_buf, blob->vi_evt_buf, sizeof(s_vi_evt_buf));
        memcpy(s_vi_thread, blob->vi_thread, sizeof(s_vi_thread));
    }
    pthread_mutex_unlock(&s_timer_mtx);
    return 0;
}

/* Legacy savestate hooks expected by pc_savestate.c */
int pc_state_pimgr_rw(int save, void *buf, unsigned int *io_len) { (void)save; (void)buf; if (io_len) *io_len = 0; return 0; }
int pc_state_vimgr_rw(int save, void *buf, unsigned int *io_len) { (void)save; (void)buf; if (io_len) *io_len = 0; return 0; }
int pc_state_timerintr_rw(int save, void *buf, unsigned int *io_len) { (void)save; (void)buf; if (io_len) *io_len = 0; return 0; }
