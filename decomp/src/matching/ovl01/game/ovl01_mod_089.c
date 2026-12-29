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

u8 func_80030fd0(void *arg0) {
    u8 *temp_v1;
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x14)));
    if ((*(s32 *)((s8 *)(temp_s0) + (4))) == 0) {
        if ((*(s32 (**)())((s8 *)(temp_s0) + (0xC)))() == 0) {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x11;
            (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
        }
    }
    temp_v1 = (*(u8 **)(temp_s0));
    (*(s32 *)((s8 *)(temp_s0) + (4))) = (s32) ((*(s32 *)((s8 *)(temp_s0) + (4))) - 1);
    return *(*(u8 **)(temp_s0))++;
}
