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
        u8 pad0[0x1CA4];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        u8 *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
        u8 pad1CF0[0x50];
        u8 *f1D40;
    } s18000;
} GameState;

extern s32 func_80033144(void *, void *);
extern u32 func_80033604(void);
extern s32 func_8004276c();
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern s32 func_80077d18();
extern s32 func_80089d54();
extern void ovl33_80166510(void *, void *);
extern void ovl33_80166598(void *, void *);
extern GameState D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e1134;
extern SVECTOR ovl33_D_801671f8[];

void ovl33_801643ec(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    u8 *p = *(u8 **)(arg0 + 0x234);
    s32 val;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        s32 r;
        *(s32 *)(arg0 + 0x1E8) = 0;
        r = (func_80033604() & 3) * 4;
        *(u16 *)(arg0 + 0x64) = ovl33_D_801671f8[*(u8 *)(arg0 + 0x2B4) + r].vx;
        *(u16 *)(arg0 + 0x66) = ovl33_D_801671f8[*(u8 *)(arg0 + 0x2B4) + r].vy;
        *(u16 *)(arg0 + 0x68) = ovl33_D_801671f8[*(u8 *)(arg0 + 0x2B4) + r].vz;
        *(u16 *)(arg0 + 0x1F6) = 0x40;
        *(s8 *)(arg0 + 0x206) = 0;
        *(u16 *)(arg0 + 0x1F4) = 0;
        *(s8 *)(arg0 + 0x2B5) = 0;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(p + 0x124) = 0;
        *(u32 *)p |= 1;
        func_80077d18(0, arg0);
        *(u8 *)(D_800c76b0.s18000.f1D40 + 0x2C4) &= ~(1 << (*(u8 *)(arg0 + 0x2B4) + 4));
    }
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(u16 *)(p + 0x124) += *(u16 *)(arg0 + 0x1F4);
        *(u16 *)(arg0 + 0x1F4) += 8;
        if (*(s16 *)(p + 0x124) >= 0xC01) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = 0x02001F00;
        }
        *(u16 *)(arg0 + 0x68) -= *(u16 *)(arg0 + 0x1F6);
        *(u16 *)(arg0 + 0x1F6) -= 4;
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x80);
        *(u16 *)(p + 0x124) += *(u16 *)(arg0 + 0x1F4);
        *(u16 *)(arg0 + 0x1F4) += 0x10;
        if (*(s16 *)(p + 0x124) >= 0x1001) {
            *(u16 *)(p + 0x124) = 0x1000;
            *(u8 *)(arg0 + 6) = 3;
            func_80077d18(0xF, arg0);
        }
    case 3:
        *(u16 *)(arg0 + 0x68) -= *(u16 *)(arg0 + 0x1F6);
        if (*(u8 *)(arg0 + 6) == 3) {
            *(u16 *)(arg0 + 0x1F6) -= 4;
        }
        ovl33_80166510(arg0, *(u8 **)(arg0 + 0x234));
        {
            u8 *base = *(u8 **)(arg0 + 0x234);
            p = base + 0x468;
            sp10.vx = 0x5DC;
            sp10.vy = 0;
            sp10.vz = 0;
            func_8004276c(base + 0x4A0, &sp10, &sp10);
        }
        sp10.vy += *(u16 *)(p + 0x52);
        sp10.vz += *(u16 *)(p + 0x56);
        if (sp10.vy > 0 && *(s8 *)(arg0 + 0x206) == 0) {
            *(u8 *)(arg0 + 6) = 4;
        }
        if (sp10.vy < -0x1388 && *(s8 *)(arg0 + 0x206) == 0) {
            *(u8 *)(arg0 + 6) = 4;
        }
        if (sp10.vz < -0x6978 && *(s8 *)(arg0 + 0x206) == 0) {
            *(u8 *)(arg0 + 6) = 4;
        }
        if (sp10.vz >= -0x4D57 && *(s8 *)(arg0 + 0x206) == 0) {
            *(u8 *)(arg0 + 6) = 4;
        }
        if ((*(u16 *)(arg0 + 0x2BC) & 2) && D_800c76b0.s18000.f1CEF == 0) {
            s32 side;
            func_80059e00(0xF, 1);
            side = func_80033144(arg0, &D_800e1130);
            D_800c76b0.s18000.f1CD0 = arg0;
            D_800c76b0.s18000.f1CEF |= 0x80;
            D_800c76b0.s18000.f1CA4 = *(s32 *)(arg0 + 0x224);
            D_800c76b0.s18000.f1CA8 = *(s32 *)(arg0 + 0x228);
            D_800e1134 = ((~side & 1) << 16) + 0x05000000;
            func_80052bd0(3, 0);
            func_80052c6c(5, 0xFA, 0);
        }
        break;
    case 4:
        *(u16 *)(arg0 + 0x1F6) = 0x40;
        *(u16 *)(arg0 + 0x1F4) = 0x3C;
        *(u8 *)(arg0 + 6) = 5;
        *(s8 *)(arg0 + 0x206) = 1;
        func_80077d18(2, arg0);
        *(s8 *)(arg0 + 0x2BE) = 7;
        *(s8 *)(arg0 + 0x2BF) = 1;
    case 5:
        *(u16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x1F4) == -1) {
            *(u8 *)(arg0 + 6) = 6;
            *(s32 *)(arg0 + 0x1E8) = 0x3F00;
            *(u16 *)(arg0 + 0x1F4) = 8;
            *(s16 *)(arg0 + 0x2B6) = *(u16 *)(arg0 + 0x2A) + 0x2000;
            *(u16 *)(arg0 + 0x2B8) = *(u16 *)(p + 0x124);
        }
        *(u16 *)(p + 0x5C) += *(u16 *)(arg0 + 0x1F6);
        *(u16 *)(p + 0x1D4) -= *(u16 *)(arg0 + 0x1F6);
        *(u16 *)(p + 0x34C) -= *(u16 *)(arg0 + 0x1F6);
        *(u16 *)(p + 0x4C4) -= *(s16 *)(arg0 + 0x1F6) >> 1;
        *(u16 *)(arg0 + 0x1F6) -= *(s8 *)(arg0 + 0x206) * 2;
        if (*(s16 *)(arg0 + 0x1F6) == 0) {
            *(u16 *)(arg0 + 0x1F4) = 0;
        }
        ovl33_80166598(arg0, *(u8 **)(arg0 + 0x234));
        p = *(u8 **)(arg0 + 0x234);
        if ((u32)(((*(s16 *)(arg0 + 0x68) + *(s16 *)(p + 0x5C) + *(s16 *)(p + 0x1D4) + *(s16 *)(p + 0x34C) + *(s16 *)(p + 0x4C4)) & 0xFFF) - 0x801) < 0x7FFU) {
            *(s16 *)(p + 0x5C) -= *(u16 *)(arg0 + 0x1F6);
            *(s16 *)(p + 0x1D4) += *(u16 *)(arg0 + 0x1F6);
            *(s16 *)(p + 0x34C) += *(u16 *)(arg0 + 0x1F6);
            *(s16 *)(p + 0x4C4) += *(s16 *)(arg0 + 0x1F6) >> 1;
            ovl33_80166598(arg0, *(u8 **)(arg0 + 0x234));
            *(u16 *)(arg0 + 0x1F6) = 0;
            *(s8 *)(arg0 + 0x206) = 0;
        }
        break;
    case 6:
        *(u16 *)(arg0 + 0x2BC) |= 1;
        *(u32 *)p = (*(u32 *)p & ~0x400) | 0x2000;
        *(u32 *)(p + 0x178) &= ~0x800;
        val = *(s16 *)(arg0 + 0x2B6) - *(s32 *)(arg0 + 0x28);
        *(u16 *)(p + 0x124) = (((val << 8) / 0x2000) * *(s16 *)(arg0 + 0x2B8)) >> 8;
        *(u16 *)(arg0 + 0x1F4) = 0;
        break;
    case 7:
        if (*(s16 *)(arg0 + 0x1F4) < 0xA) {
            *(u16 *)(p + 0x5C) -= *(s16 *)(arg0 + 0x1F4) * 2;
            *(u16 *)(p + 0x1D4) += *(s16 *)(arg0 + 0x1F4) * 2;
            *(u16 *)(p + 0x34C) += *(s16 *)(arg0 + 0x1F4) * 2;
            *(u16 *)(p + 0x4C4) += *(u16 *)(arg0 + 0x1F4);
            ovl33_80166598(arg0, *(u8 **)(arg0 + 0x234));
        }
        if ((u32)(*(u16 *)(arg0 + 0x1F4) - 6) < 0x4AU) {
            *(s32 *)(arg0 + 0x28) += (s32)(func_80033604() & 0xF) * (1 - ((*(u16 *)(arg0 + 0x1F4) & 1) * 2));
            *(s32 *)(arg0 + 0x2C) += (s32)(func_80033604() & 0xF) * (1 - ((*(u16 *)(arg0 + 0x1F4) & 1) * 2));
            *(s32 *)(arg0 + 0x30) += (s32)(func_80033604() & 0xF) * (1 - ((*(u16 *)(arg0 + 0x1F4) & 1) * 2));
        }
        if (*(s16 *)(arg0 + 0x1F4) >= 0x51) {
            *(u16 *)(p + 0x5C) += 4;
            *(u16 *)(p + 0x1D4) -= 4;
            *(u16 *)(p + 0x34C) -= 4;
            *(u16 *)(p + 0x4C4) -= 2;
            ovl33_80166598(arg0, *(u8 **)(arg0 + 0x234));
        }
        if (*(s16 *)(arg0 + 0x1F4) == 0x5A) {
            *(u8 *)(arg0 + 6) = 8;
        }
        val = *(s16 *)(arg0 + 0x2B6) - *(s32 *)(arg0 + 0x28);
        *(u16 *)(p + 0x124) = (((val << 8) / 0x2000) * *(s16 *)(arg0 + 0x2B8)) >> 8;
        *(u16 *)(arg0 + 0x1F4) += 1;
    case 8:
        *(s8 *)(arg0 + 0x206) = 0;
        *(s32 *)(arg0 + 0x1E8) = 0x3F00;
        val = *(s16 *)(arg0 + 0x2B6) - *(s32 *)(arg0 + 0x28);
        *(u16 *)(p + 0x124) = (((val << 8) / 0x2000) * *(s16 *)(arg0 + 0x2B8)) >> 8;
        break;
    case 9:
        *(u16 *)(arg0 + 0x68) -= 1;
        *(u16 *)(p + 0x124) += 0x80;
        if (*(s16 *)(arg0 + 0x2B8) < *(s16 *)(p + 0x124)) {
            *(u16 *)(p + 0x124) = *(u16 *)(arg0 + 0x2B8);
            *(u32 *)p = (*(u32 *)p | 0x400) & ~0x2000;
            *(u32 *)(p + 0x178) |= 0x800;
            *(u8 *)(arg0 + 6) = 0xA;
            *(u16 *)(arg0 + 0x2BC) &= ~1;
            func_80077d18(0, arg0);
        }
        func_80089d54(arg0, arg1, arg2, 0x40);
        break;
    case 10:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(u16 *)(p + 0x124) -= *(u16 *)(arg0 + 0x1F4);
        *(u16 *)(arg0 + 0x1F4) += 1;
        *(u16 *)(arg0 + 0x68) -= 1;
        if (*(s16 *)(p + 0x124) < 0) {
            *(u16 *)(p + 0x124) = 0;
            *(s32 *)(arg0 + 4) = 0x01000000;
        }
        break;
    }
}
