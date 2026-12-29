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
    s32 f_0x0;
    u8 pad_0[0x11C];
    u8 f_0x120[2];
    u16 f_0x122;
    u8 pad_1[0x6];
    u16 f_0x12A;
    u16 f_0x12C;
    u8 pad_2[0x74];
    u8 f_0x1A2;
    u8 pad_3[0x9];
    s32 f_0x1AC;
    s32 f_0x1B0;
    u16 f_0x1B4;
    u16 f_0x1B6;
    u8 pad_4[0xC8];
    s32 f_0x280;
} Arg4dcb8;

typedef struct {
    u8 pad[0x199B8];
    s32 f199B8;
} S_800c76b0;

extern s32 func_800667d4(void *, s32, s32, s32);
extern S_800c76b0 D_800c76b0;

void func_8004dcb8(Arg4dcb8 *arg0, s32 arg1) {
    arg0->f_0x1AC = 0;
    if (!(arg0->f_0x0 & 8) && (arg0->f_0x280 == 0)) {
        arg0->f_0x0 &= ~0x4000;
        arg0->f_0x1AC = func_800667d4(arg0->f_0x120, arg0->f_0x12C, 1 << arg0->f_0x1A2, arg1 | 0x01000000);
        arg0->f_0x1B0 = D_800c76b0.f199B8;
    }
    arg0->f_0x1B4 = arg0->f_0x122;
    arg0->f_0x1B6 = arg0->f_0x12A;
}
