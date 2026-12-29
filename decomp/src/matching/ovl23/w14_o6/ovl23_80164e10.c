typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x264];
        u32 f0264;
        u8 pad268[0x17F4];
        s32 f1A5C;
        s32 f1A60;
        u8 pad1A64[0x1C];
        s32 f1A80;
        u8 pad1A84[0x24];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x32];
        u16 f1AE6;
        u8 pad1AE8[0x1CC];
        u8 *f1CB4;
    } s18000;
    u8 pad_gap[0x8000 - 0x1CB8];
    struct {
        u8 pad0[0x15FC];
        s16 f15FC;
    } s20000;
} GameState;

typedef struct {
    u8 pad[0xE];
    u8 f0E;
    u8 f0F;
} StructE9174;

extern s32 func_80004a6c();
extern u32 func_80033604(void);
extern s32 func_80035b84();
extern s32 func_80037780();
extern s32 func_800385a4();
extern s32 func_80038e98();
extern s32 func_80038f40();
extern s32 func_80052bd0();
extern s32 func_80052d10();
extern s32 func_80077adc();
extern s32 func_80083c14();
extern s32 func_80089d54();
extern s32 ovl23_80161cf0();
extern s32 ovl23_80161e28();
extern void ovl23_80162140(void *);
extern s32 ovl23_801621e8();
extern s32 ovl23_80162f84();
extern s32 ovl23_801630b0();
extern GameState D_800c76b0;
extern s32 D_800e1158;
extern s32 D_800e9028;
extern s32 D_800e90f8;
extern StructE9174 D_800e9174;
extern s16 ovl23_D_801666a0;
extern s16 ovl23_D_801666a2;
extern u16 ovl23_D_801666a4;
extern s16 ovl23_D_801666a6;

void ovl23_80164e10(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    u8 *pl = D_800c76b0.s18000.f1CB4;
    u8 *parts = *(u8 **)(arg0 + 0x234);

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u16 ox = *(u16 *)(arg0 + 0x2A);
        u16 oz = *(u16 *)(arg0 + 0x32);
        u16 px, pz, pr;
        *(s32 *)(arg0 + 0x28) = -0x38D3;
        *(s32 *)(arg0 + 0x30) = -0x392C;
        *(s16 *)(arg0 + 0x66) = 0x598;
        *(s16 *)(arg0 + 0x1F6) = 0;
        *(s8 *)(arg0 + 0x206) = 0;
        *(u32 *)arg0 |= 0xA;
        *(s32 *)(arg0 + 0x1E8) = 0x050A0000;
        *(u16 *)(arg0 + 0x2CC) = ox;
        *(u16 *)(arg0 + 0x2CE) = oz;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        *(u16 *)(arg0 + 0x2B8) |= 4;
        func_80089d54(arg0, arg1, arg2, 0x1000);
        D_800e90f8 = 1;
        px = (u16)D_800c76b0.s18000.f1AA8;
        pz = (u16)D_800c76b0.s18000.f1AB0;
        D_800c76b0.s18000.f1AA8 = -0x4A51;
        D_800c76b0.s18000.f1AAC = 0xC8;
        D_800c76b0.s18000.f1AB0 = -0x517D;
        pr = D_800c76b0.s18000.f1AE6;
        D_800c76b0.s18000.f1AE6 = 0x1151;
        D_800c76b0.s18000.f1A60 |= 0x80000000U;
        D_800c76b0.s18000.f1A60 |= 0x01000000U;
        D_800c76b0.s18000.f1A5C |= 0x10;
        ovl23_D_801666a0 = px;
        ovl23_D_801666a2 = pz;
        ovl23_D_801666a4 = pr;
        ovl23_D_801666a6 = D_800c76b0.s20000.f15FC;
        D_800c76b0.s18000.f1A5C |= 0x100;
        func_80083c14(0xB);
        D_800e9174.f0F = 1;
        *(s16 *)(arg0 + 0x272) = 1;
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(u8 *)(arg0 + 6) += 1;
    }
    case 1:
        if (*(s16 *)(arg0 + 0x1F6) != 0) {
            D_800c76b0.s18000.f0264 |= 0x100;
        } else {
            D_800c76b0.s18000.f0264 |= 0x140;
            *(s8 *)(arg0 + 0x206) = 1;
        }
        if (*(s8 *)(arg0 + 0x206) == 8) {
            func_80038e98(2, 0xD, 0);
        }
        if (*(s8 *)(arg0 + 0x206) > 0) {
            *(s8 *)(arg0 + 0x206) += 1;
        }
        if (*(s16 *)(arg0 + 0x272) == 2) {
            *(s16 *)(arg0 + 0x1F6) = 1;
            D_800c76b0.s18000.f1A60 &= ~0x80000000U;
        }
        if (*(s16 *)(arg0 + 0x272) != 3) {
            break;
        }
        D_800c76b0.s18000.f1A60 |= 0x80000000U;
        func_80083c14(8);
        D_800e9174.f0F = 1;
        D_800c76b0.s18000.f1A80 |= 0x80400;
        ovl23_801630b0(arg0, 0x2710);
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(u8 *)(arg0 + 6) += 1;
    case 2:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (*(s16 *)(arg0 + 0x1F4) == 1) {
            func_800385a4(0x020D1000, 0x80, pl + 0x1060, &sp10);
            func_80077adc(0x01000001, &D_800e1158);
        }
        if (*(s16 *)(arg0 + 0x1F4) == 0xF) {
            D_800c76b0.s18000.f1A60 |= 0x10000000;
        }
        *(s16 *)(arg0 + 0x1F4) += 1;
        if (*(s16 *)(arg0 + 0x1F4) == 0x28) {
            *(u8 *)(arg0 + 6) += 1;
        }
        break;
    case 3:
        D_800c76b0.s18000.f1A60 &= ~0x10000000;
        func_80038e98(3, 0xA, 0);
        func_80038f40(0x80);
        func_80083c14(9);
        D_800e9174.f0F = 1;
        ovl23_801630b0(arg0, 0x1388);
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(u8 *)(arg0 + 6) += 1;
    case 4:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (*(s16 *)(arg0 + 0x1F4) == 1) {
            func_800385a4(0x020D1000, 0x81, pl + 0x1060, &sp10);
            func_80077adc(0x01000001, &D_800e1158);
        }
        if (*(s16 *)(arg0 + 0x1F4) == 7) {
            D_800c76b0.s18000.f1A60 |= 0x10000000;
        }
        *(s16 *)(arg0 + 0x1F4) += 1;
        if (*(s16 *)(arg0 + 0x1F4) == 0x20) {
            *(u8 *)(arg0 + 6) += 1;
        }
        break;
    case 5:
        D_800c76b0.s18000.f1A60 &= ~0x10000000;
        func_80038e98(3, 0xA, 0);
        func_80038f40(0x81);
        func_80083c14(0xA);
        D_800e9174.f0F = 1;
        ovl23_801630b0(arg0, 0xBB8);
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(u8 *)(arg0 + 6) += 1;
    case 6:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (*(s16 *)(arg0 + 0x1F4) == 1) {
            func_800385a4(0x270A1000, 0x82, pl + 0x1060, &sp10);
            func_80077adc(0x01000001, &D_800e1158);
        }
        *(s16 *)(arg0 + 0x1F4) += 1;
        if (*(s16 *)(arg0 + 0x1F4) == 0xA) {
            *(u8 *)(arg0 + 6) += 1;
            func_80038f40(0x82);
            func_80052bd0(6, 3);
            func_80052d10(0x3C, 0xFA, 0, 0);
        }
        break;
    case 7:
        func_80038f40(0x82);
        D_800e9174.f0E = 5;
        D_800c76b0.s18000.f1A5C |= 4;
        *(u32 *)arg0 |= 0x400;
        sp10.vx = *(u16 *)(arg0 + 0x2A);
        sp10.vy = -0x708;
        sp10.vz = *(u16 *)(arg0 + 0x32);
        func_80037780(0x031F5000, 0, &D_800e9028, &sp10);
        func_80077adc(0x010A0001, arg0 + 0x28);
        func_80077adc(0x020F0001, arg0 + 0x28);
        func_80038f40(0x90);
        func_80038f40(0x91);
        func_80038f40(0x92);
        func_80038f40(0x93);
        func_80038f40(0x94);
        func_80038f40(0x95);
        func_80038f40(0x96);
        func_80038f40(0x97);
        func_80038f40(0x98);
        func_80038f40(0x99);
        func_80038f40(0x9A);
        func_80038f40(0x9B);
        func_80038f40(0x9C);
        func_80038f40(0x9D);
        func_80038f40(0x9E);
        func_80004a6c(0, 3);
        D_800c76b0.s18000.f1A5C |= 0x20;
        ovl23_80161cf0(arg0);
        ovl23_80162f84(arg0, 0);
        ovl23_80162f84(arg0, 3);
        ovl23_80162f84(arg0, 5);
        ovl23_80162f84(arg0, 7);
        ovl23_80162f84(arg0, 0xD);
        ovl23_80162f84(arg0, 0x14);
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(u16 *)(arg0 + 0x1AA) |= 0x4000;
        *(u8 *)(arg0 + 6) += 1;
    case 8:
        ovl23_80161e28(arg0);
        if ((*(s16 *)(arg0 + 0x1F4))++ < 0xE) {
            sp10.vx = *(u16 *)(arg0 + 0x2A) + ((s8)func_80033604() * 0x14);
            sp10.vy = ((s8)func_80033604() * 0x14) - 0x9C4;
            sp10.vz = *(u16 *)(arg0 + 0x32) + ((s8)func_80033604() * 0x14);
            func_80037780(0x031F5000, 0, &D_800e9028, &sp10);
        }
        if (*(s16 *)(arg0 + 0x1F4) == 0x10) {
            D_800c76b0.s18000.f1A5C &= ~4;
            *(s32 *)(parts + 0) = 0;
            *(s32 *)(parts + 0x468) = 0;
            *(s32 *)(parts + 0x758) = 0;
            *(s32 *)(parts + 0xA48) = 0;
            *(s32 *)(parts + 0x1318) = 0;
            *(s32 *)(parts + 0x1D60) = 0;
            ovl23_80162140(arg0);
        }
        if (!(D_800c76b0.s18000.f1A5C & 0x20)) {
            func_80035b84(arg0);
            D_800c76b0.s18000.f1AAC = 0;
            D_800c76b0.s18000.f1AA8 = ovl23_D_801666a0;
            D_800c76b0.s18000.f1AB0 = ovl23_D_801666a2;
            D_800c76b0.s18000.f1AE6 = ovl23_D_801666a4;
            *(s8 *)(arg0 + 0x2D2) = 0;
            *(u8 *)(arg0 + 6) += 1;
        }
        break;
    case 9:
        if (*(s16 *)(arg0 + 0x272) == 4) {
            s32 r;
            D_800e9174.f0E = 2;
            ovl23_801621e8(arg0, *(s16 *)(arg0 + 0x2CC), *(s16 *)(arg0 + 0x2CE));
            r = ovl23_D_801666a6;
            *(s32 *)(arg0 + 0x28) = *(s16 *)(arg0 + 0x2CC);
            *(s32 *)(arg0 + 0x30) = *(s16 *)(arg0 + 0x2CE);
            func_80083c14(r);
            D_800e9174.f0F = 1;
            D_800c76b0.s18000.f1A60 &= ~0x80000000U;
            D_800c76b0.s18000.f1A60 &= ~0x01000000U;
            D_800c76b0.s18000.f1A80 &= ~0x80400;
            *(u8 *)(arg0 + 6) += 1;
        }
        break;
    }
}
