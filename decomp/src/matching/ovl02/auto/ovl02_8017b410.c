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

extern void *ovl02_80180070();
extern s32 ovl02_D_80184b20;
extern s32 ovl02_D_80184b24;
extern s32 ovl02_D_80184b28;
void ovl02_8017b410(void) {
    ovl02_D_80184b20 = 0;
    ovl02_D_80184b28 = 0;
    ovl02_D_80184b24 = ovl02_80180070(0x1000);
}
