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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x1A80 - 0x1A40];
        u32 f1A80;
        u8 pad1A84;
        u8 f1A85;
        u8 f1A86;
        u8 pad1A87;
        u8 f1A88;
        u8 pad1A89[0x1AA8 - 0x1A89];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1C86 - 0x1AB4];
        u8 f1C86;
        u8 pad1C87[0x1CA4 - 0x1C87];
        void *f1CA4;
        void *f1CA8;
        u8 pad1CAC[0x1CD0 - 0x1CAC];
        void *f1CD0;
        u8 pad1CD4[0x1CEF - 0x1CD4];
        u8 f1CEF;
        u8 pad1CF0[0x1D38 - 0x1CF0];
        u8 *f1D38[32];
        u8 pad1DB8[0x8000 - 0x1DB8];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 f1962;
    } s20000;
} GameState;

typedef struct {
    u32 f00;
    u32 f04;
} StructE1130;

extern void func_80032b5c(void *, s32);
extern void func_80032dbc(void *, s32, s32, s32);
extern u8 func_80033144(void *, void *);
extern s32 func_800331b8(void);
extern void func_800331fc(void *, s32, s32, s32);
extern void func_8003331c(void *, s32, s32, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, void *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern s32 func_80059e00(u8, s32);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);

extern GameState D_800c76b0;
extern StructE1130 D_800e1130;
extern u32 D_800e1134;
typedef struct { u8 v[4][2]; } Tbl8;
extern const Tbl8 ovl11_D_8016dd04;
extern const Tbl8 ovl11_D_8016dd0c;

void ovl11_80163ee4(u8 *arg0, s32 arg1, s32 arg2) {
    Tbl8 tbl1 = ovl11_D_8016dd04;
    SVECTOR sv;
    s32 pad[8];
    Tbl8 tbl2 = ovl11_D_8016dd0c;
    s32 idx;

    idx = *(u16 *)(arg0 + 0x1AA) & 1;
    if (*(u8 *)(arg0 + 8) == 0x17 || *(u8 *)(arg0 + 8) == 0x11) {
        idx += 2;
    }

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = (tbl1.v[idx][0] << 24) + 0xF00;
        *(u8 *)(arg0 + 6) = 1;
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x800);
        D_800c76b0.s18000.f1CD0 = arg0;
        func_800331fc(&D_800e1130, arg1, arg2, 0);
        D_800e1134 = (func_80033144(arg0, &D_800e1130) << 16) | 0x05000000;
        if (idx & 1) {
            D_800c76b0.s18000.f1A85 += 2;
        }
        D_800c76b0.s18000.f1CA4 = *(void **)(arg0 + 0x224);
        D_800c76b0.s18000.f1CA8 = *(void **)(arg0 + 0x228);
        D_800c76b0.s18000.f1CEF |= 0x80;
        *(u8 *)(arg0 + 0x26F) = 0xF;
        *(u32 *)(arg0) |= 0x1000;
        D_800c76b0.s18000.f1A80 |= 0x1000;
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            func_80077d18((func_80033604() & 1) ? 0xA : 0xB, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        func_80052d10(0x14, 0, 0xFA, 0);
        /* fallthrough */
    case 1:
        func_8003331c(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        *(s32 *)(arg0 + 0x1E8) = (tbl1.v[idx][0] + 1) << 24;
        *(u8 *)(arg0 + 6) = 3;
        *(u16 *)(arg0 + 0x1F4) = 0x94;
        /* fallthrough */
    case 3:
        func_8003331c(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        {
            s32 d = (func_800331b8() * 5) + 2;
            *(s16 *)(arg0 + 0x1F4) -= d;
        }
        if (*(s16 *)(arg0 + 0x1F4) < 0) {
            *(u8 *)(arg0 + 6) = 4;
            D_800c76b0.s18000.f1A86 = 4;
        }
        if (*(u8 *)(arg0 + 0x1E9) == tbl2.v[idx][0]) {
            s32 res;
            func_80052c6c(6, 0xFA, 0);
            func_80052bd0(0xA, 0);
            func_80052c6c(4, 0xFA, 0xF);
            func_80052bd0(4, 0xD);
            func_80077d18(3, arg0);
            res = func_80059e00(tbl2.v[idx][1], idx & 1);
            if (res & 1) {
                *(u8 *)(arg0 + 6) = 4;
                D_800c76b0.s18000.f1A86 = 4;
                D_800c76b0.s18000.f1C86 = 1;
            }
            if (res & 2) {
                *(u32 *)(arg0 + 4) = 0x01060000;
                D_800e1130.f04 = (func_80033144(arg0, &D_800e1130) << 16) | 0x06000000;
                D_800c76b0.s18000.f1A3C |= 0x100;
            }
        }
        break;
    case 4:
        *(s32 *)(arg0 + 0x1E8) = ((tbl1.v[idx][0] + 2) << 24) + 0x700;
        *(u8 *)(arg0 + 6) = 5;
        *(u16 *)(arg0 + 0x1F4) = 0;
        *(s8 *)(arg0 + 0x206) = 0;
        func_80052c6c(4, 0xFA, 0xA);
        /* fallthrough */
    case 5:
        if ((D_800c76b0.s20000.f1962 & 8) && !(*(u16 *)(arg0 + 0x2B6) & 0x60) && *(u8 *)(arg0 + 0x1E9) == 3 && !(idx & 1)) {
            if (!(((s32)(func_80033604() & 0xFF) >> (func_80033604() & 3)) & 0xF)) {
                *(s8 *)(arg0 + 0x2D8) = 1;
                *(u8 *)(arg0 + 0x2D9) = func_80033144(arg0, &D_800e1130);
                *(u8 *)(arg0 + 0x2D9) |= func_80033604() & 2;
                *(u16 *)(arg0 + 0x2B6) |= 0x40;
                if (*(u8 *)(arg0 + 0x2D9) & 2) {
                    *(u16 *)(arg0 + 0x2B6) = (*(u16 *)(arg0 + 0x2B6) & ~0x40) | 0x20;
                }
            }
        }
        func_8003331c(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x200);
        if (idx & 1) {
            if ((!(D_800c76b0.s18000.f1A88 & 1) && D_800c76b0.s18000.f1A88 < 0xC) || D_800c76b0.s18000.f1A88 == 0xC || D_800c76b0.s18000.f1A88 == 0xD) {
                if (*(u8 *)(arg0 + 0x1E9) == 0x16) {
                    u8 *p = *(u8 **)(arg0 + 0x234);
                    u32 flags = *(u32 *)(p + 0xBC0);
                    u8 *part = p + 0xBC0;
                    if (D_800c76b0.s20000.f1962 & 8) {
                        flags |= 0x4A;
                    }
                    *(u32 *)(p + 0xBC0) = flags;
                    *(u16 *)(part + 0x130) = *(u16 *)(arg0 + 0x66);
                    *(s16 *)(part + 0x138) = 0;
                    *(s16 *)(part + 0x134) = 0;
                    *(s16 *)(part + 0x132) = 0;
                    *(s16 *)(part + 0x136) = 0;
                    *(s16 *)(part + 0x13C) = 0;
                    *(s32 *)(part + 0x60) = 0x101040;
                    part = *(u8 **)(arg0 + 0x234);
                    sv.vx = 0;
                    sv.vy = -0x258;
                    sv.vz = 0;
                    func_80037780(0x08001000, *(s16 *)(arg0 + 0x66), part + 0x38, &sv);
                    func_80077d18(2, arg0);
                    func_80052c6c(4, 0xFA, 0);
                }
            } else {
                if (*(u8 *)(arg0 + 0x1E9) == 0x1B) {
                    if (D_800c76b0.s20000.f1962 & 8) {
                        *(u16 *)(arg0 + 0x2B6) |= 0x80;
                    }
                    func_80077d18(8, arg0);
                    func_80052c6c(4, 0xFA, 0);
                }
            }
            if (*(u8 *)(arg0 + 0x1E9) >= 0x17 && *(u8 *)(arg0 + 0x1E9) < 0x2A && (*(u8 *)(arg0 + 0x1E9) & 1)) {
                u8 *p = *(u8 **)(arg0 + 0x234);
                sv.vx = 0;
                sv.vy = 0x64;
                sv.vz = 0;
                func_80037780(0x1000, (s16)(*(u16 *)(arg0 + 0x66) + ((func_80033604() & 0xFF) * 4) - 0x200), p + 0xBF8, &sv);
            }
        }
        if (!(idx & 1)) {
            if (*(u8 *)(arg0 + 0x1E9) == 7) {
                *(u8 *)(arg0 + 6) = 7;
            }
        }
        break;
    case 6:
        *(u32 *)(arg0 + 4) = 0x07000000;
        *(s16 *)(arg0 + 0x1F2) = -1;
        *(u16 *)(arg0 + 0x2B6) &= ~4;
        *(u32 *)(arg0) = (*(u32 *)(arg0) & 0xF3FFFFFF) | 0x04000000;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        break;
    case 7:
        func_800334c8(arg0, arg1, arg2, 0);
        func_800334c8(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) = 8;
        /* fallthrough */
    case 8:
        func_800334c8(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x200);
        *(s16 *)(arg0 + 0x1E0) -= 0x1E;
        func_80032b5c(arg0, 0);
        if ((((s32)(func_80033604() & 0xFF) >> (func_80033604() & 3)) & 0xF) != 2 && *(u8 *)(arg0 + 0x1E9) == 0x16) {
            *(u32 *)(arg0 + 4) = 0x01050000;
            *(s8 *)(arg0 + 0x2BF) = (func_80033604() & 0xF) + 0x10;
            *(s8 *)(arg0 + 0x206) = 1;
            *(u8 *)(arg0 + 6) = 1;
            *(u16 *)(arg0 + 0x2B6) &= ~8;
            *(s32 *)(arg0 + 0x1E8) = (((*(s8 *)(arg0 + 0x206) * 10) + 10) << 16) + 0x02000A00;
            *(u32 *)(arg0) = (*(u32 *)(arg0) & 0xF3FFFFFF) | 0x04000000;
            *(s8 *)(arg0 + 0x2BE) = 0;
            *(s8 *)(arg0 + 0x207) = 0;
            *(u16 *)(arg0 + 0x2B6) |= 4;
            *(u8 *)(arg0 + 0x26F) |= 0x80;
            *(u16 *)(arg0 + 0x2B6) |= 0x202;
            *(u16 *)(arg0 + 0x1AA) |= 0x2000;
            func_80077d18((func_80033604() & 1) ? 0xC : 0xD, arg0);
            *(u16 *)(arg0 + 0x1F4) = 1;
            break;
        }
        if (*(u8 *)(arg0 + 0x1E9) >= 7 && *(u8 *)(arg0 + 0x1E9) < 0x19 && *(u8 *)(arg0 + 0xD) != 0xFF) {
            u8 *e = D_800c76b0.s18000.f1D38[*(u8 *)(arg0 + 0xD)];
            if ((*(u8 *)(e + 8) & 0x10) && *(s16 *)(e + 0x1F2) >= 0) {
                u16 f = *(u16 *)(e + 0x1AA);
                if (!(f & 1) && *(u8 *)(e + 0x26F) == 0 && !(*(u16 *)(e + 0x2B6) & 8) && !(f & 0x2000)) {
                    *(u32 *)(e + 4) = 0x01090000;
                    *(u8 *)(e + 0x207) = func_80033144(arg0, e);
                    func_80077d18(4, arg0);
                }
            }
        }
        break;
    case 9:
        *(u32 *)(arg0 + 4) = 0x01000000;
        break;
    }
}
