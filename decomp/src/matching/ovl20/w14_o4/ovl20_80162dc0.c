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
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
} PlayerWork;

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A85];
        u8 f1A85;
        u8 pad1A86[0x22];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        s32 f1AAC;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x1BC];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState;

typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s16 f28;
    s16 f2A;
    s32 f2C;
    s16 f30;
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x2C];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    u8 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x2F];
    u32 f28C;
    u8 pad290[0x28];
    s8 f2B8;
    s8 f2B9;
    u8 pad2BA[2];
    s8 f2BC;
    u8 pad2BD[1];
    s8 f2BE;
} Work;

extern void func_80032b5c(Work *, s32);
extern s32 func_80032d14(s32, s32, s32, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern s32 func_80033024(void *, void *, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);

extern GameState D_800c76b0;
extern s32 D_800e1134;
extern s32 D_800e1158;

void ovl20_80162dc0(Work *arg0, s32 arg1, s32 arg2) {
    if (arg0->f2BE < 3) {
        arg0->f2BE = (u8)arg0->f2BE | 0x82;
    }
    if (arg0->f2BC < 2) {
        arg0->f2BC = 1;
    }
    arg0->f2B9 = 0xF;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x04003F00;
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f25C |= 2;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f66 += 0x400;
            arg0->f2BE = (u8)arg0->f2BE & 0x7F;
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x10);
            arg0->f2B8 = ((func_80033604() & 0xFF) >> 1) + 0x78;
        }
        func_80032b5c(arg0, 0);
        if ((u32)(arg0->f1E8.b.b1 - 6) < 0x18U) {
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 8);
            if (arg0->f28C >= 0x1195U || func_80032e74(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x4C8) != 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2B9 = 0xF;
                arg0->f2BE = (u8)arg0->f2BE & 0x7F;
            }
        }
        arg0->f66 += 0x200;
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 4);
        arg0->f66 -= 0x200;
        if ((u32)(arg0->f1E8.b.b1 - 0x36) < 0x16U) {
            arg0->f66 += 0x200;
            func_80032dbc(arg0, D_800c76b0.s18000.f1AA8.w, D_800c76b0.s18000.f1AB0.w, 0x20);
            arg0->f66 -= 0x200;
            if (arg0->f1F4 == 0) {
                s32 hit = 0;
                u8 *parts = arg0->f234;
                if (func_80033024(parts + 0x11EC, &D_800e1158, 0x320) != 0 ||
                    func_80033024(parts + 0xEFC, &D_800e1158, 0x3E8) != 0) {
                    hit = 1;
                }
                if (hit != 0 && D_800c76b0.s18000.f1CEF == 0) {
                    if (func_80059e00(0x1E, 0) == 2) {
                        D_800e1134 = 0x03000000;
                    } else {
                        D_800e1134 = 0x05000000;
                        if (((((s16)(func_80032d14(D_800c76b0.s18000.f1AA8.h.lo,
                                                   D_800c76b0.s18000.f1AB0.h.lo,
                                                   arg0->f2A, arg0->f32) - 0x400) -
                               D_800c76b0.s18000.f1AE6) + 0x400) & 0xFFF) < 0x800) {
                            D_800c76b0.s18000.f1A85++;
                        }
                    }
                    D_800c76b0.s18000.f1CD0 = arg0;
                    D_800c76b0.s18000.f1CEF |= 0x80;
                    D_800c76b0.s18000.f1CA4 = arg0->f224;
                    D_800c76b0.s18000.f1CA8 = arg0->f228;
                    arg0->f1F4 = 1;
                    arg0->f1F6 = 4;
                    func_80052bd0(3, 0);
                    func_80052c6c(0xA, 0xC8, 0);
                    func_80077d18(6, arg0);
                }
            }
        }
        if (arg0->f1F4 != 0) {
            if (arg0->f1F6 != 0) {
                arg0->f1F6--;
                func_80037780(((arg0->f1F6 * 0xC8) + 0x818) | 0x10000, 0, arg0->f234 + 0x11D8, 0);
            }
        }
        break;
    case 2:
        arg0->f2B9 = 0x1E;
        break;
    }
}
