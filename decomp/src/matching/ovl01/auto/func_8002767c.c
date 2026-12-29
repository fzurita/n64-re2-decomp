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

typedef struct M2cAutoElem_func_8002767c_D_800e9174 { u8 pad_0[0x10]; s16 f_0x10; u8 pad_end[0x1A]; } M2cAutoElem_func_8002767c_D_800e9174;

extern s32 D_800e9174;
u32 func_8002767c(s32 arg0) {
    return (u32) ((M2cAutoElem_func_8002767c_D_800e9174 *)&D_800e9174)[arg0].f_0x10 >> 0x1F;
}
