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
    u8 pad00[0x1656];
    s16 f1656;
    u8 pad1658[2];
    s16 f165A;
    u8 pad165C[2];
    s16 f165E;
} Parts;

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
    u8 pad34[0x1B4];
    s8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Parts *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x58];
    u16 f2B8;
    u16 f2BA;
    u8 pad2BC[4];
    u16 f2C0;
} Work;

extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80036c68(Work *, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 ovl22_80161e10(Work *, s32, s32, s32, s32);
extern void ovl22_80162114(s32);
extern void ovl22_80162228(Work *);
extern Work D_800e1130;
extern s32 D_800e9028;

void ovl22_80164200(Work *arg0) {
    SVECTOR sv2;
    SVECTOR sv;
    Parts *parts = arg0->f234;
    Work *pl = &D_800e1130;
    s16 vy;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f04.b.b2++;
    case 1:
        if (func_80036c68(arg0, 0xF, 0xF, 0) != 0) {
            arg0->f04.w = 0x01010000;
        }
        func_80032dbc(arg0, pl->f28, pl->f30, 8);
        sv2.vx = arg0->f2B8;
        sv2.vz = arg0->f2BA;
        if (ovl22_80161e10(arg0, 0xF, 0xE, 0x13, 0x3B6) != 0) {
            func_80077d18(2, arg0);
            func_80032dbc(pl, arg0->f28, arg0->f30, 0x100);
            do {
                s32 vy32;
                sv.vx = parts->f1656;
                vy = parts->f165A;
                sv.vy = vy;
                vy32 = vy;
                sv.vz = parts->f165E;
                pl->f04.w = 0x02000000;
                if (vy32 < arg0->f25E - 0xBB8) {
                    sv.vy = arg0->f25E - 0xBB8;
                }
            } while (0);
            func_80037780(0x2400, 0, &D_800e9028, &sv);
            func_80052bd0(3, 0);
            func_80052c6c(8, 0xDC, 0);
            func_80052d10(6, 0xDC, 0x28, 8);
            ovl22_80162114(0xA);
            arg0->f2C0 |= 0x20;
        }
        break;
    case 2:
        arg0->f1E8 = 0xF;
        if (func_80036c68(arg0, 0xF, 0, 1) != 0) {
            arg0->f04.w = 0x01010000;
        }
        func_80032dbc(arg0, pl->f28, pl->f30, 8);
        if (arg0->f1E9 == 0x16) {
            func_80077d18(2, arg0);
            func_80032dbc(pl, arg0->f28, arg0->f30, 0x100);
            ovl22_80162228(arg0);
            sv.vx = parts->f1656;
            sv.vy = parts->f165A;
            sv.vz = parts->f165E;
            func_80037780(0x2400, 0, &D_800e9028, &sv);
            func_80052bd0(3, 0);
            func_80052d10(0xC, 0xA0, 0x28, 0);
            ovl22_80162114(0xA);
        }
        break;
    }
}
