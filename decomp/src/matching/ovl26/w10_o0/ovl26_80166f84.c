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
    s32 pad50;
    s32 f54;
    u8 pad58[0xD8];
    u16 f130;
    u8 pad132[0x46];
} Part;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 pad2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x1CC];
    Part *f234;
    u8 pad238[0x25];
    u8 f25D;
} Work;

extern s32 func_80040bb4(s32);
extern s16 ovl26_80166d64(Work *, s32, s32, s16);
extern Work D_800e1130;

s16 ovl26_80166f84(Work *arg0, u32 arg1, s16 arg2, s32 *arg3) {
    s32 sav_x;
    s32 sav_z;
    s32 sav_y;
    s32 dx;
    s32 dz;
    s16 ret;
    Part *p;
    Work *pl;

    sav_x = arg0->f28;
    sav_z = arg0->f30;
    sav_y = arg0->f66;
    p = &arg0->f234[arg1];
    arg0->f28 = p->f4C;
    arg0->f30 = p->f54;
    pl = &D_800e1130;
    if (arg1 >= 9U) {
        p = &arg0->f234[arg0->f25D];
        arg0->f66 += p->f130;
    }
    dx = arg0->f28 - pl->f28;
    dz = arg0->f30 - pl->f30;
    *arg3 = func_80040bb4(dx * dx + dz * dz);
    ret = ovl26_80166d64(arg0, pl->f28, pl->f30, arg2);
    arg0->f28 = sav_x;
    arg0->f30 = sav_z;
    arg0->f66 = sav_y;
    return ret;
}
