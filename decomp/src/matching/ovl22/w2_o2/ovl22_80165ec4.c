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

extern s32 func_80032b5c();
extern f32 func_80077adc();
extern s32 func_80089d54();
void ovl22_80165ec4(void *arg0) {
    s32 temp_s0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        func_80077adc(0x04020001, (unsigned char *)(arg0) + 0x28);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0x1F4U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 0x12);
    case 1:
        func_80032b5c(arg0, 0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))), 0x400));
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) != 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) -= 0x1E;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) -= 0x3C;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0U;
        }
        return;
    case 2:
    case 4:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
    case 5:
        temp_s0 = func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))), 0x400);
        temp_s0 += func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))), 0x400);
        if (temp_s0 != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000300;
        }
        return;
    case 6:
        if (func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0x10400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xED);
        }
        break;
    default:
        return;
    }
}
