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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 raw[4];
} Table4;

typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x20];
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad00[0x50];
    s32 f50;
    u8 pad54[0xBB8];
    s32 fC0C;
    s32 fC10;
    s32 fC14;
} PlParts;

typedef struct {
    u32 f00;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xA];
    s16 f212;
    u8 pad214[0x10];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xE];
    s8 f26E;
    u8 f26F;
    u8 pad270[0x54];
    u16 f2C4;
    s16 f2C6;
    u16 f2C8;
} Work;

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x38];
        u16 f1A78;
        u8 pad1A7A[0xA];
        union {
            s32 w;
            struct { u8 b0; s8 b1; s8 b2; u8 b3; } b;
        } f1A84;
        u8 pad1A88[0x20];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        u8 pad1AAC[4];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x18A];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[8];
        PlParts *f1CB4;
        u8 pad1CB8[0x18];
        Work *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState;

extern void func_80032bd8(Work *, s32, s32);
extern s32 func_80032d14(s16, s16, s16, s16);
extern void func_80032dbc(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s16, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern void func_80077d18(s32, Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern s32 ovl19_80163da0(void);
extern void ovl19_80164980(Work *, s16, s16);

extern GameState D_800c76b0;
extern s32 D_800e1134;
extern Table4 ovl19_D_801653c8;

void ovl19_80162f14(Work *arg0, s32 arg1, s32 arg2) {
    s32 ox, oz;
    SVECTOR sv;
    s32 pad[8];
    Table4 tbl;

    tbl = ovl19_D_801653c8;
    if (arg0->f04.b.b2 < 9) {
        if (D_800c76b0.s18000.f1A78 & 1) {
            arg0->f04.b.b2 = 9;
        }
        if (arg0->f04.b.b2 < 9 && (D_800c76b0.s18000.f1CEF & 0x80)) {
            arg0->f04.b.b2 = 9;
        }
    }

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x07000300;
        arg0->f04.b.b2 = 1;
        arg0->f2C4 = func_80032d14(D_800c76b0.s18000.f1AA8.h.lo, D_800c76b0.s18000.f1AB0.h.lo, arg0->f28.h.lo, arg0->f30.h.lo);
        arg0->f2C4 = (arg0->f2C4 - D_800c76b0.s18000.f1AE6) & 0xFFF;
        arg0->f1F4 = 0x40 - ((func_80033604() & 1) << 7);
        arg0->f2C6 = (func_80033604() & 0x3F) + 0x186;
        arg0->f2C8 &= 0xFFFE;
        arg0->f26F |= 0x80;
        func_80052c6c(8, 0x50, 0);
    case 1:
        {
            s32 diff;
            func_80089d54(arg0, arg1, arg2, 0x200);
            ovl19_80164980(arg0, 0x12C, arg0->f2C4 + D_800c76b0.s18000.f1AE6);
            arg0->f2C4 += arg0->f1F4;
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x400);
            {
                s32 y = arg0->f2C;
                arg0->f2C = y - 0x96;
                y -= 0x1C2;
                diff = D_800c76b0.s18000.f1CB4->f50 - y;
            }
            if (diff < 0) {
                diff = -diff;
            }
            if ((u16)diff < 0x12CU) {
                arg0->f04.b.b2 = 2;
            }
        }
        break;
    case 2:
        arg0->f04.b.b2 = 3;
        arg0->f1F4 = (func_80033604() & 0x1F) + 0x3C;
        arg0->f1F6 = 4;
        arg0->f206 = 7;
        arg0->f207 = 8;
    case 3:
        func_80089d54(arg0, arg1, arg2, 0x200);
        ovl19_80164980(arg0, 0x12C, arg0->f2C4 + D_800c76b0.s18000.f1AE6);
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x400);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 4;
        }
        arg0->f2C -= 3;
        arg0->f2C4 += arg0->f1F6;
        arg0->f1F6 += arg0->f207;
        if (--arg0->f206 == -1) {
            arg0->f206 = 0xF;
            arg0->f207 *= -1;
        }
        arg0->f2C6 -= ovl19_80163da0() * 0x10;
        if (arg0->f2C6 < 0) {
            arg0->f04.b.b2 = 9;
            arg0->f66 += 0x800;
        }
        break;
    case 4:
        arg0->f1F4 = (func_80033604() & 0xF) + 0xF;
        arg0->f04.b.b2 = 5;
        if (func_80033604() & 1) {
            func_80077d18(1, arg0);
        }
        arg0->f207 = 0;
        func_80052c6c(8, 0x64, 0);
    case 5:
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (--arg0->f1F4 == -1) {
            if (D_800c76b0.s18000.f1A84.b.b0 != 5) {
                D_800c76b0.s18000.f1A84.b.b0 = 5;
                D_800c76b0.s18000.f1A84.b.b1 = 0;
                D_800c76b0.s18000.f1A84.b.b2 = 0;
            }
            D_800c76b0.s18000.f1CD0 = arg0;
            D_800c76b0.s18000.f1CA4 = arg0->f224;
            D_800c76b0.s18000.f1CA8 = arg0->f228;
            arg0->f207 = -0x7C;
        }
        if (arg0->f207 & 0x80) {
            arg0->f207--;
            if (!(arg0->f207 & 0x7F)) {
                arg0->f04.b.b2 = 6;
            }
        }
        ovl19_80164980(arg0, 0x12C, arg0->f2C4 + D_800c76b0.s18000.f1AE6);
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x400);
        arg0->f2C6 -= ovl19_80163da0() * 0x10;
        if (arg0->f2C6 < 0) {
            arg0->f04.b.b2 = 9;
            arg0->f66 += 0x800;
        }
        break;
    case 6:
        {
            u32 ang;
            s32 diff;
            arg0->f1F6 = 0x140;
            ang = (0x340 - arg0->f2C4) & 0xFFF;
            if (ang < 0x280U) {
                arg0->f1F6 = 0;
                arg0->f2C4 = 0x200;
            }
            arg0->f2C4 -= arg0->f1F6;
            if (ang < 0x801U) {
                arg0->f2C4 += arg0->f1F6 * 2;
            }
            arg0->f2C -= 0xC8;
            diff = D_800c76b0.s18000.f1CB4->fC10 - arg0->f2C;
            if (diff < 0) {
                diff = -diff;
            }
            if ((u16)diff < 0xC8U) {
                arg0->f04.b.b2 = 7;
            }
            ovl19_80164980(arg0, 0x12C, arg0->f2C4 + D_800c76b0.s18000.f1AE6);
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x400);
            arg0->f2C6 -= ovl19_80163da0() * 0x10;
            if (arg0->f2C6 < 0) {
                arg0->f04.b.b2 = 9;
                arg0->f66 += 0x800;
            }
        }
        break;
    case 7:
        arg0->f1E8.w = 0x08000700;
        arg0->f04.b.b2 = 8;
        arg0->f1F4 = (func_80033604() & 0xF) + 0x2D;
        if (--arg0->f1F2 < 0) {
            arg0->f2C8 |= 1;
        }
        if (func_80059e00(0xA, 0) == 2) {
            arg0->f04.b.b2 = 0xB;
            D_800c76b0.s18000.f1A3C |= 0x100;
            D_800c76b0.s18000.f1CEF |= 0x80;
            break;
        }
    case 8:
        {
            func_80089d54(arg0, arg1, arg2, 0x200);
            ox = D_800c76b0.s18000.f1AA8.w;
            D_800c76b0.s18000.f1AA8.w = D_800c76b0.s18000.f1CB4->fC0C;
            oz = D_800c76b0.s18000.f1AB0.w;
            D_800c76b0.s18000.f1AB0.w = D_800c76b0.s18000.f1CB4->fC14;
            ovl19_80164980(arg0, 0x15E, arg0->f2C4 + D_800c76b0.s18000.f1AE6);
            D_800c76b0.s18000.f1AA8.w = ox;
            D_800c76b0.s18000.f1AB0.w = oz;
            func_80032dbc(arg0, ox, oz, 0x400);
            if (--arg0->f1F4 == -1) {
                arg0->f04.b.b2 = 9;
                arg0->f66 += 0x800;
            }
            if (!(arg0->f1F4 & 3) && arg0->f1F4 >= 0xB) {
                Part *p = arg0->f234;
                sv.vx = 0x64;
                sv.vy = 0xC8;
                sv.vz = 0;
                func_80037780((((func_80033604() & 0xFF) * 2) + 0x5F4) | 0x10000, arg0->f66 - (((func_80033604() & 0xFF) * 4) - 0xA00), p[3].f38, &sv);
            }
            if (!(arg0->f1F4 & 7)) {
                func_80077d18(tbl.raw[func_80033604() & 3], arg0);
                func_80052bd0((func_80033604() & 1) + 1, func_80033604() & 3);
                func_80052c6c((func_80033604() & 3) + 2, 0x96, func_80033604() & 3);
            }
        }
        break;
    case 9:
        arg0->f1E2 = 0x64;
        arg0->f1E0 = 0x78;
        arg0->f04.b.b2 = 0xA;
        arg0->f1E4 = 0;
        arg0->f1F4 = 0;
        arg0->f1E8.w = 0x03000000;
        arg0->f66 = (arg0->f66 + 0x900) - ((func_80033604() & 0xFF) * 2);
        if (arg0->f2C8 & 1) {
            u32 r = func_80033604();
            u16 vy = D_800c76b0.s18000.f1AE6;
            arg0->f1E2 = 0x12C;
            arg0->f1E0 = 0xC8;
            arg0->f66 = vy - (((r & 0xFF) * 2) + 0x100);
        }
        if (!(D_800c76b0.s18000.f1CEF & 0x80)) {
            u8 st = D_800c76b0.s18000.f1A84.b.b0;
            if ((st | (((u32)arg0 << 1) & 1U)) == 5) {
                D_800c76b0.s18000.f1A84.b.b2 = 2;
                if (st == 5) {
                    goto c9_done;
                }
            }
            D_800c76b0.s18000.f1A84.b.b0 = 5;
            D_800c76b0.s18000.f1A84.b.b1 = 0;
            D_800c76b0.s18000.f1A84.b.b2 = 2;
            D_800c76b0.s18000.f1CD0 = arg0;
            D_800c76b0.s18000.f1CA4 = arg0->f224;
            D_800c76b0.s18000.f1CA8 = arg0->f228;
        c9_done:;
        }
        D_800c76b0.s18000.f1A78 |= 1;
        arg0->f26F &= 0x7F;
    case 10:
        if (arg0->f1E8.b.b1 == 1) {
            D_800c76b0.s18000.f1A78 &= 0xFFFE;
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        func_80032bd8(arg0, 0, 0);
        arg0->f1E2 += arg0->f1F4 * 0xF;
        arg0->f1F4++;
        if (arg0->f25E < arg0->f2C) {
            arg0->f2C = arg0->f25E;
            arg0->f04.w = 0x01010000;
            if (arg0->f2C8 & 1) {
                arg0->f04.w = 0x03010000;
                arg0->f26E = 0;
            }
        }
        break;
    case 11:
        arg0->f1E8.w = 0x0F000F00;
        arg0->f04.b.b2 = 0xC;
        arg0->f1F4 = 0x78;
        arg0->f1F6 = 0xFA;
        D_800c76b0.s18000.f1C72 = -1;
        D_800c76b0.s18000.f1A84.b.b2 = 4;
        D_800c76b0.s18000.f1CEF |= 0x80;
        arg0->f2C -= 0x64;
        arg0->f234[2].f00 |= 0x4000;
        arg0->f234[3].f00 |= 0x4000;
        arg0->f212 = 0x1000;
        arg0->f00 |= 0x800;
        func_80052bd0(2, 0);
        func_80052c6c(3, 0x96, 0);
        func_80052bd0(1, 3);
        func_80052c6c(2, 0x96, 5);
        func_80052bd0(2, 7);
        func_80052c6c(4, 0x96, 9);
        func_80052bd0(3, 0xC);
        func_80052c6c(2, 0x96, 0x10);
        func_80052bd0(2, 0x12);
        func_80052c6c(4, 0x96, 0x14);
        func_80052bd0(1, 0x16);
        func_80052c6c(3, 0x96, 0x1A);
        func_80052bd0(3, 0x16);
        func_80052c6c(3, 0x96, 0x1F);
        func_80052bd0(3, 0x1D);
        func_80052d10(0x14, 0xC8, 0x64, 0x25);
        func_80052bd0(2, 0x25);
        func_80052bd0(3, 0x29);
        func_80052bd0(3, 0x30);
        func_80052bd0(2, 0x37);
        func_80052c6c(0x50, 0x8C, 0x37);
        func_80052bd0(5, 0x46);
        func_80052c6c(0xF, 0xFA, 0x4B);
        func_80052bd0(3, 0x5A);
        func_80052c6c(0xA, 0xFA, 0x5F);
        func_80052d10(0x5A, 0xC8, 0, 0x87);
    case 12:
        {
            arg0->f212 -= 0xF;
            func_80089d54(arg0, arg1, arg2, 0x100);
            ox = D_800c76b0.s18000.f1AA8.w;
            D_800c76b0.s18000.f1AA8.w = D_800c76b0.s18000.f1CB4->fC0C;
            oz = D_800c76b0.s18000.f1AB0.w;
            D_800c76b0.s18000.f1AB0.w = D_800c76b0.s18000.f1CB4->fC14;
            ovl19_80164980(arg0, arg0->f1F6, arg0->f2C4 + D_800c76b0.s18000.f1AE6);
            D_800c76b0.s18000.f1AA8.w = ox;
            D_800c76b0.s18000.f1AB0.w = oz;
            func_80032dbc(arg0, ox, oz, 0x400);
            if (--arg0->f1F4 == -1) {
                arg0->f04.b.b2 = 0xD;
            }
            if (!(arg0->f1F4 & 3)) {
                Part *p = arg0->f234;
                sv.vx = 0x64;
                sv.vy = 0xC8;
                sv.vz = 0;
                func_80037780((((func_80033604() & 0xFF) * 2) + 0xDC4) | 0x10000, arg0->f66 - (((func_80033604() & 0xFF) * 4) - 0xA00), p[3].f38, &sv);
                func_80037780((((func_80033604() & 0xFF) * 2) + 0x5F4) | 0x10000, arg0->f66 - (((func_80033604() & 0xFF) * 4) - 0xA00), p[3].f38, &sv);
                func_80037780((((func_80033604() & 0xFF) * 2) + 0x5F4) | 0x10000, arg0->f66 - (((func_80033604() & 0xFF) * 4) - 0xA00), p[3].f38, &sv);
                if (arg0->f1F4 < 0x1E) {
                    func_80037780((((func_80033604() & 0xFF) * 2) + 0x9DC) | 0x30000, arg0->f66 - (((func_80033604() & 0xFF) * 4) - 0xA00), p[3].f38, &sv);
                }
            }
            if (!(arg0->f1F4 & 7)) {
                func_80077d18(tbl.raw[func_80033604() & 3], arg0);
            }
            if (arg0->f1F4 == 0x3C) {
                D_800c76b0.s18000.f1A84.b.b2 = 6;
                arg0->f234[1].f00 |= 0x4000;
                func_80077d18(4, arg0);
            }
            if (arg0->f1F4 < 0x3C) {
                arg0->f1F6 -= 2;
                arg0->f2C += 5;
            }
            if (arg0->f1F4 == 5) {
                s32 i;
                Part *p = arg0->f234;
                Part *p2;
                sv.vx = 0x64;
                sv.vy = 0xC8;
                sv.vz = 0;
                func_80037780(0x11F40, arg0->f66 + 0x800, p[3].f38, &sv);
                p2 = arg0->f234;
                for (i = 10; i != 0; i--) {
                    p2->f00 |= 0x4000;
                    p2++;
                }
                func_80077d18(4, arg0);
            }
        }
        break;
    case 13:
        arg0->f04.b.b2 = 0xE;
        D_800e1134 = 0x05000800;
        break;
    case 14:
        break;
    }
}
