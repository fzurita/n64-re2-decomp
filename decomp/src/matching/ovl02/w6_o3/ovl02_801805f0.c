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

extern s32 func_80004cfc();
extern s32 func_800752dc();
extern s32 func_800a2218();
extern s32 func_800a8bc8();
extern s32 D_800c52dc;
extern u8 D_80119e74;
s32 ovl02_801805f0(s32 arg0, u16 arg1, u16 arg2) {
    s32 temp_v0;

    func_80004cfc(arg0, (D_800c52dc + 0x3B807) & ~7, 0, 0);
    func_800752dc(arg1, 8, 1);
    temp_v0 = func_800a8bc8(arg1, arg2, (D_800c52dc + 0x3B807) & ~7, 0);
    func_800a2218(((u32)(D_80119e74 * 0x7F) / 100U) & 0xFF, 0, temp_v0, 0);
    return temp_v0;
}
