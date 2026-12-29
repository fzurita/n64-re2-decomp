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

extern f32 func_80077d18();
extern s32 ovl15_80165364();
extern s32 ovl15_D_801660d0;
extern s32 ovl15_D_801660f0;
void ovl15_80163a84(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u16 *)((s8 *)(arg0) + (0x2CE))) == 0) {
        func_80077d18(5, arg0);
    }
    ovl15_80165364(arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 1) {
        ((s32 (*)(void *)) (&ovl15_D_801660d0)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
        ((s32 (*)(void *, s32, s32)) (&ovl15_D_801660f0)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    }
}
