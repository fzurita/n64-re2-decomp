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

extern s32 func_80077adc();
extern s32 ovl11_8016d778();
extern s32 ovl11_D_8016e85c;
void ovl11_8016caf8(void *arg0) {
    s16 temp_v1;

    (*(s32 (**)())((((s32)&ovl11_D_8016e85c) + ((*(u8 *)((s8 *)(arg0) + (5))) * 4))))();
    temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x1A8)));
    if ((temp_v1 != 0) && (((*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x50))) - 0x1F4) < temp_v1) && (((*(u8 *)((s8 *)(arg0) + (0x1E9))) & 0xF) == 1)) {
        ovl11_8016d778(arg0);
        func_80077adc(0x02020001, (unsigned char *)(arg0) + 0x28);
    }
}
