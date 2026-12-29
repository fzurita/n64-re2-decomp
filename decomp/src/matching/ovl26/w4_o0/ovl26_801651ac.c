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

extern s32 func_80033604();
extern f32 func_80077d18();
extern s32 ovl26_80166b98();
extern u8 ovl26_D_8016733c[];
void ovl26_801651ac(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2D9))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 6;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
    ovl26_80166b98(arg0, ovl26_D_8016733c[func_80033604() & 7], 0);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0x12) {
        ovl26_80166b98(arg0, ovl26_D_8016733c[func_80033604() & 7], 1);
    }
    func_80077d18(2, arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x2CA))) << 0x10) + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) << 8) + (*(u8 *)((s8 *)(arg0) + (0x2CC))) + 0x01000000);
}
