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
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x1A3];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[0x83];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 f2B5;
    u8 f2B6;
    u8 pad2B7[2];
    s8 f2B9;
    u8 pad2BA[0xC];
    u16 f2C6;
} Work;

typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} GState;

extern void func_80032bd8(Work *, s32, s32);
extern void func_80032dbc(Work *, s32, s32, u8);
extern s32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl13_80165c68(Work *, s32);
extern GState D_800c76b0;

void ovl13_80162a50(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f06) {
    case 0:
        arg0->f1AA &= ~0x40;
        if (func_80033604() & 1) {
            func_80077d18(1, arg0);
        }
        arg0->f1E8 = ((func_80033604() & 7) << 16) + 0x06000700;
        arg0->f2B9 = 0;
        arg0->f1E0 = (func_80033604() & 7) + 0x3C;
        arg0->f2B5 = 0xC;
        arg0->f1E2 = 0;
        arg0->f2B6 = 0;
        arg0->f2B4 = 1;
        arg0->f06 = 2;
        arg0->f2C6 |= 1;
        goto case_2;
    case 1:
        arg0->f00 &= ~8;
        arg0->f26F &= ~0x80;
        arg0->f1E0 = (func_80033604() & 7) | 0x50;
        arg0->f1E2 = 0x50;
        arg0->f2B5 = 0xFF;
        arg0->f2B6 = 0x20;
        arg0->f06 = 2;
    case 2:
    case_2:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, arg0->f2B6);
        func_80032bd8(arg0, 0, 0);
        if (arg0->f1E0 < 0x12C) {
            arg0->f1E0++;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 3;
        }
        if (--arg0->f2B5 == 0xFF) {
            arg0->f06 = arg0->f2B4;
        }
        break;
    case 3:
        ovl13_80165c68(arg0, 4);
        break;
    }
}
