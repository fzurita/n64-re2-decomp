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
extern s32 ovl35_801643d4();
extern s32 ovl35_80166270();
void ovl35_801648ac(s32 arg0, s32 arg1, s32 arg2) {
    ovl35_80166270(arg0, (func_80033604() + 1) & 1, 0);
    ovl35_801643d4(arg0, arg1, arg2);
}
