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
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1AC];
    s16 f19C60;
    u8 pad19C62[0x8D];
    u8 f19CEF;
} S_800c76b0;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1A2];
    s16 f1AA;
    u8 pad1AC[0x3D];
    u8 f1E9;
    u8 pad1EA[8];
    s16 f1F2;
    u8 pad1F4[0x98];
    u32 f28C;
    u8 pad290[0x26];
    s8 f2B6;
    u8 pad2B7[9];
    u16 f2C0;
    u8 pad2C2[2];
    s8 f2C4;
} Work;

extern s32 func_80032e74();
extern u8 func_80033144();
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;

void ovl29_8016345c(Work *arg0) {
    u32 dist;
    s16 ang;

    if (arg0->f2C0 == 0 || arg0->f1F2 < 100) {
        arg0->f1AA = 1;
        arg0->f4 = 0x01060000;
        return;
    }
    dist = arg0->f28C;
    ang = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400);
    if (D_800c76b0.f19CEF == 0 && arg0->f1E9 >= 11) {
        if (ang == 0) {
            if (dist < 1500) {
                if (D_800c76b0.f19C60 > 0) {
                    if (!func_80033144(arg0, &D_800e1130)) {
                        arg0->f4 = 0x01040000;
                        arg0->f2C4 = 0;
                    }
                }
                if (D_800c76b0.f19C60 < 0) {
                    if (func_80033144(arg0, &D_800e1130)) {
                        arg0->f4 = 0x01040000;
                        arg0->f2C4 = 0;
                    }
                }
            }
        }
    }
    if (ang != 0 || dist > 5000) {
        if (arg0->f1E9 >= 26) {
            arg0->f4 = 0x01010000;
            arg0->f2B6 = 10;
        }
    }
}
