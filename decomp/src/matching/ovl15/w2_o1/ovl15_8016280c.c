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

extern s32 func_80036c68();
extern f32 func_80077d18();
extern s32 ovl15_80162d84();
void ovl15_8016280c(void *arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s0;
    u8 temp_v1;

    ovl15_80162d84();
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        func_80077d18(4, arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C8))) != 0) {
            var_s0 = func_80036c68(arg0, 2, 0x10, 0) + func_80036c68(arg0, 2, 0x10, 0);
        } else {
            var_s0 = func_80036c68(arg0, 2, 0x10, 0);
        }
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 1;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + (var_s0 != 0));
        break;
    case 2:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C8))) != 0) {
            temp_s0_2 = func_80036c68(arg0, 3, 0, 0);
            var_s0 = temp_s0_2 + func_80036c68(arg0, 3, 0, 0);
        } else {
            var_s0 = func_80036c68(arg0, 3, 0, 0);
        }
        if (((*(u8 *)((s8 *)(arg0) + (0x2B6))) == 2) && ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 3) && ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) >= 0x72U)) {
            (*(u16 *)((s8 *)(arg0) + (0x2B4))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B4))) | 0x10);
        }
        if (var_s0 != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 0;
            (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x400);
            if ((*(u8 *)((s8 *)(arg0) + (0x2B6))) == 2) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01070000;
                (*(u8 *)((s8 *)(arg0) + (0x2CA))) = 0xFF;
            } else {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            }
        }
        break;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x2B8))) > 0) {
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x28))) + 6);
        (*(s16 *)((s8 *)(arg0) + (0x2B8))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2B8))) - 6);
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x2BA))) > 0) {
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x30))) - 6);
        (*(s16 *)((s8 *)(arg0) + (0x2BA))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2BA))) - 6);
    }
}
