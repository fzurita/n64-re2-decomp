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
extern s32 func_80036734();
extern s32 ovl22_D_80166458;
extern s32 ovl22_D_80166528;
extern s32 ovl22_D_801665f8;
extern s32 ovl22_D_80166638;
extern s32 ovl22_D_80166678;
void ovl22_80161d84(s32 arg0) {
    func_80036290(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166458);
    func_80036290(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166528);
    func_80036290(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_801665f8);
    func_80036290(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166638);
    func_80036290(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl22_D_80166678);
    func_80036734(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))));
}
