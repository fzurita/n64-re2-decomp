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
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 pad3;
    s16 f4;
    u8 pad6[2];
} S_snd;

typedef union {
    s32 w;
    struct {
        u16 hi;
        u16 lo;
    } h;
} U_vol;

extern void func_80078b40(s32);
extern void func_800790a4(s8);
extern void func_800793a4(s16, s16);
extern s16 func_80079418(s8, s32);
extern S_800c76b0 D_800c76b0;
extern u8 D_80119e70;
extern u8 D_80119e71;
extern u8 D_80119e72;
extern U_vol D_80119e7c;
extern S_snd D_80119ee4[3];

void func_800774f4(void) {
    s32 i;

    if (D_800c76b0.f19A3C & 0x2000) {
        return;
    }
    switch (D_80119e70) {
    case 0:
        if (D_80119ee4[0].f0 >= 6) {
            if (--D_80119ee4[0].f0 == 5) {
                D_80119ee4[0].f0 = 0;
                if (func_80079418(D_80119ee4[0].f2, 0) != 0) {
                    func_800790a4(D_80119ee4[0].f2);
                }
            }
        }
        if (D_80119ee4[1].f0 >= 6) {
            if (--D_80119ee4[1].f0 == 5) {
                D_80119ee4[1].f0 = 0;
                if (func_80079418(D_80119ee4[1].f2, 0) != 0) {
                    func_800790a4(D_80119ee4[1].f2);
                }
            }
        }
        if (D_80119ee4[2].f0 >= 6) {
            if (--D_80119ee4[2].f0 == 5) {
                D_80119ee4[2].f0 = 0;
                if (func_80079418(D_80119ee4[2].f2, 0) != 0) {
                    func_800790a4(D_80119ee4[2].f2);
                }
            }
        }
        break;
    case 1:
        D_80119e71--;
        if (D_80119e72 == 0x18) {
            D_80119e7c.h.hi = (D_80119e7c.h.hi * 98) / 100;
            D_80119e7c.h.lo = (D_80119e7c.h.lo * 98) / 100;
            func_800793a4(D_80119e7c.h.hi, D_80119e7c.h.lo);
        }
        if (D_80119e71 == 1) {
            i = 3;
            do {
                i--;
                if (D_80119ee4[i].f0 != 0) {
                    D_80119ee4[i].f0 = 0;
                    if (func_80079418(D_80119ee4[i].f2, 0) != 0) {
                        func_800790a4(D_80119ee4[i].f2);
                    }
                }
            } while (i != 0);
            if (D_80119e72 == 0x18) {
                D_80119e7c.w = 0x007F007F;
                func_800793a4(D_80119e7c.h.hi, D_80119e7c.h.lo);
            }
            D_80119e70 = 2;
        }
        break;
    case 2:
        if (!(D_800c76b0.f19A3C & 0x02000000)) {
            func_80078b40(0);
        }
        D_80119e71 = 0;
        D_80119e70 = 0;
        break;
    }
}
