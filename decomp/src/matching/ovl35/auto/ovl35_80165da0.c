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

extern s32 ovl35_80165bd0();
extern s32 ovl35_80165ea0();
void ovl35_80165da0(s32 arg0, void *arg1) {
    ovl35_80165ea0();
    ovl35_80165bd0(arg0, 3, (*(s16 *)((s8 *)(arg1) + (2))), 0);
    ovl35_80165bd0(arg0, 4, (*(s16 *)((s8 *)(arg1) + (4))), 0);
}
