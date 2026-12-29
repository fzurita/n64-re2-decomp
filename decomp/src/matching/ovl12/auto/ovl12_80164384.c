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

extern s32 ovl12_801643d0();
extern s32 ovl12_80164530();
extern s32 ovl12_801664d8();
void ovl12_80164384(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl12_801643d0();
    } else {
        ovl12_80164530(arg0);
    }
    ovl12_801664d8(arg0);
}
