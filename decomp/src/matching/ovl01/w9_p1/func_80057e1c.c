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
    u32 f19A5C;
    s32 f19A60;
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 pad1[0x43];
    s32 f44;
} S_80131780;

typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } f4;
    u8 pad8[0x1D8];
    s32 f1E0;
    s32 f1E4;
    s32 f1E8;
} WorkObj;

extern void func_800551e0(void);
extern s32 func_80089d54(void *, s32, s32, s32);
extern S_800c76b0 D_800c76b0;
extern u8 D_8012bfa8;
extern S_80131780 D_80131780;

void func_80057e1c(WorkObj *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f4.b[2]) {
    case 0:
        arg0->f1E8 = 0x06000700;
        arg0->f4.b[2] = 1;
        arg0->f1E0 = 0;
        D_800c76b0.f19A5C |= 0xC0;
    case 1:
        arg0->f4.b[2] += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        D_8012bfa8 = 2;
        D_800c76b0.f19A5C |= 0x8000;
        D_80131780.f0 = 1;
        D_80131780.f44 = D_800c76b0.f19A60;
        arg0->f4.b[2] = 3;
        break;
    case 4:
        arg0->f1E8 = 0x06000700;
        arg0->f4.b[2] = 5;
    case 5:
        arg0->f4.b[2] += func_80089d54(arg0, arg1, arg2, 0x10200);
        break;
    case 6:
        func_800551e0();
        arg0->f4.w = 0x01000000;
        D_800c76b0.f19A5C &= ~0x80;
        D_800c76b0.f19A5C &= ~0x40;
        break;
    }
}
