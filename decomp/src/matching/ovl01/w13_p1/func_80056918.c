typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x184A];
    u32 f19A5C;
    u8 pad19A60[0x2D4];
    u16 f19D34;
    u8 pad19D36[0x7758];
    u8 f2148E;
} GlobalC76B0;

typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08;
    u8 pad09[0x5D];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u16 f1AC;
    u8 pad1AE[0x32];
    s16 f1E0;
    u8 pad1E2[7];
    u8 f1E9;
    u8 pad1EA[3];
    s8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
} Obj56918;

typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 f08;
} Obj56918_B;

extern f32 func_80048060(f32);
extern s32 func_8004e438(s32);
extern void func_800551e0(void);
extern void func_80055234(void *, u8);
extern void func_80069854(void *, s32, s32);

extern GlobalC76B0 D_800c76b0;
extern s8 D_8010dc05;
extern s8 D_8010dc06;
extern s8 D_8010dc07;
extern s8 D_8010dc08;
extern s8 D_8010dc09;
extern s32 D_8010dd70;
extern s32 D_80112718;

void func_80056918(Obj56918 *arg0, u32 arg1, u32 arg2) {
    u8 sp[3] = { 56, 48, 24 };
    s32 mag;

    if (*((u8 *)arg0 + 6) == 0 || arg0->f1E9 == 0) {
        s32 hp = arg0->f1F2;
        s32 prev = arg0->f1ED;
        arg0->f1ED = 0;
        if (hp < 101) {
            arg0->f1ED = 1;
        }
        if (D_800c76b0.f19D34 != 0) {
            arg0->f1ED = 1;
        }
        if (hp < 21) {
            arg0->f1ED = 2;
        }
        if (prev != arg0->f1ED) {
            *((u8 *)arg0 + 6) = 0;
        }
    }

    if (D_800c76b0.f2148E < 2) {
        mag = D_800c76b0.f18211;
    } else {
        s32 x = D_800c76b0.f18210;
        f32 sq;
        mag = D_800c76b0.f18211;
        sq = (f32)(x * x + mag * mag);
        D_8010dd70 = (s32)(sq * func_80048060(sq));
        mag = D_8010dd70;
    }

    if ((!(arg1 & 0x200) && !(D_8010dc09 < mag)) || (!(arg1 & 1) && D_8010dc07 >= mag)) {
        s32 sx;
        func_800551e0();
        arg0->f04 = 0x01000000;
        sx = D_800c76b0.f18210;
        if ((arg1 & 0xA) || sx < D_8010dc06 || D_8010dc05 < sx) {
            arg0->f04 = 0x01040000;
        }
        if ((arg1 & 4) || mag < D_8010dc08) {
            arg0->f04 = 0x01030000;
        }
        if ((arg1 & 1) || D_8010dc07 < mag) {
            arg0->f04 = 0x01010000;
        }
    } else if (D_800c76b0.f19A5C & 0x2000) {
        arg0->f04 = 0x010A0000;
    } else {
        if (arg0->f1E0 >= 51) {
            if (arg1 & 2) {
                arg0->f66 += sp[arg0->f1ED];
            } else if (arg1 & 8) {
                arg0->f66 -= sp[arg0->f1ED];
            } else {
                func_80055234(arg0, sp[arg0->f1ED]);
            }
        }
        if ((arg1 & 0x80) || (arg2 & 0x80)) {
            if (arg0->f1AC & 0x10) {
                func_80069854(arg0, 0x1C2, D_80112718);
                return;
            }
            if (func_8004e438(*((u8 *)arg0 + 8) + 4) != 0) {
                return;
            }
            if (arg2 & 0x80) {
                D_800c76b0.f19A5C |= 0x200000;
            }
        }
        if ((arg1 & 0x100) && (arg0->f1AA & 0xFFF)) {
            arg0->f04 = 0x01050000;
        }
    }
}
