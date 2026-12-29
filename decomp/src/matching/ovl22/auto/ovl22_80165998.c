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

extern s32 ovl22_801623c8();
extern s32 ovl22_8016592c();
extern s32 ovl22_D_801668dc;
void ovl22_80165998(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = temp_v0;
        ovl22_801623c8();
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        ovl22_8016592c(arg0);
    }
    ((s32 (*)(void *, s32, s32)) (&ovl22_D_801668dc)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}
