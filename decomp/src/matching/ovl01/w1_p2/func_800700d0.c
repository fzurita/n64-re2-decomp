typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern s32 func_800701d8(s32, s32);
extern s16 D_800e8c78[];
s32 func_800700d0(void *arg0) {
    s8 *temp_v0;
    s32 idx;
    s32 a1;

    temp_v0 = (*(s8 **)((s8 *)(arg0) + (0x1C)));
    idx = temp_v0[1];
    a1 = temp_v0[2];
    (*(s8 **)((s8 *)(arg0) + (0x1C))) = temp_v0 + 3;
    D_800e8c78[idx] = func_800701d8((*(s32 *)((s8 *)(arg0) + (0x154))), a1);
    return 1;
}
