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
    u8 pad0[0x38];
    u8 f38[0x140];
} Part_178;

typedef struct {
    u8 pad0[0x14];
    u8 f14[0x220];
    Part_178 *f234;
} Actor_6f740;

typedef struct {
    u8 pad0[0x44];
    u8 f44[0x324];
} Obj_368;

typedef struct {
    u8 pad0[0x19A80];
    Actor_6f740 f19A80;
    u8 pad19CB8[0x80];
    Actor_6f740 *f19D38[16];
    u8 pad19D78[0x4D0];
    Obj_368 f1A248[16];
} S_800c76b0;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u16 pad6A;
    u8 pad6C[4];
    void *f70;
} Sub_154;

typedef struct {
    u8 f0, f1, f2, f3;
    s16 f4, f6, f8, fA, fC, fE;
} Cmd_16;

typedef struct {
    u8 pad0[0x1C];
    Cmd_16 *f1C;
    u8 pad20[0x134];
    Sub_154 *f154;
} Arg_6f740;

extern S_800c76b0 D_800c76b0;
extern s32 D_800e9028;

s32 func_8006f740(Arg_6f740 *arg0) {
    Cmd_16 *t0 = arg0->f1C;
    Sub_154 *a3 = arg0->f154;
    S_800c76b0 *g = &D_800c76b0;
    u32 a1 = t0->f2;
    u32 a2 = t0->f3;
    Actor_6f740 *act;
    s32 x, y;

    switch (a1 & 0xC0) {
    case 0x00:
        a3->f70 = &D_800e9028;
        break;
    case 0x40:
        if (a2 & 0x80) {
            act = &g->f19A80;
            a3->f70 = act->f234[a2 & 0x7F].f38;
        } else {
            a3->f70 = g->f19A80.f14;
        }
        break;
    case 0x80:
        if (a2 & 0x80) {
            act = g->f19D38[a1 - 0x80];
            a3->f70 = act->f234[a2 & 0x7F].f38;
        } else {
            a3->f70 = g->f19D38[a1 - 0x80]->f14;
        }
        break;
    case 0xC0:
        a3->f70 = g->f1A248[a1 - 0xC0].f44;
        break;
    }
    x = t0->f4;
    y = t0->f6;
    a1 = t0->f8;
    a3->f28 = x;
    a3->f2C = y;
    a3->f30 = a1;
    x = t0->fA;
    y = t0->fC;
    a1 = t0->fE;
    a3->f64 = x;
    a3->f66 = y;
    a3->f68 = a1;
    arg0->f1C = t0 + 1;
    return 1;
}
