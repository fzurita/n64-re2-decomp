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

void ovl35_80165ea0(s32 arg0, void *arg1) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg1) + (7)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg1) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg1) + (2))) = -0x100;
        (*(s16 *)((s8 *)(arg1) + (4))) = -0x100;

    case 1:
        (*(s16 *)((s8 *)(arg1) + (2))) += 0x200;
        if ((*(s16 *)((s8 *)(arg1) + (2))) >= 0x300) {
            (*(u8 *)((s8 *)(arg1) + (7))) = 2U;
            (*(s16 *)((s8 *)(arg1) + (2))) = 0x300;
        }
        break;
    case 2:
        (*(s16 *)((s8 *)(arg1) + (2))) -= 0x200;
        if ((*(s16 *)((s8 *)(arg1) + (2))) < -0xFF) {
            (*(u8 *)((s8 *)(arg1) + (7))) = 1U;
            (*(s16 *)((s8 *)(arg1) + (2))) = -0x100;
        }
        break;
    }
    (*(u16 *)((s8 *)(arg1) + (4))) = (*(u16 *)((s8 *)(arg1) + (2)));
}
