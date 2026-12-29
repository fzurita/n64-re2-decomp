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

extern s32 func_80077adc();
void func_8005eb50(void *arg0) {
    s32 temp_v1;

    temp_v1 = *(*(s32 **)((s8 *)(arg0) + (0x214)));
    if (temp_v1 & 0x100000) {
        func_80077adc((temp_v1 & 0xF0000) | 0x01000001, (unsigned char *)(arg0) + 0x28);
    }
}
