#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x1E];
    u16 f1E;
    u8 pad20[2];
    u16 f22;
    u8 pad24[2];
    u16 f26;
    u8 pad28[0x10];
    u8 f38[0xF9];
    u8 f131;
    u8 pad132[0x46];
} Part11;

typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 pad08[0x22];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x1AC];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0x2D];
    Part11 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x2C];
    Part11 *f29C;
    u8 pad2A0[0x16];
    u16 f2B6;
} Work11;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState;

extern void func_80032b5c(Work11 *, s32);
extern s16 func_80032d14(s16, s16, s16, s16);
extern s32 func_80033144(Work11 *, void *);
extern u32 func_80033604(void);
extern void func_80033680(Work11 *, s32, s32);
extern void func_80035b84(Work11 *);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80077d18(s32, Work11 *);
extern u32 func_80089d54(Work11 *, s32, s32, s32);
extern GameState D_800c76b0;
extern s32 D_800e1130;

void ovl11_8016ae0c(Work11 *arg0, s32 arg1, s32 arg2) {
    u8 tbl[2] = { 1, 2 };
    SVECTOR vec;
    s32 i;
    Part11 *p;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f25C |= 1;
        arg0->f26F |= 0x80;
        arg0->f1F4 = func_80032d14(arg0->f2A, arg0->f32, D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2);
        i = (func_80033604() & 3) + 1;
        if (arg0->f04.b.b1 != 0xC) {
            p = arg0->f234;
            vec.vx = 0;
            vec.vy = -300;
            vec.vz = 0;
            func_80037780(0x1FA0, arg0->f1F4, &p->f38, &vec);
            vec.vx = 0;
            vec.vy = -100;
            vec.vz = 0;
            func_80037780(0x17D0, arg0->f1F4, &p->f38, &vec);
            do {
                vec.vx = 0x100 - ((func_80033604() & 0xFF) << 1);
                vec.vy = 0x38 - ((func_80033604() & 0xFF) << 1);
                vec.vz = 0x100 - ((func_80033604() & 0xFF) << 1);
                func_80037780((((func_80033604() & 0xFF) << 2) + 0x600) | 0x09020000,
                              (s16)(arg0->f1F4 - (((func_80033604() & 0xFF) << 2) - 0x200)),
                              &p->f38, &vec);
            } while (--i);
        } else {
            p = arg0->f29C;
            arg0->f206 = p->f131;
            p = &arg0->f234[arg0->f206];
            func_80037780(0x17D0, arg0->f1F4, &p->f38, NULL);
        }
        arg0->f206 = ~func_80033144(arg0, &D_800e1130) & 1;
        arg0->f2B6 &= ~4;
        if (arg0->f206 != 0) {
            arg0->f2B6 |= 4;
        }
        arg0->f1E8.w = (tbl[arg0->f206] << 24) + 0x000F0F00;
        arg0->f04.b.b2 = 1;
        func_80077d18((func_80033604() & 1) ? 0xD : 0xB, arg0);
        func_80035b84(arg0);
        arg0->f1E0 = 0x190;
        arg0->f1E4 = 0;
    case 1:
        if (arg0->f04.b.b1 != 0xC) {
            if (arg0->f1E8.b.b1 >= arg0->f206 * 10 + 4 && arg0->f1E8.b.b1 <= arg0->f206 * 10 + 16) {
                if (arg0->f1E8.b.b1 & 1) {
                    p = &arg0->f234[8];
                    vec.vx = p->f1E;
                    vec.vy = p->f22 + 500;
                    vec.vz = p->f26;
                    p = arg0->f234;
                    func_80037780(((func_80033604() & 0xFF) << 3) + 0xFD0,
                                  (func_80033604() & 0xFF) << 4,
                                  &p->f38, &vec);
                }
            }
        }
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, arg0->f206 << 11);
        arg0->f1E0 -= 0x32;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        if (arg0->f1E0 == 0) {
            func_80033680(arg0, 0, 1);
        }
        break;
    case 2:
        arg0->f04.w = 0x07000000;
        break;
    }
}
