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
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u16 h0, h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x1B0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0xBB];
    u16 f2C2;
    u8 pad2C4[4];
    s32 f2C8;
    u8 pad2CC;
    u8 f2CD;
    u8 pad2CE[4];
    s8 f2D2;
} Work;

typedef struct {
    u8 pad00[0x19A78];
    u16 f19A78;
} GState;

extern u32 func_80033604(void);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl17_80166c70(Work *, s16);
extern void ovl17_80166cbc(Work *, s32, s32, s32);
extern void ovl17_80167938(Work *);
extern GState D_800c76b0;
extern s16 ovl17_D_80167e5c[];

void ovl17_80163d6c(Work *arg0, s32 arg1, s32 arg2) {
    s32 v;
    u16 av;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        if (arg0->f2CD == 0) {
            s16 *tbl = ovl17_D_80167e5c;
            arg0->f1F6 = tbl[func_80033604() & 7];
        } else {
            arg0->f1F6 = 0x40;
        }
        arg0->f2D2 = 1;
    case 1:
        arg0->f04.b.b2 = 2;
        if (arg0->f2CD == 0) {
            arg0->f206 = (func_80033604() & 0xF) + 0xF;
        } else {
            arg0->f206 = -1;
        }
        v = arg0->f1F6;
        if (v < 0) {
            v = -v;
        }
        if (v == 0x20) {
            arg0->f1E8 = 0x02000300;
        } else {
            arg0->f1E8 = 0x01000300;
        }
    case 2:
        ovl17_80166c70(arg0, arg0->f1F6);
        v = arg0->f1F6;
        if (v < 0) {
            v = -v;
        }
        {
            u16 ang = arg0->f2C2;
            s32 off;
            av = v;
            off = av - 0x800;
            if ((((ang & 0xFFF) + off) & 0xFFF) <= av * 2) {
                if (D_800c76b0.f19A78 & 0x20) {
                    arg0->f04.b.b2 = 4;
                    arg0->f1E8 = 0x300;
                } else {
                    arg0->f04.b.b2 = 5;
                }
            }
        }
        if (--arg0->f206 == 0) {
            arg0->f04.b.b2 = 3;
            arg0->f206 = (func_80033604() & 0xF) + 0xF;
            arg0->f1E8 = 0x300;
        }
        break;
    case 3:
        if (--arg0->f206 == 0) {
            arg0->f04.b.b2 = 1;
        }
        break;
    case 4:
        if (D_800c76b0.f19A78 & 0x20) {
            break;
        }
    case 5:
        arg0->f04.b.b2 = 6;
        arg0->f2C2 = 0x800;
        arg0->f2D2 = 1;
        D_800c76b0.f19A78 |= 0x20;
        arg0->f1E0 = 0x64;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1E8 = 0x02000300;
        break;
    case 6:
        ovl17_80166cbc(arg0, 0, 0, 0);
        if (arg0->f2C <= arg0->f2C8) {
            arg0->f2C = arg0->f2C8;
            arg0->f04.b.b1 = 5;
            arg0->f04.h.h2 = 0;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x400);
    ovl17_80167938(arg0);
}
