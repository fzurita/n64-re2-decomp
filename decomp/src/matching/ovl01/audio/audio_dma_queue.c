/* Merged Pure-C TU: ovl01/text2/ovl01_text2_01 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
extern DmaReq *g_auddma_hw_req_list;
extern u8 g_auddma_sync_pending;
extern s32 g_auddma_sync_mesg_queue;
extern s32 g_auddma_sync_mesg_buf;

extern void osSendMesg(void *, s32, s32);
extern s32 auddma_callback_fn(s32, s32);
extern void osInvalDCache(s32, s32);
extern void osRecvMesg(void *, s32, s32);
extern void osYieldThread(void);
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);

void auddma_service_queue_cb(void) {
    extern volatile u8 g_auddma_pending_count;
    extern DmaReq g_auddma_pending_queue[4];

    u8 i;

    if (g_auddma_sync_pending != 0) {
        osSendMesg(&g_auddma_sync_mesg_queue, 0, 0);
    }
    if (g_auddma_pending_count != 0) {
        for (i = 0; i < g_auddma_pending_count; i++) {
            g_auddma_hw_req_bytes += 0xC;
            g_auddma_hw_buf_ptr = auddma_callback_fn(g_auddma_hw_buf_ptr, g_auddma_hw_req_bytes);
            g_auddma_hw_req_list[g_auddma_hw_req_count].rom_addr = g_auddma_pending_queue[i].rom_addr;
            g_auddma_hw_req_list[g_auddma_hw_req_count].addr_or_size = g_auddma_pending_queue[i].size_or_addr;
            g_auddma_hw_req_list[g_auddma_hw_req_count++].size_or_addr = g_auddma_pending_queue[i].addr_or_size;
        }
        g_auddma_pending_count = 0;
        g_auddma_sync_pending = 1;
    } else {
        g_auddma_sync_pending = 0;
    }
}

void auddma_enqueue_sync(s32 arg0, s32 arg1, s32 arg2) {
    extern void osCreateMesgQueue(void *, void *, s32);
    extern void (*g_auddma_service_cb_ptr)(void);
    extern volatile u8 g_auddma_pending_count;
    extern volatile DmaReq g_auddma_pending_queue[4];

    hwDisableIrq();
    if (g_auddma_service_cb_ptr == NULL) {
        osCreateMesgQueue(&g_auddma_sync_mesg_queue, &g_auddma_sync_mesg_buf, 1);
        g_auddma_pending_count = 0;
        g_auddma_service_cb_ptr = auddma_service_queue_cb;
    }
    if (g_auddma_pending_count < 4U) {
        g_auddma_pending_queue[g_auddma_pending_count].addr_or_size = arg0;
        g_auddma_pending_queue[g_auddma_pending_count].rom_addr = arg1;
        g_auddma_pending_queue[g_auddma_pending_count].size_or_addr = (arg2 + 0xF) & ~0xF;
        g_auddma_pending_count++;
        osInvalDCache(arg0, arg2);
        hwEnableIrq();
        osRecvMesg(&g_auddma_sync_mesg_queue, 0, 1);
        osYieldThread();
        return;
    }
    hwEnableIrq();
}

void auddma_install_callback(void) {
    extern s32 g_auddma_service_cb_ptr;
    extern u8 g_auddma_pending_count;
    extern s32 osCreateMesgQueue();

    if (g_auddma_service_cb_ptr == 0) {
        osCreateMesgQueue(&g_auddma_sync_mesg_queue, &g_auddma_sync_mesg_buf, 1);
        g_auddma_pending_count = 0;
        g_auddma_service_cb_ptr = (s32) &auddma_service_queue_cb;
    }
}

void auddma_uninstall_callback(void) {
    extern s32 g_auddma_service_cb_ptr;

    g_auddma_service_cb_ptr = 0;
}

void auddma_enqueue_async(s32 arg0, s32 arg1, s32 arg2) {
    extern void osCreateMesgQueue(void *, void *, s32);
    extern void (*g_auddma_service_cb_ptr)(void);
    extern volatile u8 g_auddma_pending_count;
    extern volatile DmaEntry g_auddma_pending_queue[4];

    hwDisableIrq();
    if (g_auddma_service_cb_ptr == NULL) {
        osCreateMesgQueue(&g_auddma_sync_mesg_queue, &g_auddma_sync_mesg_buf, 1);
        g_auddma_pending_count = 0;
        g_auddma_service_cb_ptr = auddma_service_queue_cb;
    }
    if (g_auddma_pending_count < 4) {
        g_auddma_pending_queue[g_auddma_pending_count].dram_addr = arg0;
        g_auddma_pending_queue[g_auddma_pending_count].rom_addr = arg1;
        g_auddma_pending_queue[g_auddma_pending_count].size = (arg2 + 15) & ~15;
        g_auddma_pending_count++;
        osInvalDCache(arg0, arg2);
    }
    hwEnableIrq();
}
