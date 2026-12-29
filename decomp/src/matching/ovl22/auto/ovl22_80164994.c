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

extern s32 func_80036b84();
extern s32 func_80036c68();
void ovl22_80164994(void *arg0) {
    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        temp_v1_2 = (*(u16 *)((s8 *)(arg0) + (0x270)));
        if (temp_v1_2 & 8) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
            return;
        }
        if ((temp_v1_2 << 0x10) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
block_7:
            func_80036c68(arg0, 1, 0xF, 0);
            if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
                (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
block_9:
                func_80036b84(arg0, 0xC, 0x1F, 0);
                (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 1;
                if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
                    (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
                    (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
block_11:
                    (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80036c68(arg0, 0xC, 0xF, 0));
                    return;
                }
            }
        } else {
            return;
        }
        break;
    case 2:
        goto block_7;
    case 3:
        goto block_9;
    case 4:
        goto block_11;
    case 5:
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 8) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
        }
        break;
    default:
        return;
    }
}
