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
extern s32 func_80032dbc();
extern s32 func_800334c8();
extern s32 func_8008a994();
void ovl14_80164194(void *arg0, s32 arg1, s32 arg2) {
    s32 var_v0;
    u32 temp_v1_2;
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
        func_80032dbc(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x10);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032b5c(arg0, 0);
        if (func_8008a994(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        temp_v1_2 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
        if (temp_v1_2 > 0xFA0U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01140000;
        } else if (((*(u8 *)((s8 *)(arg0) + (0x2CA))) == 0) && (temp_v1_2 < 0x7D0U)) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
        }
        return;
    }
}
