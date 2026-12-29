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

extern f32 func_80077adc();
extern s32 func_80089d54();
extern u8 ovl30_D_80167fe4[];
void ovl30_80166b54(void *arg0) {
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v1;
    void *temp_a0;
    u8 *temp_v1_2;

    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x1A4)));
    temp_a2 = (*(s32 *)((s8 *)(arg0) + (0x218)));
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 0) {
        if (func_80089d54(arg0, temp_a1, temp_a2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xFE;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
            return;
        }
    } else {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = ((((*(u8 *)((s8 *)(arg0) + (5))) + 1) << 0x18) + 0xF00);
        func_80089d54(arg0, temp_a1, temp_a2, 0x100);
        func_80077adc((((*(s16 *)((s8 *)(arg0) + (0x1F4))) + 1) << 0x10) | 0x04000001, (u8 *)arg0 + 0x28);
    }
    temp_a0 = (*(void **)((s8 *)(arg0) + (0x250)));
    temp_v1 = ((u32) *(*(u32 **)((s8 *)(temp_a0) + (0x214))) >> 0x14) & 0xF;
    if (temp_v1 != 0) {
        temp_v1_2 = (*(u8 **)((s8 *)(temp_a0) + (0x234))) + (ovl30_D_80167fe4[temp_v1 - 1] * 0x178);
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (*(s32 *)(temp_v1_2 + 0x4C));
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (*(s32 *)(temp_v1_2 + 0x54));
    }
}
