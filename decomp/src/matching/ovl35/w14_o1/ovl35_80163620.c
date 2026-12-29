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
extern s32 func_80033604();
extern s32 func_80033648();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl35_801665a0();

void ovl35_80163620(u8 *arg0, s32 arg1, s32 arg2) {
    u16 temp_s0;

    if (*(u8 *)(arg0 + 7) == 0) {
        *(u8 *)(arg0 + 7) = 1;
        *(s16 *)(arg0 + 0x1E0) = -0x46;
        *(s16 *)(arg0 + 0x1E2) = 0;
        *(u16 *)(arg0 + 0x1F4) = *(u16 *)(arg0 + 0x66);
        *(s8 *)(arg0 + 0x206) = (func_80033604() & 1) ? 0x40 : -0x40;
        *(s32 *)(arg0 + 0x1E8) = 0x04000F00;
    }
    if (*(s16 *)(arg0 + 0x68) < 0) {
        *(s16 *)(arg0 + 0x68) += 0x80;
    } else {
        *(s16 *)(arg0 + 0x68) = 0;
        *(s8 *)(arg0 + 0x2C5) = 0;
    }
    *(u16 *)(arg0 + 0x66) += (s8)(*(u8 *)(arg0 + 0x206));
    if (*(s16 *)(arg0 + 0x1E2) < 0x1F4) {
        *(s16 *)(arg0 + 0x1E2) += 0xA;
    }
    temp_s0 = *(u16 *)(arg0 + 0x68);
    *(s16 *)(arg0 + 0x68) = 0;
    func_80032bd8(arg0, *(s16 *)(arg0 + 0x1F4) - *(s16 *)(arg0 + 0x66), 0);
    *(s16 *)(arg0 + 0x68) = temp_s0;
    if ((*(s32 *)(arg0 + 0x2C) + 0x30F) >= *(s16 *)(arg0 + 0x25E)) {
        *(s32 *)(arg0 + 0x2C) = *(s16 *)(arg0 + 0x25E) - 0x30F;
        *(s8 *)(arg0 + 0x2BC) = 0;
        func_80077d18(7, arg0);
        if (*(s16 *)(arg0 + 0x68) >= 0) {
            if (*(u8 *)(arg0 + 4) == 1) {
                *(s8 *)(arg0 + 5) = 0;
                *(s16 *)(arg0 + 6) = 0;
            } else {
                *(s16 *)(arg0 + 6) = 0x200;
            }
            *(s32 *)arg0 &= ~4;
            ovl35_801665a0(arg0, 0);
            *(s8 *)(arg0 + 0x2C4) = 0;
            *(s8 *)(arg0 + 0x2C3) = 0;
            *(s32 *)(arg0 + 0x1E8) = 0xF00;
            *(s32 *)(arg0 + 0x2C) = *(s16 *)(arg0 + 0x25E);
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}
