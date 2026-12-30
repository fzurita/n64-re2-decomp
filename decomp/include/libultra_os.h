/* Clean-room N64 libultra hardware, OS, I/O, GU, and S2DEX ABI declarations. */
#ifndef RE2_LIBULTRA_OS_H
#define RE2_LIBULTRA_OS_H

/* --- Primitive types ---------------------------------------------------- */
#ifndef RE2_BASE_TYPES_H
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#endif

typedef volatile unsigned char vu8;
typedef volatile signed char vs8;
typedef volatile unsigned short vu16;
typedef volatile short vs16;
typedef volatile unsigned int vu32;
typedef volatile int vs32;
typedef volatile unsigned long long vu64;
typedef volatile long long vs64;

#ifndef _SIZE_T_DEF
#define _SIZE_T_DEF
#ifdef PC_PORT
typedef __SIZE_TYPE__ size_t;
#else
typedef unsigned int size_t;
#endif
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

/* --- Compiler & utility macros ------------------------------------------ */
#ifndef __GNUC__
#ifndef __attribute__
#define __attribute__(x)
#endif
#endif

#define ALIGNED(x) __attribute__((aligned(x)))
#define UNUSED __attribute__((unused))
#define ARRLEN(x) ((s32)(sizeof(x) / sizeof((x)[0])))
#define STUBBED_PRINTF(x) ((void)(x))
#define ALIGN8(val) (((val) + 7) & ~7)
#define STACK(stack, size) u64 stack[ALIGN8(size) / sizeof(u64)]
#define STACK_START(stack) ((u8 *)(stack) + sizeof(stack))

#ifndef assert
#ifdef NDEBUG
#define assert(EX) ((void)0)
#else
extern void __assert(const char *, const char *, int);
#define assert(EX) ((EX) ? ((void)0) : __assert("EX", __FILE__, __LINE__))
#endif
#endif

/* --- Varargs (MIPS32 GCC 2.x O32 & host fallback) ----------------------- */
#ifdef PC_PORT
#include <stdarg.h>
#else
#ifndef _STDARG_H
#define _STDARG_H
typedef char *va_list;
#if defined(__mips) && (__mips >= 3)
#define __re2_va_size(t) (((sizeof(t) + 8 - 1) / 8) * 8)
#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last))
#define va_arg(ap, type) \
    ((type *)(void *)((ap) = (char *)(((((__PTRDIFF_TYPE__)(ap) + 8 - 1) & -8) + __re2_va_size(type)))))[-1]
#else
#define __re2_va_size(t) (((sizeof(t) + sizeof(int) - 1) / sizeof(int)) * sizeof(int))
#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last))
#define va_arg(ap, type) \
    (((ap) = (char *)((__alignof__(type) > 4 ? (((int)(ap) + 8 - 1) & -8) : (((int)(ap) + 4 - 1) & -4)) + \
                      __re2_va_size(type))), \
     *(type *)(void *)((ap) - __re2_va_size(type)))
#endif
#define va_end(ap) ((void)0)
#endif
#endif

/* --- Minimal libc / xstdio ABI ------------------------------------------ */
#ifndef _DIV_T_DEF
#define _DIV_T_DEF
typedef struct {
    int quot;
    int rem;
} div_t;
#endif

#ifndef _LDIV_T_DEF
#define _LDIV_T_DEF
typedef struct {
    long quot;
    long rem;
} ldiv_t;
#endif

#ifndef _LLDIV_T_DEF
#define _LLDIV_T_DEF
typedef struct {
    long long quot;
    long long rem;
} lldiv_t;
#endif

#ifdef __sgi
typedef double ldouble;
#else
typedef long double ldouble;
#endif

typedef struct {
    union {
        long long ll;
        ldouble ld;
    } v;
    unsigned char *s;
    int n0;
    int nz0;
    int n1;
    int nz1;
    int n2;
    int nz2;
    int prec;
    int width;
    size_t nchar;
    unsigned int flags;
    char qual;
} _Pft;

#define FLAGS_SPACE 1
#define FLAGS_PLUS  2
#define FLAGS_MINUS 4
#define FLAGS_HASH  8
#define FLAGS_ZERO  16

extern void *memcpy(void *, const void *, size_t);
extern char *strchr(const char *, int);
extern size_t strlen(const char *);
extern void bzero(void *, int);
extern void bcopy(const void *, void *, int);
extern int bcmp(const void *, const void *, int);
extern ldiv_t ldiv(long, long);
extern lldiv_t lldiv(long long, long long);
extern int _Printf(void *pfn(void *, const char *, size_t), void *arg, const char *fmt, va_list ap);
extern void _Litob(_Pft *px, char code);
extern void _Ldtob(_Pft *px, char code);
extern short _Ldunscale(short *pex, ldouble *px);
extern void _Genld(_Pft *px, char code, unsigned char *p, short nsig, short xexp);

/* --- SDK release-version ordering constants ----------------------------- */
#define VERSION_D 1
#define VERSION_E 2
#define VERSION_F 3
#define VERSION_G 4
#define VERSION_H 5
#define VERSION_I 6
#define VERSION_J 7
#define VERSION_K 8
#define VERSION_L 9

/* --- MIPS R4300 address space & CP0 / FPU register bits ----------------- */
#define K0BASE 0x80000000
#define K1BASE 0xA0000000
#define K2BASE 0xC0000000

#define K0_TO_PHYS(x) ((u32)(x) & 0x1FFFFFFF)
#define K1_TO_PHYS(x) ((u32)(x) & 0x1FFFFFFF)
#define PHYS_TO_K0(x) ((u32)(x) | 0x80000000)
#define PHYS_TO_K1(x) ((u32)(x) | 0xA0000000)
#define IS_KSEG0(x)   ((u32)(x) >= K0BASE && (u32)(x) < K1BASE)
#define IS_KSEG1(x)   ((u32)(x) >= K1BASE && (u32)(x) < K2BASE)

#define UT_VEC  K0BASE
#define XUT_VEC (K0BASE + 0x80)
#define ECC_VEC (K0BASE + 0x100)
#define E_VEC   (K0BASE + 0x180)

#define SR_IE    0x00000001
#define SR_EXL   0x00000002
#define SR_IMASK 0x0000FF00
#define SR_IBIT4 0x00000800
#define SR_CU1   0x20000000

#define CAUSE_IP5 0x00001000

#define FPCSR_RM_RN 0x00000000
#define FPCSR_EV    0x00000800
#define FPCSR_FS    0x01000000

/* --- N64 RCP hardware MMIO registers ------------------------------------ */
#ifndef IO_READ
#define IO_READ(addr)        (*(vu32 *)PHYS_TO_K1(addr))
#define IO_WRITE(addr, data) (*(vu32 *)PHYS_TO_K1(addr) = (u32)(data))
#endif

/* RSP (SP) */
#ifndef SP_DMEM_START
#define SP_DMEM_START 0x04000000
#define SP_IMEM_START 0x04001000
#define SP_BASE_REG   0x04040000
#define SP_STATUS_REG (SP_BASE_REG + 0x10)
#define SP_PC_REG     0x04080000
#endif
#define SP_MEM_ADDR_REG  (SP_BASE_REG + 0x00)
#define SP_DRAM_ADDR_REG (SP_BASE_REG + 0x04)
#define SP_RD_LEN_REG    (SP_BASE_REG + 0x08)
#define SP_WR_LEN_REG    (SP_BASE_REG + 0x0C)

#define SP_STATUS_HALT     (1 << 0)
#define SP_STATUS_DMA_BUSY (1 << 2)
#define SP_STATUS_SIG0     (1 << 7)
#define SP_STATUS_SIG1     (1 << 8)
#define SP_STATUS_YIELD    SP_STATUS_SIG0
#define SP_STATUS_YIELDED  SP_STATUS_SIG1

#define SP_CLR_HALT       (1 << 0)
#define SP_SET_HALT       (1 << 1)
#define SP_CLR_BROKE      (1 << 2)
#define SP_CLR_INTR       (1 << 3)
#define SP_SET_INTR       (1 << 4)
#define SP_CLR_SSTEP      (1 << 5)
#define SP_SET_SSTEP      (1 << 6)
#define SP_CLR_INTR_BREAK (1 << 7)
#define SP_SET_INTR_BREAK (1 << 8)
#define SP_CLR_SIG0       (1 << 9)
#define SP_CLR_SIG1       (1 << 11)
#define SP_CLR_SIG2       (1 << 13)
#define SP_CLR_YIELD      SP_CLR_SIG0
#define SP_CLR_YIELDED    SP_CLR_SIG1
#define SP_CLR_TASKDONE   SP_CLR_SIG2

/* RDP Command (DPC) */
#ifndef DPC_BASE_REG
#define DPC_BASE_REG     0x04100000
#define DPC_STATUS_REG   (DPC_BASE_REG + 0x0C)
#define DPC_CLOCK_REG    (DPC_BASE_REG + 0x10)
#define DPC_BUFBUSY_REG  (DPC_BASE_REG + 0x14)
#define DPC_PIPEBUSY_REG (DPC_BASE_REG + 0x18)
#define DPC_TMEM_REG     (DPC_BASE_REG + 0x1C)
#endif
#define DPC_STATUS_TMEM_BUSY (1 << 4)
#define DPC_STATUS_PIPE_BUSY (1 << 5)
#define DPC_STATUS_DMA_BUSY  (1 << 8)

/* MIPS Interface (MI) */
#define MI_BASE_REG      0x04300000
#define MI_INTR_REG      (MI_BASE_REG + 0x08)
#define MI_INTR_MASK_REG (MI_BASE_REG + 0x0C)

/* Video Interface (VI) */
#ifndef VI_BASE_REG
#define VI_BASE_REG    0x04400000
#define VI_CONTROL_REG (VI_BASE_REG + 0x00)
#define VI_ORIGIN_REG  (VI_BASE_REG + 0x04)
#define VI_WIDTH_REG   (VI_BASE_REG + 0x08)
#define VI_INTR_REG    (VI_BASE_REG + 0x0C)
#define VI_CURRENT_REG (VI_BASE_REG + 0x10)
#define VI_BURST_REG   (VI_BASE_REG + 0x14)
#define VI_V_SYNC_REG  (VI_BASE_REG + 0x18)
#define VI_H_SYNC_REG  (VI_BASE_REG + 0x1C)
#define VI_LEAP_REG    (VI_BASE_REG + 0x20)
#define VI_H_START_REG (VI_BASE_REG + 0x24)
#define VI_V_START_REG (VI_BASE_REG + 0x28)
#define VI_V_BURST_REG (VI_BASE_REG + 0x2C)
#define VI_X_SCALE_REG (VI_BASE_REG + 0x30)
#define VI_Y_SCALE_REG (VI_BASE_REG + 0x34)
#endif

#define VI_CTRL_GAMMA_DITHER_ON 0x00004
#define VI_CTRL_GAMMA_ON        0x00008
#define VI_CTRL_DIVOT_ON        0x00010
#define VI_CTRL_ANTIALIAS_MASK  0x00300
#define VI_CTRL_DITHER_FILTER_ON 0x10000

#define VI_NTSC_CLOCK 48681812
#define VI_PAL_CLOCK  49656530
#define VI_MPAL_CLOCK 48628316

/* Audio Interface (AI) */
#ifndef AI_BASE_REG
#define AI_BASE_REG    0x04500000
#define AI_CONTROL_REG (AI_BASE_REG + 0x08)
#define AI_STATUS_REG  (AI_BASE_REG + 0x0C)
#define AI_DACRATE_REG (AI_BASE_REG + 0x10)
#define AI_BITRATE_REG (AI_BASE_REG + 0x14)
#endif
#define AI_DRAM_ADDR_REG  (AI_BASE_REG + 0x00)
#define AI_LEN_REG        (AI_BASE_REG + 0x04)
#define AI_CONTROL_DMA_ON 1
#define AI_STATUS_FIFO_FULL (1 << 31)
#define AI_MAX_DAC_RATE   16384
#define AI_MIN_DAC_RATE   132
#define AI_MAX_BIT_RATE   16
#define AI_NTSC_MAX_FREQ  368000
#define AI_NTSC_MIN_FREQ  3000
#define AI_PAL_MAX_FREQ   376000
#define AI_PAL_MIN_FREQ   3050
#define AI_MPAL_MAX_FREQ  368000
#define AI_MPAL_MIN_FREQ  3000

/* Peripheral Interface (PI) */
#ifndef PI_BASE_REG
#define PI_BASE_REG         0x04600000
#define PI_DRAM_ADDR_REG    (PI_BASE_REG + 0x00)
#define PI_CART_ADDR_REG    (PI_BASE_REG + 0x04)
#define PI_RD_LEN_REG       (PI_BASE_REG + 0x08)
#define PI_WR_LEN_REG       (PI_BASE_REG + 0x0C)
#define PI_STATUS_REG       (PI_BASE_REG + 0x10)
#define PI_BSD_DOM1_LAT_REG (PI_BASE_REG + 0x14)
#define PI_BSD_DOM1_PWD_REG (PI_BASE_REG + 0x18)
#define PI_BSD_DOM1_PGS_REG (PI_BASE_REG + 0x1C)
#define PI_BSD_DOM1_RLS_REG (PI_BASE_REG + 0x20)
#define PI_BSD_DOM2_LAT_REG (PI_BASE_REG + 0x24)
#define PI_BSD_DOM2_PWD_REG (PI_BASE_REG + 0x28)
#define PI_BSD_DOM2_PGS_REG (PI_BASE_REG + 0x2C)
#define PI_BSD_DOM2_RLS_REG (PI_BASE_REG + 0x30)
#endif

#define PI_STATUS_DMA_BUSY (1 << 0)
#define PI_STATUS_IO_BUSY  (1 << 1)
#define PI_STATUS_ERROR    (1 << 2)
#define PI_STATUS_CLR_INTR (1 << 1)
#define PI_CLR_INTR        PI_STATUS_CLR_INTR

#define PI_DOM1_ADDR2 0x10000000
#define PI_DOM2_ADDR1 0x05000000

#define DEVICE_TYPE_CART 0
#define DEVICE_TYPE_64DD 2
#define DEVICE_TYPE_INIT 7

/* Serial Interface (SI) & PIF RAM */
#ifndef SI_BASE_REG
#define SI_BASE_REG   0x04800000
#define SI_STATUS_REG (SI_BASE_REG + 0x18)
#endif
#define SI_DRAM_ADDR_REG      (SI_BASE_REG + 0x00)
#define SI_PIF_ADDR_RD64B_REG (SI_BASE_REG + 0x04)
#define SI_PIF_ADDR_WR64B_REG (SI_BASE_REG + 0x10)
#define SI_STATUS_DMA_BUSY    (1 << 0)
#define SI_STATUS_RD_BUSY     (1 << 1)

#ifndef PIF_RAM_START
#define PIF_RAM_START 0x1FC007C0
#define PIF_RAM_END   0x1FC007FF
#endif

#define CHNL_ERR_MASK 0xC0

/* 64DD (LEO) registers */
#ifndef LEO_BASE_REG
#define LEO_BASE_REG    0x05000000
#define LEO_C2_BUFF     (LEO_BASE_REG + 0x000)
#define LEO_SECTOR_BUFF (LEO_BASE_REG + 0x400)
#endif
#define LEO_CMD        (LEO_BASE_REG + 0x508)
#define LEO_STATUS     (LEO_BASE_REG + 0x508)
#define LEO_BM_CTL     (LEO_BASE_REG + 0x510)
#define LEO_BM_STATUS  (LEO_BASE_REG + 0x510)
#define LEO_SEQ_CTL    (LEO_BASE_REG + 0x518)
#define LEO_SEQ_STATUS (LEO_BASE_REG + 0x518)

#define LEO_STATUS_DATA_REQUEST            0x40000000
#define LEO_STATUS_C2_TRANSFER             0x10000000
#define LEO_STATUS_BUFFER_MANAGER_ERROR    0x08000000
#define LEO_STATUS_BUFFER_MANAGER_INTERRUPT 0x04000000
#define LEO_STATUS_MECHANIC_INTERRUPT      0x02000000

#define LEO_BM_STATUS_RUNNING      0x80000000
#define LEO_BM_STATUS_ERROR        0x04000000
#define LEO_BM_STATUS_MICRO        0x02000000
#define LEO_BM_STATUS_BLOCK        0x01000000
#define LEO_BM_STATUS_C1CORRECTION 0x00800000
#define LEO_BM_STATUS_C1DOUBLE     0x00400000
#define LEO_BM_STATUS_C1SINGLE     0x00200000
#define LEO_BM_STATUS_C1ERROR      0x00010000

#define LEO_BM_CTL_START             0x80000000
#define LEO_BM_CTL_MODE              0x40000000
#define LEO_BM_CTL_IMASK             0x20000000
#define LEO_BM_CTL_RESET             0x10000000
#define LEO_BM_CTL_DISABLE_OR        0x08000000
#define LEO_BM_CTL_DISABLE_C1        0x04000000
#define LEO_BM_CTL_BLOCK             0x02000000
#define LEO_BM_CTL_CLR_MECHANIC_INTR 0x01000000

#define LEO_CMD_TYPE_0 0
#define LEO_CMD_TYPE_1 1
#define LEO_CMD_TYPE_2 2

#define LEO_TRACK_MODE  2
#define LEO_SECTOR_MODE 3

#define LEO_ERROR_GOOD 0
#define LEO_ERROR_4    4
#define LEO_ERROR_22   22
#define LEO_ERROR_23   23
#define LEO_ERROR_24   24
#define LEO_ERROR_29   29

/* --- OS threads --------------------------------------------------------- */
typedef s32 OSPri;
typedef s32 OSId;

typedef union {
    struct {
        f32 f_odd;
        f32 f_even;
    } f;
    f64 d;
} __OSfp;

typedef struct {
    u64 at, v0, v1, a0, a1, a2, a3;
    u64 t0, t1, t2, t3, t4, t5, t6, t7;
    u64 s0, s1, s2, s3, s4, s5, s6, s7;
    u64 t8, t9;
    u64 gp, sp, s8, ra;
    u64 lo, hi;
    u32 sr, pc, cause, badvaddr, rcp;
    u32 fpcsr;
    __OSfp fp0, fp2, fp4, fp6, fp8, fp10, fp12, fp14;
    __OSfp fp16, fp18, fp20, fp22, fp24, fp26, fp28, fp30;
} __OSThreadContext;

typedef struct {
    u32 flag;
    u32 count;
    u64 time;
} __OSThreadprofile_s;

typedef struct OSThread_s {
    struct OSThread_s *next;
    OSPri priority;
    struct OSThread_s **queue;
    struct OSThread_s *tlnext;
    u16 state;
    u16 flags;
    OSId id;
    int fp;
    __OSThreadprofile_s *thprof;
    __OSThreadContext context;
} OSThread;

#define OS_STATE_STOPPED  (1 << 0)
#define OS_STATE_RUNNABLE (1 << 1)
#define OS_STATE_RUNNING  (1 << 2)
#define OS_STATE_WAITING  (1 << 3)

#define OS_PRIORITY_IDLE 0
#define OS_PRIORITY_MAX  255
#define THPROF_IDMAX     64

extern struct __osThreadTail {
    OSThread *next;
    OSPri priority;
} __osThreadTail;

extern OSThread *__osRunningThread;
extern OSThread *__osActiveQueue;
extern OSThread *__osFaultedThread;
extern OSThread *__osRunQueue;

extern void osCreateThread(OSThread *, OSId, void (*)(void *), void *, void *, OSPri);
extern void osDestroyThread(OSThread *);
extern void osYieldThread(void);
extern void osStartThread(OSThread *);
extern void osStopThread(OSThread *);
extern OSId osGetThreadId(OSThread *);
extern void osSetThreadPri(OSThread *, OSPri);
extern OSPri osGetThreadPri(OSThread *);

extern void __osEnqueueAndYield(OSThread **);
extern void __osDequeueThread(OSThread **, OSThread *);
extern void __osEnqueueThread(OSThread **, OSThread *);
extern OSThread *__osPopThread(OSThread **);
extern void __osDispatchThread(void);
extern void __osCleanupThread(void);

/* --- OS messages & events ----------------------------------------------- */
typedef u32 OSEvent;
typedef void *OSMesg;

typedef struct OSMesgQueue_s {
    OSThread *mtqueue;
    OSThread *fullqueue;
    s32 validCount;
    s32 first;
    s32 msgCount;
    OSMesg *msg;
} OSMesgQueue;

typedef struct __OSEventState {
    OSMesgQueue *messageQueue;
    OSMesg message;
} __OSEventState;

#define OS_MESG_NOBLOCK 0
#define OS_MESG_BLOCK   1

#define MQ_GET_COUNT(mq) ((mq)->validCount)
#define MQ_IS_EMPTY(mq)  (MQ_GET_COUNT(mq) == 0)
#define MQ_IS_FULL(mq)   (MQ_GET_COUNT(mq) >= (mq)->msgCount)

#define OS_EVENT_COUNTER         3
#define OS_EVENT_VI              7
#define OS_EVENT_PI              8
#define OS_EVENT_RDB_REQ_RAMROM  18
#define OS_EVENT_RDB_FREE_RAMROM 19

extern __OSEventState __osEventStateTab[];

extern void osCreateMesgQueue(OSMesgQueue *, OSMesg *, s32);
extern s32 osSendMesg(OSMesgQueue *, OSMesg, s32);
extern s32 osJamMesg(OSMesgQueue *, OSMesg, s32);
extern s32 osRecvMesg(OSMesgQueue *, OSMesg *, s32);
extern void osSetEventMesg(OSEvent, OSMesgQueue *, OSMesg);

/* --- OS interrupts, exceptions, CP0, cache, TLB ------------------------- */
typedef u32 OSIntMask;
typedef u32 OSHWIntr;
typedef u32 OSPageMask;

#define OS_IM_RCP      0x00000401
#define OS_IM_PI       0x00100401
#define OS_IM_ALL      0x003FFF01
#define RCP_IMASK      0x003F0000
#define RCP_IMASKSHIFT 16

extern OSIntMask __OSGlobalIntMask;

extern OSIntMask osGetIntMask(void);
extern OSIntMask osSetIntMask(OSIntMask);
extern u32 __osDisableInt(void);
extern void __osRestoreInt(u32);
extern u32 __osGetSR(void);
extern void __osSetSR(u32);
extern u32 __osGetCause(void);
extern void __osSetCause(u32);
extern u32 __osGetCompare(void);
extern void __osSetCompare(u32);
extern u32 __osGetCount(void);
extern void __osSetCount(u32);
extern u32 __osGetConfig(void);
extern void __osSetConfig(u32);
extern u32 __osGetWatchLo(void);
extern void __osSetWatchLo(u32);
extern u32 __osGetFpcCsr(void);
extern u32 __osSetFpcCsr(u32);
extern void __osSetGlobalIntMask(OSHWIntr);
extern void __osResetGlobalIntMask(OSHWIntr);
#if defined(BUILD_VERSION) && (BUILD_VERSION >= VERSION_J)
extern void __osSetHWIntrRoutine(OSHWIntr, s32 (*)(void), void *);
extern void __osGetHWIntrRoutine(OSHWIntr, s32 (**)(void), void **);
#else
extern void __osSetHWIntrRoutine(OSHWIntr, s32 (*)(void));
extern void __osGetHWIntrRoutine(OSHWIntr, s32 (**)(void));
#endif

extern u32 osVirtualToPhysical(void *);
extern void *osPhysicalToVirtual(u32);
extern u32 __osProbeTLB(void *);
extern void osMapTLB(s32, OSPageMask, void *, u32, u32, s32);
extern void osMapTLBRdb(void);
extern void osUnmapTLB(s32);
extern void osUnmapTLBAll(void);
extern void osSetTLBASID(s32);
extern void osInvalDCache(void *, s32);
extern void osInvalICache(void *, s32);
extern void osWritebackDCache(void *, s32);
extern void osWritebackDCacheAll(void);

/* --- OS timers & system globals ----------------------------------------- */
typedef u64 OSTime;

typedef struct OSTimer_s {
    struct OSTimer_s *next;
    struct OSTimer_s *prev;
    OSTime interval;
    OSTime value;
    OSMesgQueue *mq;
    OSMesg msg;
} OSTimer;

#define OS_CLOCK_RATE  62500000LL
#define OS_CPU_COUNTER (OS_CLOCK_RATE * 3 / 4)
#define OS_USEC_TO_CYCLES(n) (((u64)(n) * (OS_CPU_COUNTER / 15625LL)) / (1000000LL / 15625LL))

#ifndef OS_TV_PAL
#define OS_TV_PAL  0
#define OS_TV_NTSC 1
#define OS_TV_MPAL 2
#endif
#define OS_TV_TYPE_PAL  0
#define OS_TV_TYPE_NTSC 1
#define OS_TV_TYPE_MPAL 2

#define OS_APP_NMI_BUFSIZE 64

extern OSTimer *__osTimerList;
extern OSTimer __osBaseTimer;
extern OSTime __osCurrentTime;
extern u32 __osBaseCounter;
extern u32 __osViIntrCount;
extern u32 __osTimerCounter;
extern u32 __osShutdown;

extern s32 osRomType;
extern u32 osRomBase;
extern s32 osTvType;
extern s32 osResetType;
extern s32 osCicId;
extern s32 osVersion;
extern u32 osMemSize;
extern s32 osAppNMIBuffer[];
extern u64 osClockRate;

extern u32 osGetCount(void);
extern OSTime osGetTime(void);
extern void osSetTime(OSTime);
extern int osSetTimer(OSTimer *, OSTime, OSTime, OSMesgQueue *, OSMesg);
extern int osStopTimer(OSTimer *);
extern void __osSetTimerIntr(OSTime);
extern OSTime __osInsertTimer(OSTimer *);
extern void __osTimerInterrupt(void);
extern void __osTimerServicesInit(void);
extern void osInitialize(void);
extern void __osInitialize_common(void);
extern void osExit(void);
extern u32 osGetMemSize(void);
extern s32 osAfterPreNMI(void);

/* --- PI / EPI / DevMgr -------------------------------------------------- */
typedef struct {
    u32 errStatus;
    void *dramAddr;
    void *C2Addr;
    u32 sectorSize;
    u32 C1ErrNum;
    u32 C1ErrSector[4];
} __OSBlockInfo;

typedef struct {
    u32 cmdType;
    u16 transferMode;
    u16 blockNum;
    s32 sectorNum;
    u32 devAddr;
    u32 bmCtlShadow;
    u32 seqCtlShadow;
    __OSBlockInfo block[2];
} __OSTranxInfo;

typedef struct OSPiHandle_s {
    struct OSPiHandle_s *next;
    u8 type;
    u8 latency;
    u8 pageSize;
    u8 relDuration;
    u8 pulse;
    u8 domain;
    u32 baseAddress;
    u32 speed;
    __OSTranxInfo transferInfo;
} OSPiHandle;

typedef struct {
    u8 type;
    u32 address;
} OSPiInfo;

typedef struct {
    u16 type;
    u8 pri;
    u8 status;
    OSMesgQueue *retQueue;
} OSIoMesgHdr;

typedef struct {
    OSIoMesgHdr hdr;
    void *dramAddr;
    u32 devAddr;
    u32 size;
    OSPiHandle *piHandle;
} OSIoMesg;

typedef struct {
    s32 active;
    OSThread *thread;
    OSMesgQueue *cmdQueue;
    OSMesgQueue *evtQueue;
    OSMesgQueue *acsQueue;
    s32 (*dma)(s32, u32, void *, u32);
    s32 (*edma)(OSPiHandle *, s32, u32, void *, u32);
} OSDevMgr;

#define OS_READ  0
#define OS_WRITE 1

#define OS_MESG_PRI_NORMAL 0
#define OS_MESG_PRI_HIGH   1

#define OS_MESG_TYPE_BASE      10
#define OS_MESG_TYPE_LOOPBACK  (OS_MESG_TYPE_BASE + 0)
#define OS_MESG_TYPE_DMAREAD   (OS_MESG_TYPE_BASE + 1)
#define OS_MESG_TYPE_DMAWRITE  (OS_MESG_TYPE_BASE + 2)
#define OS_MESG_TYPE_VRETRACE  (OS_MESG_TYPE_BASE + 3)
#define OS_MESG_TYPE_COUNTER   (OS_MESG_TYPE_BASE + 4)
#define OS_MESG_TYPE_EDMAREAD  (OS_MESG_TYPE_BASE + 5)
#define OS_MESG_TYPE_EDMAWRITE (OS_MESG_TYPE_BASE + 6)

#define OS_PIM_STACKSIZE 4096
#define PI_DOMAIN1 0
#define PI_DOMAIN2 1

extern OSPiHandle *__osPiTable;
extern OSDevMgr __osPiDevMgr;
extern OSPiHandle *__osCurrentHandle[];
extern OSPiHandle CartRomHandle;
extern OSPiHandle LeoDiskHandle;
extern OSMesgQueue __osPiAccessQueue;
extern u32 __osPiAccessQueueEnabled;

#if !defined(BUILD_VERSION) || (BUILD_VERSION < VERSION_J)
#define __osEPiRawStartDma osEPiRawStartDma
#define __osEPiRawReadIo   osEPiRawReadIo
#define __osEPiRawWriteIo  osEPiRawWriteIo
#define __osPiRawStartDma  osPiRawStartDma
#define __osPiRawWriteIo   osPiRawWriteIo
#define __osPiRawReadIo    osPiRawReadIo
#endif

extern u32 osPiGetStatus(void);
extern s32 osPiGetDeviceType(void);
extern s32 osPiWriteIo(u32, u32);
extern s32 osPiReadIo(u32, u32 *);
extern s32 osPiStartDma(OSIoMesg *, s32, s32, u32, void *, u32, OSMesgQueue *);
extern void osCreatePiManager(OSPri, OSMesgQueue *, OSMesg *, s32);
extern OSMesgQueue *osPiGetCmdQueue(void);
extern OSPiHandle *osCartRomInit(void);
extern OSPiHandle *osLeoDiskInit(void);
extern OSPiHandle *osDriveRomInit(void);
extern s32 osEPiDeviceType(OSPiHandle *, OSPiInfo *);
extern s32 osEPiWriteIo(OSPiHandle *, u32, u32);
extern s32 osEPiReadIo(OSPiHandle *, u32, u32 *);
extern s32 osEPiStartDma(OSPiHandle *, OSIoMesg *, s32);
extern s32 osEPiLinkHandle(OSPiHandle *);

extern int __osPiDeviceBusy(void);
extern void __osDevMgrMain(void *);
extern void __osPiCreateAccessQueue(void);
extern void __osPiRelAccess(void);
extern void __osPiGetAccess(void);
extern s32 __osPiRawStartDma(s32, u32, void *, u32);
extern s32 __osPiRawWriteIo(u32, u32);
extern s32 __osPiRawReadIo(u32, u32 *);
extern s32 __osEPiRawWriteIo(OSPiHandle *, u32, u32);
extern s32 __osEPiRawReadIo(OSPiHandle *, u32, u32 *);
extern s32 __osEPiRawStartDma(OSPiHandle *, s32, u32, void *, u32);
extern s32 __osLeoInterrupt(void);
extern void __osLeoAbnormalResume(void);
extern void __osLeoResume(void);

#define WAIT_ON_IOBUSY(stat)                                    \
    {                                                           \
        (stat) = IO_READ(PI_STATUS_REG);                        \
        while ((stat) & (PI_STATUS_IO_BUSY | PI_STATUS_DMA_BUSY)) \
            (stat) = IO_READ(PI_STATUS_REG);                    \
    }                                                           \
    (void)0

#define UPDATE_REG(pihandle, reg, var) \
    if (cHandle->var != (pihandle)->var) \
        IO_WRITE((reg), (pihandle)->var)

#if defined(BUILD_VERSION) && (BUILD_VERSION >= VERSION_J)
#define EPI_SYNC(pihandle, stat, domain)                             \
    WAIT_ON_IOBUSY(stat);                                            \
    (domain) = (pihandle)->domain;                                   \
    if (__osCurrentHandle[(domain)]->type != (pihandle)->type) {     \
        OSPiHandle *cHandle = __osCurrentHandle[(domain)];           \
        if ((domain) == PI_DOMAIN1) {                                \
            UPDATE_REG(pihandle, PI_BSD_DOM1_LAT_REG, latency);      \
            UPDATE_REG(pihandle, PI_BSD_DOM1_PGS_REG, pageSize);     \
            UPDATE_REG(pihandle, PI_BSD_DOM1_RLS_REG, relDuration);  \
            UPDATE_REG(pihandle, PI_BSD_DOM1_PWD_REG, pulse);        \
        } else {                                                     \
            UPDATE_REG(pihandle, PI_BSD_DOM2_LAT_REG, latency);      \
            UPDATE_REG(pihandle, PI_BSD_DOM2_PGS_REG, pageSize);     \
            UPDATE_REG(pihandle, PI_BSD_DOM2_RLS_REG, relDuration);  \
            UPDATE_REG(pihandle, PI_BSD_DOM2_PWD_REG, pulse);        \
        }                                                            \
        cHandle->type = (pihandle)->type;                            \
        cHandle->latency = (pihandle)->latency;                      \
        cHandle->pageSize = (pihandle)->pageSize;                    \
        cHandle->relDuration = (pihandle)->relDuration;              \
        cHandle->pulse = (pihandle)->pulse;                          \
    }                                                                \
    (void)0
#else
#define EPI_SYNC(pihandle, stat, domain)                             \
    WAIT_ON_IOBUSY(stat);                                            \
    (domain) = (pihandle)->domain;                                   \
    if (__osCurrentHandle[(domain)] != (pihandle)) {                 \
        OSPiHandle *cHandle = __osCurrentHandle[(domain)];           \
        if ((domain) == PI_DOMAIN1) {                                \
            UPDATE_REG(pihandle, PI_BSD_DOM1_LAT_REG, latency);      \
            UPDATE_REG(pihandle, PI_BSD_DOM1_PGS_REG, pageSize);     \
            UPDATE_REG(pihandle, PI_BSD_DOM1_RLS_REG, relDuration);  \
            UPDATE_REG(pihandle, PI_BSD_DOM1_PWD_REG, pulse);        \
        } else {                                                     \
            UPDATE_REG(pihandle, PI_BSD_DOM2_LAT_REG, latency);      \
            UPDATE_REG(pihandle, PI_BSD_DOM2_PGS_REG, pageSize);     \
            UPDATE_REG(pihandle, PI_BSD_DOM2_RLS_REG, relDuration);  \
            UPDATE_REG(pihandle, PI_BSD_DOM2_PWD_REG, pulse);        \
        }                                                            \
        __osCurrentHandle[(domain)] = (pihandle);                    \
    }                                                                \
    (void)0
#endif

/* --- Video Interface (VI) ----------------------------------------------- */
typedef struct {
    u32 ctrl;
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u32 vCurrent;
} OSViCommonRegs;

typedef struct {
    u32 origin;
    u32 yScale;
    u32 vStart;
    u32 vBurst;
    u32 vIntr;
} OSViFieldRegs;

typedef struct {
    u8 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;

typedef struct {
    f32 factor;
    u16 offset;
    u32 scale;
} __OSViScale;

typedef struct {
    u16 state;
    u16 retraceCount;
    void *framep;
    OSViMode *modep;
    u32 control;
    OSMesgQueue *msgq;
    OSMesg msg;
    __OSViScale x;
    __OSViScale y;
} __OSViContext;

#define OS_VIM_STACKSIZE 4096

#define OS_VI_GAMMA_ON          0x0001
#define OS_VI_GAMMA_OFF         0x0002
#define OS_VI_GAMMA_DITHER_ON   0x0004
#define OS_VI_GAMMA_DITHER_OFF  0x0008
#define OS_VI_DIVOT_ON          0x0010
#define OS_VI_DIVOT_OFF         0x0020
#define OS_VI_DITHER_FILTER_ON  0x0040
#define OS_VI_DITHER_FILTER_OFF 0x0080

#define VI_STATE_MODE_UPDATED   0x01
#define VI_STATE_XSCALE_UPDATED 0x02
#define VI_STATE_YSCALE_UPDATED 0x04
#define VI_STATE_CTRL_UPDATED   0x08
#define VI_STATE_BUFFER_UPDATED 0x10
#define VI_STATE_BLACK          0x20
#define VI_STATE_REPEATLINE     0x40
#define VI_STATE_FADE           0x80

#define VI_SCALE_MASK      0xFFF
#define VI_2_10_FPART_MASK 0x3FF
#define VI_SUBPIXEL_SH     0x10

extern OSViMode osViModeTable[];
extern OSViMode osViModeNtscLan1;
extern OSViMode osViModePalLan1;
extern OSViMode osViModeMpalLan1;
extern __OSViContext *__osViCurr;
extern __OSViContext *__osViNext;
extern u32 __additional_scanline;
extern OSDevMgr __osViDevMgr;

extern u32 osViGetStatus(void);
extern u32 osViGetCurrentMode(void);
extern u32 osViGetCurrentLine(void);
extern u32 osViGetCurrentField(void);
extern void *osViGetCurrentFramebuffer(void);
extern void *osViGetNextFramebuffer(void);
extern void osViSetXScale(f32);
extern void osViSetYScale(f32);
extern void osViExtendVStart(u32);
extern void osViSetSpecialFeatures(u32);
extern void osViSetMode(OSViMode *);
extern void osViSetEvent(OSMesgQueue *, OSMesg, u32);
extern void osViSwapBuffer(void *);
extern void osViBlack(u8);
extern void osViFade(u8, u16);
extern void osViRepeatLine(u8);
extern void osCreateViManager(OSPri);
extern void __osViSwapContext(void);
extern __OSViContext *__osViGetCurrentContext(void);
extern void __osViInit(void);

/* --- Audio Interface (AI) ----------------------------------------------- */
extern u32 osAiGetStatus(void);
extern u32 osAiGetLength(void);
extern s32 osAiSetFrequency(u32);
extern s32 osAiSetNextBuffer(void *, u32);
extern s32 __osAiDeviceBusy(void);

/* --- RSP (SP) tasks & RDP (DP) ------------------------------------------ */
typedef struct {
    u32 type;
    u32 flags;
    u64 *ucode_boot;
    u32 ucode_boot_size;
    u64 *ucode;
    u32 ucode_size;
    u64 *ucode_data;
    u32 ucode_data_size;
    u64 *dram_stack;
    u32 dram_stack_size;
    u64 *output_buff;
    u64 *output_buff_size;
    u64 *data_ptr;
    u32 data_size;
    u64 *yield_data_ptr;
    u32 yield_data_size;
} OSTask_t;

typedef union {
    OSTask_t t;
    long long int force_structure_alignment;
} OSTask;

typedef u32 OSYieldResult;

#define OS_TASK_YIELDED  0x0001
#define OS_TASK_DP_WAIT  0x0002
#define OS_TASK_LOADABLE 0x0004

#if defined(F3DEX_GBI) || defined(F3DLP_GBI) || defined(F3DEX_GBI_2)
#define OS_YIELD_DATA_SIZE 0xC00
#else
#define OS_YIELD_DATA_SIZE 0x900
#endif

extern u32 __osSpGetStatus(void);
extern void __osSpSetStatus(u32);
extern s32 __osSpSetPc(u32);
extern s32 __osSpRawWriteIo(u32, u32);
extern s32 __osSpRawReadIo(u32, u32 *);
extern s32 __osSpRawStartDma(s32, u32, void *, u32);
extern int __osSpDeviceBusy(void);
extern void osSpTaskLoad(OSTask *);
extern void osSpTaskStartGo(OSTask *);
extern OSYieldResult osSpTaskYielded(OSTask *);

extern u32 osDpGetStatus(void);
extern void osDpSetStatus(u32);
extern void osDpGetCounters(u32 *);
extern s32 osDpSetNextBuffer(void *, u64);
extern int __osDpDeviceBusy(void);

/* --- Serial Interface (SI), Controllers, PFS & Rumble Pak --------------- */
#define MAXCONTROLLERS 4
#define BLOCKSIZE 32
#define EEPROM_BLOCK_SIZE 8

#define CONT_NO_RESPONSE_ERROR 0x08
#define CONT_OVERRUN_ERROR     0x04
#define CONT_CARD_ON           0x01
#define CONT_CARD_PULL         0x02
#define CONT_ADDR_CRC_ER       0x04

#define CHNL_ERR(format) (((format).rxsize & CHNL_ERR_MASK) >> 4)

#define CONT_CMD_REQUEST_STATUS 0
#define CONT_CMD_READ_BUTTON    1
#define CONT_CMD_READ_PAK       2
#define CONT_CMD_WRITE_PAK      3
#define CONT_CMD_RESET          0xFF

#define CONT_CMD_REQUEST_STATUS_TX 1
#define CONT_CMD_READ_BUTTON_TX    1
#define CONT_CMD_READ_PAK_TX       3
#define CONT_CMD_WRITE_PAK_TX      35
#define CONT_CMD_RESET_TX          1

#define CONT_CMD_REQUEST_STATUS_RX 3
#define CONT_CMD_READ_BUTTON_RX    4
#define CONT_CMD_READ_PAK_RX       33
#define CONT_CMD_WRITE_PAK_RX      1
#define CONT_CMD_RESET_RX          3

#define CONT_CMD_NOP 0xFF
#define CONT_CMD_END 0xFE
#define CONT_CMD_EXE 1

#define CONT_ADDR_DETECT  0x8000
#define CONT_ADDR_RUMBLE  0xC000
#define CONT_BLOCKS(x)    ((x) / BLOCKSIZE)
#define CONT_BLOCK_DETECT CONT_BLOCKS(CONT_ADDR_DETECT)
#define CONT_BLOCK_RUMBLE CONT_BLOCKS(CONT_ADDR_RUMBLE)

#define DIR_STATUS_EMPTY    0
#define DIR_STATUS_UNKNOWN  1
#define DIR_STATUS_OCCUPIED 2

#define PFS_READ  0
#define PFS_WRITE 1

#define PFS_FILE_EXT_LEN        4
#define PFS_FILE_NAME_LEN       16
#define PFS_ONE_PAGE            8
#define PFS_MAX_BANKS           62
#define PFS_INODE_SIZE_PER_PAGE 128
#define PFS_BANK_LAPPED_BY      8
#define PFS_SECTOR_PER_BANK     32
#define PFS_SECTOR_SIZE         (PFS_INODE_SIZE_PER_PAGE / PFS_SECTOR_PER_BANK)
#define PFS_INODE_DIST_MAP      (PFS_BANK_LAPPED_BY * PFS_SECTOR_PER_BANK)
#define DEF_DIR_PAGES           2

#define PFS_ID_BANK_256K 0
#define PFS_ID_0AREA     1
#define PFS_ID_1AREA     3
#define PFS_ID_2AREA     4
#define PFS_ID_3AREA     6
#define PFS_LABEL_AREA   7

#define PFS_EOF           1
#define PFS_PAGE_NOT_USED 3

#define PFS_INITIALIZED       0x1
#define PFS_CORRUPTED         0x2
#define PFS_ID_BROKEN         0x4
#define PFS_MOTOR_INITIALIZED 0x8

#define PFS_ERR_NOPACK       1
#define PFS_ERR_NEW_PACK     2
#define PFS_ERR_INCONSISTENT 3
#define PFS_ERR_CONTRFAIL    CONT_OVERRUN_ERROR
#define PFS_ERR_INVALID      5
#define PFS_ERR_BAD_DATA     6
#define PFS_DATA_FULL        7
#define PFS_DIR_FULL         8
#define PFS_ERR_EXIST        9
#define PFS_ERR_ID_FATAL     10
#define PFS_ERR_DEVICE       11

typedef struct {
    u16 type;
    u8 status;
    u8 errno;
} OSContStatus;

typedef struct {
    u16 button;
    s8 stick_x;
    s8 stick_y;
    u8 errno;
} OSContPad;

typedef struct {
    int status;
    OSMesgQueue *queue;
    int channel;
    u8 id[32];
    u8 label[32];
    int version;
    int dir_size;
    int inode_table;
    int minode_table;
    int dir_table;
    int inode_start_page;
    u8 banks;
    u8 activebank;
} OSPfs;

typedef struct {
    u32 file_size;
    u32 game_code;
    u16 company_code;
    char ext_name[4];
    char game_name[16];
} OSPfsState;

typedef struct {
    u32 ramarray[15];
    u32 pifstatus;
} OSPifRam ALIGNED(0x10);

typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u16 button;
    s8 stick_x;
    s8 stick_y;
} __OSContReadFormat;

typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 typeh;
    u8 typel;
    u8 status;
    u8 dummy1;
} __OSContRequesFormat;

typedef struct {
    u8 txsize;
    u8 rxsize;
    u8 cmd;
    u8 typeh;
    u8 typel;
    u8 status;
} __OSContRequesFormatShort;

typedef struct {
    u8 dummy;
    u8 txsize;
    u8 rxsize;
    u8 cmd;
#if defined(BUILD_VERSION) && (BUILD_VERSION >= VERSION_J)
    u8 addrh;
    u8 addrl;
#else
    u16 address;
#endif
    u8 data[BLOCKSIZE];
    u8 datacrc;
} __OSContRamReadFormat;

typedef union {
    struct {
        u8 bank;
        u8 page;
    } inode_t;
    u16 ipage;
} __OSInodeUnit;

typedef struct {
    u32 game_code;
    u16 company_code;
    __OSInodeUnit start_page;
    u8 status;
    s8 reserved;
    u16 data_sum;
    u8 ext_name[PFS_FILE_EXT_LEN];
    u8 game_name[PFS_FILE_NAME_LEN];
} __OSDir;

typedef struct {
    __OSInodeUnit inode_page[128];
} __OSInode;

typedef struct {
    u32 repaired;
    u32 random;
    u64 serial_mid;
    u64 serial_low;
    u16 deviceid;
    u8 banks;
    u8 version;
    u16 checksum;
    u16 inverted_checksum;
} __OSPackId;

typedef struct {
    __OSInode inode;
    u8 bank;
    u8 map[PFS_INODE_DIST_MAP];
} __OSInodeCache;

extern s32 __osEepromRead16K;
extern u8 __osPfsInodeCacheBank;
extern u8 __osContLastCmd;
extern OSPifRam __osContPifRam;
extern OSPifRam __osPfsPifRam;
extern u8 __osMaxControllers;

extern void __osSiGetAccess(void);
extern void __osSiRelAccess(void);
extern int __osSiDeviceBusy(void);
extern void __osSiCreateAccessQueue(void);
extern u32 __osSiGetStatus(void);
extern s32 __osSiRawWriteIo(u32, u32);
extern s32 __osSiRawReadIo(u32, u32 *);
extern s32 __osSiRawStartDma(s32, void *);

extern s32 osContInit(OSMesgQueue *, u8 *, OSContStatus *);
extern s32 osContReset(OSMesgQueue *, OSContStatus *);
extern s32 osContStartQuery(OSMesgQueue *);
extern s32 osContStartReadData(OSMesgQueue *);
extern s32 osContSetCh(u8);
extern void osContGetQuery(OSContStatus *);
extern void osContGetReadData(OSContPad *);

extern s32 osPfsInitPak(OSMesgQueue *, OSPfs *, int);
extern s32 osPfsRepairId(OSPfs *);
extern s32 osPfsInit(OSMesgQueue *, OSPfs *, int);
extern s32 osPfsReFormat(OSPfs *, OSMesgQueue *, int);
extern s32 osPfsChecker(OSPfs *);
extern s32 osPfsAllocateFile(OSPfs *, u16, u32, u8 *, u8 *, int, s32 *);
extern s32 osPfsFindFile(OSPfs *, u16, u32, u8 *, u8 *, s32 *);
extern s32 osPfsDeleteFile(OSPfs *, u16, u32, u8 *, u8 *);
extern s32 osPfsReadWriteFile(OSPfs *, s32, u8, int, int, u8 *);
extern s32 osPfsFileState(OSPfs *, s32, OSPfsState *);
extern s32 osPfsGetLabel(OSPfs *, u8 *, int *);
extern s32 osPfsSetLabel(OSPfs *, u8 *);
extern s32 osPfsIsPlug(OSMesgQueue *, u8 *);
extern s32 osPfsFreeBlocks(OSPfs *, s32 *);
extern s32 osPfsNumFiles(OSPfs *, s32 *, s32 *);
extern s32 osMotorInit(OSMesgQueue *, OSPfs *, int);

extern u16 __osSumcalc(u8 *ptr, int length);
extern s32 __osIdCheckSum(u16 *ptr, u16 *csum, u16 *icsum);
extern s32 __osRepairPackId(OSPfs *pfs, __OSPackId *badid, __OSPackId *newid);
extern s32 __osCheckPackId(OSPfs *pfs, __OSPackId *temp);
extern s32 __osGetId(OSPfs *pfs);
extern s32 __osCheckId(OSPfs *pfs);
extern s32 __osPfsRWInode(OSPfs *pfs, __OSInode *inode, u8 flag, u8 bank);
#if defined(BUILD_VERSION) && (BUILD_VERSION >= VERSION_J)
extern s32 __osPfsSelectBank(OSPfs *pfs, u8 bank);
extern s32 __osPfsReleasePages(OSPfs *pfs, __OSInode *inode, u8 start_page, u8 bank, __OSInodeUnit *last_page);
#else
extern s32 __osPfsSelectBank(OSPfs *pfs);
extern s32 __osPfsReleasePages(OSPfs *pfs, __OSInode *inode, u8 start_page, u16 *sum, u8 bank, __OSInodeUnit *last_page, int flag);
#endif
extern s32 __osPfsDeclearPage(OSPfs *pfs, __OSInode *inode, int file_size_in_pages, int *first_page, u8 bank, int *decleared, int *last_page);
extern s32 __osBlockSum(OSPfs *pfs, u8 page_no, u16 *sum, u8 bank);
extern s32 __osContRamRead(OSMesgQueue *mq, int channel, u16 address, u8 *buffer);
extern s32 __osContRamWrite(OSMesgQueue *mq, int channel, u16 address, u8 *buffer, int force);
extern void __osContGetInitData(u8 *pattern, OSContStatus *data);
extern void __osPackRequestData(u8 cmd);
extern void __osPfsRequestData(u8 cmd);
extern void __osPfsGetInitData(u8 *pattern, OSContStatus *data);
extern u8 __osContAddressCrc(u16 addr);
extern u8 __osContDataCrc(u8 *data);
extern s32 __osPfsGetStatus(OSMesgQueue *queue, int channel);

#define ERRCK(fn)     \
    ret = (fn);       \
    if (ret != 0)     \
        return ret

#if defined(BUILD_VERSION) && (BUILD_VERSION >= VERSION_J)
#define SELECT_BANK(pfs, bank) __osPfsSelectBank((pfs), (bank))
#define SET_ACTIVEBANK_TO_ZERO()          \
    if (pfs->activebank != 0) {           \
        ERRCK(__osPfsSelectBank(pfs, 0)); \
    }                                     \
    (void)0
#else
#define SELECT_BANK(pfs, bank) ((pfs)->activebank = (bank), __osPfsSelectBank((pfs)))
#define SET_ACTIVEBANK_TO_ZERO()       \
    if (pfs->activebank != 0) {        \
        pfs->activebank = 0;           \
        ERRCK(__osPfsSelectBank(pfs)); \
    }                                  \
    (void)0
#endif

#define PFS_CHECK_ID()                        \
    if (__osCheckId(pfs) == PFS_ERR_NEW_PACK) \
        return PFS_ERR_NEW_PACK

#define PFS_CHECK_STATUS()                    \
    if ((pfs->status & PFS_INITIALIZED) == 0) \
        return PFS_ERR_INVALID

#define PFS_GET_STATUS()                    \
    __osSiGetAccess();                      \
    ret = __osPfsGetStatus(queue, channel); \
    __osSiRelAccess();                      \
    if (ret != 0)                           \
        return ret

/* --- Profiling / Debug / Error / Log ------------------------------------ */
typedef struct {
    u16 *histo_base;
    u32 histo_size;
    u32 text_start;
    u32 text_end;
} OSProf;

#define OS_LOG_FLOAT(x) (*(int *)&(x))

extern void __osError(s16, s16, ...);
extern void osAckRamromRead(void);
extern void osAckRamromWrite(void);
extern int sprintf(char *, const char *, ...);
extern void rmonPrintf(const char *, ...);

/* --- Graphics math (GU) & S2DEX ----------------------------------------- */
#ifdef PC_PORT
typedef int Mtx_t[4][4];
#else
typedef long Mtx_t[4][4];
#endif

typedef union {
    Mtx_t m;
    long long int force_structure_alignment;
} Mtx;

#ifdef PC_PORT
#define FTOFIX32(x) ((s32)((x) * (float)0x00010000))
#else
#define FTOFIX32(x) ((long)((x) * (float)0x00010000))
#endif
#define FIX32TOF(x) ((float)(x) * (1.0f / (float)0x00010000))

extern void guMtxIdentF(float mf[4][4]);
extern void guMtxIdent(Mtx *m);
extern void guMtxF2L(float mf[4][4], Mtx *m);
extern void guMtxL2F(float mf[4][4], Mtx *m);
extern void guPerspectiveF(float mf[4][4], u16 *perspNorm, float fovy, float aspect, float near, float far, float scale);
extern void guPerspective(Mtx *m, u16 *perspNorm, float fovy, float aspect, float near, float far, float scale);
extern float cosf(float);
extern float sinf(float);

#define G_IM_FMT_CI      2
#define G_TX_DXT_FRAC    11
#define G_BGLT_LOADBLOCK 0x0033
#define GS_CALC_DXT(line) (((1 << G_TX_DXT_FRAC) - 1) / (line) + 1)

typedef struct {
    u16 imageX;
    u16 imageW;
    s16 frameX;
    u16 frameW;
    u16 imageY;
    u16 imageH;
    s16 frameY;
    u16 frameH;
    u64 *imagePtr;
    u16 imageLoad;
    u8 imageFmt;
    u8 imageSiz;
    u16 imagePal;
    u16 imageFlip;
    u16 tmemW;
    u16 tmemH;
    u16 tmemLoadSH;
    u16 tmemLoadTH;
    u16 tmemSizeW;
    u16 tmemSize;
} uObjBg_t;

typedef struct {
    u16 imageX;
    u16 imageW;
    s16 frameX;
    u16 frameW;
    u16 imageY;
    u16 imageH;
    s16 frameY;
    u16 frameH;
    u64 *imagePtr;
    u16 imageLoad;
    u8 imageFmt;
    u8 imageSiz;
    u16 imagePal;
    u16 imageFlip;
    u16 scaleW;
    u16 scaleH;
    s32 imageYorig;
    u8 padding[4];
} uObjScaleBg_t;

typedef union {
    uObjBg_t b;
    uObjScaleBg_t s;
    long long int force_structure_alignment;
} uObjBg;

extern void guS2DInitBg(uObjBg *bg);

#endif /* RE2_LIBULTRA_OS_H */
