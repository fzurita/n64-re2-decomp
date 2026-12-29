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
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[0x16];
    u16 f1A;
    u8 f1C;
    u8 f1D;
} Cmd1E;

typedef struct {
    u8 pad0[0x1C];
    Cmd1E *f1C;
} Arg6f1b0;

typedef struct {
    u32 f00;
    u8 pad04[0x1DD];
    u8 f1E1;
    u8 pad1E2[0x368 - 0x1E2];
} Ent368;

typedef struct {
    u8 pad0[0x184B0];
    u8 *f184B0[64];
    u8 pad185B0[0x1A248 - 0x185B0];
    Ent368 f1A248[32];
    u8 pad20F48[0x20F54 - 0x20F48];
    u8 f20F54;
    u8 pad20F55[0x215F8 - 0x20F55];
    s16 f215F8;
} GlobalC76B0;

extern s32 func_800837ac(s32, u32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_801150b0;
extern s32 D_80115118;

s32 func_8006f1b0(Arg6f1b0 *arg0) {
    GlobalC76B0 *g = &D_800c76b0;
    Cmd1E *p;
    u32 id;
    u32 idx;
    u32 flg;
    s32 pad[2];
    (void)&pad;

    p = arg0->f1C;
    flg = p->f1A;
    id = p->f1C;
    p->f03 |= 0x80;
    arg0->f1C = p + 1;
    idx = p->f01;
    if (g->f184B0[idx] == NULL) {
        g->f20F54++;
    }
    g->f184B0[idx] = &p->f02;
    if (func_800837ac(g->f215F8 >= 4 ? D_80115118 : D_801150b0, flg) != 0) {
        *g->f184B0[idx] = 0;
        if (id < 0x20) {
            g->f1A248[id].f00 = 0x80000000;
            g->f1A248[id].f1E1 = 0;
        }
    } else {
        idx = p->f1D;
        if (id < 0x20) {
            g->f1A248[id].f1E1 = idx;
            if (idx & 2) {
                g->f1A248[id].f00 = 0x80000000;
            }
        }
    }
    return 1;
}
