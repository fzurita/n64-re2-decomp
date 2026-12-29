/* game/sys/sram_save.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define SRAM_SIZE                0x8000
#define SRAM_PHYS_ADDR           0x08000000
#define SRAM_KSEG1_ADDR          0xA8000000
#define SRAM_MAGIC_BIO2          0x42494F32
#define SRAM_DMA_READ            0
#define SRAM_DMA_WRITE           1
#define SRAM_MESG_BLOCK          1
#define SRAM_PI_TYPE             3
#define SRAM_PI_LATENCY          5
#define SRAM_PI_PULSE            0xC
#define SRAM_PI_PAGE_SIZE        0xD
#define SRAM_PI_REL_DURATION     2
#define SRAM_PI_DOMAIN           1
#define SRAM_TRANSFER_INFO_SIZE  0x60
#define SRAM_ERR_VERIFY_FAILED   (-2)

typedef struct {
    s32 magic;
    s32 header_word;
} SramHeader;
typedef struct {
    u8 pad0[0x18498];
    s32 sram_slot_flags;
    u8 pad1[0x199B4 - 0x1849C];
    s32 sram_status_flags;
} SramGameState;
typedef struct {
    u16 type;
    u8 pri;
    u8 status;
    F5_PTR_CELL(void) retQueue;
    F5_PTR_CELL(void) dramAddr;
    u32 devAddr;
    u32 size;
    F5_PTR_CELL(void) piHandle;
} OSIoMesg;
typedef struct SramPiHandle {
    F5_PTR_CELL(struct SramPiHandle) next;
    u8 type;
    u8 latency;
    u8 page_size;
    u8 rel_duration;
    u8 pulse;
    u8 domain;
    s32 base_address;
    u8 pad2[4];
    u8 transfer_info[0x60];
} SramPiHandle;

extern SramGameState g_game_state;
extern s32 g_sram_dma_mesg_queue;
extern s32 g_sram_dma_mesg_buf;
extern s32 g_sram_pi_handle;
extern F5_PTR_CELL(SramPiHandle) g_os_pi_handle_list;

extern void bzero(void *, unsigned long);
extern s32 osEPiStartDma(void *, OSIoMesg *, s32);
extern void osInvalDCache(void *, s32);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSetIntMask(s32);
extern void osCreateMesgQueue(void *, void *, s32);
s32 sram_read_or_format(s32 *buf);
s32 sram_write_and_verify(s32 *buf);
void sram_init_pi_handle(SramPiHandle *handle);

void sram_clear_state_flags(void) {
    g_game_state.sram_status_flags = 0;
    g_game_state.sram_slot_flags = 0;
}

s32 sram_read_header_word(SramHeader *header) {
    sram_read_or_format((s32 *)header);
    return header->header_word;
}

void sram_write_header_word(SramHeader *header, s32 value) {
    sram_read_or_format((s32 *)header);
    header->header_word = value;
    sram_write_and_verify((s32 *)header);
}

s32 sram_read_or_format(s32 *buf) {
    OSIoMesg io;

    sram_init_pi_handle((SramPiHandle *)&g_sram_pi_handle);

    {
        s32 saved = osSetIntMask(1);
        osInvalDCache(buf, SRAM_SIZE);
        osSetIntMask(saved);
    }

    io.pri = 0;
    F5_PTR_SET(io.retQueue, void, &g_sram_dma_mesg_queue);
    F5_PTR_SET(io.dramAddr, void, buf);
    io.devAddr = SRAM_PHYS_ADDR;
    io.size = SRAM_SIZE;
    osEPiStartDma(&g_sram_pi_handle, &io, SRAM_DMA_READ);
    osRecvMesg(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, SRAM_MESG_BLOCK);

    if (*buf != SRAM_MAGIC_BIO2) {
        bzero(buf, SRAM_SIZE);
        *buf = SRAM_MAGIC_BIO2;

        {
            s32 saved = osSetIntMask(1);
            osInvalDCache(buf, SRAM_SIZE);
            osSetIntMask(saved);
        }

        io.pri = 0;
        F5_PTR_SET(io.retQueue, void, &g_sram_dma_mesg_queue);
        F5_PTR_SET(io.dramAddr, void, buf);
        io.devAddr = SRAM_PHYS_ADDR;
        io.size = SRAM_SIZE;
        osEPiStartDma(&g_sram_pi_handle, &io, SRAM_DMA_WRITE);
        osRecvMesg(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, SRAM_MESG_BLOCK);

        bzero(buf, SRAM_SIZE);

        {
            s32 saved = osSetIntMask(1);
            osInvalDCache(buf, SRAM_SIZE);
            osSetIntMask(saved);
        }

        io.pri = 0;
        F5_PTR_SET(io.retQueue, void, &g_sram_dma_mesg_queue);
        F5_PTR_SET(io.dramAddr, void, buf);
        io.devAddr = SRAM_PHYS_ADDR;
        io.size = SRAM_SIZE;
        osEPiStartDma(&g_sram_pi_handle, &io, SRAM_DMA_READ);
        osRecvMesg(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, SRAM_MESG_BLOCK);

        if (*buf != SRAM_MAGIC_BIO2) {
            return SRAM_ERR_VERIFY_FAILED;
        }
        return 1;
    }
    return 0;
}

s32 sram_write_and_verify(s32 *buf) {
    OSIoMesg iom;
    s32 mask;

    *buf = SRAM_MAGIC_BIO2;
    sram_init_pi_handle((SramPiHandle *)&g_sram_pi_handle);
    mask = osSetIntMask(1);
    osInvalDCache(buf, SRAM_SIZE);
    osSetIntMask(mask);

    iom.pri = 0;
    F5_PTR_SET(iom.retQueue, void, &g_sram_dma_mesg_queue);
    F5_PTR_SET(iom.dramAddr, void, buf);
    iom.devAddr = SRAM_PHYS_ADDR;
    iom.size = SRAM_SIZE;
    osEPiStartDma(&g_sram_pi_handle, &iom, SRAM_DMA_WRITE);
    osRecvMesg(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, SRAM_MESG_BLOCK);

    iom.pri = 0;
    F5_PTR_SET(iom.retQueue, void, &g_sram_dma_mesg_queue);
    F5_PTR_SET(iom.dramAddr, void, buf);
    iom.devAddr = SRAM_PHYS_ADDR;
    iom.size = SRAM_SIZE;
    osEPiStartDma(&g_sram_pi_handle, &iom, SRAM_DMA_READ);
    osRecvMesg(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, SRAM_MESG_BLOCK);

    if (*buf != SRAM_MAGIC_BIO2) {
        return SRAM_ERR_VERIFY_FAILED;
    }
    return 0;
}

void sram_init_pi_handle(SramPiHandle *handle) {
    s32 mask;

    if (handle->base_address != (s32)SRAM_KSEG1_ADDR) {
        osCreateMesgQueue(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, 1);
        handle->type = SRAM_PI_TYPE;
        handle->latency = SRAM_PI_LATENCY;
        handle->pulse = SRAM_PI_PULSE;
        handle->page_size = SRAM_PI_PAGE_SIZE;
        handle->rel_duration = SRAM_PI_REL_DURATION;
        handle->base_address = (s32)SRAM_KSEG1_ADDR;
        handle->domain = SRAM_PI_DOMAIN;
        bzero(handle->transfer_info, SRAM_TRANSFER_INFO_SIZE);
        mask = osSetIntMask(1);
        F5_PTR_SET(handle->next, struct SramPiHandle, F5_PTR_GET(g_os_pi_handle_list, SramPiHandle));
        F5_PTR_SET(g_os_pi_handle_list, SramPiHandle, handle);
        osSetIntMask(mask);
    }
}

u32 sram_calc_checksum(u16 *data, s32 byte_len) {
    s32 q = byte_len;
    s32 z = 0;
    s32 n, rem;
    u32 hi, lo;
    s32 i;
    u32 c1, c2;
    if (byte_len < 0) q = byte_len + 3;
    if (((u32)byte_len << 1) & 1U) z = 1;
    hi = 0;
    do { lo = 0; } while (0);
    q >>= 2;
    n = q * 2;
    rem = byte_len - q * 4;
    i = 0;
    if (z < n) {
        do {
            hi += data[i];
            lo += data[i + 1];
            i += 2;
        } while (i < n);
    }
    if (rem > 0) {
        hi += ((u8 *)&data[n])[0] << 8;
    }
    if (rem >= 2) {
        hi += ((u8 *)&data[n])[1];
    }
    if (rem == 3) {
        lo += ((u8 *)&data[n])[2] << 8;
    }
    while ((c1 = hi >> 16, c2 = lo >> 16, c1 != 0 || c2 != 0)) {
        hi = (hi & HALFWORD_MASK) + c2;
        lo = (lo & HALFWORD_MASK) + c1;
    }
    return (hi << 16) + lo;
}
