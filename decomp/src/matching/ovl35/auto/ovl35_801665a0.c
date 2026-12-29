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

void ovl35_801665a0(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x320;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x3E8;
        (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x320;
        (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x578;
        return;
    }
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x7D0;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 4;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 4;
}
