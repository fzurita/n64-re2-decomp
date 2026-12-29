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
extern s32 D_800eb414;
extern s32 D_800eb4a8;
extern s32 D_800eb53c;
extern s32 D_800eb604;
extern s32 D_800eb684;
s32 func_80035c08(s32 arg0, s32 arg1) {
    return func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &D_800eb684, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &D_800eb604, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &D_800eb53c, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &D_800eb4a8, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &D_800eb414, arg1)))));
}
