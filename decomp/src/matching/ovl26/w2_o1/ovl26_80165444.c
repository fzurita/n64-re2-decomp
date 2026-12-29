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

extern s32 func_80033604();
extern s32 ovl26_80164e88();
extern s32 ovl26_80166b98();
extern u8 ovl26_D_80167230[];
void ovl26_80165444(void *arg0, s32 arg1, s32 arg2) {
    ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 0xA);
    ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 0xA);
    (*(s8 *)((s8 *)(arg0) + (0x2D8))) = 0xF;
    ovl26_80164e88(arg0, arg1, arg2);
}
