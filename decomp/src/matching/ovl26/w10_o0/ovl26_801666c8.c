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
    u8 f4C[0x12C];
} Part;

typedef struct {
    u8 pad00[0x28];
    u8 f28[0x17A];
    u8 f1A2;
    u8 pad1A3[0x4F];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x49];
    u8 f2B9;
    u8 pad2BA[0x13];
    u8 f2CD;
    u8 pad2CE[6];
    u16 f2D4;
} Work;

typedef struct {
    u8 pad00[0x19A78];
    u16 f19A78;
} GState;

extern s32 func_80033024(void *, void *, s32);
extern s32 func_80033144(Work *, Work *);
extern s32 func_80059e00(u8, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80080e00(Work *, u8, s32);
extern void ovl26_80166908(Work *, u8);
extern void ovl26_80166960(Work *);
extern GState D_800c76b0;
extern Work D_800e1130;

s32 ovl26_801666c8(Work *arg0, Work *arg1, s32 arg2, s32 arg3) {
    s32 var_v1;
    u32 flag;
    u32 flag2;

    flag = arg0->f2D4 >> 15;
    flag2 = flag;
    if (func_80033024(arg1->f28, arg0->f234[arg2].f4C, arg3) != 0 && !(arg1->f26F & 0x80) && arg0->f1A2 == arg1->f1A2) {
    if (arg1->f1F2 >= 0) {
        if (arg1 == &D_800e1130) {
            var_v1 = func_80059e00(arg0->f2B9, flag);
        } else {
            var_v1 = func_80080e00(arg0, arg0->f2B9, flag2);
        }
        switch (var_v1) {
        case 1:
            D_800c76b0.f19A78 |= 0x20;
        case 0:
            ovl26_80166908(arg1, arg0->f2CD ^ func_80033144(arg0, arg1));
            break;
        case 2:
            ovl26_80166960(arg1);
            break;
        default:
            break;
        }
    }
    func_80077d18(1, arg0);
    return 1;
    }
    return 0;
}
