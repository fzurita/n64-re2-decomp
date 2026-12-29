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

extern s32 func_800334c8();
extern s32 func_80036c68();
void ovl22_80165178(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 8);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
            (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0x1A;
            (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0x10;
            func_800334c8(arg0, arg1, arg2, 0);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
block_12:
            (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0x10;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80036c68(arg0, 0x10, 7, 0));
            return;
        }
        return;
    case 2:
        goto block_12;
    case 3:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
        break;
    }
}
