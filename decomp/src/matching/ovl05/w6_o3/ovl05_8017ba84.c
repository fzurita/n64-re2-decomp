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
    u8 pad0[0x1827C];
    s32 *f1827C;
    u8 pad1[0x19A3C - 0x18280];
    s32 f19A3C;
    u8 pad2[0x215FC - 0x19A40];
    s16 f215FC;
} S_800c76b0;

typedef struct {
    u8 pad0[0xE];
    s8 fE;
    u8 pad1[0xCB - 0xF];
    u8 fCB;
} S_800e9174;

extern void func_80026910();
extern void func_80026980();
extern void func_80026a88();
extern void func_800274e4();
extern void func_8004cdd4();
extern void func_8004cec4();
extern S_800c76b0 D_800c76b0;
extern s32 D_800e911c;
extern s32 D_800e9120;
extern S_800e9174 D_800e9174;
extern u32 D_8010bfa8;
extern s32 ovl05_D_8017e5b4;
extern s32 ovl05_D_8017e5b8;
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5cb;
extern u8 ovl05_D_8017e5ce;
extern s32 ovl05_D_8017e5d4;
void ovl05_8017ba84(void) {
    s32 pad[2];

    D_800e9174.fCB = ovl05_D_8017e5cb;
    if (ovl05_D_8017e5bf & 0x10) {
        D_800c76b0.f19A3C |= 0x1000;
    }
    if (!(D_800c76b0.f19A3C & 0x08000000)) {
        if (D_800c76b0.f1827C != NULL) {
            (*(s32 *)((s8 *)(D_800c76b0.f1827C) + (0x2C))) = ovl05_D_8017e5d4;
        }
        D_800e9174.fE = 2;
        D_800c76b0.f215FC = ovl05_D_8017e5ce;
        func_800274e4(0, 0);
    }
    func_8004cec4(0);
    func_80026980(ovl05_D_8017e5b4);
    D_800e9120 = -1;
    D_800e911c = -1;
    D_8010bfa8 >>= 1;
    func_80026910(ovl05_D_8017e5b8);
    func_80026a88();
    func_8004cdd4();
}
