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

typedef struct {
    u8 pad[0x19CEF];
    u8 f19CEF;
} S_c76b0;
extern s32 func_80032dbc();
extern s32 func_80033144();
extern s32 func_80033604();
extern f32 func_80077adc();
extern s32 func_80089d54();
extern S_c76b0 D_800c76b0;
void ovl25_80162e6c(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s0_2;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x250)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        func_80077adc((((func_80033604() & 1) + 1) << 0x10) | 0x04000001, (unsigned char *)(arg0) + 0x28);
        temp_s0_2 = func_80033144(arg0, temp_s0);
        func_80032dbc(arg0, (*(s32 *)((s8 *)(temp_s0) + (0x28))), (*(s32 *)((s8 *)(temp_s0) + (0x30))), 0x800);
        if (temp_s0_2 & 0xFF) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        }
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
    case 3:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x100));
        break;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        D_800c76b0.f19CEF &= 0x7F;
        break;
    }
}
