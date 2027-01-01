/* engine/task_sched.c (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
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
    union {
        u16 u;
        volatile u16 v;
    } state;
    s16 sleep_ticks;
    u32 align_04;
    u8 thread[0x1B0];
    Re2Word32 entry;
    s32 id;
    RE2_PTR_CELL(void) stack;
    s16 flag;
    u16 reserved_1c6;
} TaskSlot;
typedef struct {
    TaskSlot thr[2];
    RE2_PTR_CELL(TaskSlot) volatile cur;
} TaskSchedTickCtx;
typedef struct {
    s32 rom_offset;
    s32 comp_size;
    s32 dst_addr;
} RomSegmentDesc;
typedef void (*ModeOvlCallFn)(void);
typedef struct {
    u8 seg_id;
    union {
        RE2_FPTR_CELL(ModeOvlCallFn) fn;
        s32 entry_addr;
    } entry;
} ModeOvlEntry;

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
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osJamMesg(void *, s32, s32);
extern void osStartThread(void *);
extern void osStopThread(void *);
extern void *rom_get_segment_entry(s32);
extern void *zlib_stream_open_at(Re2ZlibStream *, s32);
extern void zlib_stream_close(Re2ZlibStream *, s32);
extern s32 zlib_inflate_buffer(Re2ZlibStream *, u32, u8 *, s32);
TaskSlot *task_spawn(s32 slot_idx, s32 entry_addr);
s32 task_chain(s32 entry_addr);

void task_halt_forever(void) {
    while (1) {
    }
}

void task_sched_init(void) {
    osCreateMesgQueue(&g_tasksched_yield_mq, &g_tasksched_yield_msg_buf, 1);
    ((Re2TaskSchedCtx *)g_task_sched_ctx)->slot0_id = TASK_WORKER0_THREAD_ID;
    ((Re2TaskSchedCtx *)g_task_sched_ctx)->slot1_id = TASK_WORKER1_THREAD_ID;
    RE2_PTR_SET(((Re2TaskSchedCtx *)g_task_sched_ctx)->slot0_stack, void, &g_sched_worker0_thread_stack);
    RE2_PTR_SET(((Re2TaskSchedCtx *)g_task_sched_ctx)->slot1_stack, void, &g_sched_worker1_thread_stack);
    ((Re2TaskSchedCtx *)g_task_sched_ctx)->state = TASK_STATE_IDLE;
    ((Re2TaskSchedCtx *)g_task_sched_ctx)->slot1_state = TASK_STATE_IDLE;
    ((Re2TaskSchedCtx *)g_task_sched_ctx)->slot0_flag = 0;
    ((Re2TaskSchedCtx *)g_task_sched_ctx)->slot1_flag = 0;
}

void task_sched_tick(void) {
    s32 msg;
    s32 i = 0;

    while (1) {
        if (i >= TASK_SLOT_COUNT) {
            break;
        }
        RE2_PTR_SET(((TaskSchedTickCtx *)g_task_sched_ctx)->cur, TaskSlot, &((TaskSchedTickCtx *)g_task_sched_ctx)->thr[i]);
        switch (RE2_PTR_GET(((TaskSchedTickCtx *)g_task_sched_ctx)->cur, TaskSlot)->state.u) {
        case TASK_STATE_SPAWNING: {
            s32 mask = os_disable_interrupts();
            TaskSlot *t0 = RE2_PTR_GET(((TaskSchedTickCtx *)g_task_sched_ctx)->cur, TaskSlot);
            TaskSlot *t1 = RE2_PTR_GET(((TaskSchedTickCtx *)g_task_sched_ctx)->cur, TaskSlot);
            TaskSlot *t2 = RE2_PTR_GET(((TaskSchedTickCtx *)g_task_sched_ctx)->cur, TaskSlot);
            s32 pri = osGetThreadPri(&g_n64_sched_game_thread) + 1;
            s32 id = t0->id;
            void *entry = RE2_PTR_GET(t1->entry.p, void);
            void *stack = RE2_PTR_GET(t2->stack, void);
            osCreateThread(RE2_PTR_GET(((TaskSchedTickCtx *)g_task_sched_ctx)->cur, TaskSlot)->thread, id, entry, NULL, stack, pri);
            os_enable_interrupts(mask);
        }
        case TASK_STATE_READY:
            RE2_PTR_GET(((TaskSchedTickCtx *)g_task_sched_ctx)->cur, TaskSlot)->state.u = TASK_STATE_RUNNING;
            osStartThread(RE2_PTR_GET(((TaskSchedTickCtx *)g_task_sched_ctx)->cur, TaskSlot)->thread);
            osRecvMesg(&g_tasksched_yield_mq, &msg, 1);
            break;
        case TASK_STATE_SLEEPING:
            if (--RE2_PTR_GET(((TaskSchedTickCtx *)g_task_sched_ctx)->cur, TaskSlot)->sleep_ticks <= 0) {
                RE2_PTR_GET(((TaskSchedTickCtx *)g_task_sched_ctx)->cur, TaskSlot)->state.u = TASK_STATE_RUNNING;
                osStartThread(RE2_PTR_GET(((TaskSchedTickCtx *)g_task_sched_ctx)->cur, TaskSlot)->thread);
                osRecvMesg(&g_tasksched_yield_mq, &msg, 1);
            }
            break;
        }
        i++;
    }
}

s32 mode_ovl_decompress(RomSegmentDesc *seg) {
    struct {
        Re2ZlibStream stream;
        s32 reserved_54;
    } inflate_ctx;
    s32 ret;

    if (seg->comp_size != 0) {
        zlib_stream_open_at(&inflate_ctx.stream, g_gfx_zbuf_addr);
        zlib_inflate_buffer(&inflate_ctx.stream, seg->rom_offset, RE2_PTR(u8, seg->dst_addr), seg->comp_size);
        ret = inflate_ctx.stream.total_out;
        zlib_stream_close(&inflate_ctx.stream, TASK_ZLIB_CLOSE_MODE);
        return ret;
    }
    return 0;
}

void mode_ovl_load_and_call(s32 mode_idx) {
    mode_ovl_decompress(rom_get_segment_entry(((ModeOvlEntry *)k_task_mode_ovl_table)[mode_idx].seg_id));
    RE2_FPTR_GET(((ModeOvlEntry *)k_task_mode_ovl_table)[mode_idx].entry.fn, ModeOvlCallFn)();
}

s32 mode_ovl_load_and_spawn(s32 slot_idx, s32 mode_idx) {
    ModeOvlEntry *base = (ModeOvlEntry *)k_task_mode_ovl_table; ModeOvlEntry *p = &base[mode_idx]; s32 decomp_size = mode_ovl_decompress(rom_get_segment_entry(p->seg_id)); task_spawn(slot_idx, p->entry.entry_addr); return decomp_size;
}

void mode_ovl_load_and_chain(s32 mode_idx) {
    mode_ovl_decompress(rom_get_segment_entry(((ModeOvlEntry *)k_task_mode_ovl_table)[mode_idx].seg_id));
    task_chain(((ModeOvlEntry *)k_task_mode_ovl_table)[mode_idx].entry.entry_addr);
}

TaskSlot *task_spawn(s32 slot_idx, s32 entry_addr) {
    ((TaskSlot *)g_task_sched_ctx)[slot_idx].entry.s = entry_addr;
    ((TaskSlot *)g_task_sched_ctx)[slot_idx].state.v = TASK_STATE_SPAWNING;
    return &((TaskSlot *)g_task_sched_ctx)[slot_idx];
}

void task_sleep(s16 sleep_ticks) {
    RE2_PTR_GET(((Re2TaskSchedCtx *)g_task_sched_ctx)->cur_slot, TaskSlot)->sleep_ticks = sleep_ticks;
    RE2_PTR_GET(((Re2TaskSchedCtx *)g_task_sched_ctx)->cur_slot, TaskSlot)->state.u = TASK_STATE_SLEEPING;
    osJamMesg(&g_tasksched_yield_mq, 0, 0);
    osStopThread(NULL);
}

void task_exit(void) {
    Re2TaskSchedCtx *p = (Re2TaskSchedCtx *)g_task_sched_ctx;
    *RE2_PTR_GET(p->cur_slot, s16) = TASK_STATE_IDLE;
    osJamMesg(&g_tasksched_yield_mq, ((RE2_PTR_ADDR(p) << 1) & 1U), 0);
    osStopThread(NULL);
}

void task_kill(s32 slot_idx) {
    ((TaskSlot *)g_task_sched_ctx)[slot_idx].state.v = TASK_STATE_IDLE;
}

s32 task_chain(s32 entry_addr) {
    Re2TaskSchedCtx *ctx = (Re2TaskSchedCtx *)g_task_sched_ctx;
    TaskSlot *cur = RE2_PTR_GET(ctx->cur_slot, TaskSlot);

    if (cur == NULL) {
        return (s32)RE2_PTR_ADDR(ctx);
    }
    RE2_PTR_SET(cur->entry.p, void, RE2_PTR(void, entry_addr));
    cur->state.u = TASK_STATE_SPAWNING;
    osJamMesg(&g_tasksched_yield_mq, 0, 0);
    osStopThread(NULL);
}

void task_suspend(s32 slot_idx) {
    ((TaskSlot *)g_task_sched_ctx)[slot_idx].state.v |= TASK_STATE_SUSPENDED_BIT;
}

void task_resume(s32 slot_idx) {
    ((TaskSlot *)g_task_sched_ctx)[slot_idx].state.v &= ~TASK_STATE_SUSPENDED_BIT;
}

RE2_RET_ABI(s32, u16) task_get_state(s32 slot_idx) {
    return ((TaskSlot *)g_task_sched_ctx)[slot_idx].state.u;
}
