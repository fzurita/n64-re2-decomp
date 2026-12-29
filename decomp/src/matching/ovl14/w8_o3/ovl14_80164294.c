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

extern void func_80032b5c();
extern void func_80032dbc();
extern void func_800334c8();
extern s32 func_80033604();
extern void func_8008a994();
extern void ovl14_80162f58();

void ovl14_80164294(void *arg0, s32 arg1, s32 arg2) {
    u8 *p;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s8 *)((u8 *)arg0 + 0x2CE) = 4;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x1E000F00;
        *(s16 *)((u8 *)arg0 + 0x1F4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1F6) = 0;
        *(s8 *)((u8 *)arg0 + 0x2CC) = 0;
        *(u16 *)((u8 *)arg0 + 0x2C8) |= 2;
        *(u8 *)((u8 *)arg0 + 6) += 1;
    case 1:
        if (*(s32 *)((u8 *)arg0 + 0x1AC) & 1) {
            *(s16 *)((u8 *)arg0 + 0x1F6) += 1;
        } else {
            *(s16 *)((u8 *)arg0 + 0x1F6) = 0;
        }
        if (*(s16 *)((u8 *)arg0 + 0x1F6) >= 6) {
            *(s16 *)((u8 *)arg0 + 0x1F4) += 1;
            if (*(s16 *)((u8 *)arg0 + 0x1F6) >= 0x15) {
                if (*(s16 *)((u8 *)arg0 + 0x1F6) == 0x15) {
                    *(s8 *)((u8 *)arg0 + 0x2CC) = 0;
                }
                ovl14_80162f58(arg0, 0x32, 0);
            } else {
                func_80032dbc(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 0x32);
            }
        } else {
            if (func_80033604() & 2) {
                p = *(u8 **)((u8 *)arg0 + 0x2C4);
                func_80032dbc(arg0, *(s32 *)(p + 0x28), *(s32 *)(p + 0x30), 0x32);
            } else {
                func_80032dbc(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 0x32);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        func_8008a994(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if (++(*(s16 *)((u8 *)arg0 + 0x1F4)) >= 0xB4) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
        } else if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x898U) {
            *(s32 *)((u8 *)arg0 + 4) = 0x010F0000;
        }
        break;
    }
}
