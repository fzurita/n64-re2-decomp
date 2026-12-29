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

extern s32 func_8008c51c(s32);
u32 func_8007277c(void *arg0) {
    u8 *temp_v0;
    s32 val;

    temp_v0 = (*(u8 **)((s8 *)(arg0) + (0x1C)));
    val = temp_v0[1];
    (*(u8 **)((s8 *)(arg0) + (0x1C))) = temp_v0 + 2;
    return (u32) ~func_8008c51c(val) >> 0x1F;
}
