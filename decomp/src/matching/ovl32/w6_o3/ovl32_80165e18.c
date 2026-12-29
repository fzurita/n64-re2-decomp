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

void ovl32_80165e18(void *arg0, void *arg1) {
    u8 temp_v1;
    void *temp_a0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2B5)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) = 0x24U;
        (*(u8 *)((s8 *)(arg0) + (0x2B7))) = 0xAU;
        (*(u8 *)((s8 *)(arg0) + (0x2BC))) = 0xAU;
        (*(s16 *)((s8 *)(arg0) + (0x2BA))) = 1;
    case 1:
        temp_a0 = (*(s32 **)((s8 *)(arg1) + (0x120)));
        (*(u16 *)((s8 *)(temp_a0) + (0x10))) += (*(u16 *)((s8 *)(arg0) + (0x2B8)));
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) -= (*(s16 *)((s8 *)(arg0) + (0x2BA))) * 4;
        if (--(*(s8 *)((s8 *)(arg0) + (0x2B7))) == -1) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = (*(u8 *)((s8 *)(arg0) + (0x2BC)));
            (*(u8 *)((s8 *)(arg0) + (0x2BC))) -= 1;
            (*(s16 *)((s8 *)(arg0) + (0x2BA))) *= -1;
            if ((*(s8 *)((s8 *)(arg0) + (0x2B7))) == 0) {
                (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 0;
                (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0U;
            }
        }
        break;
    }
}
