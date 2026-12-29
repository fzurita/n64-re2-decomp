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

extern s32 ovl12_80164d90();
void ovl12_80165a0c(void *arg0) {
    if (((*(s32 *)(arg0)) & 0x18000000) && ((*(u8 *)((s8 *)(arg0) + (0x2B5))) == 0)) {
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x8C;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xF0;
    }
    ovl12_80164d90();
}
