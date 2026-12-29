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
void ovl31_8016a8c0(void *arg0, s32 arg1) {
    s32 temp_s1;
    s32 temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x14;
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s2);
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_800424ec(temp_s2, temp_s1 + 8, arg1);
    func_800424ec(arg1, temp_s1 + 0xD40, arg1);
    func_800424ec(arg1, temp_s1 + 0xEB8, arg1);
    func_800424ec(arg1, temp_s1 + 0x1610, arg1);
    func_800424ec(arg1, temp_s1 + 0x1788, arg1);
    func_800424ec(arg1, temp_s1 + 0x1900, arg1);
    func_800424ec(arg1, temp_s1 + 0x1A78, arg1);
}
