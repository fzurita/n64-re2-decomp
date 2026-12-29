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

s32 ovl18_80162884(void *arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_v0 = temp_v1 < 2;
    if ((temp_v1 != 1) && (temp_v0 != 0) && (temp_v1 == 0)) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    }
    return temp_v0;
}
