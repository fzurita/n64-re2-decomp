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
    u8 a[3];
} Byte3;

typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x5E];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x41];
    s8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
} Obj56f70;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x1E2];
    u8 f1E9;
} Obj56f70_b;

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

extern f32 func_80048060(f32);
extern void func_800551e0(void);
extern void func_80055234(void *, u32);
extern Byte3 D_800b8f70;
extern GlobalC76B0 D_800c76b0;
extern s8 D_8010dc05;
extern s8 D_8010dc06;
extern s8 D_8010dc07;
extern s8 D_8010dc08;
extern s32 D_8010dd70;

void func_80056f70(Obj56f70 *arg0, u32 arg1, u32 arg2) {
    Byte3 tbl;
    s32 stick_y;

    tbl = D_800b8f70;
    if (((Obj56f70_b *)arg0)->f06 == 0 || ((Obj56f70_b *)arg0)->f1E9 == 0) {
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
            ((Obj56f70_b *)arg0)->f06 = 0;
        }
    }
    if (D_800c76b0.f2148E < 2) {
        stick_y = D_800c76b0.f18211;
    } else {
        s32 x = D_800c76b0.f18210;
        s32 xx = x * x;
        f32 f;
        stick_y = D_800c76b0.f18211;
        f = (f32)(xx + stick_y * stick_y);
        D_8010dd70 = (s32)(f * func_80048060(f));
        stick_y = D_8010dd70;
    }
    if (!(arg1 & 4) && !(stick_y < D_8010dc08)) {
        func_800551e0();
        arg0->f04 = 0x01000000;
        {
            s32 sx = D_800c76b0.f18210;
            if ((arg1 & 0xA) || sx < D_8010dc06 || D_8010dc05 < sx) {
                arg0->f04 = 0x01040000;
            }
        }
        if ((arg1 & 1) || D_8010dc07 < stick_y) {
            arg0->f04 = 0x01010000;
        }
    } else {
        if (arg1 & 2) {
            arg0->f66 += tbl.a[arg0->f1ED];
        } else if (arg1 & 8) {
            arg0->f66 -= tbl.a[arg0->f1ED];
        } else {
            func_80055234(arg0, tbl.a[arg0->f1ED]);
        }
        if (arg2 & 0x80) {
            D_800c76b0.f19A5C |= 0x200000;
        }
        if ((arg1 & 0x100) && (arg0->f1AA & 0xFFF)) {
            arg0->f04 = 0x01050000;
        }
    }
}
