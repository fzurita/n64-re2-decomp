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

extern s32 func_8000c9e0();
extern volatile s32 D_801127e0;
extern volatile s32 D_801127e4;
extern s32 D_80139f70;
void func_8006bbe4(void) {
    while (1) {
        if (D_801127e4 == D_801127e0) {
            break;
        }
        func_8000c9e0(&D_80139f70, &D_801127e4, 1);
    }
}
