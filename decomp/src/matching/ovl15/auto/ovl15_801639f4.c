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

extern s32 ovl15_801638cc();
extern s32 ovl15_D_80166110;
s32 ovl15_801639f4(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2CC))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        ovl15_801638cc(arg0);
        temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x1E9)));
        if (temp_v1 >= 2U) {
            (*(u8 *)((s8 *)(arg0) + (0x1E9))) = (u8) (temp_v1 - 2);
        }
    }
    return ((s32 (*)(void *, s32, s32)) (&ovl15_D_80166110)[(*(u8 *)((s8 *)((void *) arg0) + (0x26E)))])((void *) arg0, arg1, arg2);
}
