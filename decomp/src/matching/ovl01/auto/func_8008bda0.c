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

extern s32 func_800274f8();
extern u8 D_8012bf99;
void func_8008bda0(void) {
    func_800274f8(0x200, 0x1800, 7, 1);
    D_8012bf99 = 1;
}
