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

s32 func_800837ac(s32 arg0, u32 arg1) {
    return (*(s32 *)((((arg1 >> 5) * 4) + arg0))) & (0x80000000U >> (arg1 & 0x1F));
}
