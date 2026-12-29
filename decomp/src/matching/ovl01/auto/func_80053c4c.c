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

extern s32 D_8010d940;
s32 func_80053c4c(s32 arg0) {
    s32 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(D_8010d940) + (1))) * 0x1E;
    (*(s8 *)((s8 *)((D_8010d940 + ((*(u8 *)(D_8010d940)) + temp_v0))) + (4))) = (s8) arg0;
    return temp_v0;
}
