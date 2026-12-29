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
void ovl29_801695d0(void *arg0, s32 arg1) {
    s32 temp_s1;
    s32 temp_s2;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    func_800424ec(temp_s1, temp_s2 + 8, arg1);
    func_800424ec(arg1, temp_s2 + 0x180, arg1);
    func_800424ec(arg1, temp_s2 + 0x2F8, arg1);
    func_800424ec(arg1, temp_s2 + 0xD40, arg1);
    func_800424ec(arg1, temp_s2 + 0xEB8, arg1);
    func_800424ec(arg1, temp_s2 + 0x1030, arg1);
}
