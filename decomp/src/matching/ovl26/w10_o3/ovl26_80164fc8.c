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
    u32 f0;
    s32 f4;
    u8 pad8[0x128];
    s16 f130;
    u8 pad132[0xB6];
    s32 f1E8;
    u8 pad1EC[0x82];
    u8 f26E;
    u8 pad26F[0x39];
    s32 f2A8;
    s16 f2AC;
    u8 pad2AE[0x13];
    s8 f2C1;
    u8 pad2C2[1];
    s8 f2C3;
    u8 pad2C4[9];
    u8 f2CD;
    u8 pad2CE[0xB];
    u8 f2D9;
} Work;

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GlobalC76B0;

extern void func_80032b5c(void *, s32);
extern u32 func_80033144(void *, void *);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl26_80164e88(void *, s32, s32);
extern void ovl26_80166b98(void *, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

void ovl26_80164fc8(Work *arg0, s32 arg1, s32 arg2) {
    if (arg0->f2D9 != 0) {
        ovl26_80164e88(arg0, arg1, arg2);
        return;
    }
    if (*((u8 *)arg0 + 6) == 0) {
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        D_800c76b0.f19A78 &= ~0x40;
        { s32 t = func_80033144(arg0, &D_800e1130) & 0xFF; s32 b = arg0->f2CD * 13 + 3; arg0->f1E8 = (t + b) << 24; }
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f2A8 = 0;
        arg0->f2AC = 0;
        if (arg0->f2D9 == 0) {
            arg0->f2C1 = 6;
            arg0->f2C3 = 3;
        }
        if ((arg0->f26E % 3) != 0 || arg0->f2D9 != 0) {
            ovl26_80166b98(arg0, 10, 0);
        } else {
            ovl26_80166b98(arg0, ((func_80033604() & 1) << 2) | 3, 0);
        }
        func_80077d18(11, arg0);
        arg0->f0 &= ~4;
        return;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        if (arg0->f2D9 == 0) { arg0->f4 = 0x01010000; } else { arg0->f4 = 0x01090000; }
        arg0->f130 = (arg0->f2CD == 0) ? 800 : -800;
        return;
    }
    func_80032b5c(arg0, 0);
}
