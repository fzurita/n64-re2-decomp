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
    u8 pad0[0x19A85];
    u8 unk_19A85;
    u8 pad1[0x19A8E - 0x19A86];
    u16 unk_19A8E;
    u8 pad2[0x19CD0 - 0x19A90];
    void *unk_19CD0;
    u8 pad3[0x19CEF - 0x19CD4];
    u8 unk_19CEF;
} GlobalC76B0;

typedef struct {
    s32 unk_0;
    s32 unk_4;
} GlobalE1130;

extern s32 func_80032ef4();
extern s32 func_80033144();
extern s32 ovl15_8016525c();
extern s32 ovl15_801656e4();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;
extern u32 D_800e1134;

s32 ovl15_80162fdc(void *arg0) {
    if (D_800c76b0.unk_19A8E != 0 && D_800c76b0.unk_19CEF == 0) {
        D_800c76b0.unk_19CD0 = arg0;
        D_800e1134 = 0x05020000;
        if (func_80033144(arg0, &D_800e1130) & 0xFF) {
            D_800c76b0.unk_19A85 += 1;
        }
        if (*(s32 *)((s8 *)arg0 + 0x30) >= -0x2327) {
            if (func_80033144(arg0, &D_800e1130) & 0xFF) {
                func_80032ef4(&D_800e1130, 0, 0x600);
            } else {
                func_80032ef4(&D_800e1130, 0x800, 0x600);
            }
        } else if (*(s32 *)((s8 *)arg0 + 0x28) >= -0x3CEF) {
            if (func_80033144(arg0, &D_800e1130) & 0xFF) {
                func_80032ef4(&D_800e1130, 0x800, 0x600);
            } else {
                func_80032ef4(&D_800e1130, 0, 0x600);
            }
        } else {
            if (func_80033144(arg0, &D_800e1130) & 0xFF) {
                func_80032ef4(&D_800e1130, 0xC00, 0x600);
            } else {
                func_80032ef4(&D_800e1130, 0x400, 0x600);
            }
        }
        ovl15_8016525c((*(u16 *)((s8 *)arg0 + 0x2B4) & 0x20) ? 0x1E : 0x3C);
        *(s8 *)((s8 *)arg0 + 0x2D4) = 0x46;
        *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        ovl15_801656e4(arg0);
    }
}
