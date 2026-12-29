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
void ovl12_80164a40(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        func_80032bd8(arg0, 0x800, 0);
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= (*(s16 *)((s8 *)(arg0) + (0x25E)))) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 0;
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
            (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x04000000);
            func_80077d18(0xA, arg0);
        }
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) < 0x11U) {
            func_80089d54(arg0, arg1, arg2, 0x100);
        } else {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        }
    } else if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xD;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) < 0x400) {
        (*(u16 *)((s8 *)(arg0) + (0x66))) += 0x100;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) += 0x100;
    }
}
