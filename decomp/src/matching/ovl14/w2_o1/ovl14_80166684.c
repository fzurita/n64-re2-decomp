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

extern s32 func_80036be4();
extern s32 func_80036dc4();
extern f32 func_80077d18();
extern s32 func_8008a994();
extern s32 ovl14_801629c0();
void ovl14_80166684(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        func_80036dc4(arg0, 3, 0, 0);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x13000F00;
            (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
            (*(u16 *)((s8 *)(arg0) + (0x1E2))) = 0U;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        return;
    case 1:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x48;
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = temp_v0;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x2C))) + (s16) temp_v0);
        func_8008a994(arg0, arg1, arg2, 0x100);
        if (((*(s32 *)((s8 *)(arg0) + (0x2C))) + (s16) (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x48) >= 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            func_80077d18(2, arg0);
            ovl14_801629c0(arg0);
            (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0;
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80036be4(arg0, 0x13, 0, 0));
        return;
    case 3:
        func_80036dc4(arg0, 3, 3, 0);
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010E0000;
        }
        break;
    }
}
