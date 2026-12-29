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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[0x10];
} CamEntry;

typedef struct {
    u8 pad0[0x18294];
    CamEntry *f18294;
    u8 pad18298[0x1810];
    s32 f19AA8;
    u8 pad19AAC[0x176];
    u8 f19C22;
    u8 pad19C23[0x79D9];
    s16 f215FC;
} GlobalC76B0;

extern void func_80083c14(s16);
extern s32 func_80083d2c(s32 *, CamEntry *);
extern GlobalC76B0 D_800c76b0;

s32 func_80083afc(s32 arg0) {
    GlobalC76B0 *g = &D_800c76b0;
    CamEntry *p = g->f18294 + 1;

    while (p->f2 == g->f215FC) {
        if (p->f0 != 0) {
            if (p->f1 == 0xFF || p->f1 == g->f19C22) {
                if (func_80083d2c(&g->f19AA8, p) != 0) {
                    func_80083c14(p->f3);
                    return 1;
                }
            }
        }
        p++;
    }
    if (arg0 != 0) {
        func_80083c14(g->f215FC);
        return 1;
    }
    return 0;
}
