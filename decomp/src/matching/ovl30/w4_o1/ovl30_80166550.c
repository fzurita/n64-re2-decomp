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

extern s32 func_80032bd8();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl30_80167c1c();

void ovl30_80166550(void *arg0, s32 arg1, s32 arg2) {
    s16 temp_v1_2;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0x2EE;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0;
        *(s8 *)((u8 *)arg0 + 0x207) = 0;
        *(s32 *)arg0 &= ~0x400;
    case 1:
        func_80032bd8(arg0, 0, 0);
        if ((*(s32 *)((u8 *)arg0 + 0x2C) + 0x3B6) >= *(s16 *)((u8 *)arg0 + 0x25E) && *(s8 *)((u8 *)arg0 + 0x207) == 0) {
            func_80077d18(8, arg0);
            *(s8 *)((u8 *)arg0 + 0x207) = 1;
            *(s8 *)((u8 *)arg0 + 0x2CF) = 0x1D;
            *(s8 *)((u8 *)arg0 + 0x2CE) = 0xA;
        }
        temp_v1_2 = *(s16 *)((u8 *)arg0 + 0x25E);
        if ((*(s32 *)((u8 *)arg0 + 0x2C) + 0xC8) >= temp_v1_2) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x0E000000;
            *(s32 *)((u8 *)arg0 + 0x2C) = temp_v1_2;
            func_80089d54(arg0, arg1, arg2, 0x100);
        }
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(u8 *)((u8 *)arg0 + 6) = 3;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0xF00;
        }
        break;
    case 3:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*(s16 *)((u8 *)arg0 + 0x270) == 2) {
            *(s8 *)((u8 *)arg0 + 5) = 2;
            *(u16 *)((u8 *)arg0 + 6) = 0;
        }
        break;
    }
    ovl30_80167c1c(arg0);
}
