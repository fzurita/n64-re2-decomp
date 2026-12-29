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
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x178 - 0x58];
} Part178;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B5];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part178 *f234;
    u8 pad238[0x54];
    u32 f28C;
    u8 pad290[0x28];
    s16 f2B8;
    s16 f2BA;
} Work;

extern s16 func_80032d14(s16, s16, s16, s16);
extern s32 func_80040bb4(s32);
extern Work D_800e1130;

s32 ovl22_80161f0c(Work *arg0, s32 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5) {
    Part178 *part = (Part178 *)((u32)(arg1 * 0x178) + (u32)(arg0->f234));
    Work *pl = &D_800e1130;
    s16 ox = arg0->f2B8;
    s16 oz = arg0->f2BA;
    s32 dx1, dz1, dx2, dz2;
    u32 d, d1;
    s32 a1, a2, tmp;
    s32 ang;

    arg0->f2B8 = part->f4C;
    arg0->f2BA = part->f54;
    if (arg0->f1E9 >= arg2 && arg0->f1E9 <= arg3) {
        dx1 = arg0->f28 - part->f4C;
        dz1 = arg0->f30 - part->f54;
        d1 = func_80040bb4(dx1 * dx1 + dz1 * dz1);
        dx2 = arg0->f28 - ox;
        dz2 = arg0->f30 - oz;
        { s32 d2 = func_80040bb4(dx2 * dx2 + dz2 * dz2); s32 a5 = arg5 + 0x1F4; d = (u32)(d1 + (d2 + a5)) >> 1; }
        if (arg0->f1F4 == 0 && arg0->f28C < d) {
            a1 = func_80032d14(arg0->f28, arg0->f30, ox, oz);
            a2 = func_80032d14(arg0->f28, arg0->f30, part->f4C, part->f54);
            if (a2 < a1) {
                tmp = a1;
                a1 = a2;
                a2 = tmp;
            }
            a2 = (a2 - a1) & 0xFFF;
            if (a2 >= 0x800) {
                a1 = (a2 + a1) - 0x1000;
                a2 = 0x1000 - a2;
            }
            a1 -= arg4;
            a2 += arg4 * 2;
            ang = (func_80032d14(arg0->f28, arg0->f30, pl->f28, pl->f30) - a1) & 0xFFF;
            if (ang > 0 && ang < a2) {
                arg0->f1F4 = 1;
                return 1;
            }
        }
    }
    return 0;
}
