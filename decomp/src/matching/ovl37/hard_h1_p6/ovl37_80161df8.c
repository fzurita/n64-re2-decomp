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

typedef struct {
    u8 pad0[4];
    s8 f4;
    u8 f5;
    u8 pad1[0x1E8 - 6];
    s32 f1E8;
    u8 pad2[0x2B4 - 0x1EC];
    s32 f2B4;
    s32 f2B8;
} Work37;

extern s32 func_80089d54();

void ovl37_80161df8(Work37 *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f5) {
    case 10:
        arg0->f2B8 = 1;
        arg0->f1E8 = 0x700;
        arg0->f2B4 = 0;
        arg0->f5 = 12;
        goto c12;
    case 11:
        arg0->f2B4 = 1;
        arg0->f1E8 = 0x01000700;
        arg0->f2B8 = 0;
        arg0->f5 = 12;
    case 12:
    c12:
        if (func_80089d54(arg0, arg1, arg2, (arg0->f2B4 << 16) | 0x200) == 0) {
            break;
        }
        arg0->f5 = 13;
        arg0->f1E8 = (arg0->f2B8 << 24) + 0x700;
    case 13:
    c13:
        if (func_80089d54(arg0, arg1, arg2, (arg0->f2B4 << 16) | 0x200) != 0) {
            arg0->f4 = 2;
        }
        break;
    default:
        arg0->f2B4 = arg0->f5 % 2;
        arg0->f1E8 = ((arg0->f5 / 2) << 24) + 0x700;
        arg0->f5 = 13;
        goto c13;
    }
}
