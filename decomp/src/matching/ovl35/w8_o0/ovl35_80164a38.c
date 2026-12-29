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

typedef struct M2cAutoStruct_ovl35_80164a38_arg0 {
    u8 pad_0[0x5];
    u8 f_0x5;
    s16 f_0x6;
    u8 pad_1[0x22C];
    u8 *f_0x234;
    u8 pad_2[0x37];
    u8 f_0x26F;
    u8 pad_3[0x4C];
    u8 f_0x2BC;
    u8 f_0x2BD;
    u8 pad_4[0x7];
    u8 f_0x2C5;
    u8 pad_5[0x5];
    s8 f_0x2CB;
    u8 pad_6[0xA];
    u8 f_0x2D6;
} M2cAutoStruct_ovl35_80164a38_arg0;

extern f32 func_80077d18();
extern s32 ovl35_801647ac();
extern s32 ovl35_80166270();
extern s32 ovl35_D_801667c8[];
void ovl35_80164a38(M2cAutoStruct_ovl35_80164a38_arg0 *arg0, s32 arg1, s32 arg2) {
    u32 var_a2;
    s32 off;

    func_80077d18(3, arg0);
    arg0->f_0x2D6 = arg0->f_0x5;
    if (!(arg0->f_0x2BD & 1)) {
        arg0->f_0x5 = 7U;
        ovl35_80166270(arg0, 0, 3);
        return;
    }
    arg0->f_0x26F |= 0x80;
    arg0->f_0x2CB -= 0xF;
    if (arg0->f_0x2CB < 0) {
        arg0->f_0x2CB = 0;
    }
    if (arg0->f_0x2CB == 0) {
        for (var_a2 = 3; var_a2 < 7U; var_a2++) {
            u8 *p = arg0->f_0x234 + 0x60;
            (*(s32 *)(p + (var_a2 * 0x178))) = ovl35_D_801667c8[(s8)(arg0->f_0x2CB / 10)];
        }
    }
    if (arg0->f_0x2BC == 0) {
        arg0->f_0x6 = 0x200;
        return;
    }
    if (arg0->f_0x2C5 != 0) {
        arg0->f_0x6 = 0x300;
        return;
    }
    arg0->f_0x6 = 0x100;
    ovl35_801647ac(arg0, arg1, arg2);
}
