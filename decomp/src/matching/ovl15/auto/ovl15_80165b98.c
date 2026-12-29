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

extern s32 ovl15_801654d0();
extern s32 ovl15_D_80166368;
void ovl15_80165b98(void *arg0, s32 arg1) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        (*(void (**)(void *, s32))((s8 *)(arg0) + (0x2D0))) = ovl15_80165b98;
        (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
        ovl15_D_80166368 = arg1;
        return;
    }
    ovl15_801654d0(arg0, 1, 0, 6, 0x3000, 1);
    ovl15_801654d0(arg0, 1, 0, 6, 0x3000, 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == ovl15_D_80166368) {
        (*(void (**)(void *, s32))((s8 *)(arg0) + (0x2D0))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
}
