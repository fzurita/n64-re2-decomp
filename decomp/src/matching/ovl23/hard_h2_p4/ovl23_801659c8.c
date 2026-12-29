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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct Work Work;
struct Work {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[4];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x11];
    s32 f218;
    u8 pad21C[8];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    Work *f250;
    u8 pad254[8];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
};

extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_800331b8(void);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl23_801628f0(Work *, s32, s32, s32, s32, s32, SVECTOR *);
extern void ovl23_80163154(Work *, s16);

void ovl23_801659c8(Work *arg0) {
    SVECTOR sv;
    Work *tgt = arg0->f250;
    s16 rot = tgt->f66;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x03000300;
        func_80077adc(0x04010001, &arg0->f28);
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 5;
        arg0->f1E0 = 0x2BC;
        arg0->f26F |= 0x80;
        arg0->f206 = 1;
        arg0->f1F6 = 0;
        arg0->f1E4 = 0;
        arg0->f25C |= 0x12;
    case 1:
        ovl23_80163154(arg0, rot);
        if (arg0->f1F6 == 0) {
            arg0->f1F6 = func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            if (arg0->f1F6 == 0) {
                arg0->f1F6 = func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            }
        }
        if (--arg0->f1F4 == 0) {
            arg0->f04.b.b2++;
        }
        arg0->f1E0 -= 0x64;
        if (arg0->f1AC & 1) {
            arg0->f04.b.b2 = 5;
            arg0->f206 = 0;
        }
        break;
    case 2:
        arg0->f1E8 = 0x04000300;
        arg0->f1F4 = 0;
        arg0->f206 = 0;
        func_80077adc(0x022A0001, &arg0->f28);
        arg0->f04.b.b2 = 3;
    case 3:
        ovl23_80163154(arg0, rot);
        {
            s32 r = func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            r += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            arg0->f04.b.b2 += r;
        }
        sv.vz = 0;
        sv.vx = 0;
        sv.vy = 0x64;
        if ((u16)(arg0->f1F4++ - 5) < 8U) {
            ovl23_801628f0(arg0, 4, 0x55, 0x448, 0, 4, &sv);
            ovl23_801628f0(arg0, 4, 0x55, 0x448, 0, 7, &sv);
        }
        arg0->f1E0 -= 0xA;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        arg0->f04.w = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= ~0x12;
        break;
    case 5:
        arg0->f1E8 = 0x01000300;
        arg0->f04.b.b2++;
        func_80077adc(0x04020001, &arg0->f28);
        func_80077adc(0x02290001, &arg0->f28);
    case 6:
        {
            s32 r = func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            r += func_80089d54(arg0, arg0->f224, arg0->f228, 0x400);
            if (r != 0) {
                arg0->f04.b.b2++;
            }
        }
        break;
    case 7:
        arg0->f1E8 = 0x05000300;
        arg0->f1F4 = 0;
        arg0->f04.b.b2++;
    case 8:
        func_80089d54(arg0, arg0->f224, arg0->f228, 0x10400);
        {
            s32 d = func_800331b8() * 5 + 1;
            arg0->f1F4 -= d;
        }
        if (arg0->f1F4 < 0) {
            arg0->f04.b.b2 = 9;
        }
        break;
    case 9:
        arg0->f1E8 = 0x02000300;
        arg0->f26F = 0;
        arg0->f04.b.b2++;
    case 10:
        if (func_80089d54(arg0, arg0->f224, arg0->f228, 0x400) != 0) {
            arg0->f04.b.b2 = 0xB;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 11:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0 ||
            func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            arg0->f04.b.b2 = 4;
        }
        break;
    }
    if (arg0->f206 != 0) {
        func_80032dbc(arg0, tgt->f28, tgt->f30, 0x20);
    }
}
