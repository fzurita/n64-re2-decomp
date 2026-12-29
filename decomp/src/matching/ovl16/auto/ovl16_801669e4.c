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

extern s32 func_80033144();
extern s32 D_800e1130;
void ovl16_801669e4(void *arg0) {
    if (((*(s32 *)((s8 *)(arg0) + (0x2BC))) != 0) || ((*(s32 *)((s8 *)(arg0) + (0x2C))) < (*(s16 *)((s8 *)(arg0) + (0x25E))))) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 5;
        return;
    }
    if (func_80033144(arg0, &D_800e1130) & 0xFF) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}
