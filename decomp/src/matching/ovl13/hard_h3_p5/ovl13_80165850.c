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
    u8 pad00[0xE];
    s8 f0E;
} SubWork;

typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x25];
    s32 f2C;
    u8 pad30[0x34];
    s16 f64;
    s16 pad66;
    s16 f68;
    u8 pad6A[0x178];
    s16 f1E2;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    union {
        s16 h;
        struct {
            u8 b0, b1;
        } b;
    } f1F4;
    s16 f1F6;
    u8 pad1F8[0x10];
    SubWork *f208;
    u8 pad20C[0x52];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x45];
    u8 f2B5;
    u8 f2B6;
} Work;

extern s32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl13_80166294(Work *, s32);

void ovl13_80165850(Work *arg0, s32 arg1, s32 arg2) {
    s32 y;

    switch (arg0->f06) {
    case 0:
        arg0->f26F = 0x80;
        arg0->f06 = 1;
        arg0->f00 |= 2;
        arg0->f2B5 = (func_80033604() & 0x1F) + 0x19;
        arg0->f1F4.h = arg0->f2B5;
        arg0->f208->f0E = 0;
        arg0->f1F6 = 0x3C;
        arg0->f06 = 1;
    case 1:
        if (--arg0->f2B5 == 0xFF) {
            arg0->f1E8.w = 0x04000700;
            if (arg0->f1F4.h >= 0x79) {
                arg0->f2B5 = ((func_80033604() & 1) * 5) + 10;
            } else {
                arg0->f2B5 = ((func_80033604() & 7) * 5) + 5;
            }
            arg0->f06 = 2;
        }
        break;
    case 2:
        y = 1;
        if (arg0->f1F4.h >= 0x65) {
            if (++arg0->f2B6 & 1) {
                y = 0;
            }
        }
        if (y != 0) {
            func_80089d54(arg0, arg1, arg2, 0x200);
            if (arg0->f1F4.h < 0x64) {
                arg0->f1E8.b.b1++;
            }
            arg0->f2B5--;
        }
        if (arg0->f2B5 == 0) {
            s32 r = (func_80033604() & 0xF) + 10;
            arg0->f1F4.h += r;
            if (arg0->f1F4.h >= 0x97) {
                arg0->f1E2 = 0;
                arg0->f06 = 3;
            } else {
                arg0->f06 = 1;
                arg0->f2B5 = arg0->f1F4.b.b1;
            }
        }
        break;
    case 3:
        arg0->f2C += arg0->f1E2;
        arg0->f1E2 += 0x14;
        y = arg0->f25E - 0xFA;
        if (y < arg0->f2C) {
            ovl13_80166294(arg0, 0x15E);
            func_80077d18(5, arg0);
            arg0->f1E8.w = 0x0B000700;
            arg0->f2B5 = 0xB;
            arg0->f68 = 0;
            arg0->f64 = 0;
            arg0->f2C = y;
            arg0->f06 = 4;
        }
        break;
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (--arg0->f2B5 == 0xFF) {
            arg0->f06 = 5;
        }
        break;
    case 5:
        break;
    }
}
