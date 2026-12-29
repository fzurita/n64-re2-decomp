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
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x68];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
} GState;

typedef struct {
    u8 pad00[4];
    s32 f04;
} Player;

typedef struct {
    u8 pad00[0x11EE];
    s16 f11EE;
    u8 pad11F0[2];
    s16 f11F2;
    u8 pad11F4[2];
    s16 f11F6;
} Parts;

typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x1E1];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Parts *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x2C];
    u32 f28C;
    u8 pad290[0x28];
    s16 f2B8;
    s16 f2BA;
    u8 pad2BC[0xD];
    s8 f2C9;
} Work;

extern void func_80032dbc(Work *, s32, s32, s32);
extern void func_80036b84(Work *, s32, s32, s32);
extern s32 func_80036c68(Work *, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 ovl22_80161e10(Work *, s32, s32, s32, s32);
extern void ovl22_80162114(s32);
extern s32 ovl22_801621c4(Work *);
extern void ovl22_8016227c(Work *, SVECTOR *, s32);
extern GState D_800c76b0;
extern Player D_800e1130;
extern s32 D_800e9028;

void ovl22_80163a38(Work *arg0) {
    Parts *parts = arg0->f234;
    Player *pl = &D_800e1130;
    SVECTOR sv1;
    SVECTOR sv2;
    s16 ang;

    switch (arg0->f06) {
    case 0:
        arg0->f06 = 1;
        arg0->f1F4 = 0;
    case 1:
        ang = ovl22_801621c4(arg0);
        if ((u32)(arg0->f1E9 - 1) < 0x33U) {
            s32 a = ang;
            if (a < 0) {
                a = -a;
            }
            if (a >= 0x353 || arg0->f28C > 0x1068U) {
                arg0->f06 = 3;
                arg0->f2C9 = 0x1E;
                *(s32 *)&arg0->f04 = 0x01010000;
                return;
            }
        }
        arg0->f06 += func_80036c68(arg0, 2, 0xF, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 4);
        sv1.vx = arg0->f2B8;
        sv1.vz = arg0->f2BA;
        if (ovl22_80161e10(arg0, 0xC, 0x38, 0x3B, 0x352) != 0) {
            func_80077d18(2, arg0);
            func_80052bd0(3, 0);
            func_80052c6c(8, 0xFF, 0);
            func_80052d10(4, 0xFF, 0x28, 8);
            ovl22_8016227c(arg0, &sv1, 0xC);
            sv2.vx = parts->f11EE;
            sv2.vy = parts->f11F2;
            sv2.vz = parts->f11F6;
            if (sv2.vy < arg0->f25E - 3000) {
                sv2.vy = arg0->f25E - 3000;
            }
            func_80037780(0x2400, 0, &D_800e9028, &sv2);
            ovl22_80162114(0x32);
            if (D_800c76b0.f19C72 < 0) {
                D_800c76b0.f19C72 = -1;
                pl->f04 = 0x05020000;
                D_800c76b0.f19A3C |= 0x04000100;
                *(s32 *)&arg0->f04 = 0x01100000;
            }
        }
        break;
    case 3:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 4);
        arg0->f1E9 = 0;
        func_80036b84(arg0, 2, 0xF, 0);
        if (--arg0->f1F4 == 0) {
            *(s32 *)&arg0->f04 = 0x01010000;
        }
        break;
    case 2:
        *(s32 *)&arg0->f04 = 0x01010000;
        break;
    }
}
