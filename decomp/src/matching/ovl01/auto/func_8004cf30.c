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

extern void func_8004d178();
extern void func_8004d184();
extern s32 func_8008b048();
extern s32 func_8008b0ec();
s32 func_8004cf30(s32 arg0) {
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_s1;
    void *temp_v0;

    temp_v0 = func_8008b048(0x10);
    (*(s32 *)(temp_v0)) = 0x12C;
    temp_v0_2 = func_8008b0ec(0x4B0);
    var_s1 = temp_v0_2;
    var_s0 = 0x12B;
    do {
        func_8004d184(var_s1 + 2);
        var_s0 -= 1;
        var_s1 += 4;
    } while (var_s0 != -1);
    (*(s32 *)((s8 *)(temp_v0) + (4))) = temp_v0_2;
    func_8004d178((s32) temp_v0);
    (*(s32 **)(arg0)) = temp_v0;
    return arg0;
}
