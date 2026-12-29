typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08[3];
} Ovl21Tbl;

typedef struct {
    u8 pad0[0x19AAA];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
    u8 pad19AB4[0x200];
    u8 *f19CB4;
} GlobalC76B0;

extern s32 func_80032b5c();
extern s16 func_80032d14();
extern void func_80036e70();
extern s32 func_80040e58();
extern s32 func_800424ec();
extern s32 func_80069f1c();
extern s32 func_80077d18();
extern void func_800837d0();
extern s32 ovl21_801634c8();
extern GlobalC76B0 D_800c76b0;
extern s32 D_80112710;
extern Ovl21Tbl ovl21_D_8016393c[];
extern u32 ovl21_D_80163b00;

typedef struct {
    s16 x, y, z, pad;
} SVECTOR;

extern const SVECTOR ovl21_D_801637c0;

void ovl21_80162d54(u8 *arg0) {
    SVECTOR sv;
    MATRIX m0;
    MATRIX m1;
    s32 pad[4];
    u8 *parts;

    parts = *(u8 **)(arg0 + 0x234);
    sv = ovl21_D_801637c0;
    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        Ovl21Tbl *tbl = &ovl21_D_8016393c[*(u8 *)(arg0 + 0x2C2)];
        u8 *p;
        s16 ang;
        *(u32 *)arg0 &= 0xFEFFFFFF;
        p = D_800c76b0.f19CB4;
        func_80040e58(tbl->f08, &m0);
        m0.t[0] = tbl->f02;
        m0.t[1] = tbl->f04;
        m0.t[2] = tbl->f06;
        func_800424ec(p + tbl->f00 * 0x178 + 0x38, &m0, &m1);
        *(s32 *)(arg0 + 0x28) = m1.t[0];
        *(s32 *)(arg0 + 0x2C) = m1.t[1];
        *(s32 *)(arg0 + 0x30) = m1.t[2];
        ang = func_80032d14(D_800c76b0.f19AAA, D_800c76b0.f19AB2, *(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32));
        *(s16 *)(arg0 + 0x1E0) = 0x32;
        *(s16 *)(arg0 + 0x1E4) = 0;
        func_800837d0(ang, arg0 + 0x1E0, arg0 + 0x1E0);
        *(s16 *)(arg0 + 0x64) = 0;
        *(s16 *)(arg0 + 0x66) = 0;
        *(s16 *)(arg0 + 0x68) = 0;
        *(u8 **)(arg0 + 0x70) = arg0 + 0x1B8;
        func_80036e70(arg0);
        *(u16 *)(arg0 + 0x1F4) = 0;
        *(u16 *)(arg0 + 0x1E2) = 0x14;
        *(u8 *)(arg0 + 6) += 1;
    }
    case 1: {
        s32 diff;
        s16 flr;
        func_80032b5c(arg0, 0);
        *(u16 *)(arg0 + 0x1F4) += 2;
        *(s16 *)(arg0 + 0x1E2) += *(u16 *)(arg0 + 0x1F4);
        *(s32 *)(arg0 + 0x2C) += *(s16 *)(arg0 + 0x1E2);
        diff = *(s16 *)(arg0 + 0x1DC) - 0xC00;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff > 0x10) {
            if (*(s16 *)(arg0 + 0x1DC) >= 0xC00) {
                *(s16 *)(arg0 + 0x1DC) += 0x10;
            } else {
                *(s16 *)(arg0 + 0x1DC) -= 0x10;
            }
            func_80040e58(arg0 + 0x1D8, *(void **)(arg0 + 0x70));
        }
        flr = func_80069f1c(arg0 + 0x28, 1, 0x400, 0);
        if (D_80112710 < flr) {
            flr = D_80112710;
        }
        if (*(s32 *)(arg0 + 0x2C) >= flr) {
            func_80077d18(1, arg0);
            *(s32 *)(arg0 + 0x2C) = flr;
            ovl21_801634c8(arg0);
            *(s32 *)(parts + 0x2F0) = 0;
            *(s32 *)(parts + 0x468) = 0;
            *(u16 *)(arg0 + 0x2BA) &= 0xFFFE;
            ovl21_D_80163b00 &= ~(1 << *(u8 *)(arg0 + 0x2C2));
            *(s32 *)(arg0 + 4) = 0x01000000;
        }
        break;
    }
    }
}
