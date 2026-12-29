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
extern s32 D_80139fd0;
void func_8006b9f0(void) {
    s32 sp10;

    func_8000c9e0(&D_80139fd0, &sp10, 1);
}
