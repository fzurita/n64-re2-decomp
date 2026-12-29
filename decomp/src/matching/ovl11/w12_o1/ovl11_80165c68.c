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
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x19A];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0x58];
    s16 f260;
    s16 f262;
    u8 pad264[0xB];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[6];
    s8 f2BE;
    u8 f2BF;
    u8 pad2C0[0x15];
    u8 f2D5;
} Work;

typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19C22 - 0x19AB4];
    u8 f19C22;
    u8 pad19C23[0x19CEF - 0x19C23];
    u8 f19CEF;
} GState;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s16 func_80032e74(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl11_80165c68(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x0A000F00;
        arg0->f04.b.b2 = 1;
        func_80032dbc(arg0, arg0->f260, arg0->f262, 0x80);
        arg0->f1F4 = 0;
        arg0->f2BE = 0;
        arg0->f207 = 0;
        arg0->f2B6 = (arg0->f2B6 & ~4) | 2;
        arg0->f00 = (arg0->f00 & 0xF3FFFFFF) | 0x04000000;
        arg0->f26F |= 0x80;
        arg0->f1AA |= 0x2000;
        if (arg0->f2D5 == 0) {
            func_80077d18((func_80033604() & 1) ? 0xA : 0xB, arg0);
            arg0->f2D5 = 0x96;
        }
    case 1:
        if (++arg0->f1F4 & 1) {
            func_800334c8(arg0, arg1, arg2, 0);
        } else {
            arg0->f1E0 >>= 2;
        }
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if (arg0->f1E8.b.b1 >= 0x12) {
            if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100) == 0 &&
                arg0->f28C < 0x708U &&
                !(D_800c76b0.f19CEF & 0x80) &&
                arg0->f1A2 == D_800c76b0.f19C22) {
                arg0->f04.w = 0x01010000;
                arg0->f1AA = (arg0->f1AA & 0xFFC0) | 1;
                D_800c76b0.f19CEF |= 0x80;
            }
        } else {
            func_80032dbc(arg0, arg0->f260, arg0->f262, 0x10);
        }
        break;
    case 2:
        arg0->f04.w = 0x01050200;
        arg0->f2BF = (func_80033604() & 0xF) + 0x10;
        arg0->f206 = 0;
        break;
    }
}
