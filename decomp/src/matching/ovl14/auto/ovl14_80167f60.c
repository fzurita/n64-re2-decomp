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
extern s32 ovl14_801630bc();
extern s32 ovl14_80167eb0();
extern s32 D_800e1130;
extern s32 ovl14_D_80168d34;
void ovl14_80167f60(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2CB))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        (*(s32 **)((s8 *)(arg0) + (0x2C4))) = &D_800e1130;
        func_80035b84();
        ovl14_801630bc(arg0);
        ovl14_80167eb0(arg0);
    }
    ((s32 (*)(void *, s32, s32)) (&ovl14_D_80168d34)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}
