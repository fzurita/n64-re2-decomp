#include "common.h"

typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x284];
    u32 f28C;
    u8 pad290[0x26];
    u8 f2B6;
    u8 pad2B7;
    u16 f2B8;
} Work;

typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad2;
    s32 f19AB0;
    u8 pad3[0x19CEF - 0x19AB4];
    u8 f19CEF;
} S_c76b0;

extern s32 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern S_c76b0 D_800c76b0;

void ovl28_80162a6c(Work *arg0) {
    s32 pad[14];
    u32 dist;
    s16 r1, r2;

    dist = arg0->f28C;
    func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x5F4);
    r1 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x270);
    r2 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x338);

    if (r2 == 0 && dist < 0x5DCU) {
        arg0->f04 = 0x01050000;
        if (arg0->f2B6 < 10 && (func_80033604() & 1)) {
            arg0->f04 = 0x01030000;
        }
    }

    if (arg0->f2B6 == 0 && D_800c76b0.f19CEF == 0) {
        if (r2 == 0 && dist < 0xBB8U && dist > 0x708U) {
            arg0->f04 = 0x01020000;
            if ((arg0->f2B8 & 1) && (func_80033604() & 3)) {
                arg0->f04 = 0x01070000;
            }
            if (arg0->f2B8 & 0x20) {
                arg0->f04 = 0x01070000;
            }
        }
        if (r1 == 0 && dist < 0x9C4U && dist > 0x708U && !(func_80033604() & 3)) {
            arg0->f04 = 0x01070000;
        }
        if (r2 == 0 && dist < 0x708U) {
            arg0->f04 = 0x01030000;
        }
    }

    if (D_800c76b0.f19CEF != 0 && dist < 0xBB8U) {
        arg0->f04 = 0x01040000;
    }
}
