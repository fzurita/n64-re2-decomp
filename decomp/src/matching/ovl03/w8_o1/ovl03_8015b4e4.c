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
    u8 pad0[0x1825E];
    u16 f1825E;
} S_c76b0;

typedef struct {
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    u8 pad4[0xA];
    s16 fE;
    s16 f10;
    s16 f12;
} S_160c1c;

extern s32 func_800274f8();
extern s32 func_800275c0();
extern s32 func_8002767c();
extern f32 func_80077adc();
extern s32 ovl03_8015fbb8();
extern S_c76b0 D_800c76b0;
extern S_160c1c ovl03_D_80160c1c;

void ovl03_8015b4e4(void) {
    ovl03_D_80160c1c.f10 += ovl03_D_80160c1c.f12;
    func_800274f8(0x200, 0, 7, 1);
    func_800275c0(0, (s16)ovl03_D_80160c1c.f10, 0, 0);
    if (func_8002767c(0) != 0) {
        ovl03_D_80160c1c.f12 = 0;
        ovl03_D_80160c1c.f10 = -1;
    }
    if ((D_800c76b0.f1825E & 0x9FF) || (func_8002767c(0) != 0)) {
        if (D_800c76b0.f1825E & 0x9FF) {
            func_80077adc(0x04060000, 0);
        }
        ovl03_D_80160c1c.f12 = -0x1000;
        ovl03_D_80160c1c.fE = 0;
        ovl03_D_80160c1c.f1 = 1;
        ovl03_D_80160c1c.f2 = 0;
        ovl03_D_80160c1c.f3 = 0;
    }
    ovl03_8015fbb8();
}
