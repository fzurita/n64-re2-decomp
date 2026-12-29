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
void ovl14_80167eb0(void *arg0) {
    u16 temp_a0;

    temp_a0 = (*(u16 *)((s8 *)(arg0) + (0x2C8)));
    if (temp_a0 & 0x40) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 3;
        return;
    }
    if (temp_a0 & 0x200) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 5;
        return;
    }
    if (((*(s32 *)((s8 *)(arg0) + (0x2BC))) != 0) || ((*(s32 *)((s8 *)(arg0) + (0x2C))) < (*(s16 *)((s8 *)(arg0) + (0x25E))))) {
        if (temp_a0 & 0x80) {
            (*(s8 *)((s8 *)(arg0) + (0x26E))) = 4;
            return;
        }
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 2;
        return;
    }
    if (func_80033144(arg0, &D_800e1130) & 0xFF) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}
