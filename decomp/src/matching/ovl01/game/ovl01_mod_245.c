/* Merged Pure-C TU: ovl01/game/ovl01_mod_245 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x215F8];
    s16 f215F8;
} S_800c76b0;
typedef struct {
    u8 pad0[0x25C];
    u16 f25C;
    u8 pad25E[0x17FE];
    u32 f1A5C;
} S_800df6b0;
typedef struct {
    u8 pad0[0x96];
    s16 f96;
} S_800e9174;
typedef struct {
    u8 b[5];
} Blk5;
typedef struct {
    s32 w[5];
    s32 f_0x14;
    s32 f_0x18;
} Img28;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8;
    s32 f_0xC;
    s32 f_0x10;
} S_80132628;
typedef struct {
    u8 pad_0[1];
    s8 f_0x1;
    u8 pad_2[2];
    s16 f_0x4;
    s16 f_0x6;
} S_80119ee4;
typedef struct {
    u8 pad_0[0x18284];
    u8 *f_0x18284;
    u8 pad_18288[0x19A3C - 0x18288];
    s32 f_0x19A3C;
    u8 pad_19A40[0x19A5C - 0x19A40];
    s32 f_0x19A5C;
    u8 pad_19A60[0x19A74 - 0x19A60];
    u8 f_0x19A74;
    s8 f_0x19A75;
    u8 pad_19A76[0x2148B - 0x19A76];
    u8 f_0x2148B;
} S_800c76b0_u2;
typedef struct {
    u16 f0, f2, f4, f6, f8, fA, fC, fE, f10, f12;
} S_80132614;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} S_800c76b0_u1;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
    u8 pad12[0x82];
    s16 f94;
    s16 f96;
} S_800e9174_u1;
typedef struct {
    u8 pad[0x10];
    s16 f10;
    s16 f12;
    u8 pad2[0x18];
} Entry2C;
typedef struct {
    u8 pad[0x14];
    s32 f_14;
    u8 pad2[4];
} Img28_u1;
typedef struct {
    u8 pad[0x19A3C];
    s32 f_19A3C;
    u8 pad2[0x19A5C - 0x19A40];
    s32 f_19A5C;
} S_800c76b0_u4;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
} GlobalC76B0;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    s32 f04;
    s32 f08;
} Item9e584;
typedef struct {
    u16 f00;
    u16 f02;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
} Spr9e584;
typedef struct {
    union {
        s32 col;
        struct {
            u8 r, g, b, code;
        } c;
    } u0;
    s16 x0, y0;
    u8 u0_, v0;
    s16 clut;
    s16 x1, y1;
    u8 u1, v1;
    s16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad26;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad34;
    void *tex;
} Poly9e584;
typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
    u8 pad18208[0x330];
    u8 f18538;
} Global9e584;

extern S_800df6b0 D_800df6b0;
extern void (*D_801321d0[])(void);
extern void (*D_801321e0[])(void);
extern u8 D_80132728;
extern u8 D_80132729;
extern u8 D_8013272a;
extern u8 D_8013272b;
extern u8 D_8013272c;
extern u16 D_8013272e;
extern u16 D_8013273a;
extern u16 D_8013273c;
extern u16 D_8013273e;
extern s32 D_8013a440;
extern s16 D_800e9184;
extern u8 D_80119e70;
extern s16 D_80132738;
extern s32 D_80132740;
extern Blk5 D_800ba450;
extern u8 *D_800c52dc;
extern s32 D_800e90f8;
extern u8 D_800e9182;
extern s32 D_8010b6fc;
extern S_80119ee4 D_80119ee4;
extern s32 D_8013235c;
extern s32 D_801324ac;
extern s32 D_8013253c;
extern u16 D_80132614[];
extern u8 *D_8013263c;
extern u8 *D_80132640;
extern Img28 D_801326ec;
extern u16 D_80132730;
extern u16 D_80132734;
extern u8 D_80012888;
extern s32 D_8010b6f8;
extern Spr9e584 D_801321f4[];
extern s16 D_80132732;
extern s16 D_80132736;
extern Poly9e584 D_8013274c[][32];

extern void func_80004b5c(void);
extern s32 func_80025b0c(void);
extern void func_8006c070(s32);
extern void func_800762b0(void);
extern void func_80077430(s32, s32);
extern void func_80026980(s32);
extern void func_800428e0(s32);
extern u32 func_800479c8(void *, Img28 *, s32, s32);
extern void func_8004ce90(s32);
extern void func_80076c84(void);
extern void func_80082200(void *, s32, s32);
extern void func_80026040(void);
extern void func_8004cdd4(void);
extern void func_8004cec4(s32);
extern void func_80075da0(void);
extern void func_800777d8(s32);
extern void func_80004a6c(s32, s32);
extern void func_80025f78(s32, s32, void *);
extern void func_8009f320(s32);
extern void func_80043620(void);
extern s32 func_80044fdc(s32, Poly9e584 *, s32);
void func_8009c660(void);
void func_8009cce4(void);
void func_8009ced8(void);
void func_8009e584(void);
void func_8009e8d4(s8 arg0, u8 arg1);
void func_8009e93c(s32 arg0, s16 arg1, s32 arg2, void *arg3);

void func_8009c370(void) {
    extern S_800e9174 D_800e9174;

    extern void func_8004cd88(s32);
    extern S_800c76b0 D_800c76b0;
    extern u32 D_80132744;

    u16 saved = D_800c76b0.f215F8;
    s32 *pa = &D_8013a440;

    *pa = func_80025b0c();
    D_800c76b0.f215F8 = -1;
    func_800762b0();
    D_800c76b0.f215F8 = saved;
    func_8009c660();
    func_8006c070(1);
    while (1) {
        if (D_80132744 >= 401U && D_80132729 != 0 && (D_800df6b0.f25C & 0x20)) {
            if (D_8013272c == 0) {
                D_8013272c = 1;
                if (D_800df6b0.f1A5C & 0x20) {
                    func_80004b5c();
                }
                func_80077430(90, 24);
                D_80132728 = 8;
                D_800e9174.f96 = 1;
                D_8013272b = 0;
                D_80132728 = 0;
                func_8009ced8();
                D_8013272b = 3;
                D_80132728 = 0;
                func_8009ced8();
                D_8013273a = 0;
                D_8013273e = D_8013273c;
                switch (D_8013273c) {
                case 0:
                case 1:
                    D_8013272e = 6;
                    break;
                case 2:
                    D_8013272e = 7;
                    break;
                case 3:
                    D_8013272e = 10;
                    break;
                }
                D_8013273c = 4;
            }
            { u8 t2c = D_8013272c; if (t2c == 2) {
                u16 four = (u16)(4 + (((u32)t2c << 1) & 1U));
                D_8013273e = four;
                D_8013273c = four;
                D_8013272c = 3;
                D_8013272a = 3;
            } }
        }
        D_801321d0[D_8013272a]();
        D_801321e0[D_8013273c]();
        func_8009e584();
        D_80132744++;
        if (D_80132744 == 0xFFFFFFFFU) {
            D_80132744 = 401;
        }
        func_8004cd88(1);
    }
}

void func_8009c594(void) {
    extern s32 func_8002767c();

    extern s32 D_80132744;
    extern s32 D_80132748;

    s32 var_v1;
    u32 var_a0;

    var_v1 = D_80132748;
    var_a0 = 0;
    do {
        if ((*(u8 *)((s8 *)(var_v1) + (1))) & 0x10) {
            (*(s8 *)(var_v1)) = 0;
        }
        var_a0 += 1;
        var_v1 += 0xC;
    } while (var_a0 < (u32) D_80132738);
    if (D_8013272c == 1) {
        D_80132744 = 0;
        if ((D_80119e70 == 0) && ((func_8002767c(0) != 0) || (D_800e9184 == 0x7FFF))) {
            D_80132740 = 0;
            func_8009e8d4(0, 1);
            D_8013272c = 2;
            D_8013273a = 0x5A;
            D_8013273c = D_8013273e;
        }
    }
}

void func_8009c660(void) {
    extern volatile s32 D_80012820;
    extern u8 *D_800c52d8;
    extern s16 *D_80119ea0;
    extern S_80132628 D_80132628;
    extern Img28 D_80132644;
    extern Img28 D_80132660;
    extern Img28 D_8013267c;
    extern Img28 D_80132698;
    extern Img28 D_801326b4;
    extern Img28 D_801326d0;
    extern Img28 D_80132708;
    extern void func_800274e4(s32, s32);

    extern void func_8004cd88(s16);
    extern S_800c76b0_u2 D_800c76b0;
    extern s32 D_80132744;
    extern s32 *D_80132748;

    u8 pad10[16];
    u8 sp20[8];
    Blk5 sp28;
    s16 sp30;
    u8 *p;
    u8 *saved;

    (void)pad10;
    D_80012820 = D_8010b6fc;
    p = D_800c52dc + 0x3B800;
    func_8004cd88(1);

    p = (u8 *)(((u32)p + 0xF) & ~0xF);
    D_8013263c = p;
    while (p < D_800c52dc + 0x4E400) {
        *p++ = 0;
    }
    p = (u8 *)(((u32)p + 0xF) & ~0xF);
    D_80132640 = p;
    while (p < D_800c52dc + 0x4E600) {
        *p++ = 0;
    }

    D_80132628.f_0x8 = 0x140;
    D_80132628.f_0x4 = 0x140;
    D_80132628.f_0xC = 0xF0;
    D_80132628.f_0x10 = 1;
    func_80082200(sp20, 0, 5);
    sp28 = D_800ba450;
    func_8004ce90(0);
    func_800274e4(2, 1);
    D_800e90f8 = 1;
    D_800c76b0.f_0x19A5C |= 0x10;
    func_800428e0(0xD0);

    D_800e9182 = 0;
    D_80132729 = 1;
    D_8013272b = 0;
    D_8013272a = 1;
    D_8013272e = 0;
    D_8013273a = 0;
    D_80132740 = 0;
    D_80132730 = 0;
    D_80132734 = 0;
    D_8013272c = 0;
    D_80132744 = 0;
    D_80132728 = 0;
    func_80026980(0);
    func_8004cd88(1);

    if (D_800c76b0.f_0x19A3C & 0x20000) {
        if (D_800c76b0.f_0x19A3C & 8) {
            D_8013272a = 3;
            D_8013273c = 4;
        } else if (D_800c76b0.f_0x19A5C < 0) {
            if (D_800c76b0.f_0x19A5C & 0x40000000) {
                D_8013273c = 3;
            } else {
                D_8013273c = 1;
            }
        } else {
            if (D_800c76b0.f_0x19A5C & 0x40000000) {
                D_8013273c = 2;
            } else {
                D_8013273c = 0;
            }
        }
    } else if (D_800c76b0.f_0x19A3C & 8) {
        D_8013272a = 3;
        D_8013273c = 4;
    } else {
        sp30 = D_800c76b0.f_0x2148B - 0xF;
        switch ((u16)sp30) {
        case 0:
            if (D_800c76b0.f_0x19A5C < 0) {
                D_8013273c = 1;
            } else {
                D_8013273c = 0;
            }
            break;
        case 1:
            if (D_800c76b0.f_0x19A5C < 0) {
                D_8013273c = 3;
            } else {
                D_8013273c = 2;
            }
            break;
        default:
            func_8009cce4();
            break;
        }
    }

    D_800c76b0.f_0x19A75 = 0;
    sp30 = 0;
    switch (D_8013273c) {
    case 0:
    case 1: {
        u16 *t14;
        saved = D_800c76b0.f_0x18284;
        sp30 = 0x2BFF;
        D_80119ea0 = &sp30;
        D_80119ee4.f_0x1 = 0;
        D_80119ee4.f_0x4 = 0x64;
        D_80119ee4.f_0x6 = 0x64;
        D_800c76b0.f_0x18284 = D_800c52d8 + 0x52C38;
        func_80076c84();
        D_800c76b0.f_0x18284 = saved;
        D_80132738 = 0x1C;
        D_80132748 = &D_8013235c;
        func_800479c8(D_800c52d8, &D_80132644, D_80132614[0], 0);
        func_800479c8(D_800c52d8 + 0xF230, &D_80132660, D_80132614[1], 0);
        func_800479c8(D_800c52d8 + 0x255A8, &D_8013267c, D_80132614[2], 0);
        func_800479c8(D_800c52d8 + 0x347D8, &D_80132698, D_80132614[3], 0);
        func_800479c8(D_800c52d8 + 0x43A08, &D_801326b4, D_80132614[4], 0);
        break;
    }
    case 2: {
        saved = D_800c76b0.f_0x18284;
        sp30 = 0x2CFF;
        D_80119ea0 = &sp30;
        D_80119ee4.f_0x1 = 0;
        D_80119ee4.f_0x4 = 0x64;
        D_80119ee4.f_0x6 = 0x64;
        D_800c76b0.f_0x18284 = D_800c52d8;
        func_80076c84();
        D_800c76b0.f_0x18284 = saved;
        D_80132738 = 0xC;
        D_80132748 = &D_801324ac;
        func_800479c8(D_800c52d8, &D_80132644, D_80132614[8], 0);
        func_800479c8(D_800c52d8 + 0xF230, &D_80132660, D_80132614[9], 0);
        break;
    }
    case 3: {
        D_800c76b0.f_0x19A75 = -1;
        D_800c76b0.f_0x19A74 = sp28.b[4];
        func_8004cd88(1);
        saved = D_800c76b0.f_0x18284;
        sp30 = 0x2CFF;
        D_80119ea0 = &sp30;
        D_80119ee4.f_0x1 = 0;
        D_80119ee4.f_0x4 = 0x64;
        D_80119ee4.f_0x6 = 0x64;
        D_800c76b0.f_0x18284 = D_800c52d8 + 0x52C38;
        func_80076c84();
        D_800c76b0.f_0x18284 = saved;
        D_80132738 = 0x12;
        D_80132748 = &D_8013253c;
        func_800479c8(D_800c52d8, &D_80132644, D_80132614[7], 0);
        func_800479c8(D_800c52d8 + 0xF230, &D_80132660, D_80132614[9], 0);
        break;
    }
    }

    func_800479c8((void *)((func_800479c8(D_800c52dc + 0x3B800, &D_801326ec, 0x15BC, 1) + 7) & ~7), &D_801326d0, 0x15BD, 1);
    D_80132708 = D_801326ec;
    D_80012820 = 0;
    D_80132644.f_0x14 -= 0x1E00;
    D_80132660.f_0x14 -= 0x1E00;
    D_8013267c.f_0x14 -= 0x1E00;
    D_80132698.f_0x14 -= 0x1E00;
    D_801326b4.f_0x14 -= 0x1E00;
}

void func_8009cce4(void) {
    extern s32 D_80012820;
    extern u16 *D_80119ea0;
    extern void func_8004cd88(s32);

    extern void func_800274e4(s32, s32);
    extern s32 func_8002767c(s32);
    extern S_800c76b0_u1 D_800c76b0;
    extern S_800e9174_u1 D_800e9174;

    u16 sp10;
    s32 flag;

    D_80012820 = D_8010b6f8;
    while (1) {
        flag = 0;
        if (func_8002767c(0) == 0 && D_800e9174.f10 != 0x7FFF) {
            flag = (func_8002767c(3) == 0);
        }
        if (flag == 0) {
            break;
        }
        func_8004cd88(1);
    }
    func_8006c070(0);
    func_8004cd88(1);
    if (D_800c76b0.f19A5C & 0x20) {
        func_80004b5c();
    }
    sp10 = 0xFFFF;
    D_80119ea0 = &sp10;
    func_80076c84();
    func_80075da0();
    D_800e90f8 = 1;
    D_800c76b0.f19A5C &= ~0x10;
    func_800274e4(2, 1);
    func_80026040();
    func_80026980(12);
    D_800e9174.f96 = 0;
    D_800e9174.f94 = -1;
    func_800777d8(0x01007800);
    D_80012888 = 120;
    func_8004cec4(0);
    func_8004cdd4();
}

void func_8009ce40(void) {
    extern s32 func_800274e4();
    extern s32 func_800274f8();
    extern s32 func_8002767c();

    if (D_80132728 & 1) {
        if (func_8002767c(D_8013272b) != 0) {
            D_8013272a = 1;
            D_80132728 ^= 1;
        }
    } else {
        func_800274f8(D_8013272b | 0x200, -0x100, 7, 1);
        D_8013272a = 0;
        D_80132728 |= 1;
        func_800274e4(5, 0);
    }
}

void func_8009ced8(void) {
    extern s32 func_800274e4(s32, s32);
    extern s32 func_800274f8(s32, s32, s32, s32);
    extern s32 func_8002767c(s32);
    extern Entry2C D_800e9174[];

    u8 flags;
    Entry2C *base;
    Entry2C *e;

    base = D_800e9174;
    e = &base[D_8013272b];
    if ((e->f10 != 0x7FFF) && ((u16) e->f10 != 0x8000) && (e->f12 != 0x100)) {
        if (D_80132728 & 2) {
            if (func_8002767c(D_8013272b) != 0) {
                flags = D_80132728;
                D_80132728 = flags & 0xFD;
                if (flags & 4) {
                    D_8013272a = 3;
                    D_80132740 = 0;
                    func_8009e8d4(0, 1);
                } else {
                    if (flags & 8) {
                        D_8013272a = 1;
                    } else {
                        D_8013272a = 0;
                    }
                    D_80132728 &= 0xF7;
                }
                func_800274e4(5, 0);
            }
        } else {
            if ((((u32)e) << 1) & 1U) {
                D_8013272b = 0;
            }
            func_800274f8(D_8013272b | 0x200, 0x100, 7, 1);
            D_8013272a = 2;
            D_80132728 |= 2;
        }
    }
}

void func_8009d010(void) {

}

void func_8009d018(void) {
    extern s32 D_800c52d8;
    extern Img28_u1 D_8013267c;
    extern Img28_u1 D_80132698;
    extern Img28_u1 D_801326b4;
    extern Img28_u1 D_801326d0;

    extern s32 func_8002767c(s32);
    extern S_800c76b0_u4 D_800c76b0;
    extern Img28_u1 D_80132628;
    extern Img28_u1 D_80132644;
    extern Img28_u1 D_80132660;
    extern Img28_u1 D_80132708;

    switch (D_8013272e) {
    case 0:
        func_8009e93c(3, 0, 0xFFFF, 0);
        func_800777d8(0x01006B00);
        D_80012888 = 0x6B;
        D_8013273a = 0;
        D_8013272e = 1;
        D_8013272b = 3;
        break;
    case 1:
        if (D_8013273a == 0xF0) {
            func_80025f78(1, 2, &D_80132644);
            func_80025f78(0, 2, &D_80132628);
            func_8009ce40();
        }
        if (D_8013273a == 0x1A4) {
            func_80004a6c(1, 1);
        }
        if (D_8013273a == 0x1AE) {
            D_80132740 = 3;
            func_8009e8d4(7, 1);
        }
        if (D_8013273a == 0x319) {
            D_80132740 = 3;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0x337) {
            D_80132644.f_14 = D_800c52d8 + 0xF230;
            func_80025f78(0, 2, &D_80132644);
            func_8009ced8();
            D_8013272b = 0;
            func_8009ce40();
            D_80132728 = 8;
            D_80132740 = 0x3C;
            func_8009e8d4(0x17, 0);
            D_8013272e = 2;
            D_8013273a = 0;
        }
        break;
    case 2:
        if ((D_8013273a & 0xF) == 0) {
            D_80132660.f_14 += 0x140;
            func_80025f78(0, 2, &D_80132660);
        }
        if (D_8013273a == 0x40) {
            func_80004a6c(1, 2);
        }
        if (D_8013273a == 0x4A) {
            D_80132740 = 0xC0;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0x15D) {
            D_80132740 = 0xC0;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0x167) {
            D_80132740 = 0x300;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0x36B) {
            D_80132740 = 0x300;
            func_8009e8d4(0xB, 0);
            func_8009ced8();
        }
        if (D_8013273a == 0x389) {
            D_80132740 = 0x3C;
            func_8009e8d4(0x1B, 0);
            D_80132740 = 0x400;
            func_8009e8d4(0x47, 0);
            D_8013272e = 3;
            D_8013273a = 0;
        }
        break;
    case 3:
        if (D_8013273a == 0x5E) {
            func_80025f78(1, 2, &D_8013267c);
            D_8013272b = 3;
            func_8009ce40();
            D_80132740 = 0x7800;
            func_8009e8d4(7, 0);
            func_80004a6c(1, 3);
        }
        if (D_8013273a == 0x68) {
            D_80132740 = 0x18000;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0xCC) {
            D_80132740 = 0x400;
            func_8009e8d4(0x4B, 0);
        }
        if (D_8013273a == 0x17D) {
            D_80132740 = 0x18000;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0x19B) {
            func_80025f78(0, 2, &D_80132698);
            D_8013272b = 3;
            D_80132728 = 0;
            func_8009ced8();
            D_8013272b = 0;
            func_8009ce40();
            D_80132740 = 0x7800;
            func_8009e8d4(0xB, 0);
            D_8013272e = 4;
            D_8013273a = 0;
        }
        break;
    case 4:
        if (D_8013273a == 0x5E) {
            D_80132740 = 0;
            func_8009e8d4(0, 1);
            func_80004a6c(1, 4);
        }
        if (D_8013273a == 0x68) {
            D_80132740 = 0x60000;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0x226) {
            D_80132708 = D_801326d0;
            D_80132728 ^= 2;
            func_8009ced8();
            D_80132740 = 0x60000;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0x244) {
            D_80132728 = 8;
            D_80132740 = 0x80000;
            func_8009e8d4(0x27, 0);
            D_8013272e = 5;
            D_8013273a = 0;
        }
        break;
    case 5:
        if (D_8013273a == 0x60) {
            func_80025f78(1, 2, &D_801326b4);
            D_8013272b = 3;
            D_80132728 = 0;
            func_8009ce40();
            D_80132740 = 0xF00000;
            func_8009e8d4(7, 0);
            func_80004a6c(1, 5);
        }
        if (D_8013273a == 0x6A) {
            D_80132740 = 0x03000000;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0xC9) {
            D_80132740 = 0x03000000;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0xD3) {
            D_80132740 = 0x0C000000;
            func_8009e8d4(7, 0);
        }
        if (D_8013273a == 0x105) {
            D_80132740 = 0x80000;
            func_8009e8d4(0x2B, 0);
        }
        if (D_8013273a == 0x145) {
            D_80132740 = 0x0C000000;
            func_8009e8d4(0xB, 0);
        }
        if (D_8013273a == 0x1BD) {
            func_80077430(0x5A, 0x18);
            D_80132728 = 8;
            D_80132729 = 0;
            D_8013272c = 2;
            func_8009ced8();
        }
        if (D_8013273a >= 0x1BE) {
            if (func_8002767c(D_8013272b) != 0) {
                D_80132729 = 1;
                D_80132740 = 0;
                func_8009e8d4(0, 1);
                D_8013272e = 6;
                D_8013273a = 0;
            }
        }
        break;
    case 6:
        if (D_8013273a == 0x64 && D_80119e70 == 0) {
            D_800e90f8 = 1;
            D_800c76b0.f_19A5C &= ~0x10;
            func_8006c070(0);
            func_8009f320(3);
            D_8013272e = 7;
            D_8013273a = 0;
        }
        break;
    case 7:
        if (!(D_800c76b0.f_19A3C & 0x200)) {
            func_8006c070(1);
            D_8013272e = 8;
            D_8013273a = 0;
        }
        break;
    case 8:
        if (D_8013273a == 1) {
            func_8006c070(0);
            func_8009f320(0xF);
            D_8013272e = 9;
            D_8013273a = 0;
        }
        break;
    case 9:
        if (!(D_800c76b0.f_19A3C & 0x200)) {
            func_8006c070(1);
            D_8013272e = 0xA;
            D_8013273a = 0;
        }
        break;
    case 10:
        if (D_8013273a == 0xA) {
            D_8013272a = 3;
            D_8013273c = 4;
        }
        break;
    }
    D_8013273a++;
}

void func_8009d878(void) {
    extern s32 func_8002767c(u8);
    extern GlobalC76B0 D_800c76b0;
    extern s32 D_80132628;
    extern s32 D_80132644;
    extern s32 D_80132660;

    switch (D_8013272e) {
        case 0:
            func_8009e93c(3, 0, 0xFFFF, 0);
            func_800777d8(0x01006B00);
            D_80012888 = 0x6B;
            D_8013273a = 0;
            D_8013272e = 1;
            D_8013272b = 3;
            break;
        case 1:
            if (D_8013273a == 0xF0) {
                func_80004a6c(1, 6);
            }
            if (D_8013273a == 0xFA) {
                D_80132740 = 3;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x20B) {
                D_80132740 = 3;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 2;
            }
            break;
        case 2:
            if (D_8013273a == 1) {
                func_80004a6c(1, 7);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0xC;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0xBE) {
                func_80004a6c(1, 8);
            }
            if (D_8013273a == 0x184) {
                D_80132740 = 0xC;
                func_8009e8d4(0xB, 0);
                func_80025f78(0, 2, &D_80132628);
                func_80025f78(1, 2, &D_80132644);
                func_8009ce40();
                D_8013273a = 0;
                D_8013272e = 3;
            }
            break;
        case 3:
            if (D_8013273a == 0x80) {
                func_80004a6c(1, 9);
            }
            if (D_8013273a == 0x8A) {
                D_80132740 = 0x30;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x150) {
                D_80132740 = 0x30;
                func_8009e8d4(0xB, 0);
            }
            if (D_8013273a == 0x18C) {
                func_8009ced8();
                D_80132728 = 8;
                D_8013273a = 0;
                D_8013272e = 4;
            }
            break;
        case 4:
            if (D_8013273a == 0x3C) {
                func_80004a6c(1, 0xA);
            }
            if (D_8013273a == 0x46) {
                D_80132740 = 0xC0;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x112) {
                D_80132740 = 0xC0;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 5;
            }
            break;
        case 5:
            if (D_8013273a == 1) {
                func_80004a6c(1, 0xB);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0x300;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0xFD) {
                D_80132740 = 0x300;
                func_8009e8d4(0xB, 0);
                func_80025f78(1, 2, &D_80132660);
                func_8009ce40();
                D_8013273a = 0;
                D_8013272e = 6;
            }
            break;
        case 6:
            if (D_8013273a == 0x80) {
                func_80004a6c(1, 0xC);
            }
            if (D_8013273a == 0x8A) {
                D_80132740 = 0xC00;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x133) {
                D_80132740 = 0xC00;
                func_8009e8d4(0xB, 0);
            }
            if (D_8013273a == 0x205) {
                func_80077430(0x5A, 0x18);
                D_80132728 = 8;
                func_8009ced8();
                D_80132729 = 0;
                D_8013272c = 2;
            }
            if (D_8013273a >= 0x206U) {
                if (func_8002767c(D_8013272b) != 0) {
                    D_80132740 = 0;
                    func_8009e8d4(0, 1);
                    D_80132729 = 1;
                    D_8013272e = 7;
                    D_8013273a = 0;
                }
            }
            break;
        case 7:
            if (D_8013273a == 0x64 && D_80119e70 == 0) {
                D_800e90f8 = 1;
                D_800c76b0.f19A5C &= ~0x10;
                func_8006c070(0);
                func_8009f320(3);
                D_8013272e = 8;
                D_8013273a = 0;
            }
            break;
        case 8:
            if (!(D_800c76b0.f19A3C & 0x200)) {
                func_8006c070(1);
                D_8013272e = 9;
                D_8013273a = 0;
            }
            break;
        case 9:
            if (D_8013273a == 1) {
                func_8006c070(0);
                func_8009f320(0x10);
                D_8013272e = 0xA;
                D_8013273a = 0;
            }
            break;
        case 10:
            if (!(D_800c76b0.f19A3C & 0x200)) {
                func_8006c070(1);
                D_8013272e = 0xB;
                D_8013273a = 0;
            }
            break;
        case 11:
            if (D_8013273a == 0xA) {
                D_8013272a = 3;
                D_8013273c = 4;
            }
            break;
    }
    D_8013273a++;
}

void func_8009de50(void) {
    extern s32 func_8002767c(u8);
    extern GlobalC76B0 D_800c76b0;
    extern s32 D_80132628;
    extern s32 D_80132644;
    extern s32 D_80132660;

    switch (D_8013272e) {
        case 0:
            func_8009e93c(3, 0, 0xFFFF, 0);
            func_800777d8(0x01006B00);
            D_80012888 = 0x6B;
            D_8013273a = 0;
            D_8013272e = 1;
            D_8013272b = 3;
            break;
        case 1:
            if (D_8013273a == 0xF0) {
                func_80004a6c(1, 6);
            }
            if (D_8013273a == 0xFA) {
                D_80132740 = 3;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x20B) {
                D_80132740 = 3;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 2;
            }
            break;
        case 2:
            if (D_8013273a == 1) {
                func_80004a6c(1, 7);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0xC;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x1B6) {
                D_80132740 = 0xC;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 3;
            }
            break;
        case 3:
            if (D_8013273a == 0xA) {
                func_80004a6c(1, 8);
            }
            if (D_8013273a == 0x14) {
                D_80132740 = 0x30;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x8C) {
                D_80132740 = 0x30;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 4;
            }
            break;
        case 4:
            if (D_8013273a == 1) {
                func_80004a6c(1, 9);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0xC0;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x142) {
                D_80132740 = 0xC0;
                func_8009e8d4(0xB, 0);
                func_80025f78(0, 2, &D_80132628);
                func_80025f78(1, 2, &D_80132644);
                func_8009ce40();
                D_8013273a = 0;
                D_8013272e = 5;
            }
            break;
        case 5:
            if (D_8013273a == 0x80) {
                func_80004a6c(1, 0xE);
            }
            if (D_8013273a == 0x151) {
                func_8009ced8();
                D_80132728 = 8;
                D_8013273a = 0;
                D_8013272e = 6;
            }
            break;
        case 6:
            if (D_8013273a == 0x5A) {
                func_80004a6c(1, 0xA);
            }
            if (D_8013273a == 0x64) {
                D_80132740 = 0x300;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x150) {
                D_80132740 = 0x300;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 7;
            }
            break;
        case 7:
            if (D_8013273a == 1) {
                func_80004a6c(1, 0xB);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0xC00;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x10A) {
                D_80132740 = 0xC00;
                func_8009e8d4(0xB, 0);
                D_8013273a = 0;
                D_8013272e = 8;
            }
            break;
        case 8:
            if (D_8013273a == 1) {
                func_80004a6c(1, 0xC);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0x3000;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x1B9) {
                D_80132740 = 0x3000;
                func_8009e8d4(0xB, 0);
                func_80025f78(1, 2, &D_80132660);
                func_8009ce40();
            }
            if (D_8013273a == 0x1C3) {
                D_80132740 = 0xC000;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x2E2) {
                D_80132740 = 0xC000;
                func_8009e8d4(0xB, 0);
            }
            if (D_8013273a == 0x300) {
                D_8013273a = 0;
                D_8013272e = 9;
            }
            break;
        case 9:
            if (D_8013273a == 1) {
                func_80004a6c(1, 0xD);
            }
            if (D_8013273a == 0xB) {
                D_80132740 = 0x30000;
                func_8009e8d4(7, 0);
            }
            if (D_8013273a == 0x181) {
                D_80132740 = 0x30000;
                func_8009e8d4(0xB, 0);
            }
            if (D_8013273a == 0x253) {
                func_80077430(0x5A, 0x18);
                D_80132728 = 8;
                func_8009ced8();
                D_80132729 = 0;
                D_8013272c = 2;
            }
            if (D_8013273a >= 0x254U) {
                if (func_8002767c(D_8013272b) != 0) {
                    D_80132740 = 0;
                    func_8009e8d4(0, 1);
                    D_80132729 = 1;
                    D_8013272e = 0xA;
                    D_8013273a = 0;
                }
            }
            break;
        case 10:
            if (D_8013273a == 0x64 && D_80119e70 == 0) {
                D_800e90f8 = 1;
                D_800c76b0.f19A5C &= ~0x10;
                func_8006c070(0);
                func_8009f320(3);
                D_8013272e = 0xB;
                D_8013273a = 0;
            }
            break;
        case 11:
            if (!(D_800c76b0.f19A3C & 0x200)) {
                func_8006c070(1);
                D_8013272e = 0xC;
                D_8013273a = 0;
            }
            break;
        case 12:
            if (D_8013273a == 1) {
                func_8006c070(0);
                func_8009f320(0x10);
                D_8013272e = 0xD;
                D_8013273a = 0;
            }
            break;
        case 13:
            if (!(D_800c76b0.f19A3C & 0x200)) {
                func_8006c070(1);
                D_8013272e = 0xE;
                D_8013273a = 0;
            }
            break;
        case 14:
            if (D_8013273a == 0xA) {
                D_8013272a = 3;
                D_8013273c = 4;
            }
            break;
    }
    D_8013273a++;
}

void func_8009e584(void) {
    extern Global9e584 D_800c76b0;
    extern s32 D_80132708;
    extern Item9e584 *D_80132748;

    Item9e584 *item;
    Poly9e584 *poly;
    s32 cnt;
    Spr9e584 *spr;
    s32 col;
    s16 x, y;
    s16 x2, y2;
    s16 u2;
    u8 v2;
    Poly9e584 *cur;

    func_80043620();
    if (D_80132730 != 0) {
        D_80132730--;
        D_80132732 = 0;
    } else {
        D_80132730 = 10;
        D_80132732 = -1;
    }
    if (D_80132734 != 0) {
        D_80132734--;
        D_80132736 = 0;
    } else {
        D_80132734 = 3;
        D_80132736 = -1;
    }
    item = D_80132748;
    cnt = D_80132738;
    poly = D_8013274c[D_800c76b0.f18538];
    do {
        cnt--;
        if (item->f01 & 0x10) {
            item->f00 = 0;
        }
        if ((item->f00 & 1) && ((item->f01 >> 4) == 2)) {
            spr = &D_801321f4[item->f03];
            if (item->f00 & 4) {
                item->f08 += 0x20202;
                if (item->f08 > 0x60605F) {
                    item->f08 = 0x606060;
                    item->f00 &= ~6;
                }
            }
            if (item->f00 & 8) {
                item->f08 -= 0x10101;
                if (item->f08 <= 0) {
                    item->f08 = 0;
                    item->f00 &= ~8;
                }
            }
            col = item->f08 + 0x2E000000;
            if (item->f00 & 0x20) {
                spr->f08 -= D_80132736 * 2;
                spr->f09 -= D_80132736 * 2;
            }
            if (item->f00 & 0x40) {
                spr->f08 += D_80132736 * 2;
                spr->f09 += D_80132736 * 2;
            }
            x = (0x140 - spr->f08) / 2;
            y = (0xF0 - spr->f09) / 2;
            x2 = x + spr->f08;
            y2 = y + spr->f09;
            u2 = spr->f04 + spr->f06;
            v2 = spr->f05 + spr->f07;
            poly->u0.col = col;
            cur = poly;
            poly->x0 = x;
            poly->y0 = y;
            poly->u0_ = spr->f04;
            poly->v0 = spr->f05;
            poly->clut = 0;
            poly->x1 = x2;
            poly->y1 = y;
            poly->u1 = u2;
            poly->v1 = spr->f05;
            poly->tpage = spr->f00 + 0xA0;
            poly->x2 = x;
            poly->y2 = y2;
            poly->u2 = spr->f04;
            poly->v2 = v2;
            poly->x3 = x2;
            poly->y3 = y2;
            poly->u3 = u2;
            poly->v3 = v2;
            poly->tex = &D_80132708;
            poly->u0.c.code = 4;
            poly++;
            D_800c76b0.f18204 = func_80044fdc(D_800c76b0.f18204, cur, 0);
        }
        item++;
    } while (cnt != 0);
}

void func_8009e8d4(s8 arg0, u8 arg1) {
    extern s32 D_80132748;

    s32 var_v1;
    u32 var_a2;

    var_v1 = D_80132748;
    var_a2 = 0;
    do {
        if (((u32) D_80132740 >> var_a2) & 1) {
            (*(s8 *)(var_v1)) = arg0;
        } else if (arg1) {
            (*(s8 *)(var_v1)) = 0;
        }
        if ((*(u8 *)((s8 *)(var_v1) + (1))) & 0x10) {
            (*(s8 *)(var_v1)) = 0;
        }
        var_a2 += 1;
        var_v1 += 0xC;
    } while (var_a2 < (u32) D_80132738);
}

void func_8009e93c(s32 arg0, s16 arg1, s32 arg2, void *arg3) {
    void *temp_v1;

    temp_v1 = (s16 *)((unsigned char *)&D_800e9184 + (arg0 * 0x2C));
    (*(s16 *)(temp_v1)) = arg1;
    (*(s32 *)((s8 *)(temp_v1) + (0x10))) = (s32) (arg2 | ((*(u8 *)((s8 *)(temp_v1) + (0x13))) << 0x18));
    if (arg3 != NULL) {
        (*(u16 *)((s8 *)(temp_v1) + (0x14))) = (u16) (*(u16 *)(arg3));
        (*(u16 *)((s8 *)(temp_v1) + (0x16))) = (u16) (*(u16 *)((s8 *)(arg3) + (2)));
        (*(u16 *)((s8 *)(temp_v1) + (0x18))) = (u16) (*(u16 *)((s8 *)(arg3) + (4)));
        (*(u16 *)((s8 *)(temp_v1) + (0x1A))) = (u16) (*(u16 *)((s8 *)(arg3) + (6)));
        return;
    }
    (*(u32 *)((s8 *)(temp_v1) + (0x14))) = 0;
    (*(u32 *)((s8 *)(temp_v1) + (0x18))) = 0x014000F0;
}
