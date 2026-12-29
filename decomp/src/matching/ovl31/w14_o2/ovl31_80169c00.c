#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    u8 pad1E2[0x6];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0x8];
    s16 f200;
    u8 pad202[0x2];
    s16 f204;
    u8 pad206[0xE];
    u32 *f214;
    s32 f218;
    u8 pad21C[0x18];
    u8 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad1[0x19AE6 - 0x19A60];
    s16 f19AE6;
} S_c76b0;

extern void func_80032b5c(Work *, s32);
extern void func_80032ef4(Work *, s32, s32);
extern void func_8003331c(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80077adc(u32, void *);
extern void func_80077f30(s32, s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern S_c76b0 D_800c76b0;

void ovl31_80169c00(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8.w = 0x01000700;
        arg0->st.b.f06 = 1;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
    case 1:
        arg0->f28 += (arg0->f200 - arg0->f28) >> 1;
        arg0->f30 += (arg0->f204 - arg0->f30) >> 1;
        func_80032ef4(arg0, arg0->f1F6, 0x100);
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f1E8.b.b1 == 8) {
            arg0->st.b.f06 = 2;
            arg0->f66 = arg0->f1F6;
            func_80077adc(0x04010001, &arg0->f28);
        }
        break;
    case 2:
        D_800c76b0.f19AE6 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        D_800c76b0.f19AE6 -= 0x800;
        if (func_80089d54(arg0, arg1, arg2, 0x200)) {
            arg0->st.b.f06 = 3;
        }
        break;
    case 3:
        arg0->f1E8.w = 0x02000000;
        arg0->st.b.f06 = 4;
        arg0->f66 += 0x12C;
        arg0->f00 &= ~8;
    case 4:
        if (arg0->f1E8.b.b1 < 10) {
            u8 *p;
            vec.vx = 0x100 - ((func_80033604() & 0xFF) << 1);
            vec.vy = 0x100 - ((func_80033604() & 0xFF) << 1);
            vec.vz = 0x100 - ((func_80033604() & 0xFF) << 1);
            p = arg0->f234;
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) << 1) + 0x830), arg0->f66, p + 0x38, &vec);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f1E0 += arg0->f1E0 >> 1;
        arg0->st.b.f06 += func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032b5c(arg0, 0x800);
        if (arg0->f1E8.b.b1 == 3) {
            func_80077adc(0x04020001, &arg0->f28);
        }
        if (*arg0->f214 & 0x10000) {
            func_80077f30(2, 0, arg0);
            func_80052bd0(3, 0);
            func_80052c6c(6, 0xFA, 0);
        }
        break;
    case 5:
        arg0->st.b.f06 = 6;
        arg0->f1E8.w = 0x06000700;
    case 6:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10200)) {
            arg0->st.w = 0x01000000;
            arg0->f25C = 0;
            arg0->f26F &= 0x7F;
            D_800c76b0.f19A5C &= ~0x40;
        }
        break;
    }
}
