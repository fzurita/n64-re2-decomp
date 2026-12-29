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
    u8 pad00[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[0x2C];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
    u8 pad19C74[0x7B];
    u8 f19CEF;
} GState;

typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x1A2];
    s16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x26];
    u8 f2B6;
    u8 pad2B7[9];
    u16 f2C0;
    u8 pad2C2[2];
    u8 f2C4;
} Work;

extern s32 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern GState D_800c76b0;

void ovl29_80162820(Work *arg0) {
    s32 pad[14];
    s32 flag = 0;
    u32 dist = arg0->f28C;
    s16 r1, r2, r3;

    r1 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x4C8);
    r2 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x270);
    r3 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400);

    if (arg0->f2C0 == 0 || arg0->f1F2 < 100) {
        arg0->f1AA = 1;
        arg0->f04 = 0x01060000;
        return;
    }
    if (r3 == 0 && dist < 1500) {
        arg0->f04 = 0x01050000;
        arg0->f1F4 = 40;
        return;
    }
    if (arg0->f2B6 == 0 && D_800c76b0.f19CEF == 0 && r3 == 0 && dist < 3400 && dist > 2500) {
        arg0->f04 = 0x01020000;
        flag = 1;
    }
    if (dist < 2500 && r1 == 0 && D_800c76b0.f19CEF == 0 && arg0->f2B6 < 10) {
        arg0->f04 = 0x01040000;
        flag = 1;
    }
    if (arg0->f2B6 != 0 && D_800c76b0.f19CEF == 0 && r2 == 0 && dist < 3400) {
        if ((D_800c76b0.f19A7A & 4) && !(func_80033604() & 3)) {
            arg0->f04 = 0x01080000;
            flag = 1;
        }
    }
    if (D_800c76b0.f19C72 != 0 && D_800c76b0.f19C72 < 60 && flag == 1) {
        if (++arg0->f2C4 < 3) {
            arg0->f04 = 0x01030000;
        } else {
            arg0->f2C4 = 0;
        }
    }
}
