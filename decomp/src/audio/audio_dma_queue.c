/* audio/audio_dma_queue.c (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

#define AUDDMA_HW_REQ_ENTRY_SIZE  0xC
#define AUDDMA_DMA_ALIGN_MASK     0xF

typedef struct {
    s32 addr_or_size;
    s32 rom_addr;
    s32 size_or_addr;
} DmaReq;
typedef struct {
    s32 dram_addr;
    s32 rom_addr;
    s32 size;
} DmaEntry;

extern u16 g_auddma_hw_req_count;
extern s32 g_auddma_hw_req_bytes;
extern s32 g_auddma_hw_buf_ptr;
extern RE2_PTR_CELL(DmaReq) g_auddma_hw_req_list;
extern u8 g_auddma_sync_pending;
extern s32 g_auddma_sync_mesg_queue;
extern s32 g_auddma_sync_mesg_buf;
extern volatile u8 g_auddma_pending_count;
extern volatile DmaReq g_auddma_pending_queue[4];
typedef void (*AuddmaServiceCbFn)(void);
extern RE2_FPTR_CELL(AuddmaServiceCbFn) g_auddma_service_cb_ptr;

extern s32 osSendMesg(void *, s32, s32);
extern s32 auddma_callback_fn(s32, s32);
extern void osInvalDCache(s32, s32);
extern s32 osRecvMesg(void *, void *, s32);
extern void osYieldThread(void);
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern void osCreateMesgQueue(void *, void *, s32);

void auddma_service_queue_cb(void) {
    u8 i;

    if (g_auddma_sync_pending != 0) {
        osSendMesg(&g_auddma_sync_mesg_queue, 0, 0);
    }
    if (g_auddma_pending_count != 0) {
        for (i = 0; i < g_auddma_pending_count; i++) {
            g_auddma_hw_req_bytes += AUDDMA_HW_REQ_ENTRY_SIZE;
            g_auddma_hw_buf_ptr = auddma_callback_fn(g_auddma_hw_buf_ptr, g_auddma_hw_req_bytes);
            RE2_PTR_GET(g_auddma_hw_req_list, DmaReq)[g_auddma_hw_req_count].rom_addr = g_auddma_pending_queue[i].rom_addr;
            RE2_PTR_GET(g_auddma_hw_req_list, DmaReq)[g_auddma_hw_req_count].addr_or_size = g_auddma_pending_queue[i].size_or_addr;
            RE2_PTR_GET(g_auddma_hw_req_list, DmaReq)[g_auddma_hw_req_count++].size_or_addr = g_auddma_pending_queue[i].addr_or_size;
        }
        g_auddma_pending_count = 0;
        g_auddma_sync_pending = 1;
    } else {
        g_auddma_sync_pending = 0;
    }
}

void auddma_enqueue_sync(s32 dram_addr, s32 rom_addr, s32 size) {
    hwDisableIrq();
    if (RE2_FPTR_GET(g_auddma_service_cb_ptr, AuddmaServiceCbFn) == NULL) {
        osCreateMesgQueue(&g_auddma_sync_mesg_queue, &g_auddma_sync_mesg_buf, 1);
        g_auddma_pending_count = 0;
        RE2_FPTR_SET(g_auddma_service_cb_ptr, AuddmaServiceCbFn, auddma_service_queue_cb);
    }
    if (g_auddma_pending_count < 4U) {
        g_auddma_pending_queue[g_auddma_pending_count].addr_or_size = dram_addr;
        g_auddma_pending_queue[g_auddma_pending_count].rom_addr = rom_addr;
        g_auddma_pending_queue[g_auddma_pending_count].size_or_addr = (size + AUDDMA_DMA_ALIGN_MASK) & ~AUDDMA_DMA_ALIGN_MASK;
        g_auddma_pending_count++;
        osInvalDCache(dram_addr, size);
        hwEnableIrq();
        osRecvMesg(&g_auddma_sync_mesg_queue, NULL, 1);
        osYieldThread();
        return;
    }
    hwEnableIrq();
}

void auddma_install_callback(void) {
    if (RE2_FPTR_GET(g_auddma_service_cb_ptr, AuddmaServiceCbFn) == NULL) {
        osCreateMesgQueue(&g_auddma_sync_mesg_queue, &g_auddma_sync_mesg_buf, 1);
        g_auddma_pending_count = 0;
        RE2_FPTR_SET(g_auddma_service_cb_ptr, AuddmaServiceCbFn, auddma_service_queue_cb);
    }
}

void auddma_uninstall_callback(void) {
    RE2_FPTR_SET(g_auddma_service_cb_ptr, AuddmaServiceCbFn, NULL);
}

void auddma_enqueue_async(s32 dram_addr, s32 rom_addr, s32 size) {
    hwDisableIrq();
    if (RE2_FPTR_GET(g_auddma_service_cb_ptr, AuddmaServiceCbFn) == NULL) {
        osCreateMesgQueue(&g_auddma_sync_mesg_queue, &g_auddma_sync_mesg_buf, 1);
        g_auddma_pending_count = 0;
        RE2_FPTR_SET(g_auddma_service_cb_ptr, AuddmaServiceCbFn, auddma_service_queue_cb);
    }
    if (g_auddma_pending_count < 4) {
        ((volatile DmaEntry *)g_auddma_pending_queue)[g_auddma_pending_count].dram_addr = dram_addr;
        ((volatile DmaEntry *)g_auddma_pending_queue)[g_auddma_pending_count].rom_addr = rom_addr;
        ((volatile DmaEntry *)g_auddma_pending_queue)[g_auddma_pending_count].size = (size + AUDDMA_DMA_ALIGN_MASK) & ~AUDDMA_DMA_ALIGN_MASK;
        g_auddma_pending_count++;
        osInvalDCache(dram_addr, size);
    }
    hwEnableIrq();
}
