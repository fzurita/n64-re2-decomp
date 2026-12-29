/* game/sys/sram_save.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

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
    void *retQueue;
    void *dramAddr;
    u32 devAddr;
    u32 size;
    void *piHandle;
} OSIoMesg;
typedef struct SramPiHandle {
    struct SramPiHandle *next;
    u8 type;
    u8 latency;
    u8 page_size;
    u8 rel_duration;
    u8 pulse;
    u8 domain;
    u8 pad[2];
    s32 base_address;
    u8 pad2[4];
    u8 transfer_info[0x60];
} SramPiHandle;

extern SramGameState g_game_state;
extern s32 g_sram_dma_mesg_queue;
extern s32 g_sram_dma_mesg_buf;
extern s32 g_sram_pi_handle;
extern SramPiHandle *g_os_pi_handle_list;

extern void bzero(void *, s32);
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

    sram_init_pi_handle(&g_sram_pi_handle);

    {
        s32 saved = osSetIntMask(1);
        osInvalDCache(buf, 0x8000);
        osSetIntMask(saved);
    }

    io.pri = 0;
    io.retQueue = &g_sram_dma_mesg_queue;
    io.dramAddr = buf;
    io.devAddr = 0x08000000;
    io.size = 0x8000;
    osEPiStartDma(&g_sram_pi_handle, &io, 0);
    osRecvMesg(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, 1);

    if (*buf != 0x42494F32) {
        bzero(buf, 0x8000);
        *buf = 0x42494F32;

        {
            s32 saved = osSetIntMask(1);
            osInvalDCache(buf, 0x8000);
            osSetIntMask(saved);
        }

        io.pri = 0;
        io.retQueue = &g_sram_dma_mesg_queue;
        io.dramAddr = buf;
        io.devAddr = 0x08000000;
        io.size = 0x8000;
        osEPiStartDma(&g_sram_pi_handle, &io, 1);
        osRecvMesg(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, 1);

        bzero(buf, 0x8000);

        {
            s32 saved = osSetIntMask(1);
            osInvalDCache(buf, 0x8000);
            osSetIntMask(saved);
        }

        io.pri = 0;
        io.retQueue = &g_sram_dma_mesg_queue;
        io.dramAddr = buf;
        io.devAddr = 0x08000000;
        io.size = 0x8000;
        osEPiStartDma(&g_sram_pi_handle, &io, 0);
        osRecvMesg(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, 1);

        if (*buf != 0x42494F32) {
            return -2;
        }
        return 1;
    }
    return 0;
}

s32 sram_write_and_verify(s32 *buf) {
    OSIoMesg iom;
    s32 mask;

    *buf = 0x42494F32;
    sram_init_pi_handle(&g_sram_pi_handle);
    mask = osSetIntMask(1);
    osInvalDCache(buf, 0x8000);
    osSetIntMask(mask);

    iom.pri = 0;
    iom.retQueue = &g_sram_dma_mesg_queue;
    iom.dramAddr = buf;
    iom.devAddr = 0x08000000;
    iom.size = 0x8000;
    osEPiStartDma(&g_sram_pi_handle, &iom, 1);
    osRecvMesg(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, 1);

    iom.pri = 0;
    iom.retQueue = &g_sram_dma_mesg_queue;
    iom.dramAddr = buf;
    iom.devAddr = 0x08000000;
    iom.size = 0x8000;
    osEPiStartDma(&g_sram_pi_handle, &iom, 0);
    osRecvMesg(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, 1);

    if (*buf != 0x42494F32) {
        return -2;
    }
    return 0;
}

void sram_init_pi_handle(SramPiHandle *handle) {
    s32 mask;

    if (handle->base_address != (s32)0xA8000000) {
        osCreateMesgQueue(&g_sram_dma_mesg_queue, &g_sram_dma_mesg_buf, 1);
        handle->type = 3;
        handle->latency = 5;
        handle->pulse = 0xC;
        handle->page_size = 0xD;
        handle->rel_duration = 2;
        handle->base_address = (s32)0xA8000000;
        handle->domain = 1;
        bzero(handle->transfer_info, 0x60);
        mask = osSetIntMask(1);
        handle->next = g_os_pi_handle_list;
        g_os_pi_handle_list = handle;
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
        hi = (hi & 0xFFFF) + c2;
        lo = (lo & 0xFFFF) + c1;
    }
    return (hi << 16) + lo;
}
