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

extern s32 func_8008a994();
extern s32 ovl14_801628a0();
void ovl14_801640a0(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_v0;
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
    case 1:
        if (func_8008a994(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000300;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        }
        break;
    case 2:
        if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
        }
        break;
    }
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (7))) + 1;
    (*(u8 *)((s8 *)(arg0) + (7))) = temp_v0;
    if ((u32) temp_v0 >= 0xBU) {
        var_v0 = ovl14_801628a0(arg0);
        (*(s32 *)((s8 *)(arg0) + (0x2C4))) = var_v0;
        if (var_v0 != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
    }
}
