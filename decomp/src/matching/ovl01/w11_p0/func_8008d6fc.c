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
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} GlobalC76B0;

typedef struct {
    u8 f00;
    s8 f01;
    s8 f02;
    s8 f03;
    s8 f04;
    s8 f05;
    s8 f06;
    s8 f07;
    u8 pad08[4];
    s8 f0C;
    u8 pad0D;
    u8 f0E;
    u8 pad0F[7];
    u8 f16;
} Global12BF98;

extern void func_80077adc(s32, s32);
extern GlobalC76B0 D_800c76b0;
extern Global12BF98 D_8012bf98;

void func_8008d6fc(void) {
    Global12BF98 *p = &D_8012bf98;
    GlobalC76B0 *g = &D_800c76b0;
    s32 prev;

    prev = p->f0E;
    p->f16 = 1;
    if (g->f19A3C < 0) {
        if (g->f1825C & 0x2000) {
            if (p->f0E < 3) {
                p->f0E++;
            }
        }
        if (g->f1825C & 0x8000) {
            if (p->f0E != 0) {
                p->f0E--;
            }
        }
        if (prev != p->f0E) {
            func_80077adc(0x04040000, 0);
        }
    }
    if (g->f18268 & 0x1000) {
        switch (p->f0E) {
        case 0:
        case 1:
        case 2:
            p->f01 = 5 - p->f0E;
            p->f02 = 0;
            p->f03 = 0;
            p->f04 = 0;
            p->f05 = 0;
            p->f06 = 0;
            p->f07 = 0;
            p->f0C = 0;
            func_80077adc(0x04060000, 0);
            break;
        case 3:
            p->f01 = 0;
            func_80077adc(0x04050000, 0);
            break;
        }
    }
    if (g->f18268 & 0x2000) {
        func_80077adc(0x04050000, 0);
        p->f01 = 0;
    }
    if (D_800c76b0.f18268 & 0x4000) {
        if (D_8012bf98.f16 == 1) {
            func_80077adc(0x04050000, 0);
            D_8012bf98.f01 = 0;
        }
    }
}
