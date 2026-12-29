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
    u8 pad0[0x4C];
    u8 f4C[0x178 - 0x4C];
} Part178;

typedef struct {
    u32 f00;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x1AA - 0x34];
    u16 f1AA;
    u8 pad1AC[0x234 - 0x1AC];
    Part178 *f234;
    u8 pad238[0x254 - 0x238];
    void *f254;
    u8 pad258[4];
    u8 f25C;
    u8 f25D;
    u8 pad25E[0x28C - 0x25E];
    u32 f28C;
} Obj57718;

typedef struct {
    u8 pad0[0x1828C];
    Obj57718 **f1828C;
    u8 pad18290[0x19A5C - 0x18290];
    u32 f19A5C;
    u8 pad19A60[0x19A76 - 0x19A60];
    u8 f19A76;
} GlobalC76B0;

extern s32 func_80032e74(Obj57718 *, s32, s32, s16);
extern s32 func_8006ab40(void *, void *, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern Obj57718 *D_800e13ec[];
extern u8 D_8010dc00;

void func_80057718(Obj57718 *arg0, u32 arg1, s16 arg2) {
    GlobalC76B0 *g = &D_800c76b0;
    Obj57718 *best1 = NULL;
    u32 best2_dist = 0x7FFFFFFF;
    Obj57718 *best2 = NULL;
    Obj57718 **ep;
    u32 best1_dist;

    if (arg0->f25C & 1) {
        return;
    }
    if (--D_8010dc00 != 0xFF) {
        return;
    }
    D_8010dc00 = 45;
    if (g->f19A76 == 0 && !(g->f19A5C & 0x10000000)) {
        arg0->f254 = arg0;
        return;
    }
    best1_dist = arg1;
    ep = D_800e13ec;
    do {
        Obj57718 *e = *ep;
        if (!(e->f00 & 1)) {
            ep++;
            continue;
        }
        if (!(e->f1AA & 0xC000)) {
            s32 ok = 0;
            u32 d = e->f28C;
            if (func_8006ab40(arg0->f234[arg0->f25D].f4C, e->f234[e->f25D].f4C, 0x2080, 1) == 0) {
                ok = (func_80032e74(arg0, e->x, e->z, arg2) == 0);
            }
            if (ok != 0) {
                if (!(e->f1AA & 0x2000)) {
                    if (d < best1_dist) {
                        best1_dist = d;
                        best1 = e;
                    }
                } else {
                    if (d < best2_dist) {
                        best2_dist = d;
                        best2 = e;
                    }
                }
            }
        }
        ep++;
    } while (ep != g->f1828C);

    if (best1 != NULL) {
        arg0->f254 = best1;
        return;
    }
    if (best2 != NULL) {
        arg0->f254 = best2;
        return;
    }
    arg0->f254 = arg0;
}
