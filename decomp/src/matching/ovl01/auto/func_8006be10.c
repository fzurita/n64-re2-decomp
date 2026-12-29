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

extern s32 func_8000e9d0();
extern u8 D_801127f4;
void func_8006be10(void) {
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;

    var_a0 = 2;
    if (D_801127f4 & 1) {
        var_a0 = 1;
    }
    func_8000e9d0(var_a0);
    var_a0_2 = 8;
    if (D_801127f4 & 2) {
        var_a0_2 = 4;
    }
    func_8000e9d0(var_a0_2);
    var_a0_3 = 0x20;
    if (D_801127f4 & 4) {
        var_a0_3 = 0x10;
    }
    func_8000e9d0(var_a0_3);
    var_a0_4 = 0x80;
    if (D_801127f4 & 8) {
        var_a0_4 = 0x40;
    }
    func_8000e9d0(var_a0_4);
}
