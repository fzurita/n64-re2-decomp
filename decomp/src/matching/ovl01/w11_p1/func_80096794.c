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
} Quad96794;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Spr96794;

typedef struct {
    u8 pad0[0x19A88];
    u8 f19A88;
} S_c76b0;

extern void func_8004786c(Spr96794 *, s32, s32, s32);
extern void func_800478ac(Spr96794 *, u32, u32);
extern void func_800479bc(Spr96794 *, u32, u32);
extern void func_80047b04(Spr96794 *, s32);
extern u32 D_800c52dc;
extern S_c76b0 D_800c76b0;
extern s32 D_8012f530;
extern Quad96794 D_8013115c[13];
extern Quad96794 D_80131190[10];

void func_80096794(void) {
    Spr96794 *spr = (Spr96794 *)(D_800c52dc + 0x3BA28);
    s32 i = 13;
    u8 v = D_800c76b0.f19A88;

    if (v == 13) {
        D_8013115c[0].a = 42;
        D_8013115c[2].a = 0;
        D_8013115c[1].a = 0;
        D_8013115c[2].b = 180;
        D_8013115c[1].b = 180;
        D_8013115c[0].b = 180;
    } else {
        if (v >= 14) {
            D_8013115c[2].a = 44;
            D_8013115c[1].a = 44;
            D_8013115c[0].a = 44;
        } else if (v == 12) {
            D_8013115c[2].a = 88;
            D_8013115c[1].a = 88;
            D_8013115c[0].a = 88;
        } else {
            D_8013115c[2].a = 0;
            D_8013115c[1].a = 0;
            D_8013115c[0].a = 0;
        }
        D_8013115c[0].b = 200;
        D_8013115c[1].b = 214;
        D_8013115c[2].b = 235;
    }
    do {
        i--;
        func_80047b04(spr, 0);
        func_8004786c(spr, 0x80, 0x80, 0x80);
        func_800478ac(spr, D_8013115c[i].a, D_8013115c[i].b);
        func_800479bc(spr, D_8013115c[i].c, D_8013115c[i].d);
        spr->fC = &D_8012f530;
        spr->fA = 0;
        spr++;
    } while (i != 0);

    spr = (Spr96794 *)(D_800c52dc + 0x3BB2C);
    i = 10;
    do {
        i--;
        func_80047b04(spr, 0);
        func_8004786c(spr, 0x80, 0x80, 0x80);
        func_800478ac(spr, D_80131190[i].a, D_80131190[i].b);
        func_800479bc(spr, D_80131190[i].c, D_80131190[i].d);
        spr->fC = &D_8012f530;
        spr->fA = 0;
        spr++;
    } while (i != 0);
}
