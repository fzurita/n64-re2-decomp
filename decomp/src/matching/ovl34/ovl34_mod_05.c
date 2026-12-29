/* Merged Pure-C TU: ovl34/ovl34_mod_05 (8 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x1BC];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;
typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
} GState;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1D8];
    s16 f1E0;
    u16 pad1E2;
    s16 f1E4;
    u16 pad1E6;
    s32 f1E8;
    u8 pad1EC[0x70];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u6;

extern s32 ovl34_D_80162b14;
extern GState D_800c76b0;
extern s32 ovl34_D_80162b1c;

extern void func_800334c8(Work *, s32, s32, s32);
extern void func_80077adc(s32, void *);

void ovl34_80162244(void) {

}

void ovl34_8016224c(void *arg0) {
    ((s32 (*)()) (&ovl34_D_80162b14)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl34_80162280(void) {

}

void ovl34_80162288(void) {

}

void ovl34_80162290(void *arg0) {
    ((s32 (*)()) (&ovl34_D_80162b14)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl34_801622c4(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work *, s32);
    extern s32 func_80089d54(Work *, s32, s32, s32);

    switch (((u8 *)arg0)[6]) {
    case 0:
        ((u8 *)arg0)[6] = 1;
        arg0->f1E8 = (((u8 *)arg0)[5] << 24) + 0x300;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
        if (((u8 *)arg0)[5] == 0) {
            func_80077adc(0x04000001, &arg0->f28);
        } else {
            func_80077adc(0x04010001, &arg0->f28);
        }
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f04 = 0x01000000;
            arg0->f25C = 0;
            arg0->f26F &= ~0x80;
            D_800c76b0.f19A5C &= ~0x40;
        }
        func_80032b5c(arg0, 0);
        break;
    }
}

void ovl34_801623f0(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u6 *, s32);
    extern s32 func_80089d54(Work_u6 *, s32, s32, s32);

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x01060300;
        arg0->f04.b.b2 = 1;
        arg0->f1E0 = 0x320;
        arg0->f1E4 = 0;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
    case 1:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 0x96;
        if (arg0->f1E0 < 0x12C) {
            arg0->f1E0 = 0x12C;
        }
        break;
    case 2:
        arg0->f1E8 = 0x02000300;
        arg0->f04.b.b2 = 3;
    case 3:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 0x14;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        arg0->f04.w = 0x01000000;
        arg0->f25C = 1;
        arg0->f26F &= ~0x80;
        D_800c76b0.f19A5C &= ~0x40;
        break;
    }
    func_80032b5c(arg0, 0x800);
}

void ovl34_80162568(void *arg0) {
    ((s32 (*)()) (&ovl34_D_80162b1c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}
