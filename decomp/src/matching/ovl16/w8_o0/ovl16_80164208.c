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
extern s32 func_80033604();
extern s32 func_8008a994();
extern s32 ovl16_80162f58();
void ovl16_80164208(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x16000F00;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0U;
        (*(s8 *)((s8 *)(arg0) + (0x2CC))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) |= 2;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case 1:
        if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) += 1;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0U;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) >= 6) {
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) += 1;
            if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) >= 0x15) {
                if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) == 0x15) {
                    (*(s8 *)((s8 *)(arg0) + (0x2CC))) = 0;
                }
                ovl16_80162f58(arg0, 0x32, 0);
            } else {
                func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x32);
            }
        } else {
            if (func_80033604() & 2) {
                temp_v0 = (*(void **)((s8 *)(arg0) + (0x2C4)));
                func_80032dbc(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x32);
            } else {
                func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x32);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        func_8008a994(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) += 1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0xB4) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        } else if ((*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x898U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        break;
    }
}
