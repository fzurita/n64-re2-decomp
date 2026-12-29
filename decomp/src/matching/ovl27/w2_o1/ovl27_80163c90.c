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

extern s32 func_80036290();
extern s32 func_80036694();
extern s32 ovl27_D_80163e68;
extern s32 ovl27_D_80163ed4;
void ovl27_80163c90(s32 *arg0) {
    s32 *temp_s0;

    if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) == 0) {
        temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        func_80036290(arg0, temp_s0, &ovl27_D_80163e68);
        func_80036290(arg0, temp_s0, &ovl27_D_80163ed4);
        func_80036694(arg0);
    }
}
