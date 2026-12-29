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
    u8 pad0[0x19A5C];
    s32 f19A5C;
} GlobalC76B0;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
} Struct28;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot4;

extern s32 func_800479c8(s32, void *, s32, s32);
extern void func_8008c970(s32, void *);
extern void func_8008d2e4(void *);
extern u8 *D_800c52dc;
extern GlobalC76B0 D_800c76b0;
extern Slot4 D_800e8ec8[10];
extern s32 D_8010b6e8;
extern s32 D_8012f530;
extern s32 D_8012f548;
extern Struct28 D_8012f54c;
extern Struct28 D_8012f568;
extern s32 D_8012f584;

void func_8008b130(void) {
    s32 tmp;
    s32 base;
    u32 i;
    Slot4 *p;

    base = D_8010b6e8;
    if (D_800c76b0.f19A5C >= 0) {
        tmp = func_800479c8(base, &D_8012f530, 0x14D0, 1);
    } else {
        tmp = func_800479c8(base, &D_8012f530, 0x14D1, 1);
    }
    tmp = func_800479c8(tmp, &D_8012f54c, 0x14D5, 1);
    D_8012f568 = D_8012f54c;
    D_8012f568.f18 = D_8012f548;
    D_8012f568.f14 += D_8012f568.f04 * 60;
    func_800479c8(tmp, &D_8012f584, 0x14D2, 0);
    {
        u8 *buf = D_800c52dc + 0x3B800;
        Slot4 *q = D_800e8ec8;
        p = q + 10;
        func_8008d2e4(buf);
    }
    i = 10;
    do {
        p--;
        i--;
        if (p->f2 == 2) {
            func_8008c970((i >> 1) + i, D_800c52dc + ((p->f0 + 86) * 0x4B0 + 0x3B800));
        } else {
            func_8008c970((i >> 1) + i, D_800c52dc + (p->f0 * 0x4B0 + 0x3B800));
        }
    } while (i != 0);
}
