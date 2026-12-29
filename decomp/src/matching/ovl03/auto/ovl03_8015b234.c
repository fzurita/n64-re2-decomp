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

extern s32 func_800479c8();
extern s32 D_800c52d8;
extern s32 ovl03_D_8016149c;
extern s32 ovl03_D_80161510;
void ovl03_8015b234(void) {
    ovl03_D_80161510 = func_800479c8(D_800c52d8, &ovl03_D_8016149c, 0x14CC, 1);
}
