typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25C];
        u16 f025C;
        u8 pad25E[0x17DE];
        u32 f1A3C;
        u8 pad1A40[0x1C];
        u32 f1A5C;
    } s18000;
} GameState;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s16 f4;
    s16 f6;
} Struct9EE4;

typedef struct {
    u8 f0;
    u8 pad[11];
} Struct1AAC;

typedef struct {
    s32 w[315];
} Copy1260;

extern void func_8004cca8(s32, s32);
extern void func_8004cd88(s32);
extern void func_80076c84(void);
extern void func_80076fd0(void);
extern void func_80077430(s32, s32);
extern void func_800777d8(u32);
extern u32 func_8009bea0(s32);
extern void func_8009bec8(s32, u32);
extern void func_8009f320(s32);
extern void ovl07_8016eb74(void);
extern void ovl07_8016ebd0(void);
extern void ovl07_8016ecb8(void);
extern void ovl07_801700ac(u32, s32, s32);
extern void ovl07_801708a4(void);
extern void ovl07_80171240(s32);
extern void ovl07_80171294(s32, s32, s32, s32);
extern void ovl07_80171540(void);

extern GameState D_800c76b0;
extern Copy1260 D_800e8b30;
extern s32 D_8010b6f8;
extern u8 D_80119e70;
extern u16 *D_80119ea0;
extern Struct9EE4 D_80119ee4[];
extern Struct1AAC ovl07_D_80171aac[];
extern u8 ovl07_D_80171dd8;
extern u8 ovl07_D_80171ddb;
extern u16 ovl07_D_80171ddc;
extern u32 ovl07_D_80171de8;
extern u32 ovl07_D_80171dec;
extern u32 ovl07_D_80171df0;
extern u16 ovl07_D_80171df4;
extern Copy1260 ovl07_D_80171e80;

void ovl07_8016edb4(void) {
    s16 sp10[2] = { 600, 1200 };
    u16 sp18;

    switch (ovl07_D_80171ddb) {
    case 0:
        if (D_80119e70 == 0) {
            if (D_800c76b0.s18000.f1A5C & 0x40000000) {
                func_8009f320(0xE);
            }
            sp18 = 0x26FF;
            D_80119ea0 = &sp18;
            D_80119ee4[0].f1 = 0;
            D_80119ee4[0].f4 = 100;
            D_80119ee4[0].f6 = 100;
            func_80076c84();
            func_800777d8(0x01000000);
            ovl07_D_80171ddb = 1;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 1:
        if (ovl07_D_80171de8 == 300) {
            ovl07_80171540();
            ovl07_D_80171ddb = 3;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 2:
        break;
    case 3:
        if (!(D_800c76b0.s18000.f1A3C & 0x200)) {
            if (!(D_800c76b0.s18000.f1A5C & 0x40000000)) {
                ovl07_D_80171df4 |= 0x800;
                func_80077430(180, 24);
            }
            ovl07_D_80171ddb = 4;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 4:
        if (D_80119e70 == 0) {
            if (!(D_800c76b0.s18000.f1A5C & 0x40000000)) {
                sp18 = 0xFFFF;
                D_80119ea0 = &sp18;
                D_80119ee4[0].f1 = 0;
                D_80119ee4[0].f4 = 100;
                D_80119ee4[0].f6 = 100;
                func_80076c84();
            }
            if (D_800c76b0.s18000.f1A5C & 0x80000000U) {
                ovl07_80171240(1);
            } else {
                ovl07_80171240(0);
            }
            ovl07_80171294(0, 0, 1, 0);
            ovl07_D_80171df4 |= 0x800;
            ovl07_8016ebd0();
            sp18 = 0x26FF;
            D_80119ea0 = &sp18;
            D_80119ee4[0].f1 = 0;
            D_80119ee4[0].f4 = 100;
            D_80119ee4[0].f6 = 100;
            func_80076c84();
            func_800777d8(0x01000000);
            ovl07_D_80171ddb = 5;
            ovl07_D_80171de8 = 0;
            ovl07_D_80171dd8 = 0;
        }
        break;
    case 5:
        if (D_800c76b0.s18000.f025C & 0x800) {
            if (ovl07_D_80171de8 < 300U) {
                if (ovl07_D_80171dd8 == 0) {
                    ovl07_D_80171de8 = 480;
                }
            } else {
                if (ovl07_D_80171dd8 == 0) {
                    ovl07_D_80171de8 = 480;
                }
                if (ovl07_D_80171dd8 == 1) {
                    ovl07_D_80171de8 = 1201;
                }
            }
        }
        if (ovl07_D_80171de8 == 480 && ovl07_D_80171dd8 == 0) {
            ovl07_D_80171aac[ovl07_D_80171ddc + 4].f0 = 5;
            if (D_800c76b0.s18000.f1A5C & 0x40000000) {
                if (D_800c76b0.s18000.f1A5C & 0x80000000U) {
                    ovl07_D_80171aac[12].f0 = 5;
                } else {
                    ovl07_D_80171aac[11].f0 = 5;
                }
            } else {
                if (D_800c76b0.s18000.f1A5C & 0x80000000U) {
                    ovl07_D_80171aac[10].f0 = 5;
                } else {
                    ovl07_D_80171aac[9].f0 = 5;
                }
            }
            ovl07_801700ac(0x0003E000, 5, 0);
            ovl07_D_80171df0 = 0x10101000;
            ovl07_D_80171dd8 = 1;
            ovl07_D_80171de8 = 0;
        }
        if (ovl07_D_80171de8 >= 1201U) {
            if (ovl07_D_80171df4 & 0x80) {
                ovl07_D_80171df4 |= 0x3000;
                ovl07_D_80171dec = 0x01BC0000;
                ovl07_D_80171ddb = 6;
            } else {
                func_80077430(180, 24);
                ovl07_D_80171ddb = 7;
                ovl07_D_80171df4 |= 0x2008;
            }
            ovl07_8016ecb8();
            ovl07_D_80171de8 = 0;
        }
        break;
    case 6:
        if (ovl07_D_80171de8 >= 301U && (D_800c76b0.s18000.f025C & 0x800)) {
            ovl07_D_80171de8 = 901;
        }
        if (ovl07_D_80171de8 >= 901U) {
            func_80077430(180, 24);
            ovl07_D_80171df4 |= 0x2008;
            ovl07_8016ecb8();
            ovl07_D_80171ddb = 7;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 7:
        if (D_80119e70 == 0) {
            if (D_800c76b0.s18000.f1A5C & 0x40000000) {
                s32 id = D_8010b6f8;
                D_800c76b0.s18000.f1A5C &= ~0x40000000;
                func_8009bec8(D_8010b6f8, func_8009bea0(id) | 1);
            } else {
                D_800c76b0.s18000.f1A5C |= 0x40000000;
            }
            if (D_800c76b0.s18000.f1A5C & 0x80000000U) {
                D_800c76b0.s18000.f1A5C &= ~0x80000000U;
            } else {
                D_800c76b0.s18000.f1A5C |= 0x80000000U;
            }
            ovl07_801708a4();
            D_800c76b0.s18000.f1A3C &= ~0x00040000;
            func_8004cca8(1, 2);
            func_8004cd88(1);
            {
                u32 f = D_800c76b0.s18000.f1A5C;
                D_800c76b0.s18000.f1A5C = (f & 0x40000000) ? (f & ~0x40000000) : (f | 0x40000000);
            }
            if (D_800c76b0.s18000.f1A5C & 0x80000000U) {
                D_800c76b0.s18000.f1A5C &= ~0x80000000U;
            } else {
                D_800c76b0.s18000.f1A5C |= 0x80000000U;
            }
            if (D_800c76b0.s18000.f1A5C & 0x40000000) {
                sp18 = 0xFFFF;
                D_80119ea0 = &sp18;
                D_80119ee4[0].f1 = 0;
                D_80119ee4[0].f4 = 100;
                D_80119ee4[0].f6 = 100;
                func_80076c84();
                sp18 = 0xFF33;
                D_80119ea0 = &sp18;
                D_80119ee4[1].f1 = 0;
                D_80119ee4[1].f4 = 100;
                D_80119ee4[1].f6 = 100;
                D_80119ee4[2].f1 = 0;
                D_80119ee4[2].f4 = 100;
                D_80119ee4[2].f6 = 100;
                func_80076c84();
                func_80076fd0();
                ovl07_D_80171ddb = 8;
                ovl07_D_80171de8 = 0;
            } else {
                ovl07_8016eb74();
            }
        }
        break;
    case 8:
        if (ovl07_D_80171df4 & 0x100) {
            ovl07_80171240(2);
            ovl07_80171294(0, 0, 1, 0);
            ovl07_D_80171df4 |= 0x800;
            ovl07_8016ebd0();
            func_800777d8(0x11000000);
            ovl07_D_80171ddb = 9;
        } else {
            ovl07_D_80171ddb = 11;
        }
        ovl07_D_80171de8 = 0;
        ovl07_D_80171dd8 = 1;
        break;
    case 9:
        if ((D_800c76b0.s18000.f025C & 0x800) && ovl07_D_80171de8 >= 181U && ovl07_D_80171dd8 == 1) {
            ovl07_D_80171de8 = 341;
        }
        if (ovl07_D_80171de8 == 40 && ovl07_D_80171dd8 == 0) {
            ovl07_801700ac(0x02000000, 1, 0);
            ovl07_D_80171dd8 = 1;
        }
        if (ovl07_D_80171de8 >= 341U) {
            ovl07_801700ac(0x02000000, 0, 0);
            ovl07_D_80171df4 |= 0x2008;
            ovl07_8016ecb8();
            ovl07_D_80171ddb = 10;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 10:
        if (ovl07_D_80171de8 == 60) {
            D_800e8b30 = ovl07_D_80171e80;
            D_800c76b0.s18000.f1A3C |= 8;
            ovl07_801708a4();
            D_800c76b0.s18000.f1A3C &= ~0x00040000;
            func_8004cca8(1, 2);
            func_8004cd88(1);
            ovl07_D_80171ddb = 11;
            ovl07_D_80171de8 = 0;
            D_800c76b0.s18000.f1A3C &= ~8;
        }
        break;
    case 11:
        if (ovl07_D_80171df4 & 0x200) {
            ovl07_80171240(4);
            ovl07_80171294(0, 0, 1, 0);
            ovl07_D_80171df4 |= 0x800;
            ovl07_8016ebd0();
            func_800777d8(0x11000000);
            ovl07_D_80171ddb = 12;
        } else {
            ovl07_D_80171ddb = 14;
        }
        ovl07_D_80171de8 = 0;
        ovl07_D_80171dd8 = 1;
        break;
    case 12:
        if ((D_800c76b0.s18000.f025C & 0x800) && ovl07_D_80171de8 >= 181U && ovl07_D_80171dd8 == 1) {
            ovl07_D_80171de8 = 341;
        }
        if (ovl07_D_80171de8 == 40 && ovl07_D_80171dd8 == 0) {
            ovl07_801700ac(0x04000000, 1, 0);
            ovl07_D_80171dd8 = 1;
            ovl07_D_80171de8 = 0;
        }
        if (ovl07_D_80171de8 >= 341U) {
            ovl07_801700ac(0x04000000, 0, 0);
            ovl07_D_80171df4 |= 0x2008;
            ovl07_8016ecb8();
            ovl07_D_80171ddb = 13;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 13:
        if (ovl07_D_80171de8 == 60) {
            D_800e8b30 = ovl07_D_80171e80;
            D_800c76b0.s18000.f1A3C |= 9;
            ovl07_801708a4();
            D_800c76b0.s18000.f1A3C &= ~0x00040000;
            func_8004cca8(1, 2);
            func_8004cd88(1);
            ovl07_D_80171ddb = 14;
            ovl07_D_80171de8 = 0;
            D_800c76b0.s18000.f1A3C &= ~8;
            D_800c76b0.s18000.f1A3C &= ~1;
        }
        break;
    case 14:
        if (ovl07_D_80171df4 & 0x400) {
            ovl07_80171240(3);
            ovl07_80171294(0, 0, 1, 0);
            ovl07_D_80171df4 |= 0x800;
            ovl07_8016ebd0();
            func_800777d8(0x21000000);
            ovl07_D_80171ddb = 15;
            ovl07_D_80171de8 = 0;
            ovl07_D_80171dd8 = 1;
        } else {
            ovl07_8016eb74();
        }
        break;
    case 15:
        if (ovl07_D_80171de8 == 40 && ovl07_D_80171dd8 == 0) {
            ovl07_801700ac(0x08000000, 5, 0);
        }
        if (ovl07_D_80171de8 == 60) {
            ovl07_801700ac(0x20000000, 1, 0);
        }
        if (ovl07_D_80171de8 == 240) {
            ovl07_801700ac(0x28000000, 0, 0);
            ovl07_801700ac(0x10000000, 5, 0);
        }
        if (ovl07_D_80171de8 == 260) {
            ovl07_801700ac(0x40000000, 1, 0);
        }
        if (ovl07_D_80171de8 >= 441U) {
            ovl07_801700ac(0x40000000, 0, 0);
            ovl07_D_80171df4 |= 0x2008;
            ovl07_8016ecb8();
            ovl07_D_80171ddb = 16;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 16:
        if (ovl07_D_80171de8 == 30) {
            ovl07_801700ac(0x50000000, 0, 0);
            ovl07_8016eb74();
        }
        break;
    case 17:
        if (D_80119e70 == 0) {
            sp18 = 0x30FF;
            D_80119ea0 = &sp18;
            D_80119ee4[0].f1 = 0;
            D_80119ee4[0].f4 = 100;
            D_80119ee4[0].f6 = 100;
            func_80076c84();
            func_800777d8(0x01000000);
            ovl07_8016ebd0();
            ovl07_D_80171df0 = 0x10101000;
            ovl07_D_80171ddb = 18;
            ovl07_D_80171de8 = 0;
        }
        break;
    case 18:
        if (ovl07_D_80171de8 == 180) {
            ovl07_801700ac(1, 5, 0);
        }
        if (ovl07_D_80171de8 == 200) {
            ovl07_801700ac(4, 1, 0);
        }
        if (ovl07_D_80171de8 == 500) {
            ovl07_801700ac(4, 0, 0);
            ovl07_D_80171df4 |= 0x2008;
            ovl07_8016ecb8();
        }
        if (ovl07_D_80171de8 == 640) {
            ovl07_801700ac(2, 5, 0);
        }
        if (ovl07_D_80171de8 == 660) {
            ovl07_801700ac(8, 1, 0);
        }
        if (ovl07_D_80171de8 == 1060) {
            ovl07_801700ac(8, 0, 0);
            ovl07_D_80171df4 |= 0x2008;
            ovl07_8016ecb8();
            func_80077430(180, 24);
        }
        if (ovl07_D_80171de8 == 1200) {
            ovl07_8016eb74();
        }
        break;
    }
    ovl07_D_80171de8++;
}
