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
    u32 f0;
    u8 pad4[0x1DD];
    u8 f1E1;
    u8 pad1E2[0x186];
} Ent368;

typedef struct {
    u8 pad0[0x184B0];
    u8 *f184B0[32];
    u8 pad18530[0x1D18];
    Ent368 f1A248[32];
    u8 pad20F48[0xC];
    u8 f20F54;
    u8 pad20F55[0x6A3];
    s16 f215F8;
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2[0x10];
    u16 f12;
    u8 f14;
    u8 f15;
} Cmd16;

typedef struct {
    u8 pad0[0x1C];
    Cmd16 *f1C;
} ScriptObj;

extern s32 func_800837ac(s32, u32);
extern S_800c76b0 D_800c76b0;
extern s32 D_801150b0;
extern s32 D_80115118;

s32 func_8006f040(ScriptObj *arg0) {
    s32 pad[2];
    S_800c76b0 *g = &D_800c76b0;
    Cmd16 *cmd = arg0->f1C;
    u32 f12 = cmd->f12;
    u32 f14 = cmd->f14;
    u32 f1;
    s32 tbl;

    arg0->f1C++;
    f1 = cmd->f1;
    if (g->f184B0[f1] == NULL) {
        g->f20F54++;
    }
    g->f184B0[f1] = cmd->f2;
    if (g->f215F8 >= 4) {
        tbl = D_80115118;
    } else {
        tbl = D_801150b0;
    }
    if (func_800837ac(tbl, f12) != 0) {
        *g->f184B0[f1] = 0;
        if (f14 < 32U) {
            g->f1A248[f14].f0 = 0x80000000U;
            g->f1A248[f14].f1E1 = 0;
        }
    } else {
        f1 = cmd->f15;
        if (f14 < 32U) {
            g->f1A248[f14].f1E1 = f1;
            if (f1 & 2) {
                g->f1A248[f14].f0 = 0x80000000U;
            }
        }
    }
    return 1;
}
