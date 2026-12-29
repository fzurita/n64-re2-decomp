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
    u8 d;
} Quad4;

typedef struct {
    u8 pad0[0xA];
    s16 f0A;
    void *f0C;
    u8 pad10[4];
} Spr20;

typedef struct {
    u8 pad0[0xF];
    u8 f0F;
    u8 pad10[0x48 - 0x10];
    s16 f48;
    s16 f4A;
} S_12bf98;

extern void func_8004786c(Spr20 *, s32, s32, s32);
extern void func_800478ac(Spr20 *, s32, s32);
extern void func_800479bc(Spr20 *, s32, s32);
extern void func_80047b04(Spr20 *, s32);
extern u32 D_800c52dc;
extern S_12bf98 D_8012bf98;
extern s32 D_8012f530;
extern s32 D_8012f584;
extern Quad4 D_80131364[];

void func_80097364(s32 arg0, s32 arg1) {
    u32 base2 = D_800c52dc + 0x3C004;
    u32 base1 = D_800c52dc + 0x3BB64;
    Spr20 *sp;
    u32 i;
    S_12bf98 *g;
    s16 clut;

    if (base1 < base2) {
        base1 = base2;
    }
    sp = (Spr20 *)(base1 + 0x94C);
    clut = 0;
    i = 8;
    g = &D_8012bf98;
    if (arg1 != 0) {
        i = 9;
    }

    if (arg0 & 1) {
        D_80131364[3].a = 0;
    } else {
        D_80131364[3].a = 0x30;
    }
    if (arg0 & 2) {
        D_80131364[0].a = 0x68;
        D_80131364[0].b = 0x13;
    } else {
        D_80131364[0].a = 0xC0;
        D_80131364[0].b = 0x38;
    }

    do {
        i--;
        func_80047b04(sp, 0);
        func_8004786c(sp, 0x80, 0x80, 0x80);
        func_800478ac(sp, D_80131364[i].a, D_80131364[i].b);
        func_800479bc(sp, D_80131364[i].c, D_80131364[i].d);
        sp->f0C = &D_8012f530;
        sp->f0A = clut;
        sp++;
    } while (i >= 5);

    clut = 0;
    do {
        i--;
        func_80047b04(sp, 0);
        if (i == g->f0F) {
            func_8004786c(sp, 0x40, 0x40, 0x80);
        } else {
            func_8004786c(sp, 0x80, 0x80, 0x80);
        }
        func_800478ac(sp, D_80131364[i].a, D_80131364[i].b);
        func_800479bc(sp, D_80131364[i].c, D_80131364[i].d);
        sp->f0C = &D_8012f584;
        sp->f0A = clut;
        sp++;
    } while (i != 0);

    g->f48 = 0xA2;
    g->f4A = 0x46;
    g->f0F = 3;
}
