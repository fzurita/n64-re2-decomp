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

extern s32 D_800c24a0;
extern s32 D_800c34a0;
extern s32 D_80139b20;
extern s32 D_80139b30;
extern s32 D_80112bf0;
extern s32 D_8010b6fc;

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
    extern S_8010b328 D_8010b328;

    osCreateMesgQueue(&D_80139b30, &D_80139b20, 1);
    D_8010b328.f1BC = 4;
    D_8010b328.f384 = 5;
    D_8010b328.f1C0 = &D_800c24a0;
    D_8010b328.f388 = &D_800c34a0;
    D_8010b328.f0 = 0;
    D_8010b328.f1C8 = 0;
    D_8010b328.f1C4 = 0;
    D_8010b328.f38C = 0;
}

void task_sched_tick(void) {
    extern S_8010b328_u2 D_8010b328;

    s32 msg;
    s32 i = 0;

    while (1) {
        if (i >= 2) {
            break;
        }
        D_8010b328.cur = &D_8010b328.thr[i];
        switch (D_8010b328.cur->f0) {
        case 2: {
            s32 mask = os_disable_interrupts();
            S_thr *t0 = D_8010b328.cur;
            S_thr *t1 = D_8010b328.cur;
            S_thr *t2 = D_8010b328.cur;
            s32 pri = osGetThreadPri(&D_80112bf0) + 1;
            s32 id = t0->id;
            void *entry = t1->entry;
            void *stack = t2->stack;
            osCreateThread(D_8010b328.cur->thread, id, entry, NULL, stack, pri);
            os_enable_interrupts(mask);
        }
        case 4:
            D_8010b328.cur->f0 = 0x7F;
            osStartThread(D_8010b328.cur->thread);
            osRecvMesg(&D_80139b30, &msg, 1);
            break;
        case 1:
            if (--D_8010b328.cur->f2 <= 0) {
                D_8010b328.cur->f0 = 0x7F;
                osStartThread(D_8010b328.cur->thread);
                osRecvMesg(&D_80139b30, &msg, 1);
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
        z104_stream_open_at(&sp10, D_8010b6fc);
        z104_inflate_buffer(&sp10, arg0->f0, arg0->f8, arg0->f4);
        ret = sp10.f14;
        z104_stream_close(&sp10, 2);
        return ret;
    }
    return 0;
}

void mode_ovl_load_and_call(s32 arg0) {
    extern s32 rom_get_segment_entry(u8);
    extern S_8004cc5c D_8010b2e0[];

    mode_ovl_decompress(rom_get_segment_entry(D_8010b2e0[arg0].a));
    D_8010b2e0[arg0].fn();
}

s32 mode_ovl_load_and_spawn(s32 arg0, s32 arg1) {
    extern s32 rom_get_segment_entry(u8);
    extern S_8010b2e0 D_8010b2e0[];

    S_8010b2e0 *base = D_8010b2e0; S_8010b2e0 *p = &base[arg1]; s32 temp_s0 = mode_ovl_decompress(rom_get_segment_entry(p->unk0)); task_spawn(arg0, p->unk4); return temp_s0;
}

void mode_ovl_load_and_chain(s32 arg0) {
    extern s32 rom_get_segment_entry();
    extern Unk4cd08 D_8010b2e0[];

    mode_ovl_decompress(rom_get_segment_entry(D_8010b2e0[arg0].f0));
    task_chain(D_8010b2e0[arg0].f4);
}

S_4cd54 *task_spawn(s32 arg0, s32 arg1) {
    extern S_4cd54 D_8010b328[];

    D_8010b328[arg0].f1b8 = arg1;
    D_8010b328[arg0].f0 = 2;
    return &D_8010b328[arg0];
}

void task_sleep(s16 arg0) {
    extern void osJamMesg(void *, s32, s32);
    extern void osStopThread(s32);
    extern S_8010b328_u8 D_8010b328;

    D_8010b328.f390->f2 = arg0;
    D_8010b328.f390->f0 = 1;
    osJamMesg(&D_80139b30, 0, 0);
    osStopThread(0);
}

void task_exit(void) {
    extern S D_8010b328;
    extern s32 osJamMesg();
    extern s32 osStopThread();

    S *p = &D_8010b328;
    *p->unk390 = 0;
    osJamMesg(&D_80139b30, (((u32)p << 1) & 1U), 0);
    osStopThread(0);
}

void task_kill(s32 arg0) {
    extern Unk4ce14 D_8010b328[];

    D_8010b328[arg0].f0 = 0;
}

s32 task_chain(s32 arg0) {
    extern s32 osJamMesg();
    extern s32 osStopThread();
    extern u16 D_8010b328;

    u16 *var_v0;

    var_v0 = &D_8010b328;
    if ((*(s32 **)((s8 *)(&D_8010b328) + (0x390))) != NULL) {
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(&D_8010b328) + (0x390)))) + (0x1B8))) = arg0;
        (*(s16 *)((*(s32 **)((s8 *)(&D_8010b328) + (0x390))))) = 2;
        osJamMesg((s32) &D_80139b30, 0, 0);
        var_v0 = osStopThread(0);
    }
    return (s32) var_v0;
}

void task_suspend(s32 arg0) {
    extern Unk4ce90 D_8010b328[];

    D_8010b328[arg0].f0 |= 0x40;
}

void task_resume(s32 arg0) {
    extern S_1C8 D_8010b328[];

    D_8010b328[arg0].unk0 &= ~0x40;
}

u16 task_get_state(s32 arg0) {
    extern u16 D_8010b328;

    return *((u16 *)((unsigned char *)&D_8010b328 + (arg0 * 0x1C8)));
}
