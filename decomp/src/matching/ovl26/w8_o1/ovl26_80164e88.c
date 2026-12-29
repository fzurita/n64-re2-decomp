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

extern s32 func_800334c8();
extern s32 func_80033604(void);
extern f32 func_80077d18();
extern s32 ovl26_80166b98();

void ovl26_80164e88(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    if (*(u8 *)((s8 *)arg0 + 0x2D9) == 0) {
        *(s8 *)((s8 *)arg0 + 0x2C1) = 6;
        *(s8 *)((s8 *)arg0 + 0x2C3) = 3;
    }
    if (*(u8 *)((s8 *)arg0 + 5) != 1) {
        if (((*(u8 *)((s8 *)arg0 + 0x26E) % 3) & 0xFF) || (*(u8 *)((s8 *)arg0 + 0x2D9) != 0)) {
            ovl26_80166b98(arg0, 0xA, 1);
        } else {
            ovl26_80166b98(arg0, ((func_80033604() & 1) * 4) | 3, 1);
        }
    }
    if (*(u8 *)((s8 *)arg0 + 5) != 0x10) {
        func_80077d18(2, arg0);
    }
    func_800334c8(arg0, arg1, arg2, 0);
    temp_v0 = *(u8 *)((s8 *)arg0 + 0x2CA);
    if (temp_v0 != 0) {
        *(s32 *)((s8 *)arg0 + 4) = (temp_v0 << 0x10) + (*(u8 *)((s8 *)arg0 + 0x2CB) << 8) + *(u8 *)((s8 *)arg0 + 0x2CC) + 0x01000000;
        return;
    }
    *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
    *(s8 *)((s8 *)arg0 + 0x2C1) = 3;
    *(s8 *)((s8 *)arg0 + 0x2C3) = 3;
    *(u8 *)((s8 *)arg0 + 0x25C) &= 0xFD;
}
