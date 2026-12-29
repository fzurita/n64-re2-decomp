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
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[0x8];
    s32 f70;
    u8 pad74[0x136];
    u16 f1AA;
    u8 pad1AC[0x36];
    s16 f1E2;
    u8 pad1E4[0x4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x84];
    s16 f270;
    u8 pad272[0x56];
    u16 f2C8;
    u8 pad2CA[0x4];
    u8 f2CE;
} Work;

typedef struct {
    u8 pad00[0x66];
    s16 f66;
} Player;

typedef struct {
    u8 pad[0x18288];
    Player *f18288;
} S_c76b0;

extern s32 func_80032d14(s32, s32, s32, s32);
extern s32 func_80036be4(Work *, s32, s32, s32);
extern void func_80036dc4(Work *, s32, s32, s32);
extern void func_80036e70(Work *);
extern void func_8008383c(s32, s32, SVECTOR *, SVECTOR *);
extern void func_8008a994(Work *, s32, s32, s32);
extern void ovl14_801629c0(Work *);
extern S_c76b0 D_800c76b0;
extern SVECTOR ovl14_D_8016877c;

void ovl14_80166428(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8.b.b1 = 0;
        func_80036dc4(arg0, 3, 0, 0);
        if (arg0->f270 != 0) {
            arg0->f270 = 0;
            arg0->f1E2 = 0;
            arg0->f1AA &= 0xBFFF;
            arg0->st.b.f06++;
        }
        break;
    case 1:
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        arg0->st.b.f06 += func_80036be4(arg0, 0x12, 0, 0);
        break;
    case 2:
        vec = ovl14_D_8016877c;
        arg0->f2C += 0xA8C;
        func_8008383c(arg0->f66, arg0->f70, &vec, &vec);
        D_800c76b0.f18288->f66 = (func_80032d14(0, 0, vec.vx, vec.vz) + 0x100) & 0xC00;
        func_80036e70(arg0);
        arg0->f1E8.w = 0x13000000;
        arg0->st.b.f06++;
    case 3:
        arg0->f1E8.b.b1 = 0;
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        func_8008a994(arg0, arg1, arg2, 0x100);
        if (arg0->f2C + arg0->f1E2 + 0x48 >= 0) {
            arg0->f2CE = 3;
            ovl14_801629c0(arg0);
            arg0->f1E8.b.b0 = 0;
            arg0->f00 &= ~8;
            arg0->st.b.f06++;
        }
        break;
    case 4:
        arg0->f2C = 0;
        arg0->st.b.f06 += func_80036be4(arg0, 0x13, 0, 0);
        break;
    case 5:
        func_80036dc4(arg0, 3, 3, 0);
        arg0->f2CE = 4;
        arg0->f2C8 |= 2;
        if (arg0->f270 != 0) {
            arg0->st.w = 0x010E0000;
        }
        break;
    }
}
