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
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u16 f0;
    u16 f2;
} S_slot;

typedef struct {
    u8 pad0[0x19DC0];
    s32 f19DC0[0x60];
    s32 f19F40[2][0x60];
    S_slot f1A240[2];
} S_800c76b0;

typedef struct {
    s32 f0;
    u32 f4;
    u8 *f8;
    u8 *fC;
} S_res;

typedef struct {
    u16 off;
    u8 val;
    u8 pad;
} S_patch;

extern S_res *func_80001180(s32);
extern void func_800327ec(S_res *, S_res *);
extern void func_800888ec(s32, S_patch *, u32);
extern S_800c76b0 D_800c76b0;
extern u8 *D_800eb264[2];
extern S_patch *D_8010b6f8;

void func_8003287c(s32 arg0) {
    S_800c76b0 *g = &D_800c76b0;
    s32 slot;
    s32 id;
    S_res *r0;
    S_res *r1;

    if (g->f19F40[0][arg0 - 0x10] == 0) {
        return;
    }
    id = arg0;
    if ((u32)(arg0 - 0x10) < 0x10U) {
        id = 0x10;
    }
    if (id == 0x10) {
        for (slot = 1; slot >= 0; slot--) {
            if (g->f1A240[slot].f0 == id) {
                g->f1A240[slot].f2 = 1;
                g->f19DC0[arg0 - 0x10] = g->f19F40[slot][arg0 - 0x10];
                return;
            }
        }
        if (g->f1A240[1].f2 == 0) {
            slot = 1;
        } else if (g->f1A240[0].f2 == 0) {
            slot = 0;
        }
    } else {
        for (slot = 0; slot < 2; slot++) {
            if (g->f1A240[slot].f0 == id) {
                g->f1A240[slot].f2 = 1;
                return;
            }
        }
        if (g->f1A240[0].f2 == 0) {
            slot = 0;
        } else if (g->f1A240[1].f2 == 0) {
            slot = 1;
        }
    }
    g->f1A240[slot].f2 = 1;
    g->f1A240[slot].f0 = id;
    g->f19DC0[arg0 - 0x10] = g->f19F40[slot][arg0 - 0x10];
    if (id == 0x39) {
        id = 0x2E;
    }
    r0 = func_80001180(D_800eb264[0][id - 0x10]);
    if (slot == 0) {
        func_800327ec(r0, r0);
        return;
    }
    r1 = func_80001180(D_800eb264[slot][id - 0x10]);
    if (r1->fC != r1->f8) {
        s32 i, cnt, pos;
        S_patch *pp;
        func_800327ec(r0, r1);
        func_800888ec(r1->f0, D_8010b6f8, r1->f4);
        pos = 0;
        cnt = r1->f4 >> 2;
        pp = D_8010b6f8;
        for (i = 0; i < cnt; i++) {
            pos += pp[i].off;
            r1->f8[pos] = pp[i].val;
        }
    }
}
