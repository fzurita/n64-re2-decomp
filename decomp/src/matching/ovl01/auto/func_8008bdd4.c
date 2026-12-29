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
extern s32 func_800275c0();
extern s32 func_8002767c();
extern u8 D_8012bf98;
void func_8008bdd4(void) {
    if (func_8002767c(0) != 0) {
        func_800274f8(0x200, 0, 7, 1);
        func_800275c0(0, 0x7FFF, 0xFFFF, 0);
        D_8012bf98 = 2;
    }
}
