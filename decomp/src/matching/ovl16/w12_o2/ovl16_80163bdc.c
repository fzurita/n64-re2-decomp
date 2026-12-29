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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad00[0x4E];
    u16 f4E;
    u16 f50;
    u16 f52;
    u16 f54;
    u16 f56;
    u8 pad58[0x120];
} Part;

typedef struct Work Work;
struct Work {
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
    u8 pad34[0x1B4];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x18];
    Work *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x34];
    Work *f2C4;
    u16 f2C8;
    s8 f2CA;
    u8 pad2CB[3];
    s8 f2CE;
};

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s16 func_80032e74(Work *, s32, s32, s32);
extern s32 func_80033144(Work *, Work *);
extern void func_800334c8(Work *, s32, s32, s32);
extern s32 func_80036be4(Work *, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern s32 func_8008a994(Work *, s32, s32, s32);
extern Work D_800e1130;
extern s32 D_800e9028;

void ovl16_80163bdc(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    Part *part = &arg0->f234[13];

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b3 = 0;
        if (!(arg0->f2C8 & 2)) {
            arg0->f04.b.b2 += func_80036be4(arg0, 6, 0xF, 0);
            break;
        }
        arg0->f04.b.b2++;
    case 1:
        arg0->f1E8 = 0x0F000300;
        arg0->f2CE = 4;
        arg0->f1F4 = 0;
        arg0->f2C8 |= 2;
        arg0->f04.b.b2++;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032dbc(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 8);
        if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f04.w = 0x010F0000;
        }
        func_80032b5c(arg0, 0);
        {
            u8 t = arg0->f04.b.b3++;
            Work *tgt = arg0->f2C4;
            if (tgt->f26F == 0 && arg0->f1F4 == 0 && (u8)(t - 1) < 5 &&
                func_80032e74(arg0, tgt->f28, tgt->f30, 0x154) == 0 &&
                arg0->f28C < 0xAF0U) {
                if (arg0->f2C4->f1F2 >= 0) {
                    arg0->f2C4->f250 = arg0;
                    arg0->f2C4->f04.w = 0x02000000;
                    arg0->f2C4->f04.b.b1 += func_80033144(arg0, &D_800e1130);
                    sv.vx = part->f4E;
                    sv.vy = part->f52 + 0xC8;
                    sv.vz = part->f56;
                    func_80037780(0x2400, 0, &D_800e9028, &sv);
                    func_80052bd0(5, 0);
                    func_80052d10(0xB, 0xC8, 0x28, 3);
                    if (func_80059e00(0xF, 0) & 2) {
                        D_800e1130.f04.w = 0x03000000;
                    }
                    arg0->f2CA = 0x28;
                    arg0->f1F4 = 1;
                }
            }
        }
        break;
    }
}
