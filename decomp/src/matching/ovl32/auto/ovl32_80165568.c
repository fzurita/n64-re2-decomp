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

extern s32 func_80036008();
extern s32 ovl32_D_8016731c;
extern s32 ovl32_D_80167388;
s32 ovl32_80165568(s32 arg0, s32 arg1) {
    return func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl32_D_80167388, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl32_D_8016731c, arg1));
}
