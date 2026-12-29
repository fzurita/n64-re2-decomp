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
    u8 pad[0x19AAA];
    u16 f19AAA;
    u8 pad19AAC[6];
    u16 f19AB2;
} S_800c76b0;

typedef union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } h;
} PosWord;

typedef struct {
    u8 pad0[0x4C];
    PosWord f4C;
    PosWord f50;
    PosWord f54;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad0[0x28];
    PosWord f28;
    PosWord f2C;
    PosWord f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    u8 *f234;
    u8 pad238[0x54];
    u32 f28C;
    u8 pad290[0x38];
    s16 f2C8;
    s16 f2CA;
} Work;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;

extern s16 func_80032d14(s32, s32, s32, s32);
extern void func_80037780(u32, s32, void *, SVec *);
extern s32 func_80040bb4(s32);
extern S_800c76b0 D_800c76b0;
extern Work D_800e1130;
extern s32 D_800e9028;

s32 ovl23_801622f4(Work *arg0, s32 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5) {
    SVec vec;
    Work *pl = &D_800e1130;
    Part *part;
    s16 old_x, old_z;
    s32 dx, dz;
    u32 dist;
    s32 a0, a1, tmp;
    s32 pa;
    u32 half, d1;

    old_x = arg0->f2C8;
    old_z = arg0->f2CA;
    part = (Part *)((u32)(arg1 * 0x178) + (u32)arg0->f234);
    arg0->f2C8 = part->f4C.h.lo;
    arg0->f2CA = part->f54.h.lo;
    if (arg0->f1E9 < arg2 || arg0->f1E9 > arg3) {
        return 0;
    }
    dist = func_80040bb4((arg0->f28.l - part->f4C.l) * (arg0->f28.l - part->f4C.l) + (arg0->f30.l - part->f54.l) * (arg0->f30.l - part->f54.l));
    dist += func_80040bb4((arg0->f28.l - old_x) * (arg0->f28.l - old_x) + (arg0->f30.l - old_z) * (arg0->f30.l - old_z));
    d1 = dist + 500;
    dist = d1 + arg5;
    half = dist >> 1;
    if (arg0->f1F4 == 0 && arg0->f28C < half) {
        a0 = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, old_x, old_z);
        a1 = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, part->f4C.h.lo, part->f54.h.lo);
        if (a1 < a0) {
            tmp = a0;
            a0 = a1;
            a1 = tmp;
        }
        a1 = (a1 - a0) & 0xFFF;
        if (a1 >= 0x800) {
            a0 = a1 + a0 - 0x1000;
            a1 = 0x1000 - a1;
        }
        a0 -= arg4;
        a1 += arg4 * 2;
        pa = (func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, pl->f28.h.lo, pl->f30.h.lo) - a0) & 0xFFF;
        if (pa > 0 && pa < a1) {
            vec.x = D_800c76b0.f19AAA;
            vec.y = part->f50.h.lo;
            vec.z = D_800c76b0.f19AB2;
            func_80037780(0x62800, arg0->f66, &D_800e9028, &vec);
            arg0->f1F4 = 1;
            return 1;
        }
    }
    return 0;
}
