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

extern s32 func_800351e8();
extern s32 func_800837ac();
extern s32 D_800e8ce0;
void func_800796c4(s32 arg0) {
    if (func_800837ac(&D_800e8ce0, 0xFF) != 0) {
        func_800351e8(arg0);
    }
}
