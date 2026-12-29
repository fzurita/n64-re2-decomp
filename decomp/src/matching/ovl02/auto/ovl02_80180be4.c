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

extern s32 func_8004d138();
extern s32 D_8010b6d0;
extern s32 ovl02_D_80185498;
void ovl02_80180be4(void) {
    *(s32 *)((s32)&ovl02_D_80185498) = func_8004d138(D_8010b6d0, 0);
}
