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
extern s32 ovl35_80163620();
extern s32 ovl35_801663a4();
void ovl35_80164d80(s32 arg0) {
    ovl35_80163620();
    ovl35_801663a4(arg0, 3, func_80033604() & 7);
}
