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

extern s32 func_80032ef4();
extern f32 func_80077d18();
extern void func_800837d0();
extern s32 func_8008a994();
extern s32 ovl16_80162ba4();
extern s32 ovl16_80165a84();
extern s32 ovl16_D_801673e8;
void ovl16_80166368(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;
    void *temp_a1;
    void *temp_a1_2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        func_80077d18(7, arg0);
        ovl16_80162ba4(arg0, (s32 *)((unsigned char *)&ovl16_D_801673e8 + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 1);
        temp_a1 = (unsigned char *)(arg0) + 0x1E0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        func_800837d0((*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), temp_a1, temp_a1);
        func_80032ef4(arg0, (*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), 0x80);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0A000300;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);

    case 1:
        (*(u8 *)((s8 *)(arg0) + (7))) += func_8008a994(arg0, arg1, arg2, 0x400);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) += 1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 4) {
            temp_a1_2 = (unsigned char *)(arg0) + 0x1E0;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x32;
            (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
            func_800837d0((*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), temp_a1_2, temp_a1_2);
        }
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x28))) + (*(s16 *)((s8 *)(arg0) + (0x1E0))));
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x30))) + (*(s16 *)((s8 *)(arg0) + (0x1E4))));
        return;
    case 2:
        if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(u8 *)((s8 *)(arg0) + (7))) = 3U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
block_16:
        if (func_8008a994(arg0, arg1, arg2, 0x10100) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            ovl16_80165a84(arg0);
        }
        return;
    case 3:
        goto block_16;
    }
}
