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

typedef struct {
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
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    s16 f260;
    s16 f262;
    u8 pad264[0x50];
    u8 f2B4;
    u8 f2B5;
    u8 pad2B6[3];
    s8 f2B9;
    u8 pad2BA[3];
    s8 f2BD;
} Work;

typedef struct {
    u8 pad00[0x19C72];
    s16 f19C72;
} GState;

extern void func_80032bd8(Work *, s32, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl13_80165c68(Work *, s32);
extern GState D_800c76b0;

void ovl13_801631dc(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x03000700;
        arg0->f1E0 = 0x32;
        arg0->f1E2 = 0x78;
        arg0->f2B9 = 0;
        arg0->f2B5 = 0;
        arg0->f04.b.b2 = 1;
    case 1:
        if (--arg0->f2B5 == 0xFF) {
            if (func_80033604() & 1) {
                func_80077d18(1, arg0);
            }
            arg0->f2B5 = 0xF;
        }
        sv.vx = arg0->f28;
        sv.vy = arg0->f2C;
        sv.vz = arg0->f30;
        func_80032bd8(arg0, 0, 0);
        {
            s32 y = arg0->f25E - 0xFA;
            if (arg0->f2C - y >= -0x12B) {
                arg0->f04.b.b2 = 2;
            }
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        arg0->f1E8 = 0x0A000700;
        if (func_80033604() & 1) {
            func_80077d18(1, arg0);
        }
        arg0->f1E0 = 0x32;
        arg0->f1E2 = 0xF;
        arg0->f2B5 = 0xF;
        arg0->f2B4 = 3;
        arg0->f04.b.b2 = 5;
        goto lbl_5;
    case 3:
        if (func_80033604() & 1) {
            func_80077d18(1, arg0);
        }
        arg0->f2B5 = 5;
        arg0->f2B4 = 4;
        arg0->f04.b.b2 = 5;
        goto lbl_5;
    case 4:
        arg0->f1E0 = 0xA;
        arg0->f2B5 = 0xFF;
        arg0->f1E2 = 0;
        arg0->f04.b.b2 = 5;
        arg0->f2C = arg0->f25E - 0xFA;
    case 5:
    lbl_5:
        if (--arg0->f2B5 == 0) {
            arg0->f04.b.b2 = arg0->f2B4;
        }
        sv.vx = arg0->f28;
        sv.vy = arg0->f2C;
        sv.vz = arg0->f30;
        func_80032bd8(arg0, 0, 0);
        if (arg0->f2C > arg0->f25E - 0xFA) {
            arg0->f2C = arg0->f25E - 0xFA;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f1E0 = 0xA;
            arg0->f04.b.b2 = 6;
            arg0->f1E8 = 0x08000700;
        }
        break;
    case 6:
        func_80032dbc(arg0, arg0->f260, arg0->f262, 0x60);
        func_80032bd8(arg0, 0, 0);
        arg0->f2C = arg0->f25E - 0xFA;
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            if (D_800c76b0.f19C72 < 0 && arg0->f2BD <= 0) {
                ovl13_80165c68(arg0, 0);
            } else {
                arg0->f1F4 = (func_80033604() & 0xFF) * 2;
                ovl13_80165c68(arg0, 2);
            }
        }
        break;
    }
}
