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
    u32 f19a3c;
} S59e00C76b0;

typedef struct {
    u8 pad0[0x1F0];
    u16 f1f0;
    s16 f1f2;
    u8 pad1[0x26F - 0x1F4];
    u8 f26f;
} S59e00E1130;

extern S59e00C76b0 D_800c76b0;
extern S59e00E1130 D_800e1130;

s32 func_80059e00(s32 arg0, s32 arg1) {
    S59e00E1130 *p = &D_800e1130;

    if (arg0 < 41) {
        arg0 += arg0 >> 1;
    }
    p->f1f2 -= arg0;
    if (arg1 == 1) {
        if (p->f1f2 < 0) {
            p->f1f2 = 0;
            p->f1f0 |= 0x1000;
            return 1;
        }
        return 0;
    } else if (arg1 == 0) {
        if (p->f1f2 < 0) {
            if (p->f1f2 >= -14 && !(p->f1f0 & 0x1000)) {
                p->f1f2 = 0;
                p->f1f0 |= 0x1000;
                return 1;
            }
            p->f26f |= 0x80;
            D_800c76b0.f19a3c |= 0x04000000;
            return 2;
        }
        return 0;
    }
}
