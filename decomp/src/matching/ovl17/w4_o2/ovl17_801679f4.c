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

s32 ovl17_801679f4(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 temp_t0 = (*(s16 *)((s8 *)(arg0) + (0x1A8)));
    s16 temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x25E)));
    if (temp_t0 < temp_v1) {
        if (((*(s32 *)((s8 *)(arg0) + (0x2C))) + arg1) >= temp_t0) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = temp_t0 + arg3;
            (*(s8 *)((s8 *)(arg0) + (0x2D6))) = -1;
            return -1;
        }
    } else {
        if (((*(s32 *)((s8 *)(arg0) + (0x2C))) + arg1) >= temp_v1) {
            goto ret1;
        }
    }
    return 0;
ret1:
    (*(s32 *)((s8 *)(arg0) + (0x2C))) = temp_v1 + arg2;
    (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
    return 1;
}
