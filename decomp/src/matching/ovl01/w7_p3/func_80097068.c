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
    u8 pad0[0xE];
    u8 fE;
    u8 padF[0x35];
    s16 f44;
    s16 f46;
} S_8012bf98;

typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} UvRect;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Spr20;

extern void func_8004786c(Spr20 *, s32, s32, s32);
extern void func_800478ac(Spr20 *, u8, u8);
extern void func_800479bc(Spr20 *, u8, u8);
extern void func_80047b04(Spr20 *, s32);
extern u32 D_800c52dc;
extern S_8012bf98 D_8012bf98;
extern s32 D_8012f530;
extern UvRect D_80131324[8];

void func_80097068(void) {
    u32 base = D_800c52dc;
    u32 a = base + 0x3C004;
    u32 b = base + 0x3BB64;
    Spr20 *spr;
    S_8012bf98 *g;
    s32 i;

    if (b < a) {
        b = a;
    }
    spr = (Spr20 *)(b + 0x8AC);
    g = &D_8012bf98;
    i = 8;
    do {
        i--;
        func_80047b04(spr, 0);
        func_8004786c(spr, 0x80, 0x80, 0x80);
        func_800478ac(spr, D_80131324[i].u, D_80131324[i].v);
        func_800479bc(spr, D_80131324[i].w, D_80131324[i].h);
        spr->fC = &D_8012f530;
        spr->fA = 0;
        spr++;
    } while (i != 0);
    g->f44 = 0x3B;
    g->f46 = 0x10;
    g->fE = 2;
}
