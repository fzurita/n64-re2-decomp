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
        u8 pad0[0x1CB4];
        u8 *f1CB4;
        u8 pad1CB8[0x1CD0 - 0x1CB8];
        void *f1CD0;
        u8 pad1CD4[0x1CEF - 0x1CD4];
        u8 f1CEF;
    } s18000;
} GameState;

extern void func_80032dbc(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_8004276c(void *, SVECTOR *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl33_80166510(void *, void *);
extern void ovl33_80166598(void *, void *);

extern GameState D_800c76b0;
extern s32 D_800e1134;

void ovl33_80162848(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    u8 *p;
    u8 *p2;

    p = *(u8 **)(arg0 + 0x234);
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0;
        *(u8 *)(arg0 + 6) = 1;
        *(u8 *)(arg0 + 0x25C) &= 0xFD;
        p = *(u8 **)(arg0 + 0x234);
        *(u32 *)(p) |= 1;
        func_80032dbc(arg0, *(s32 *)(D_800c76b0.s18000.f1CB4 + 0x4C), *(s32 *)(D_800c76b0.s18000.f1CB4 + 0x54), 0x800);
        *(s16 *)(arg0 + 0x68) = -0x40;
        *(s16 *)(arg0 + 0x1F6) = 0x28;
        *(s8 *)(arg0 + 0x206) = 0;
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(s16 *)(arg0 + 0x64) = 0;
        *(s8 *)(arg0 + 0x207) = 0;
        /* fallthrough */
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s16 *)(p + 0x124) += *(s16 *)(arg0 + 0x1F4);
        *(s16 *)(arg0 + 0x1F4) += 2;
        if (*(s16 *)(p + 0x124) > 0xDDC) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = 0x01003F00;
        }
        if (*(s16 *)(p + 0x124) > 0x800 && *(s8 *)(arg0 + 0x207) == 0) {
            *(s32 *)(arg0 + 0x1E8) = 0x09003F00;
            *(s8 *)(arg0 + 0x207) = 1;
        }
        if (*(s8 *)(arg0 + 0x206) == 0) {
            *(s16 *)(arg0 + 0x68) -= *(s16 *)(arg0 + 0x1F6);
            (*(s16 *)(arg0 + 0x1F6))--;
        }
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s16 *)(p + 0x124) += *(s16 *)(arg0 + 0x1F4);
        if (*(s16 *)(p + 0x124) > 0x1000) {
            *(s16 *)(p + 0x124) = 0x1000;
            *(u8 *)(arg0 + 6) = 3;
            *(s16 *)(arg0 + 0x1F4) = (func_80033604() & 0xF) + 0xA;
        }
        if (*(s8 *)(arg0 + 0x206) == 0) {
            *(s16 *)(arg0 + 0x68) -= *(s16 *)(arg0 + 0x1F6);
            *(s16 *)(arg0 + 0x1F6) -= 8;
        }
        ovl33_80166510(arg0, *(u8 **)(arg0 + 0x234));
        p2 = *(u8 **)(arg0 + 0x234);
        sv.vx = 0x5DC;
        sv.vy = 0;
        sv.vz = 0;
        p = p2 + 0x468;
        func_8004276c(p2 + 0x4A0, &sv, &sv);
        sv.vy += *(s16 *)(p + 0x52);
        sv.vz += *(s16 *)(p + 0x56);
        if (sv.vy > -0x190 && *(s8 *)(arg0 + 0x206) == 0) {
            *(u8 *)(arg0 + 6) = 4;
            *(s16 *)(arg0 + 0x1F4) = (func_80033604() & 0xF) + 0x1E;
            *(s8 *)(arg0 + 0x206) = 1;
            *(s16 *)(arg0 + 0x1F6) = 0x40;
        }
        if ((*(u16 *)(arg0 + 0x2BC) & 2) && D_800c76b0.s18000.f1CEF == 0) {
            D_800e1134 = 0x02020000;
            D_800c76b0.s18000.f1CEF |= 0x80;
            D_800c76b0.s18000.f1CD0 = arg0;
            func_80052bd0(3, 0);
            func_80052c6c(0xA, 0xFA, 0);
        }
        if (sv.vz < -0x6978) {
            *(s16 *)(arg0 + 0x66) -= 0x20;
        }
        if (sv.vz > -0x4D58) {
            *(s16 *)(arg0 + 0x66) += 0x20;
        }
        break;
    case 3:
        if (*(s8 *)(arg0 + 0x206) == 0) {
            *(s16 *)(arg0 + 0x68) -= *(s16 *)(arg0 + 0x1F6);
            *(s16 *)(arg0 + 0x1F6) -= 8;
        }
        ovl33_80166510(arg0, *(u8 **)(arg0 + 0x234));
        p2 = *(u8 **)(arg0 + 0x234);
        sv.vx = 0x5DC;
        sv.vy = 0;
        sv.vz = 0;
        p = p2 + 0x468;
        func_8004276c(p2 + 0x4A0, &sv, &sv);
        sv.vy += *(s16 *)(p + 0x52);
        sv.vz += *(s16 *)(p + 0x56);
        if (sv.vz < -0x6978) {
            *(s16 *)(arg0 + 0x66) -= 0x20;
        }
        if (sv.vz > -0x4D58) {
            *(s16 *)(arg0 + 0x66) += 0x20;
        }
        if (sv.vy > -0x190 && *(s8 *)(arg0 + 0x206) == 0) {
            *(s8 *)(arg0 + 0x206) = 1;
            *(s16 *)(arg0 + 0x1F6) = 0x40;
            *(s16 *)(arg0 + 0x1F4) = (func_80033604() & 0xF) + 0x14;
            *(u8 *)(arg0 + 6) = 4;
        }
        if ((*(u16 *)(arg0 + 0x2BC) & 2) && D_800c76b0.s18000.f1CEF == 0) {
            D_800e1134 = 0x02020000;
            D_800c76b0.s18000.f1CEF |= 0x80;
            D_800c76b0.s18000.f1CD0 = arg0;
            func_80052bd0(3, 0);
            func_80052c6c(0xA, 0xFA, 0);
        }
        break;
    case 4:
        if (--(*(s16 *)(arg0 + 0x1F4)) == -1) {
            *(u8 *)(arg0 + 6) = 5;
            *(s32 *)(arg0 + 0x1E8) = 0x3F00;
            *(s16 *)(arg0 + 0x1F4) = 8;
        }
        p = *(u8 **)(arg0 + 0x234);
        *(s16 *)(p + 0x5C) += *(s16 *)(arg0 + 0x1F6);
        *(s16 *)(p + 0x1D4) -= *(s16 *)(arg0 + 0x1F6);
        *(s16 *)(p + 0x34C) -= *(s16 *)(arg0 + 0x1F6);
        *(s16 *)(p + 0x4C4) -= *(s16 *)(arg0 + 0x1F6) >> 1;
        *(s16 *)(arg0 + 0x1F6) -= *(s8 *)(arg0 + 0x206) * 2;
        ovl33_80166598(arg0, *(u8 **)(arg0 + 0x234));
        p = *(u8 **)(arg0 + 0x234);
        if ((((*(s16 *)(arg0 + 0x68) + *(s16 *)(p + 0x5C) + *(s16 *)(p + 0x1D4) + *(s16 *)(p + 0x34C) + *(s16 *)(p + 0x4C4)) & 0xFFF) > 0x800) &&
            (((*(s16 *)(arg0 + 0x68) + *(s16 *)(p + 0x5C) + *(s16 *)(p + 0x1D4) + *(s16 *)(p + 0x34C) + *(s16 *)(p + 0x4C4)) & 0xFFF) < 0x1000)) {
            *(s16 *)(p + 0x5C) -= *(s16 *)(arg0 + 0x1F6);
            *(s16 *)(p + 0x1D4) += *(s16 *)(arg0 + 0x1F6);
            *(s16 *)(p + 0x34C) += *(s16 *)(arg0 + 0x1F6);
            *(s16 *)(p + 0x4C4) += *(s16 *)(arg0 + 0x1F6) >> 1;
            ovl33_80166598(arg0, *(u8 **)(arg0 + 0x234));
            *(s16 *)(arg0 + 0x1F6) = 0;
            *(s8 *)(arg0 + 0x206) = 0;
            *(s16 *)(arg0 + 0x1F4) = 5;
        }
        break;
    case 5:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s16 *)(p + 0x124) -= *(s16 *)(arg0 + 0x1F4);
        *(s16 *)(arg0 + 0x1F4) += 8;
        *(s16 *)(arg0 + 0x68) += 4;
        if (*(s16 *)(p + 0x124) < 0) {
            *(s16 *)(p + 0x124) = 0;
            *(s32 *)(arg0 + 4) = 0x01000000;
        }
        break;
    }
}
