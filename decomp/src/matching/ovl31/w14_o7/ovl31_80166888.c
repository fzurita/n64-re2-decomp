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
        u8 pad1A84[0x1AA8 - 0x1A84];
        s32 f1AA8;
        u8 pad1AAC[4];
        s32 f1AB0;
        u8 pad1AB4[0x1C72 - 0x1AB4];
        s16 f1C72;
        u8 pad1C74[2];
        s16 f1C76;
        u8 pad1C78[8];
        u16 f1C80;
        u8 pad1C82[2];
        u16 f1C84;
        u8 pad1C86[0x1CA4 - 0x1C86];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x1CD0 - 0x1CAC];
        void *f1CD0;
        u8 pad1CD4[0x1CEF - 0x1CD4];
        u8 f1CEF;
    } s18000;
} GameState;

typedef struct {
    u32 f00;
    s32 f04;
} Player;

extern void func_80032dbc(void *, s32, s32, s32);
extern void func_800331fc(void *, s32, s32, s32);
extern void func_8003331c(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, void *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern s32 func_80089d54(void *, s32, s32, s32);

extern GameState D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e1134;

void ovl31_80166888(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    u8 *p;
    s32 dmg;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x1B000700;
        *(u8 *)(arg0 + 6) = 1;
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x800);
        D_800c76b0.s18000.f1CD0 = arg0;
        func_800331fc(&D_800e1130, arg1, arg2, 0);
        D_800e1134 = 0x05000000;
        *(u8 *)(arg0 + 0x207) = 0;
        dmg = 0x46;
        if (D_800c76b0.s18000.f1C72 >= 0xAB) {
            dmg = D_800c76b0.s18000.f1C72 - 0x64;
        }
        if (func_80059e00(dmg, 0) == 2) {
            D_800e1134 = 0x06020000;
            *(u8 *)(arg0 + 0x26F) |= 0x80;
            D_800c76b0.s18000.f1A3C |= 0x100;
            *(u8 *)(arg0 + 0x207) = 1;
        }
        D_800c76b0.s18000.f1CA4 = *(s32 *)(arg0 + 0x224);
        D_800c76b0.s18000.f1CA8 = *(s32 *)(arg0 + 0x228);
        D_800c76b0.s18000.f1CEF |= 0x80;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        *(u32 *)(arg0) |= 0x1000;
        D_800c76b0.s18000.f1A80 |= 0x1000;
        D_800c76b0.s18000.f1C76 = *(u16 *)(arg0 + 0x66) + 0x800;
        func_80052c6c(0x14, 0x78, 0);
        /* fallthrough */
    case 1:
        D_800c76b0.s18000.f1C80 = *(u16 *)(arg0 + 0x200);
        D_800c76b0.s18000.f1C84 = *(u16 *)(arg0 + 0x204);
        func_8003331c(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *(s32 *)(arg0 + 4) = 0x01030000;
            *(u8 *)(arg0 + 0x2BA) = 0x96;
            *(u8 *)(arg0 + 0x2CE) = 0x96;
            *(u8 *)(arg0 + 0x2D8) = 0x96;
            if (*(u8 *)(arg0 + 0x207) & 1) {
                *(u8 *)(arg0 + 0x2BA) = 0xFA;
                *(u8 *)(arg0 + 0x2CE) = 0xFA;
            }
            *(u8 *)(arg0 + 0x26F) &= 0x7F;
            *(u32 *)(arg0) &= ~0x1000;
        }
        if (*(u8 *)(arg0 + 0x1E9) == 8) {
            sv.vx = 0x76C;
            sv.vy = 0x100;
            sv.vz = 0;
            p = *(u8 **)(arg0 + 0x234);
            p += 0xEE8;
            func_80037780(0x1BB8, *(s16 *)(arg0 + 0x66), p, &sv);
            sv.vx = 0x7D0;
            sv.vy = 0;
            func_80037780(0x11FA0, *(s16 *)(arg0 + 0x66), p, &sv);
            func_80052bd0(6, 0);
            func_80052c6c(8, 0xFA, 3);
            func_80052bd0(3, 0xF);
            func_80052bd0(2, 0x14);
            func_80052c6c(0x46, 0x64, 0xB);
            func_80052bd0(3, 0x19);
            func_80052c6c(0xD, 0xFA, 0x19);
            func_80052bd0(3, 0x28);
            func_80052bd0(3, 0x2D);
            func_80052bd0(3, 0x32);
            func_80052c6c(0xD, 0xFA, 0x32);
            func_80052bd0(3, 0x41);
            func_80052bd0(0xA, 0x46);
            func_80052c6c(8, 0xFA, 0x46);
        }
        if ((*(u8 *)(arg0 + 0x207) & 1) && (*(u8 *)(arg0 + 0x1E9) == 0x1E)) {
            u8 *q = *(u8 **)(arg0 + 0x234);
            *(u32 *)(q + 0xEB0) |= 0x80;
            q += 0xEB0;
            *(s32 *)(q + 0x130) = 0x30;
            *(s32 *)(q + 0x134) = 0x202020;
            sv.vx = 0x86C - ((func_80033604() & 0xFF) * 2);
            sv.vy = 0x100 - ((func_80033604() & 0xFF) * 2);
            sv.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(((func_80033604() & 0xFF) * 2) + 0x1FA0, *(s16 *)(arg0 + 0x66), p + 0xEE8, &sv);
        }
        if (*(u8 *)(arg0 + 0x1E9) >= 9) {
            sv.vx = 0x86C - ((func_80033604() & 0xFF) * 2);
            sv.vy = 0x100 - ((func_80033604() & 0xFF) * 2);
            sv.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
            p = *(u8 **)(arg0 + 0x234);
            p += 0xEE8;
            func_80037780(((func_80033604() & 0xFF) * 2) + 0x830, *(s16 *)(arg0 + 0x66), p, &sv);
            sv.vx = 0x8D0 - ((func_80033604() & 0xFF) * 2);
            func_80037780((((func_80033604() & 0xFF) * 2) + 0x830) | 0x10000, *(s16 *)(arg0 + 0x66), p, &sv);
        }
        break;
    }
}
