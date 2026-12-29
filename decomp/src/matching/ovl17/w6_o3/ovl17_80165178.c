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

extern s32 func_80033604(void);
extern void ovl17_801647c8();
extern void ovl17_8016703c();
extern void ovl17_8016753c();
extern u8 ovl17_D_80167f18[];
void ovl17_80165178(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl17_8016703c(arg0, ovl17_D_80167f18[func_80033604() & 3], 3);
        temp_v0 = func_80033604() & 7;
        if (!(((s32) (*(u8 *)((s8 *)(arg0) + (0x2BC))) >> temp_v0) & 1)) {
            ovl17_8016703c(arg0, (temp_v0 * 2) + 3, 3);
        }
        if (((*(s8 *)((s8 *)(arg0) + (0x1ED))) < 0) || ((*(s8 *)((s8 *)(arg0) + (0x1EE))) < 0) || ((*(s8 *)((s8 *)(arg0) + (0x1EF))) < 0)) {
            ovl17_8016753c(arg0);
            (*(s8 *)((s8 *)(arg0) + (0x1ED))) = 6;
            (*(s8 *)((s8 *)(arg0) + (0x1EE))) = 6;
            (*(s8 *)((s8 *)(arg0) + (0x1EF))) = 6;
        }
    }
    ovl17_801647c8(arg0, arg1, arg2);
}
