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
    u8 pad1[3];
    u8 f4[2];
} Sub2B4;

typedef struct {
    u8 pad0[5];
    s8 f5;
    u16 f6;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x1BE];
    s16 f1F2;
    u8 pad1F4[0x98];
    u32 f28C;
    u8 pad290[0x24];
    Sub2B4 f2B4;
} Work;

extern s32 func_80032e74(void *, s32, s32, s32);
extern u32 func_80033144(void *, void *);
extern u32 func_80033604(void);
extern Work D_800e1130;

s32 ovl30_80162ea8(Work *arg0) {
    Sub2B4 *s0 = &arg0->f2B4;
    Work *p = &D_800e1130;
    s16 dir;
    u32 range;
    u8 flg;

    dir = func_80032e74(arg0, p->f28, p->f30, 0x300);
    if (p->f1F2 < 0) {
        return 0;
    }
    if (p->f1F2 < 20 && (func_80033144(arg0, p) & 0xFF) == 0) {
        if (s0->f4[0] == 0 && dir == 0) {
            if (arg0->f28C < 3500) {
                arg0->f5 = 6;
                arg0->f6 = 0;
                return 1;
            }
        }
        return 0;
    }
    if (s0->f0 == 0) {
        if (s0->f4[0] != 0 && s0->f4[1] != 0) {
            s0->f4[func_80033604() & 1] = 0;
            return -1;
        }
        if (func_80032e74(arg0, p->f28, p->f30, 1) >= 0) {
            range = 4000;
            flg = s0->f4[0];
        } else {
            range = 3000;
            flg = s0->f4[1];
        }
        if (flg == 0 && dir == 0) {
            if (arg0->f28C < range) {
                arg0->f5 = 4;
                arg0->f6 = 0;
                return 1;
            }
        }
        return 0;
    }
    if (s0->f4[0] == 0 && dir == 0) {
        if (arg0->f28C < 3000) {
            arg0->f5 = 5;
            arg0->f6 = 0;
            return 1;
        }
    }
    return 0;
}
