/* Merged Pure-C TU: ovl01/game/ovl01_mod_145 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u16 f0;
    u8 pad2[0x1BA];
    s32 f1BC;
    void *f1C0;
    s16 f1C4;
    u8 pad1C6[2];
    s16 f1C8;
    u8 pad1CA[0x1BA];
    s32 f384;
    void *f388;
    s16 f38C;
} S_8010b328;
typedef struct {
    u16 f0;
    s16 f2;
    u8 pad4[4];
    u8 thread[0x1B0];
    void *entry;
    s32 id;
    void *stack;
    u8 pad1C4[4];
} S_thr;
typedef struct {
    S_thr thr[2];
    S_thr *volatile cur;
} S_8010b328_u2;
typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad1[0x40];
} Ctx4cbf4;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Arg4cbf4;
typedef struct {
    u8 a;
    u8 pad[3];
    void (*fn)(void);
} S_8004cc5c;
typedef struct { u8 unk0; s32 unk4; } S_8010b2e0;
typedef struct {
    u8 f0;
    s32 f4;
} Unk4cd08;
typedef struct {
    volatile u16 f0;
    u8 pad[0x1B6];
    s32 f1b8;
    u8 pad2[0xC];
} S_4cd54;
typedef struct {
    s16 f0;
    s16 f2;
} Sub390;
typedef struct {
    u8 pad[0x390];
    Sub390 *f390;
} S_8010b328_u8;
typedef struct { u8 pad[0x390]; s16 *unk390; } S;
typedef struct {
    volatile u16 f0;
    u8 pad[0x1C6];
} Unk4ce14;
typedef struct {
    volatile u16 f0;
    u8 pad[0x1C6];
} Unk4ce90;
typedef struct {
    volatile u16 unk0;
    u8 pad[0x1C6];
} S_1C8;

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
extern void z104_stream_open_at(Ctx4cbf4 *, s32);
extern void z104_stream_close(Ctx4cbf4 *, s32);
extern void z104_inflate_buffer(Ctx4cbf4 *, s32, s32, s32);
S_4cd54 *task_spawn(s32 arg0, s32 arg1);
s32 task_chain(s32 arg0);

void task_halt_forever(void) {
    while (1) {
    }
}

void task_sched_init(void) {
    extern S_8010b328 g_task_sched_ctx;

    osCreateMesgQueue(&g_tasksched_yield_mq, &g_tasksched_yield_msg_buf, 1);
    g_task_sched_ctx.f1BC = 4;
    g_task_sched_ctx.f384 = 5;
    g_task_sched_ctx.f1C0 = &g_sched_worker0_thread_stack;
    g_task_sched_ctx.f388 = &g_sched_worker1_thread_stack;
    g_task_sched_ctx.f0 = 0;
    g_task_sched_ctx.f1C8 = 0;
    g_task_sched_ctx.f1C4 = 0;
    g_task_sched_ctx.f38C = 0;
}

void task_sched_tick(void) {
    extern S_8010b328_u2 g_task_sched_ctx;

    s32 msg;
    s32 i = 0;

    while (1) {
        if (i >= 2) {
            break;
        }
        g_task_sched_ctx.cur = &g_task_sched_ctx.thr[i];
        switch (g_task_sched_ctx.cur->f0) {
        case 2: {
            s32 mask = os_disable_interrupts();
            S_thr *t0 = g_task_sched_ctx.cur;
            S_thr *t1 = g_task_sched_ctx.cur;
            S_thr *t2 = g_task_sched_ctx.cur;
            s32 pri = osGetThreadPri(&g_n64_sched_game_thread) + 1;
            s32 id = t0->id;
            void *entry = t1->entry;
            void *stack = t2->stack;
            osCreateThread(g_task_sched_ctx.cur->thread, id, entry, NULL, stack, pri);
            os_enable_interrupts(mask);
        }
        case 4:
            g_task_sched_ctx.cur->f0 = 0x7F;
            osStartThread(g_task_sched_ctx.cur->thread);
            osRecvMesg(&g_tasksched_yield_mq, &msg, 1);
            break;
        case 1:
            if (--g_task_sched_ctx.cur->f2 <= 0) {
                g_task_sched_ctx.cur->f0 = 0x7F;
                osStartThread(g_task_sched_ctx.cur->thread);
                osRecvMesg(&g_tasksched_yield_mq, &msg, 1);
            }
            break;
        }
        i++;
    }
}

s32 mode_ovl_decompress(Arg4cbf4 *arg0) {
    Ctx4cbf4 sp10;
    s32 ret;

    if (arg0->f4 != 0) {
        z104_stream_open_at(&sp10, g_gfx_zbuf_addr);
        z104_inflate_buffer(&sp10, arg0->f0, arg0->f8, arg0->f4);
        ret = sp10.f14;
        z104_stream_close(&sp10, 2);
        return ret;
    }
    return 0;
}

void mode_ovl_load_and_call(s32 arg0) {
    extern s32 rom_get_segment_entry(u8);
    extern S_8004cc5c k_task_mode_ovl_table[];

    mode_ovl_decompress(rom_get_segment_entry(k_task_mode_ovl_table[arg0].a));
    k_task_mode_ovl_table[arg0].fn();
}

s32 mode_ovl_load_and_spawn(s32 arg0, s32 arg1) {
    extern s32 rom_get_segment_entry(u8);
    extern S_8010b2e0 k_task_mode_ovl_table[];

    S_8010b2e0 *base = k_task_mode_ovl_table; S_8010b2e0 *p = &base[arg1]; s32 temp_s0 = mode_ovl_decompress(rom_get_segment_entry(p->unk0)); task_spawn(arg0, p->unk4); return temp_s0;
}

void mode_ovl_load_and_chain(s32 arg0) {
    extern s32 rom_get_segment_entry();
    extern Unk4cd08 k_task_mode_ovl_table[];

    mode_ovl_decompress(rom_get_segment_entry(k_task_mode_ovl_table[arg0].f0));
    task_chain(k_task_mode_ovl_table[arg0].f4);
}

S_4cd54 *task_spawn(s32 arg0, s32 arg1) {
    extern S_4cd54 g_task_sched_ctx[];

    g_task_sched_ctx[arg0].f1b8 = arg1;
    g_task_sched_ctx[arg0].f0 = 2;
    return &g_task_sched_ctx[arg0];
}

void task_sleep(s16 arg0) {
    extern void osJamMesg(void *, s32, s32);
    extern void osStopThread(s32);
    extern S_8010b328_u8 g_task_sched_ctx;

    g_task_sched_ctx.f390->f2 = arg0;
    g_task_sched_ctx.f390->f0 = 1;
    osJamMesg(&g_tasksched_yield_mq, 0, 0);
    osStopThread(0);
}

void task_exit(void) {
    extern S g_task_sched_ctx;
    extern s32 osJamMesg();
    extern s32 osStopThread();

    S *p = &g_task_sched_ctx;
    *p->unk390 = 0;
    osJamMesg(&g_tasksched_yield_mq, (((u32)p << 1) & 1U), 0);
    osStopThread(0);
}

void task_kill(s32 arg0) {
    extern Unk4ce14 g_task_sched_ctx[];

    g_task_sched_ctx[arg0].f0 = 0;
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
    extern Unk4ce90 g_task_sched_ctx[];

    g_task_sched_ctx[arg0].f0 |= 0x40;
}

void task_resume(s32 arg0) {
    extern S_1C8 g_task_sched_ctx[];

    g_task_sched_ctx[arg0].unk0 &= ~0x40;
}

u16 task_get_state(s32 arg0) {
    extern u16 g_task_sched_ctx;

    return *((u16 *)((unsigned char *)&g_task_sched_ctx + (arg0 * 0x1C8)));
}
