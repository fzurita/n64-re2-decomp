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
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x7BB8];
    s16 f215F8;
    s16 f215FA;
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
} Entry8;

extern void func_8004cd88(s32);
extern void func_80077430(s32, s32);
extern void func_80078ee4(s8, s32, s32);
extern s16 func_80079418(s8, s32);
extern S_800c76b0 D_800c76b0;
extern u8 D_800e8b5c[];
extern u8 D_80117118[];
extern u8 D_80119e9c[2];
extern u8 *D_80119ea0;
extern Entry8 D_80119ee4[3];

void func_80076a08(void) {
    s32 i;
    u8 *p;

    if (D_800c76b0.f19A3C & 0x2000) {
        return;
    }
    D_80119ea0 = &D_800e8b5c[D_80117118[D_800c76b0.f215F8] * 2];
    p = D_80119ea0 + D_800c76b0.f215FA * 2;
    D_80119ea0 = p;
    if ((p[0] & 0x3F) != (D_80119e9c[0] & 0x3F)) {
        func_80077430(90, 22);
        return;
    }
    if ((p[1] & 0x3F) != (D_80119e9c[1] & 0x3F)) {
        if (D_80119ee4[1].f0 == 1 && func_80079418(D_80119ee4[1].f2, 0) != 0) {
            func_80078ee4(D_80119ee4[1].f2, 127, 90);
            D_80119ee4[1].f0 = 50;
        }
        if (D_80119ee4[2].f0 == 1 && func_80079418(D_80119ee4[2].f2, 0) != 0) {
            func_80078ee4(D_80119ee4[2].f2, 127, 90);
            D_80119ee4[2].f0 = 50;
        }
    }
    i = 90;
    do {
        i--;
        func_8004cd88(1);
    } while (i != 0);
}
