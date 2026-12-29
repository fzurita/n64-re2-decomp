typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x120];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x88];
    s16 f1B4;
    s16 f1B6;
} Arg67028;

s32 func_80067028(Arg67028 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 flags;
    s32 a, b;

    flags = (u32)(arg2 ^ (arg0->f120 - arg0->f1B4)) >> 31;
    flags |= ((u32)(arg3 ^ (arg0->f128 - arg0->f1B6)) >> 30) & 2;
    switch (flags) {
    case 1:
        if (arg2 < 0) a = -arg2; else a = arg2;
        if (a <= 400) {
            arg0->f120 += arg2;
            return 1;
        }
        goto case3;
    case 2:
        if (arg3 < 0) a = -arg3; else a = arg3;
        if (a <= 400) {
            arg0->f128 += arg3;
            return 1;
        }
    case 3:
    case3:
        if (arg2 < 0) a = -arg2; else a = arg2;
        if (arg3 < 0) b = -arg3; else b = arg3;
        if (a < b) {
            if (arg2 < 0) a = -arg2; else a = arg2;
            if (a > 800) {
                goto reset;
            }
            arg0->f120 += arg2;
        } else {
            if (arg3 < 0) a = -arg3; else a = arg3;
            if (a > 800) {
                goto reset;
            }
            arg0->f128 += arg3;
        }
        return 1;
    default:
        if (arg2 < 0) a = -arg2; else a = arg2;
        if (arg3 < 0) b = -arg3; else b = arg3;
        if (a < b) {
            arg0->f120 += arg2;
        } else {
            arg0->f128 += arg3;
        }
        return 1;
    }
reset:
    arg0->f120 = arg0->f1B4;
    arg0->f128 = arg0->f1B6;
    return 1;
}
