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
    u8 pad0[0x19A88];
    u8 f19A88;
} S_800c76b0;

typedef struct {
    u8 pad0[0x34];
    s16 f34;
    s16 f36;
} S_8012bf98;

extern u8 *D_800c52dc;
extern S_800c76b0 D_800c76b0;
extern S_8012bf98 D_8012bf98;
extern s32 D_8012f530;
extern Rect8 D_801313ac[7];

void func_80097764(void) {
    u8 *b = D_800c52dc + 0x3C004;
    u8 *a = D_800c52dc + 0x3BB64;
    S_8012bf98 *g;
    Sprt20 *p;
    s32 i;

    if (a < b) {
        a = b;
    }
    p = (Sprt20 *)(a + 0x6CC);
    i = 7;
    g = &D_8012bf98;
    if (D_800c76b0.f19A88 >= 14) {
        D_801313ac[0].v = 60;
    } else {
        D_801313ac[0].v = 30;
    }
    do {
        i--;
        func_80047b04(p, 0);
        func_8004786c(p, 0x80, 0x80, 0x80);
        func_800478ac(p, D_801313ac[i].u, D_801313ac[i].v);
        func_800479bc(p, D_801313ac[i].w, D_801313ac[i].h);
        p->fC = &D_8012f530;
        p->fA = 0;
        p++;
    } while (i != 0);
    g->f34 = 0xDC;
    g->f36 = 0x46;
}
