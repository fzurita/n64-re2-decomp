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

extern s32 func_80040bb4();
extern f32 func_80077adc();
extern s32 func_80089d54();
extern s32 ovl26_80166ea0();
void ovl26_80165e5c(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a2;
    s8 temp_a2;
    void *temp_s1;

    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x250)));
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
        temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x28))) - (*(s32 *)((s8 *)(temp_s1) + (0x28)));
        temp_v0_2 = (*(s32 *)((s8 *)(arg0) + (0x30))) - (*(s32 *)((s8 *)(temp_s1) + (0x30)));
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) (func_80040bb4((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) - 0x5BF);
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 7;
        func_80077adc(0x04010001, (unsigned char *)(arg0) + 0x28);
    }
    temp_a2 = (*(s8 *)((s8 *)(arg0) + (0x206)));
    if (temp_a2 != 0) {
        var_a2 = temp_a2 * ((s32) ((*(u16 *)((s8 *)(arg0) + (0x1F6))) << 0x10) >> 0x13);
        (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x206))) - 1);
    } else {
        var_a2 = 0;
    }
    ovl26_80166ea0(arg0, temp_s1, var_a2 + 0x5BF);
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}
