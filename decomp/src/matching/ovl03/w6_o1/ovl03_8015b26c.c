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

typedef struct {
    s32 w[5];
    s32 f14;
    s32 w6;
} Block28;

extern void func_80026910(s32);
extern void func_80026980(s32);
extern s32 func_800479c8(s32, Block28 *, s32, s32);
extern s32 D_800c52d8;
extern Block28 ovl03_D_80161480;
extern Block28 ovl03_D_8016149c;
extern s32 ovl03_D_80161510;

void ovl03_8015b26c(void) {
    s32 r = func_800479c8(D_800c52d8, &ovl03_D_8016149c, 0x14CC, 1);
    ovl03_D_80161480 = ovl03_D_8016149c;
    ovl03_D_80161510 = r;
    ovl03_D_80161480.f14 += 0x100;
    func_80026980(0);
    func_80026910(0x14BA);
}
