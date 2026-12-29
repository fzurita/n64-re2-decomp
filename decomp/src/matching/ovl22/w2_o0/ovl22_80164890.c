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

extern s32 func_80089d54();
void ovl22_80164890(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = -0xFA0;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0E330000;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
block_5:
            (*(u8 *)((s8 *)(arg0) + (0x1E8))) = 0xE;
            (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0x33;
            func_80089d54(arg0, arg1, arg2, 0x1000);
            temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x2C))) + 0x3E8;
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = temp_v0;
            if (temp_v0 == 0) {
                (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
                return;
            }
        } else {
            return;
        }
        break;
    case 2:
        goto block_5;
    case 3:
        (*(u8 *)((s8 *)(arg0) + (0x1E8))) = 0xE;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x1000));
        return;
    case 4:
        if ((*(s16 *)((s8 *)(arg0) + (0x272))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        }
        break;
    default:
        return;
    }
}
