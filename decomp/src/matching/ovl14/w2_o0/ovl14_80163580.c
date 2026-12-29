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
extern s32 func_80032e74();
extern s32 func_80040bb4();
extern s32 func_8008a994();
extern s32 ovl14_80162768();
void ovl14_80163580(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_lo;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s1;
    u8 temp_v1;
    void *temp_a0;
    void *temp_v0;
    void *temp_v0_4;
    void *temp_v0_5;

    ; 
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        if ((*(s32 **)((s8 *)(arg0) + (0x2C4))) != NULL) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
            goto block_15;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
block_11:
        (*(s32 **)((s8 *)(arg0) + (0x2C4))) = ovl14_80162768(arg0);
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
        func_8008a994(arg0, arg1, arg2, 0x100);
        if ((*(s32 **)((s8 *)(arg0) + (0x2C4))) == NULL) {
            if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) >= 0x79U) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
                return;
            }
        } else {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
block_15:
            temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
            if (func_80032e74(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x200) == 0) {
                temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                temp_v0_2 = (*(s32 *)((s8 *)(temp_a0) + (0x28))) - (*(s32 *)((s8 *)(arg0) + (0x28)));
                temp_lo = temp_v0_2 * temp_v0_2;
                temp_v0_3 = (*(s32 *)((s8 *)(temp_a0) + (0x30))) - (*(s32 *)((s8 *)(arg0) + (0x30)));
                if (func_80040bb4(temp_lo + (temp_v0_3 * temp_v0_3)) < 0xFA0) {
                    temp_v0_4 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                    var_s1 = func_80032e74(arg0, (*(s32 *)((s8 *)(temp_v0_4) + (0x28))), (*(s32 *)((s8 *)(temp_v0_4) + (0x30))), 0x40);
                } else {
                    temp_v0_5 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                    var_s1 = func_80032e74(arg0, (*(s32 *)((s8 *)(temp_v0_5) + (0x28))), (*(s32 *)((s8 *)(temp_v0_5) + (0x30))), 0x10);
                    (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
                }
                (*(s16 *)((s8 *)(arg0) + (0x1E0))) = -0x28;
                (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
                (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + var_s1);
                func_80032b5c(arg0, 0);
            } else {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01130000;
            }
            func_8008a994(arg0, arg1, arg2, 0x100);
            if ((var_s1 << 0x10) == 0) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
            }
            if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) >= 0x21U) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
            }
            return;
        }
        break;
    case 1:
        goto block_11;
    case 2:
        goto block_15;
    }
}
