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

extern s32 func_80035b84();
extern s32 func_80074d64();
extern s32 ovl17_801668b4();
extern void (*ovl17_D_80167f1c[])(void *, s32, s32);
void ovl17_801656d8(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2D8))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1A8))) = func_80074d64((*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))));
    }
    ovl17_D_80167f1c[(*(u8 *)((s8 *)(arg0) + (5))) - 1](arg0, arg1, arg2);
    ovl17_801668b4(arg0);
    func_80035b84(arg0);
}
