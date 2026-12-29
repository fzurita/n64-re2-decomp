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

s32 func_80083e14(void *arg0, void *arg1) {
    if (((u16) (*(u16 *)((s8 *)(arg1) + (4))) < (u32) ((*(s32 *)(arg0)) - (*(s16 *)(arg1)))) || ((u16) (*(u16 *)((s8 *)(arg1) + (6))) < (u32) ((*(s32 *)((s8 *)(arg0) + (8))) - (*(s16 *)((s8 *)(arg1) + (2)))))) {
        return 0;
    }
    return 1;
}
