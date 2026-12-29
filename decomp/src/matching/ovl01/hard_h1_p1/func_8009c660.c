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
} S_800c76b0;

extern void func_80026980(s32);
extern void func_800274e4(s32, s32);
extern void func_800428e0(s32);
typedef struct {
    u16 f0, f2, f4, f6, f8, fA, fC, fE, f10, f12;
} S_80132614;

extern u32 func_800479c8(void *, Img28 *, s32, s32);
extern void func_8004cd88(s16);
extern void func_8004ce90(s32);
extern void func_80076c84(void);
extern void func_80082200(void *, s32, s32);
extern void func_8009cce4(void);

extern volatile s32 D_80012820;
extern Blk5 D_800ba450;
extern u8 *D_800c52d8;
extern u8 *D_800c52dc;
extern S_800c76b0 D_800c76b0;
extern s32 D_800e90f8;
extern u8 D_800e9182;
extern s32 D_8010b6fc;
extern s16 *D_80119ea0;
extern S_80119ee4 D_80119ee4;
extern s32 D_8013235c;
extern s32 D_801324ac;
extern s32 D_8013253c;
extern u16 D_80132614[];
extern S_80132628 D_80132628;
extern u8 *D_8013263c;
extern u8 *D_80132640;
extern Img28 D_80132644;
extern Img28 D_80132660;
extern Img28 D_8013267c;
extern Img28 D_80132698;
extern Img28 D_801326b4;
extern Img28 D_801326d0;
extern Img28 D_801326ec;
extern Img28 D_80132708;
extern u8 D_80132728;
extern u8 D_80132729;
extern u8 D_8013272a;
extern u8 D_8013272b;
extern u8 D_8013272c;
extern u16 D_8013272e;
extern u16 D_80132730;
extern u16 D_80132734;
extern s16 D_80132738;
extern u16 D_8013273a;
extern u16 D_8013273c;
extern s32 D_80132740;
extern s32 D_80132744;
extern s32 *D_80132748;

void func_8009c660(void) {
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
