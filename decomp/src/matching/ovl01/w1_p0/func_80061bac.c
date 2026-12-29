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

extern s32 func_8005bea0();
extern f32 func_80077adc();
extern s32 func_80089d54();
extern s32 func_8008d090();
void func_80061bac(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x13000700;
    }
    if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
    temp_v1 = *(*(s32 **)((s8 *)(arg0) + (0x214)));
    if (temp_v1 & 0x100000) {
        func_80077adc((temp_v1 & 0xF0000) | 0x01000001, (unsigned char *)(arg0) + 0x28);
    }
    if ((*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x200000) && ((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 1)) {
        func_8005bea0(arg0);
        (*(u16 *)((s8 *)(arg0) + (0x1F0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0xFFFE);
    }
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x400000) {
        func_8008d090();
        (*(u16 *)((s8 *)(arg0) + (0x1F0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1F0))) | 1);
    }
}
