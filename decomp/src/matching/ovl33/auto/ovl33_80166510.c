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

extern s32 func_80040e58();
extern s32 func_800424ec();
void ovl33_80166510(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;

    temp_s0 = arg0 + 0x14;
    func_80040e58(arg0 + 0x64, temp_s0);
    temp_s0_2 = arg1 + 0x38;
    func_800424ec(temp_s0, arg1 + 8, temp_s0_2);
    temp_s0_3 = arg1 + 0x1B0;
    func_800424ec(temp_s0_2, arg1 + 0x180, temp_s0_3);
    temp_s0_4 = arg1 + 0x328;
    func_800424ec(temp_s0_3, arg1 + 0x2F8, temp_s0_4);
    func_800424ec(temp_s0_4, arg1 + 0x470, arg1 + 0x4A0);
}
