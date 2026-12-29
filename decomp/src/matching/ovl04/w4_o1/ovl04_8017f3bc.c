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

extern s32 func_8004c21c();
extern s32 func_8004cd88();
extern s16 ovl04_8017b4c8();
extern s32 ovl04_8017fdbc();
extern u8 ovl04_D_801803f0[];
extern u16 ovl04_D_801806ea;

s32 ovl04_8017f3bc(void) {
    s32 a;

    func_8004c21c((s16)ovl04_8017b4c8(7), 0xC0, &ovl04_D_801803f0[ovl04_D_801806ea], 0x4002);
    func_8004cd88(2);
    do {
        a = ovl04_8017fdbc(0) & 1;
    } while (0);
    return a | ((ovl04_8017fdbc(1) & 1) << 1);
}
