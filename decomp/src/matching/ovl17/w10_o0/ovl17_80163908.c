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
    s8 f05;
    s16 f06;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1C0];
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    u8 pad260[0x6D];
    s8 f2CD;
    u8 pad2CE[5];
    u8 f2D3;
} Work;

typedef struct {
    u8 pad00[0x19D3C];
    Work *f19D3C;
} GState;

extern s32 func_80033604(void);
extern s32 func_80074d64(s32, s32);
extern void ovl17_80163868(Work *, s32, s32);
extern GState D_800c76b0;
extern Work D_800e1130;

void ovl17_80163908(Work *arg0, s32 arg1, s32 arg2) {
    Work *target;
    s32 dy;
    s32 h;

    ovl17_80163868(arg0, arg1, arg2);
    if (arg0->f2D3 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    dy = target->f2C - arg0->f2C;
    if (dy >= 0xDAD) {
        h = func_80074d64(arg0->f28, arg0->f30);
        if (h >= arg0->f25E) {
            arg0->f1F4 = (dy - 0xDAC) / 100;
        } else {
            s32 base = arg0->f2C + 0x898;
            arg0->f1F4 = (h - base) / 100;
            if (arg0->f1F4 < 0) {
                arg0->f1F4 = 0;
            }
        }
        if (arg0->f1F4 != 0) {
            s32 r = func_80033604();
            arg0->f05 = 1;
            arg0->f2CD = 2;
            arg0->f06 = 0;
            arg0->f1F4 += r & 3;
            return;
        }
    }
    arg0->f05 = 2;
    arg0->f06 = 0x100;
    arg0->f1F4 = (func_80033604() & 0xF) + 0x1E;
}
