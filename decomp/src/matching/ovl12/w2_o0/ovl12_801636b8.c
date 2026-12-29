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

extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl12_801664d8();
extern s32 ovl12_80166980();
s32 ovl12_801636b8(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000300;
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0x20;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    }
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x1E8)));
        if (temp_v0 != 4) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((temp_v0 + 1) << 0x18) + 0x300);
            if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 4) {
                func_80077d18(4, arg0);
            }
        } else {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
        }
    }
    ovl12_801664d8(arg0);
    return ovl12_80166980(arg0, 4, 6);
}
