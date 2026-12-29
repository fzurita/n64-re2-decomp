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

extern s32 func_80032c6c();
extern s32 func_80032dbc();
extern s32 func_800334c8();
extern s32 func_8008a994();
void ovl16_801632c0(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);

    case 1:
        temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
        func_80032dbc(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x60);
        func_800334c8(arg0, arg1, arg2, 0);
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) /= 4;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) /= 4;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_8008a994(arg0, arg1, arg2, 0x100));
        func_80032c6c(arg0, 0, 0);
        return;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;

    case 3:
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
        func_8008a994(arg0, arg1, arg2, 0x100);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) >= 5U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        return;
    }
}
