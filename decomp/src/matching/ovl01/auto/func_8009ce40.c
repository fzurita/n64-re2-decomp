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

extern s32 func_800274e4();
extern s32 func_800274f8();
extern s32 func_8002767c();
extern u8 D_80132728;
extern u8 D_8013272a;
extern u8 D_8013272b;
void func_8009ce40(void) {
    if (D_80132728 & 1) {
        if (func_8002767c(D_8013272b) != 0) {
            D_8013272a = 1;
            D_80132728 ^= 1;
        }
    } else {
        func_800274f8(D_8013272b | 0x200, -0x100, 7, 1);
        D_8013272a = 0;
        D_80132728 |= 1;
        func_800274e4(5, 0);
    }
}
