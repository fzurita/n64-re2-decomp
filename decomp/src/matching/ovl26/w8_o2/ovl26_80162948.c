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
    u8 pad00[5];
    u8 f05;
    s16 f06;
    u8 pad08[0x20];
    s32 f28;
    s32 pad2C;
    s32 f30;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x18A];
    s16 f1F2;
    u8 pad1F4[0x98];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    u8 f2B4;
    u8 pad2B5[0x18];
    u8 f2CD;
    u8 f2CE;
} Work;

typedef struct {
    u8 pad00[0x19D3C];
    Work *f19D3C;
} GState;

extern s32 func_80032e74(Work *, s32, s32, s32);
extern void func_80033648(Work *);
extern void ovl26_80162678(Work *);
extern void ovl26_80162a6c(Work *);
extern void ovl26_80166a04(Work *);
extern GState D_800c76b0;
extern Work D_800e1130;

void ovl26_80162948(Work *arg0) {
    Work *target;
    s32 dist;
    s16 r;

    if (arg0->f2B4 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    if (arg0->f2B4 != 0) {
        dist = arg0->f290 & 0x3FFFFFFF;
    } else {
        dist = arg0->f28C;
    }
    func_80033648(arg0);
    arg0->rot_y = (u16)(arg0->rot_y + 0x800) + (arg0->f2CD << 11);
    r = func_80032e74(arg0, target->f28, target->f30, 0x200);
    arg0->rot_y = (u16)(arg0->rot_y - 0x800) - (arg0->f2CD << 11);
    if (dist < 3000 && r == 0 && arg0->f2CE == 0) {
        arg0->f05 = 2;
        arg0->f06 = 0;
    }
    if (target->f1F2 < 0) {
        arg0->f05 = 0;
        arg0->f06 = 0;
    }
    ovl26_80162a6c(arg0);
    ovl26_80166a04(arg0);
    ovl26_80162678(arg0);
}
