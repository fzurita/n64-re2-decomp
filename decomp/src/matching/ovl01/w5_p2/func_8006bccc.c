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

extern s32 func_8000c9e0(void *, s32 *, s32);
extern s32 D_801127e0;
extern s32 D_801127ec;
extern s32 D_80139fb0;

void func_8006bccc(s32 arg0) {
    while (1) {
        if (D_801127ec == D_801127e0 + arg0) {
            return;
        }
        func_8000c9e0(&D_80139fb0, &D_801127ec, 1);
    }
}
