typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 f08;
    u8 pad09[0x5D];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u16 f1AC;
    u8 pad1AE[0x3B];
    u8 f1E9;
    u8 pad1EA[3];
    s8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
} Player56380;

typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x184A];
    s32 f19A5C;
    u8 pad19A60[0x2D4];
    u16 f19D34;
    u8 pad19D36[0x7758];
    u8 f2148E;
} G800c76b0;

typedef struct {
    u8 v[3];
} Tbl3;

extern f32 func_80048060(f32);
extern s32 func_8004e438(s32);
extern void func_800551e0(void);
extern void func_80055234(Player56380 *, u8);
extern void func_80069854(Player56380 *, s32, s32);
extern Tbl3 D_800b8f68;
extern G800c76b0 D_800c76b0;
extern s8 D_8010dc05;
extern s8 D_8010dc06;
extern s8 D_8010dc07;
extern s8 D_8010dc08;
extern s8 D_8010dc09;
extern s32 D_8010dd70;
extern s32 D_80112718;

void func_80056380(Player56380 *arg0, u32 arg1, u32 arg2) {
    Tbl3 tbl = D_800b8f68;
    s32 joy_y;

    if (((u8 *)arg0)[6] == 0 || arg0->f1E9 == 0) {
        s32 hp = arg0->f1F2;
        s32 prev = arg0->f1ED;
        arg0->f1ED = 0;
        if (hp <= 100) {
            arg0->f1ED = 1;
        }
        if (D_800c76b0.f19D34 != 0) {
            arg0->f1ED = 1;
        }
        if (hp <= 20) {
            arg0->f1ED = 2;
        }
        if (prev != arg0->f1ED) {
            ((u8 *)arg0)[6] = 0;
        }
    }
    if (D_800c76b0.f2148E < 2) {
        joy_y = D_800c76b0.f18211;
    } else {
        s32 x = D_800c76b0.f18210;
        s32 xx = x * x;
        f32 f;
        joy_y = D_800c76b0.f18211;
        f = (f32)(xx + joy_y * joy_y);
        D_8010dd70 = (s32)(f * func_80048060(f));
        joy_y = D_8010dd70;
    }
    if (!(arg1 & 1) && !(D_8010dc07 < joy_y)) {
        s32 joy_x;
        func_800551e0();
        arg0->f04 = 0x01000000;
        joy_x = D_800c76b0.f18210;
        if ((arg1 & 0xA) || (joy_x < D_8010dc06) || (D_8010dc05 < joy_x)) {
            arg0->f04 = 0x01040000;
        }
        if ((arg1 & 4) || (joy_y < D_8010dc08)) {
            arg0->f04 = 0x01030000;
        }
    } else {
        if (arg1 & 2) {
            arg0->f66 += tbl.v[arg0->f1ED];
        } else if (arg1 & 8) {
            arg0->f66 -= tbl.v[arg0->f1ED];
        } else {
            func_80055234(arg0, tbl.v[arg0->f1ED]);
        }
        if ((arg1 & 0x200) || (D_8010dc09 < joy_y)) {
            if (!(D_800c76b0.f19A5C & 0x2000)) {
                arg0->f04 = 0x01020000;
            }
        }
        if (D_800c76b0.f19A5C & 0x2000) {
            arg0->f04 = 0x010A0000;
        }
        if ((arg1 & 0x80) || (arg2 & 0x80)) {
            if (arg0->f1AC & 0x10) {
                func_80069854(arg0, 0x1C2, D_80112718);
                return;
            }
            if (func_8004e438(arg0->f08 + 4) != 0) {
                return;
            }
            if (arg2 & 0x80) {
                D_800c76b0.f19A5C |= 0x200000;
            }
        }
        if (arg1 & 0x100) {
            if (arg0->f1AA & 0xFFF) {
                arg0->f04 = 0x01050000;
            }
        }
    }
}
