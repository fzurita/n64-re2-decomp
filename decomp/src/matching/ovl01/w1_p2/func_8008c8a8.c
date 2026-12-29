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

extern u32 func_8008c4b8(s32);
extern void func_8008c6c8(s32);
extern void func_8008c314(u32, s32, s32, s32);
extern void func_8008c970(u32, s32);
void func_8008c8a8(s32 arg0, s32 arg1, s32 arg2) {
    u32 temp_s0 = func_8008c4b8(0);
    if ((u32)(arg0 - 0xE) < 6U) {
        func_8008c6c8(1);
        func_8008c314(0U, arg0, arg1, 1);
        func_8008c970(0, arg2);
        func_8008c314(1U, arg0, arg1, 2);
        func_8008c970(1, arg2 + 0x4B0);
    } else {
        func_8008c314(temp_s0, arg0, arg1, 0);
        func_8008c970((temp_s0 >> 1) + temp_s0, arg2);
    }
}
