/* engine/task_sched.c (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define TASK_SLOT_COUNT           2
#define TASK_WORKER0_THREAD_ID    4
#define TASK_WORKER1_THREAD_ID    5
#define TASK_STATE_SUSPENDED_BIT  0x40
#define TASK_STATE_RUNNING        0x7F
#define TASK_ZLIB_CLOSE_MODE      2

typedef enum TaskSlotState {
    TASK_STATE_IDLE     = 0,
    TASK_STATE_SLEEPING = 1,
    TASK_STATE_SPAWNING = 2,
    TASK_STATE_READY    = 4
} TaskSlotState;

typedef struct {
    u16 slot0_state;
    u8 pad2[0x1BA];
    s32 slot0_id;
    void *slot0_stack;
    s16 slot0_flag;
    u8 pad1C6[2];
    s16 slot1_state;
    u8 pad1CA[0x1BA];
    s32 slot1_id;
    void *slot1_stack;
    s16 slot1_flag;
} TaskSchedInitCtx;
typedef struct {
    u16 state;
    s16 sleep_ticks;
    u8 pad4[4];
    u8 thread[0x1B0];
    void *entry;
    s32 id;
    void *stack;
    u8 pad1C4[4];
} TaskSlot;
typedef struct {
    TaskSlot thr[2];
    TaskSlot *volatile cur;
} TaskSchedTickCtx;
typedef struct {
    u8 pad0[0x14];
    s32 out_size;
    u8 pad1[0x40];
} ZlibInflateCtx;
typedef struct {
    s32 rom_offset;
    s32 comp_size;
    s32 dst_addr;
} RomSegmentDesc;
typedef struct {
    u8 seg_id;
    u8 pad[3];
    void (*fn)(void);
} ModeOvlCallEntry;
typedef struct { u8 seg_id; s32 entry_addr; } ModeOvlSpawnEntry;
typedef struct {
    u8 seg_id;
    s32 entry_addr;
} ModeOvlChainEntry;
typedef struct {
    volatile u16 state;
    u8 pad[0x1B6];
    s32 entry_addr;
    u8 pad2[0xC];
} TaskSpawnSlot;
typedef struct {
    s16 state;
    s16 sleep_ticks;
} TaskSleepSlot;
typedef struct {
    u8 pad[0x390];
    TaskSleepSlot *cur_slot;
} TaskSchedSleepCtx;
typedef struct {
    u8 pad[0x390];
    TaskSlot *cur;
} TaskSchedChainCtx;
typedef struct { u8 pad[0x390]; s16 *cur_state_ptr; } TaskSchedExitCtx;
typedef struct {
    volatile u16 state;
    u8 pad[0x1C6];
} TaskKillSlot;
typedef struct {
    volatile u16 state;
    u8 pad[0x1C6];
} TaskSuspendSlot;
typedef struct {
    volatile u16 state;
    u8 pad[0x1C6];
} TaskResumeSlot;

extern s32 g_sched_worker0_thread_stack;
extern s32 g_sched_worker1_thread_stack;
extern s32 g_tasksched_yield_msg_buf;
extern s32 g_tasksched_yield_mq;
extern s32 g_n64_sched_game_thread;
extern s32 g_gfx_zbuf_addr;
extern u8 g_task_sched_ctx[];
extern u8 k_task_mode_ovl_table[];

extern void osCreateMesgQueue(void *, void *, s32);
extern void osCreateThread(void *, s32, void *, void *, void *, s32);
extern s32 osGetThreadPri(void *);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void osRecvMesg(void *, void *, s32);
extern s32 osJamMesg(void *, s32, s32);
extern void osStartThread(void *);
extern s32 osStopThread(s32);
extern s32 rom_get_segment_entry(u8);
extern void zlib_stream_open_at(ZlibInflateCtx *, s32);
extern void zlib_stream_close(ZlibInflateCtx *, s32);
extern void zlib_inflate_buffer(ZlibInflateCtx *, s32, s32, s32);
TaskSpawnSlot *task_spawn(s32 slot_idx, s32 entry_addr);
s32 task_chain(s32 entry_addr);

void task_halt_forever(void) {
    while (1) {
    }
}

void task_sched_init(void) {
    osCreateMesgQueue(&g_tasksched_yield_mq, &g_tasksched_yield_msg_buf, 1);
    ((TaskSchedInitCtx *)g_task_sched_ctx)->slot0_id = TASK_WORKER0_THREAD_ID;
    ((TaskSchedInitCtx *)g_task_sched_ctx)->slot1_id = TASK_WORKER1_THREAD_ID;
    ((TaskSchedInitCtx *)g_task_sched_ctx)->slot0_stack = &g_sched_worker0_thread_stack;
    ((TaskSchedInitCtx *)g_task_sched_ctx)->slot1_stack = &g_sched_worker1_thread_stack;
    ((TaskSchedInitCtx *)g_task_sched_ctx)->slot0_state = TASK_STATE_IDLE;
    ((TaskSchedInitCtx *)g_task_sched_ctx)->slot1_state = TASK_STATE_IDLE;
    ((TaskSchedInitCtx *)g_task_sched_ctx)->slot0_flag = 0;
    ((TaskSchedInitCtx *)g_task_sched_ctx)->slot1_flag = 0;
}

void task_sched_tick(void) {
    s32 msg;
    s32 i = 0;

    while (1) {
        if (i >= TASK_SLOT_COUNT) {
            break;
        }
        ((TaskSchedTickCtx *)g_task_sched_ctx)->cur = &((TaskSchedTickCtx *)g_task_sched_ctx)->thr[i];
        switch (((TaskSchedTickCtx *)g_task_sched_ctx)->cur->state) {
        case TASK_STATE_SPAWNING: {
            s32 mask = os_disable_interrupts();
            TaskSlot *t0 = ((TaskSchedTickCtx *)g_task_sched_ctx)->cur;
            TaskSlot *t1 = ((TaskSchedTickCtx *)g_task_sched_ctx)->cur;
            TaskSlot *t2 = ((TaskSchedTickCtx *)g_task_sched_ctx)->cur;
            s32 pri = osGetThreadPri(&g_n64_sched_game_thread) + 1;
            s32 id = t0->id;
            void *entry = t1->entry;
            void *stack = t2->stack;
            osCreateThread(((TaskSchedTickCtx *)g_task_sched_ctx)->cur->thread, id, entry, NULL, stack, pri);
            os_enable_interrupts(mask);
        }
        case TASK_STATE_READY:
            ((TaskSchedTickCtx *)g_task_sched_ctx)->cur->state = TASK_STATE_RUNNING;
            osStartThread(((TaskSchedTickCtx *)g_task_sched_ctx)->cur->thread);
            osRecvMesg(&g_tasksched_yield_mq, &msg, 1);
            break;
        case TASK_STATE_SLEEPING:
            if (--((TaskSchedTickCtx *)g_task_sched_ctx)->cur->sleep_ticks <= 0) {
                ((TaskSchedTickCtx *)g_task_sched_ctx)->cur->state = TASK_STATE_RUNNING;
                osStartThread(((TaskSchedTickCtx *)g_task_sched_ctx)->cur->thread);
                osRecvMesg(&g_tasksched_yield_mq, &msg, 1);
            }
            break;
        }
        i++;
    }
}

s32 mode_ovl_decompress(RomSegmentDesc *seg) {
    ZlibInflateCtx inflate_ctx;
    s32 ret;

    if (seg->comp_size != 0) {
        zlib_stream_open_at(&inflate_ctx, g_gfx_zbuf_addr);
        zlib_inflate_buffer(&inflate_ctx, seg->rom_offset, seg->dst_addr, seg->comp_size);
        ret = inflate_ctx.out_size;
        zlib_stream_close(&inflate_ctx, TASK_ZLIB_CLOSE_MODE);
        return ret;
    }
    return 0;
}

void mode_ovl_load_and_call(s32 mode_idx) {
    mode_ovl_decompress(rom_get_segment_entry(((ModeOvlCallEntry *)k_task_mode_ovl_table)[mode_idx].seg_id));
    ((ModeOvlCallEntry *)k_task_mode_ovl_table)[mode_idx].fn();
}

s32 mode_ovl_load_and_spawn(s32 slot_idx, s32 mode_idx) {
    ModeOvlSpawnEntry *base = (ModeOvlSpawnEntry *)k_task_mode_ovl_table; ModeOvlSpawnEntry *p = &base[mode_idx]; s32 decomp_size = mode_ovl_decompress(rom_get_segment_entry(p->seg_id)); task_spawn(slot_idx, p->entry_addr); return decomp_size;
}

void mode_ovl_load_and_chain(s32 mode_idx) {
    mode_ovl_decompress(rom_get_segment_entry(((ModeOvlChainEntry *)k_task_mode_ovl_table)[mode_idx].seg_id));
    task_chain(((ModeOvlChainEntry *)k_task_mode_ovl_table)[mode_idx].entry_addr);
}

TaskSpawnSlot *task_spawn(s32 slot_idx, s32 entry_addr) {
    ((TaskSpawnSlot *)g_task_sched_ctx)[slot_idx].entry_addr = entry_addr;
    ((TaskSpawnSlot *)g_task_sched_ctx)[slot_idx].state = TASK_STATE_SPAWNING;
    return &((TaskSpawnSlot *)g_task_sched_ctx)[slot_idx];
}

void task_sleep(s16 sleep_ticks) {
    ((TaskSchedSleepCtx *)g_task_sched_ctx)->cur_slot->sleep_ticks = sleep_ticks;
    ((TaskSchedSleepCtx *)g_task_sched_ctx)->cur_slot->state = TASK_STATE_SLEEPING;
    osJamMesg(&g_tasksched_yield_mq, 0, 0);
    osStopThread(0);
}

void task_exit(void) {
    TaskSchedExitCtx *p = (TaskSchedExitCtx *)g_task_sched_ctx;
    *p->cur_state_ptr = TASK_STATE_IDLE;
    osJamMesg(&g_tasksched_yield_mq, (((u32)p << 1) & 1U), 0);
    osStopThread(0);
}

void task_kill(s32 slot_idx) {
    ((TaskKillSlot *)g_task_sched_ctx)[slot_idx].state = TASK_STATE_IDLE;
}

s32 task_chain(s32 entry_addr) {
    TaskSchedChainCtx *ctx = (TaskSchedChainCtx *)g_task_sched_ctx;
    TaskSlot *cur = ctx->cur;
    s32 ret;

    ret = (s32)ctx;
    if (cur != NULL) {
        cur->entry = (void *)entry_addr;
        cur->state = TASK_STATE_SPAWNING;
        osJamMesg(&g_tasksched_yield_mq, 0, 0);
        ret = osStopThread(0);
    }
    return ret;
}

void task_suspend(s32 slot_idx) {
    ((TaskSuspendSlot *)g_task_sched_ctx)[slot_idx].state |= TASK_STATE_SUSPENDED_BIT;
}

void task_resume(s32 slot_idx) {
    ((TaskResumeSlot *)g_task_sched_ctx)[slot_idx].state &= ~TASK_STATE_SUSPENDED_BIT;
}

u16 task_get_state(s32 slot_idx) {
    return ((TaskSlot *)g_task_sched_ctx)[slot_idx].state;
}
