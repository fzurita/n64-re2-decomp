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
} S_1450;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} S_sprt;

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[0xC];
} S_tile;

typedef struct {
    u8 pad0[0x3C];
    s16 f3C;
    s16 f3E;
    u8 pad40[0x20];
    s16 f60;
    u8 f62;
    u8 f63;
    s16 f64;
    s16 f66;
} S_8012bf98;

extern void func_8004786c(S_sprt *, s32, s32, s32);
extern void func_8004788c(S_tile *, s32, s32, s32);
extern void func_800478ac(S_sprt *, u8, u8);
extern void func_800479bc(S_sprt *, u8, u8);
extern void func_80047b04(S_sprt *, s32);
extern void func_80047b58(S_tile *, s32);
extern u8 *D_800c52dc;
extern S_8012bf98 D_8012bf98;
extern s32 D_8012f530;
extern S_1450 D_80131450[2];

void func_80098088(void) {
    S_sprt *sp = (S_sprt *)(D_800c52dc + 0x3B800);
    S_8012bf98 *p = &D_8012bf98;
    S_tile *tl = (S_tile *)(D_800c52dc + 0x3B828);
    s32 i;

    i = 2;
    do {
        i--;
        func_80047b04(sp, 0);
        func_8004786c(sp, 0x80, 0x80, 0x80);
        func_800478ac(sp, D_80131450[i].f0, D_80131450[i].f1);
        func_800479bc(sp, D_80131450[i].f2, D_80131450[i].f3);
        sp->fC = &D_8012f530;
        sp->fA = 0;
        sp++;
    } while (i != 0);
    i = 32;
    do {
        func_80047b58(tl, 1);
        func_8004788c(tl, 0x80, 0x80, 0x80);
        tl->f3 = 4;
        i--;
        tl++;
    } while (i != 0);
    p->f64 = 10;
    p->f66 = 70;
    p->f3C = 58;
    p->f60 = 0;
    p->f63 = 0;
    p->f62 = 0;
    p->f3E = 29;
}
