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
extern s32 func_800334c8();
extern f32 func_80077d18();
extern s32 func_80089d54();
void ovl32_8016464c(void *arg0, s32 arg1, s32 arg2) {
    (*(u16 *)((s8 *)(arg0) + (0x2C2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C2))) | 2);
    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        func_80077d18(0xC, arg0);

    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xF) {
            func_80077d18(9, arg0);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(u16 *)((s8 *)(arg0) + (0x2C2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C2))) & 0xFFFD);
        }
        func_80032b5c(arg0, 0);
        return;
    }
}
