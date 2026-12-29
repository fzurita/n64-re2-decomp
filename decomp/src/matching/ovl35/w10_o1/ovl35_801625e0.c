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
    u8 pad0[5];
    s8 f5;
    s16 f6;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0x32];
    s16 f1E2;
    u8 pad1E4[0x10];
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x56];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 pad2B5[0xF];
    u8 f2C4;
    u8 pad2C5[1];
    u8 f2C6;
    u8 f2C7;
} Work;

typedef struct {
    u8 pad[0x19D3C];
    Work *f19D3C;
} S_800c76b0;

extern void func_80032bd8(void *, s32, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 ovl35_80165fb4(void *, s32, s32, s32);
extern s8 ovl35_80166074(void *);
extern S_800c76b0 D_800c76b0;
extern Work D_800e1130;

void ovl35_801625e0(Work *arg0) {
    Work *pl;
    s32 v;

    if (arg0->f2B4 != 0) {
        pl = D_800c76b0.f19D3C;
    } else {
        pl = &D_800e1130;
    }
    if (arg0->f207 == 0 && arg0->f2C7 != 0) {
        arg0->f66 += func_80032e74(arg0, pl->f28, pl->f30, 4);
        arg0->f207 = ovl35_80166074(arg0);
        if (arg0->f207 != 0) {
            arg0->f66 += (func_80033604() & 1) ? 0x80 : -0x80;
        }
    }
    arg0->f1E2 += arg0->f1F4;
    func_80032bd8(arg0, 0, 0);
    if (arg0->f1E2 >= 0 && arg0->f2C + 0x30F >= arg0->f25E) {
        arg0->f6 = 0x200;
        return;
    }
    v = arg0->f1E2;
    if (v < 0) {
        v = -v;
    }
    if (v < arg0->f1F4 * 2) {
        if (arg0->f2C4 != 0 && (arg0->f1AC & 1)) {
            arg0->f5 = 7;
            arg0->f6 = 0;
        }
        if (arg0->f2C6 != 0 && ovl35_80165fb4(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->f26F |= 0x80;
            pl->f26F |= 0x80;
            arg0->f5 = 3;
            arg0->f6 = 0;
        }
    }
}
