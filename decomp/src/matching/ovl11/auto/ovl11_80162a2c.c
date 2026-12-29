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

extern s32 ovl11_D_8016e174;
void ovl11_80162a2c(void *arg0) {
    (*(s32 (**)())((((s32)&ovl11_D_8016e174) + (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F) * 4))))();
}
