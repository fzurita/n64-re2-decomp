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

extern s32 D_8012bae0;
void func_80088548(s32 arg0, s32 arg1) {
    void *temp_a0;

    D_8012bae0 = arg0;
    (*(s16 *)(arg0)) = 1;
    (*(s16 *)((s8 *)(arg0) + (2))) = 0;
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (arg1 - 0x20);
    temp_a0 = arg0 + arg1;
    (*(s16 *)((s8 *)(temp_a0) + (-0x10))) = 8;
    (*(s16 *)((s8 *)(temp_a0) + (-0xE))) = 0;
    (*(s32 *)((s8 *)(temp_a0) + (-0xC))) = 0;
}
