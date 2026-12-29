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

extern void func_8004786c(void *, s32, s32, s32);
extern void func_800478ac(void *, s32, s32);
extern void func_800479bc(void *, s32, s32);
extern void func_80047b04(void *, s32);

typedef struct {
    u8 u, v, w, h;
} Rect8;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    s32 f10;
} Sprt20;

typedef struct {
    u8 pad0[0xE];
    s8 fE;
    u8 padF[0xD];
    s8 f1C;
    s8 f1D;
    s8 f1E;
    s8 f1F;
    u8 pad20[0x8];
    s8 f28;
    s8 f29;
} S_8012bf98;

extern u8 *D_800c52dc;
extern S_8012bf98 D_8012bf98;
extern s32 D_8012f584;
extern Rect8 D_801310fc[3];

void func_800961dc(void) {
    u8 *b = D_800c52dc + 0x3C004;
    u8 *a = D_800c52dc + 0x3BB64;
    S_8012bf98 *g;
    Sprt20 *p;
    s32 i;

    if (a < b) {
        a = b;
    }
    p = (Sprt20 *)(a + 0xA00);
    g = &D_8012bf98;
    i = 3;
    do {
        i--;
        func_80047b04(p, 0);
        func_8004786c(p, 0x80, 0x80, 0x80);
        func_800478ac(p, D_801310fc[i].u, D_801310fc[i].v);
        func_800479bc(p, D_801310fc[i].w, D_801310fc[i].h);
        p->fC = &D_8012f584;
        p->fA = 0x20;
        p++;
    } while (i != 0);
    g->fE = 0;
    g->f29 = 0;
    g->f28 = 0x32;
    g->f1D = 0;
    g->f1C = 0;
    g->f1F = 0;
    g->f1E = 0;
}
