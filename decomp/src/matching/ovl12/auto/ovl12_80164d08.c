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

extern s32 ovl12_80165300();
extern s32 ovl12_D_80166e0c[];void ovl12_80164d08(void *arg0) {
    if (!((*(u8 *)((s8 *)(arg0) + (0x2BF))) & 0x80)) {
        ((s32 (*)()) (ovl12_D_80166e0c)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])();
        return;
    }
    ovl12_80165300();
}
