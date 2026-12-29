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

extern s32 func_800844cc(s16);
extern s16 D_800e8b5c[];
extern u8 D_80117118[];
void func_80077a80(u32 arg0) {
    s16 *p;
    u32 idx = D_80117118[(arg0 >> 24) - 1];
    p = &D_800e8b5c[idx];
    p += (arg0 >> 16) & 0xFF;
    *p = func_800844cc((s16)arg0);
}
