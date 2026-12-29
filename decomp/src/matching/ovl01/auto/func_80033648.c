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

extern s32 func_80077d18();
void func_80033648(void *arg0) {
    u32 temp_a0;

    temp_a0 = *(*(u32 **)((s8 *)(arg0) + (0x214)));
    if (temp_a0 & 0x08000000) {
        func_80077d18(temp_a0 >> 0x1C, arg0);
    }
}
