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
    u8 pad0[1];
    u8 f1;
    u8 pad2[8];
    u8 fA;
} Sub2B4;

typedef struct {
    u8 pad0[5];
    s8 f5;
    s16 f6;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x82];
    u8 f26E;
    u8 pad26F[0x45];
    Sub2B4 sub;
    u8 pad2BF[0x4];
    u8 f2C3;
} Obj_ovl12_80165cd8;

extern s32 func_80033144(void *, void *);
extern s32 func_80033604(void);
extern void func_80035b84(void *);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl12_80165b38(void *, s32, s32);
extern void ovl12_80165dd4(void *);
extern void ovl12_80166ac8(s32, s32);
extern s32 D_800e1130;

void ovl12_80165cd8(Obj_ovl12_80165cd8 *arg0, s32 arg1, s32 arg2) {
    Sub2B4 *sub = &arg0->sub;

    if (sub->f1 == 0 || sub->fA == 0 || !(func_80033604() & 5) || arg0->f26E >= 3) {
        arg0->f5 = 1;
        ovl12_80165b38(arg0, arg1, arg2);
        return;
    }
    func_80035b84(arg0);
    arg0->f6 = 0x100;
    ovl12_80165dd4(arg0);
    if (arg0->f2C3 == 0) {
        ovl12_80166ac8(0, func_80033144(arg0, &D_800e1130) & 0xFF);
    }
    *((s8 *)arg0 + 0x2BB) = 0x12;
    arg0->f1E8 = 0x11000700;
    func_80089d54(arg0, arg1, arg2, 0x200);
}
