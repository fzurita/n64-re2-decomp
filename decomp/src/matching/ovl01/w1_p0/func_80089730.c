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

typedef struct M2cAutoStruct_func_80089730_arg0 { s32 f_0x0; u8 pad_0[0x19F]; u8 f_0x1A3; u8 pad_1[0x6E]; s16 f_0x212; u8 pad_2[0x20]; s32 *f_0x234; } M2cAutoStruct_func_80089730_arg0;

extern s32 func_80040d2c();
extern s32 func_80040e58();
extern s32 func_80088e34();
void func_80089730(M2cAutoStruct_func_80089730_arg0 *arg0) {
    s32 sp10[3];
    s32 *temp_a1;
    s32 *var_s0;
    s32 temp_a2;
    s32 temp_s1;
    u8 temp_v0;
    u8 var_s1;
    void *temp_a3;
    temp_s1 = (unsigned char *)(arg0) + 0x14;
    var_s0 = arg0->f_0x234;
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    if (arg0->f_0x0 & 0x800) {
        sp10[0] = (s32) arg0->f_0x212;
        sp10[1] = (s32) arg0->f_0x212;
        sp10[2] = (s32) arg0->f_0x212;
        func_80040d2c(temp_s1, sp10);
    }
    var_s1 = arg0->f_0x1A3;
    do {
        func_80088e34(arg0, var_s0, *var_s0, var_s0 + 0xE);
        var_s0 += 0x5E;
        temp_v0 = var_s1 - 1;
        var_s1 = temp_v0;
    } while (temp_v0);
}
