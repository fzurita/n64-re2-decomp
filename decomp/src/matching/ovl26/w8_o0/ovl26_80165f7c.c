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

extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80052d10();
extern f32 func_80077adc();
extern s32 func_80089d54();
extern s32 ovl26_80166b98();
extern s32 ovl26_80166ea0();
void ovl26_80165f7c(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s1;
    s32 var_v1;
    s8 temp_a0;
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x250)));
    switch (temp_v1) {
    case 1:
        break;
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0x1F;
        func_80052c6c(0x14, 0x78, 0);
        func_80052d10(0x1E, 0x78, 0x28, 0x14);
        break;
    case 2:
        if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(u8 *)((s8 *)(arg0) + (0x207))) = 1U;
        }
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x207))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x207))) = temp_v0;
        if ((temp_v0 << 0x18) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            func_80077adc(0x04020001, (unsigned char *)(arg0) + 0x28);
            ovl26_80166b98(arg0, 0, 8);
            func_80052bd0(0xA, 0);
            func_80052c6c(6, 0xFA, 2);
            func_80052c6c(0x14, 0x78, 8);
            func_80052d10(0x14, 0x78, 0x28, 0x1C);
        }
        break;
    }
    temp_a0 = (*(s8 *)((s8 *)(arg0) + (0x206)));
    if (temp_a0 != 0) {
        (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x206))) - 1);
        var_v1 = (temp_a0 * 0x11C) / 31;
    } else {
        var_v1 = 0;
    }
    ovl26_80166ea0(arg0, temp_s1, var_v1 + 0x4A3);
    if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
        (*(s8 *)((s8 *)(arg0) + (0x1EA))) = 0x1F;
    }
}
