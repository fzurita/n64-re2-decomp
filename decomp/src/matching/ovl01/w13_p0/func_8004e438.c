typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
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
    s32 x;
    s32 y;
    s32 z;
} VECTOR;

typedef struct {
    s32 f00;
    u8 pad04[0x364];
} Omodel368;

typedef struct {
    u8 pad0[5];
    s8 f05;
    s8 f06;
    s8 f07;
    u8 pad08;
    u8 f09;
    u8 pad0A[0x1E];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0xCE];
    u16 f136;
    u8 pad138[0x6A];
    u8 f1A2;
    u8 pad1A3[0xDD];
    Omodel368 *f280;
} Player800e1130;

typedef struct {
    u8 pad0[0x20F48];
    Omodel368 *f20F48;
} G800c76b0;

extern Omodel368 *func_8004eccc(Player800e1130 *);
extern s32 func_8004f774(VECTOR *, Omodel368 *, s32, s32);
extern s32 func_8004f814(VECTOR *, Player800e1130 *);
extern s32 func_800667d4(VECTOR *, s32, s32, s32);
extern s32 func_80069f1c(VECTOR *, s32, s32, s32);
extern void func_800837d0(s16, SVECTOR *, SVECTOR *);
extern G800c76b0 D_800c76b0;
extern Player800e1130 D_800e1130;
extern Omodel368 D_800e18f8[];
extern s16 D_8010ba00[];
extern s16 D_8010ba28[];
extern s32 D_8011270c;
extern s32 D_80112710;

s32 func_8004e438(s32 arg0) {
    SVECTOR sv;
    VECTOR pos;
    s16 rot;
    s32 res;
    Omodel368 *om;
    Omodel368 *om2;
    s32 flg;
    s32 h;
    Player800e1130 *pl = &D_800e1130;

    rot = (pl->f66 + 0x200) & ~0x3FF;
    if (pl->f1A2 < 0x1F) {
        sv.vx = D_8010ba00[arg0];
        sv.vz = 0;
        func_800837d0(rot, &sv, &sv);
        pos.x = sv.vx + pl->f28;
        pos.y = pl->f2C - 0x708;
        pos.z = sv.vz + pl->f30;
        res = func_800667d4(&pos, 0, 1 << pl->f1A2, 0x8000);
        om = func_8004eccc(pl);
        if ((res & 2) || om != NULL) {
            if (pos.y >= (s16)func_80069f1c(&pos, pl->f136, 0x8000, 0)) {
                if (!(D_8011270c & 1)) {
                    if (func_8004f814(&pos, pl) == 0) {
                        if (om != NULL) {
                            pl->f280 = om;
                        } else {
                            pl->f280 = NULL;
                        }
                        pl->f05 = 8;
                        pl->f07 = 0;
                        pl->f06 = 0;
                        return 1;
                    }
                }
            }
        }
    }
    sv.vx = D_8010ba28[arg0];
    sv.vz = 0;
    func_800837d0(rot, &sv, &sv);
    pos.x = sv.vx + pl->f28;
    pos.z = sv.vz + pl->f30;
    pos.y = pl->f2C;
    h = func_80069f1c(&pos, pl->f136, pl->f09 << 8, 0);
    pos.y = h;
    if (D_80112710 < pos.y) {
        pos.y = D_80112710;
    }
    flg = func_800667d4(&pos, 0, 1 << pl->f1A2, pl->f09 << 8) & 4;
    if (pos.y > pl->f2C) {
        if (flg != 0 || pl->f280 != NULL) {
            for (om2 = D_800e18f8; om2 < D_800c76b0.f20F48; om2++) {
                if (om2->f00 & 1) {
                    if (!(om2->f00 & 2) && om2 != pl->f280) {
                        if (func_8004f774(&pos, om2, pl->f136, 1) != 0) {
                            return 0;
                        }
                        {
                            s16 saved_y = pos.y;
                            pos.y = pl->f2C;
                            if (func_8004f774(&pos, om2, pl->f136, 1) != 0) {
                                return 0;
                            }
                            pos.y = saved_y;
                        }
                    }
                }
            }
            if (func_8004f814(&pos, pl) == 0) {
                if (pl->f280 != NULL) {
                    pl->f280 = NULL;
                }
                pl->f05 = 8;
                pl->f06 = 2;
                pl->f07 = 0;
                return 1;
            }
        }
    }
    return 0;
}
