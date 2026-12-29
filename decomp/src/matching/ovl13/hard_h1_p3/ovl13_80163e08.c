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
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x25];
    s32 f2C;
    u8 pad30[0x34];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x176];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0xA0];
    u32 f28C;
    u8 pad290[0x24];
    s8 f2B4;
    u8 f2B5;
    s8 f2B6;
    u8 pad2B7[9];
    s16 f2C0;
    u8 pad2C2[4];
    u16 f2C6;
} Work;

typedef struct {
    u8 pad00[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x48];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19CDE - 0x19AB4];
    s16 f19CDE;
} GState;

extern void func_80032bd8(Work *, s32, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl13_80165c68(Work *, s32);
extern void ovl13_80166294(Work *, s32);
extern GState D_800c76b0;

void ovl13_80163e08(Work *arg0, s32 arg1, s32 arg2) {
    s32 d;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x04000700;
        arg0->f2C0 = D_800c76b0.f19CDE - ((D_800c76b0.f19A5C >= 0) ? 0xB40 : 0xA8C);
        if (arg0->f2C0 - arg0->f2C < 0) {
            arg0->f2B4 = 0;
        } else {
            arg0->f2B4 = 1;
        }
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f64 = 0;
        arg0->f68 = 0;
        arg0->f2B5 = 0;
        arg0->f06 = 1;
    case 1:
        if (--arg0->f2B5 == 0xFF) {
            func_80077d18(1, arg0);
            arg0->f2B6 = 0xE;
        }
        if (arg0->f2C6 & 4) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x60);
            if (arg0->f1E0 < 0x12C) {
                arg0->f1E0 += 4;
            }
        } else {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x180);
            if (arg0->f1E0 < 0x12C) {
                arg0->f1E0 += 0xC;
            }
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        d = arg0->f2C0 - arg0->f2C;
        if (d < -0x3C || d > 0x3C) {
            if (d < -0x3C) {
                arg0->f2C -= 0x3C;
            } else if (d > 0x3C) {
                arg0->f2C += 0x3C;
            }
        }
        if (arg0->f28C < 0x384U) {
            ovl13_80166294(arg0, 0x64);
        }
        if (arg0->f28C < 0x28AU) {
            d = arg0->f2C0;
            if (d - arg0->f2C > -100 && d - arg0->f2C < 100) {
                ovl13_80165c68(arg0, 0xE);
            }
        } else {
            func_80032bd8(arg0, 0, 0);
        }
        break;
    }
}
