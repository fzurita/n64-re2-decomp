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
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1D8];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x70];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} GlobalC76B0;

extern void func_80032b5c(void *, s32);
extern s32 func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;

void ovl20_8016796c(Work *arg0, s32 arg1, s32 arg2) {
    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x01060300;
        *((u8 *)arg0 + 6) = 1;
        arg0->f1E0 = 800;
        arg0->f1E4 = 0;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
    case 1:
        *((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 150;
        if (arg0->f1E0 < 300) {
            arg0->f1E0 = 300;
        }
        break;
    case 2:
        arg0->f1E8 = 0x02000300;
        *((u8 *)arg0 + 6) = 3;
    case 3:
        *((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 20;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        arg0->f4 = 0x01000000;
        arg0->f25C = 1;
        arg0->f26F &= 0x7F;
        D_800c76b0.f19A5C &= ~0x40;
        break;
    }
    func_80032b5c(arg0, 0x800);
}
