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

extern s32 func_80066288();
extern s32 ovl31_D_8016c518;
void ovl31_8016ab84(void *arg0, s32 arg1) {
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1) {
        (*(s32 (**)())((((s32)&ovl31_D_8016c518) + ((*(u8 *)((s8 *)(arg0) + (0x2C4))) * 4))))();
        func_80066288(arg0, arg1);
    }
}
