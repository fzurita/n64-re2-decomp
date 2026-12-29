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

extern u8 D_801127f4;
extern u8 D_80112968[8];
extern s32 D_80112a1c;
extern s32 D_80139e60;

void func_8006bda4(void) {
    D_80112968[0] = 8;
    D_80112968[1] = 8;
    D_80112968[2] = 8;
    D_80112968[3] = 8;
    D_80112968[6] = 8;
    D_80112968[4] = 0;
    D_80112968[5] = 0;
    D_80112a1c = 0;
    D_80139e60 |= 1;
    D_80139e60 &= ~2;
    D_80139e60 &= ~0x10;
    D_80139e60 &= ~0x20;
    D_801127f4 &= 0xF7;
}
