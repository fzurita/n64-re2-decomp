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

extern s32 func_80089d54();
s32 ovl12_80163570(s32 arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;

    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (6))) = 2;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000F00;
    }
    return func_80089d54(arg0, arg1, arg2, 0x100);
}
