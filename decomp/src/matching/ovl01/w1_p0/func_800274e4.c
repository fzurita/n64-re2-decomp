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

extern u8 D_800e9174[0x100];
void func_800274e4(s8 arg0, s16 arg1) {
    u8 *p = D_800e9174;
    *(s16 *)(p + 0xD6) = arg1;
    *(s8 *)(p + 0xC8) = arg0;
}
