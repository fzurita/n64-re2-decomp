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
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19A80 - 0x19A60];
    s32 f19A80;
    u8 pad2[0x19D3C - 0x19A84];
    s32 f19D3C;
} S_c76b0;

extern s32 func_80033144();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80059e00();
extern f32 func_80077d18();
extern s32 func_80080e00();
extern s32 ovl35_80165fb4();
extern s32 ovl35_801661d8();
extern s32 ovl35_8016622c();
extern S_c76b0 D_800c76b0;
extern s32 D_800e1130;

s32 ovl35_80166074(s32 arg0) {
    if (ovl35_80165fb4(arg0, 0, 0x73A, 0x180) != 0) {
        func_80077d18(4, arg0);
        if (func_80059e00(0x14, 0) != 2) {
            ovl35_801661d8(0, func_80033144(arg0, (s32)&D_800e1130) & 0xFF);
            func_80052bd0(3, 0);
            func_80052c6c(8, 0xFA, 0);
            return 1;
        }
        ovl35_8016622c(0);
        D_800c76b0.f19A80 |= 2;
        return 2;
    }
    if ((D_800c76b0.f19A5C & 0x10000000) && (ovl35_80165fb4(arg0, 1, 0x73A, 0x180) != 0)) {
        func_80077d18(4, arg0);
        if (func_80080e00(0x14, 0, 0) != 2) {
            ovl35_801661d8(1, func_80033144(arg0, D_800c76b0.f19D3C) & 0xFF);
            return 1;
        }
        ovl35_8016622c(1);
        return 2;
    }
    return 0;
}
