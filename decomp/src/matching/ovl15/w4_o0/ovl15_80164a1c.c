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
void ovl15_80164a1c(void *arg0) {
    s32 temp_s0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        func_80077adc(0x04010001, (unsigned char *)(arg0) + 0x28);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x12000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = -0x320;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 0x12);

    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        func_80032b5c(arg0, 0);
        func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) + 0x96);
        return;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x13000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;

    case 3:
        func_80032b5c(arg0, 0);
        temp_s0 = func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        temp_s0 += func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        (*(u8 *)((s8 *)(arg0) + (6))) += temp_s0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) += 0xF;
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) > 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        }
        return;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xED);
        break;
    default:
        return;
    }
}
