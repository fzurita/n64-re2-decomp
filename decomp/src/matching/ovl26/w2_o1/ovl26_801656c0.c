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

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80033648();
extern s32 func_80089d54();
void ovl26_801656c0(void *arg0, s32 arg1, s32 arg2) {
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    if ((*(u8 *)((s8 *)(arg0) + (0x2D9))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 6;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x10000) {
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 0x41;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
}
