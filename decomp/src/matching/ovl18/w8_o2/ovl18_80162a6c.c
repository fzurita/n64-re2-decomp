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
    u8 pad00[9];
    u8 f09;
} Sub;

typedef struct {
    u8 pad00[0x2C];
    s32 f2C;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0xCE];
    u16 f136;
    u8 pad138[0xA8];
    s16 f1E0;
    u8 pad1E2[0x8D];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u32 f290;
    u8 pad294[0x20];
    Sub sub;
} Work;

typedef struct {
    u8 pad00[0x19D3C];
    Work *f19D3C;
} GState;

extern u8 func_80033144(Work *, Work *);
extern void func_80052bd0(s32, s32);
extern void func_80059e00(s32, s32);
extern void func_80080e00(Work *, s32, s32);
extern void ovl18_80162b9c(Work *, s32, s32);
extern void ovl18_80162c6c(Work *, u8);
extern GState D_800c76b0;
extern Work D_800e1130;

s32 ovl18_80162a6c(Work *arg0, s32 arg1) {
    Sub *s;
    Work *target;
    u32 dist;

    s = &arg0->sub;
    if (arg1 == 0) {
        target = &D_800e1130;
        dist = arg0->f28C;
    } else {
        target = D_800c76b0.f19D3C;
        dist = arg0->f290 & 0x3FFFFFFF;
    }
    if (dist < (u32)(target->f136 + 10) && (u32)(target->f2C - arg0->f2C) < 3000U && s->f09 == 0 && !(target->f26F & 0x80)) {
        if (arg1 == 0) {
            ovl18_80162c6c(target, func_80033144(arg0, target));
            func_80059e00(1, 1);
            func_80052bd0(3, 0);
        } else {
            func_80080e00(arg0, 1, 1);
        }
        ovl18_80162b9c(arg0, 0, 1);
        s->f09 = 1;
        arg0->f1E0 = 90;
        arg0->rot_y += 0x800;
        return 1;
    }
    return 0;
}
