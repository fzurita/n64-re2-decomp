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
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} Slot4;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
} Slot3;

typedef struct {
    u8 pad0[0x1853A];
    u8 f1853A;
    u8 f1853B;
    Slot4 f1853C[12];
    u8 pad1856C[0x21488 - 0x1856C];
    u8 f21488;
    u8 pad21489[0x21818 - 0x21489];
    Slot4 f21818[12];
} GlobalC76B0;

typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09;
    u8 f0A;
} S_12bf98;

extern void func_80083758(void *, s32, u32);
extern void func_80083780(void *, s32);
extern s32 func_800837ac(void *, s32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e8ce0;
extern Slot3 D_8012be78[];
extern S_12bf98 D_8012bf98;

void func_8008be28(s32 arg0) {
    GlobalC76B0 *g = &D_800c76b0;
    S_12bf98 *m = &D_8012bf98;
    u32 i = 0;

    if ((u32)(arg0 - 14) < 2U) {
        u32 base;
        u32 cur;
        cur = m->f08;
        g->f1853A = cur;
        g->f1853B = g->f21488;
        func_80083758(&D_800e8ce0, 0x7F, cur);
        if (arg0 == 14) {
            base = 0;
            m->f0A = 3;
            m->f08 = 0;
        } else {
            base = 11;
            m->f0A = 0;
            m->f08 = 0x80;
        }
        g->f21488 = 8;
        while (i < 11) {
            g->f1853C[i].a = g->f21818[i].a;
            g->f1853C[i].b = g->f21818[i].b;
            g->f1853C[i].c = g->f21818[i].c;
            g->f21818[i].a = D_8012be78[base + i].a;
            g->f21818[i].b = D_8012be78[base + i].b;
            g->f21818[i].c = D_8012be78[base + i].c;
            i++;
        }
    } else {
        if (func_800837ac(&D_800e8ce0, 0x7F) != 0) {
            for (i = 0; i < 10; i++) {
                g->f21818[i].a = g->f1853C[i].a;
                g->f21818[i].b = g->f1853C[i].b;
                g->f21818[i].c = g->f1853C[i].c;
            }
            g->f21488 = g->f1853B;
            if ((m->f08 = g->f1853A) != 0x80) {
                m->f0A = g->f21818[g->f1853A].a;
            } else {
                m->f0A = 0;
            }
            if (arg0 & 1) {
                g->f21818[10].a = 0x30;
                g->f21818[10].b = 1;
                g->f21818[10].c = 0;
            } else {
                g->f21818[10].a = 0x2F;
                g->f21818[10].b = 1;
                g->f21818[10].c = 0;
            }
        }
        func_80083780(&D_800e8ce0, 0x7F);
    }
}
