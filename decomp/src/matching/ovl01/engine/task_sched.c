/* Merged Pure-C TU: ovl01/game/ovl01_mod_145 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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

extern void osCreateMesgQueue(void *, void *, s32);
extern void osCreateThread(void *, s32, void *, void *, void *, s32);
extern s32 osGetThreadPri(void *);
extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void osRecvMesg(void *, void *, s32);
extern void osStartThread(void *);
extern void z104_stream_open_at(ZlibInflateCtx *, s32);
extern void z104_stream_close(ZlibInflateCtx *, s32);
extern void z104_inflate_buffer(ZlibInflateCtx *, s32, s32, s32);
TaskSpawnSlot *task_spawn(s32 arg0, s32 arg1);
s32 task_chain(s32 arg0);

void task_halt_forever(void) {
    while (1) {
    }
}

void task_sched_init(void) {
    extern TaskSchedInitCtx g_task_sched_ctx;

    osCreateMesgQueue(&g_tasksched_yield_mq, &g_tasksched_yield_msg_buf, 1);
    g_task_sched_ctx.slot0_id = 4;
    g_task_sched_ctx.slot1_id = 5;
    g_task_sched_ctx.slot0_stack = &g_sched_worker0_thread_stack;
    g_task_sched_ctx.slot1_stack = &g_sched_worker1_thread_stack;
    g_task_sched_ctx.slot0_state = 0;
    g_task_sched_ctx.slot1_state = 0;
    g_task_sched_ctx.slot0_flag = 0;
    g_task_sched_ctx.slot1_flag = 0;
}

typedef enum TaskSlotState {
    TASK_STATE_SLEEPING = 1,
    TASK_STATE_SPAWNING = 2,
    TASK_STATE_READY    = 4
} TaskSlotState;

void task_sched_tick(void) {
    extern TaskSchedTickCtx g_task_sched_ctx;

    s32 msg;
    s32 i = 0;

    while (1) {
        if (i >= 2) {
            break;
        }
        g_task_sched_ctx.cur = &g_task_sched_ctx.thr[i];
        switch (g_task_sched_ctx.cur->state) {
        case TASK_STATE_SPAWNING: {
            s32 mask = os_disable_interrupts();
            TaskSlot *t0 = g_task_sched_ctx.cur;
            TaskSlot *t1 = g_task_sched_ctx.cur;
            TaskSlot *t2 = g_task_sched_ctx.cur;
            s32 pri = osGetThreadPri(&g_n64_sched_game_thread) + 1;
            s32 id = t0->id;
            void *entry = t1->entry;
            void *stack = t2->stack;
            osCreateThread(g_task_sched_ctx.cur->thread, id, entry, NULL, stack, pri);
            os_enable_interrupts(mask);
        }
        case TASK_STATE_READY:
            g_task_sched_ctx.cur->state = 0x7F;
            osStartThread(g_task_sched_ctx.cur->thread);
            osRecvMesg(&g_tasksched_yield_mq, &msg, 1);
            break;
        case TASK_STATE_SLEEPING:
            if (--g_task_sched_ctx.cur->sleep_ticks <= 0) {
                g_task_sched_ctx.cur->state = 0x7F;
                osStartThread(g_task_sched_ctx.cur->thread);
                osRecvMesg(&g_tasksched_yield_mq, &msg, 1);
            }
            break;
        }
        i++;
    }
}

s32 mode_ovl_decompress(RomSegmentDesc *arg0) {
    ZlibInflateCtx sp10;
    s32 ret;

    if (arg0->comp_size != 0) {
        z104_stream_open_at(&sp10, g_gfx_zbuf_addr);
        z104_inflate_buffer(&sp10, arg0->rom_offset, arg0->dst_addr, arg0->comp_size);
        ret = sp10.out_size;
        z104_stream_close(&sp10, 2);
        return ret;
    }
    return 0;
}

void mode_ovl_load_and_call(s32 arg0) {
    extern s32 rom_get_segment_entry(u8);
    extern ModeOvlCallEntry k_task_mode_ovl_table[];

    mode_ovl_decompress(rom_get_segment_entry(k_task_mode_ovl_table[arg0].seg_id));
    k_task_mode_ovl_table[arg0].fn();
}

s32 mode_ovl_load_and_spawn(s32 arg0, s32 arg1) {
    extern s32 rom_get_segment_entry(u8);
    extern ModeOvlSpawnEntry k_task_mode_ovl_table[];

    ModeOvlSpawnEntry *base = k_task_mode_ovl_table; ModeOvlSpawnEntry *p = &base[arg1]; s32 temp_s0 = mode_ovl_decompress(rom_get_segment_entry(p->seg_id)); task_spawn(arg0, p->entry_addr); return temp_s0;
}

void mode_ovl_load_and_chain(s32 arg0) {
    extern s32 rom_get_segment_entry();
    extern ModeOvlChainEntry k_task_mode_ovl_table[];

    mode_ovl_decompress(rom_get_segment_entry(k_task_mode_ovl_table[arg0].seg_id));
    task_chain(k_task_mode_ovl_table[arg0].entry_addr);
}

TaskSpawnSlot *task_spawn(s32 arg0, s32 arg1) {
    extern TaskSpawnSlot g_task_sched_ctx[];

    g_task_sched_ctx[arg0].entry_addr = arg1;
    g_task_sched_ctx[arg0].state = 2;
    return &g_task_sched_ctx[arg0];
}

void task_sleep(s16 arg0) {
    extern void osJamMesg(void *, s32, s32);
    extern void osStopThread(s32);
    extern TaskSchedSleepCtx g_task_sched_ctx;

    g_task_sched_ctx.cur_slot->sleep_ticks = arg0;
    g_task_sched_ctx.cur_slot->state = 1;
    osJamMesg(&g_tasksched_yield_mq, 0, 0);
    osStopThread(0);
}

void task_exit(void) {
    extern TaskSchedExitCtx g_task_sched_ctx;
    extern s32 osJamMesg();
    extern s32 osStopThread();

    TaskSchedExitCtx *p = &g_task_sched_ctx;
    *p->cur_state_ptr = 0;
    osJamMesg(&g_tasksched_yield_mq, (((u32)p << 1) & 1U), 0);
    osStopThread(0);
}

void task_kill(s32 arg0) {
    extern TaskKillSlot g_task_sched_ctx[];

    g_task_sched_ctx[arg0].state = 0;
}

s32 task_chain(s32 arg0) {
    extern s32 osJamMesg();
    extern s32 osStopThread();
    extern u16 g_task_sched_ctx;

    u16 *var_v0;

    var_v0 = &g_task_sched_ctx;
    if ((*(s32 **)((s8 *)(&g_task_sched_ctx) + (0x390))) != NULL) {
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(&g_task_sched_ctx) + (0x390)))) + (0x1B8))) = arg0;
        (*(s16 *)((*(s32 **)((s8 *)(&g_task_sched_ctx) + (0x390))))) = 2;
        osJamMesg((s32) &g_tasksched_yield_mq, 0, 0);
        var_v0 = osStopThread(0);
    }
    return (s32) var_v0;
}

void task_suspend(s32 arg0) {
    extern TaskSuspendSlot g_task_sched_ctx[];

    g_task_sched_ctx[arg0].state |= 0x40;
}

void task_resume(s32 arg0) {
    extern TaskResumeSlot g_task_sched_ctx[];

    g_task_sched_ctx[arg0].state &= ~0x40;
}

u16 task_get_state(s32 arg0) {
    extern u16 g_task_sched_ctx;

    return *((u16 *)((unsigned char *)&g_task_sched_ctx + (arg0 * 0x1C8)));
}
