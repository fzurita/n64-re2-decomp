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
    s32 f4;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    u8 pad272[0x60];
    s8 f2D2;
} Work;

extern void func_80036b84(void *, s32, s32, s32);
extern s32 func_80036c68(void *, s32, s32, s32);

void ovl23_801647e8(Work *arg0) {
    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E9 = 0;
        arg0->f1AA |= 0x4000;
        func_80036c68(arg0, 10, 0, 0);
        arg0->f1F4 = 0;
        *((u8 *)arg0 + 6) += 1;
    case 1:
        if (arg0->f270 == 1) {
            arg0->f1E9 = 1;
            arg0->f2D2 = 1;
            arg0->f1AA &= 0xBFFF;
            *((u8 *)arg0 + 6) += 1;
        }
        return;
    case 2:
        arg0->f1E8 = 10;
        if (arg0->f1E9 < 16) {
            func_80036c68(arg0, 10, 0, 0);
            return;
        }
        if (arg0->f270 == 2) {
            *((u8 *)arg0 + 6) += 1;
        }
        return;
    case 3:
        arg0->f1E8 = 10;
        *((u8 *)arg0 + 6) += func_80036c68(arg0, 10, 0, 0);
        break;
    case 4:
        if (++arg0->f1F4 >= 6) {
            *((u8 *)arg0 + 6) += 1;
        }
        break;
    case 5:
        func_80036b84(arg0, 10, 3, 1);
        break;
    default:
        return;
    }
    if (arg0->f270 == 3) {
        arg0->f4 = 0x01010000;
    }
}
