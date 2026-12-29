/* Merged Pure-C TU: ovl29/ovl29_mod_03 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19D40 - 0x19A60];
    s32 *f19D40;
} S_800c76b0;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0xF8];
    u32 f130;
    u32 f134;
    u8 pad138[0x40];
} Part29;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x21];
    u8 f28[0x3E];
    s16 f66;
    u8 pad68[0x180];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part29 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work29;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x86];
        u16 f1AE6;
    } s18000;
} GameState_u7;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
} Sub120;
typedef struct {
    u8 pad0[0x120];
    Sub120 *f120;
} Work1;
typedef struct {
    u8 pad0[0x2BC];
    s8 f2BC;
    u8 f2BD;
    u16 f2BE;
} Work0;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
} Inner;
typedef struct {
    u8 pad00[0x120];
    Inner *f120;
} Sub;
typedef struct {
    u8 pad00[0x2BB];
    s8 f2BB;
    u8 pad2BC;
    u8 f2BD;
    u16 f2BE;
} Work;

extern s32 D_800e9028;
extern s32 ovl29_D_801698c8;
extern s32 ovl29_D_801698d0;
extern s32 D_800eb290;
extern s8 ovl29_D_801697e0;
extern s8 ovl29_D_801697e1;
extern s16 ovl29_D_801697e2;
extern s16 ovl29_D_801697e4;
extern s16 ovl29_D_801697e6;
extern s16 ovl29_D_801697e8;
extern s8 ovl29_D_801697ea;
extern s8 ovl29_D_801697eb;
extern void (*ovl29_D_801698d4[])(void *);

extern s32 func_80032b5c();
extern s32 func_80032d14();
extern s32 func_800334c8();
extern s32 func_80035b84();
extern s32 func_80040e58();
extern s32 func_8004276c();
extern s32 func_80077d18();
extern s32 ovl29_8016724c();
extern s32 ovl29_801673b4();
extern s32 ovl29_801674ec();
extern s32 ovl29_8016767c();
extern s32 ovl29_8016780c();
extern s32 func_80032dbc();
extern void func_8003331c(Work29 *, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077f30(s32, s32, Work29 *);
extern void func_800341f4(s32, s16, s16, s32);
extern s32 func_800424ec();

void ovl29_801683f4(u8 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern s32 func_80037780();
    extern s32 func_80089d54();
    extern GameState D_800c76b0;

    s32 pad[4];
    MATRIX sp20;
    SVECTOR sp40;
    u8 *p208 = *(u8 **)(arg0 + 0x208);

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 *p = *(u8 **)(arg0 + 0x234) + 0x178;
        s16 ang = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2) & 0xFF;
        sp40.vx = 0;
        sp40.vy = ang;
        sp40.vz = 0;
        func_80040e58(&sp40, &sp20);
        {
            s16 vx = 0x64;
            sp40.vx = vx;
            sp40.vy = 0;
            if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) == 0) {
                sp40.vy = 0x2BC;
            }
            if (((u32)arg0 << 1) & 1U) {
                *(s16 *)(arg0 + 0x2A) = vx;
            }
        }
        func_8004276c(&sp20, &sp40, &sp40);
        sp40.vx += *(u16 *)(p + 0x4E);
        sp40.vy += *(u16 *)(p + 0x52);
        sp40.vz += *(u16 *)(p + 0x56);
        if (*(u8 *)(arg0 + 5) != 0x10) {
            u8 r;
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x10000, ang, &D_800e9028, &sp40);
            r = func_80033604() & 0x3F;
            sp40.vy -= (s32)r - 0x40;
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, ang, &D_800e9028, &sp40);
        }
        if ((u32)(*(u8 *)(arg0 + 5) - 5) < 2U) {
            *(s8 *)(arg0 + 0x2C5) = 1;
        }
        if (*(u8 *)(arg0 + 0x26E) < 3U) {
            if (*(u8 *)(arg0 + 5) == 9) {
                ovl29_801674ec(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0x11) {
                ovl29_8016767c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xA) {
                ovl29_8016724c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xB) {
                ovl29_801673b4(arg0);
            }
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl29_8016780c(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0x10) {
            ovl29_8016724c(arg0);
        }
        if (!(*(u16 *)(arg0 + 0x2B8) & 0x100)) {
            *(s16 *)(arg0 + 0x1F2) = 0xA;
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            break;
        }
        *(s32 *)(arg0 + 0x1E8) = 0x0A000300;
        *(u8 *)(arg0 + 6) = 1;
        *(s8 *)(arg0 + 0x2BC) = 2;
        *(s8 *)(arg0 + 0x2BD) = 0;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        *(u16 *)(arg0 + 0x2B8) |= 0x11;
        func_80035b84(arg0);
        *(u8 *)(arg0 + 0x25C) |= 2;
    }
    case 1:
        if (*(u8 *)(arg0 + 0x1E9) < 0xFU) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            sp40.vx = 0x40 - ((func_80033604() & 0xFF) >> 1);
            sp40.vy = 0;
            sp40.vz = 0x40 - ((func_80033604() & 0xFF) >> 1);
            func_80037780(((func_80033604() & 1) << 16) | 0xC00, (func_80033604() & 0xFF) * 0x10, p + 0x4A0, &sp40);
        }
        if ((u32)(*(u8 *)(arg0 + 0x1E9) - 0x51) < 0x1CU) {
            if (*(u8 *)(arg0 + 0x1E9) == 0x51) {
                func_80077d18(9, arg0);
            }
            {
                u8 *p1 = *(u8 **)(arg0 + 0x234);
                sp40.vx = 0x40 - ((func_80033604() & 0xFF) >> 1);
                sp40.vy = -0xC8;
                sp40.vz = 0x40 - ((func_80033604() & 0xFF) >> 1);
                func_80037780(((func_80033604() & 1) << 16) | 0xC00, (func_80033604() & 0xFF) * 0x10, p1 + 0x4A0, &sp40);
            }
            {
                u8 *p2 = *(u8 **)(arg0 + 0x234);
                sp40.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
                sp40.vy = 0xD4 - ((func_80033604() & 0xFF) * 4);
                sp40.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
                func_80037780(((func_80033604() & 1) << 16) | 0x17B8, (func_80033604() & 0xFF) * 0x10, p2 + 0x328, &sp40);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)(arg0 + 6) = 2;
            *(s16 *)(arg0 + 0x1F4) = 0xD2;
            *(s8 *)(arg0 + 0x2BC) = 0;
            *(s8 *)(arg0 + 0x2BD) = 0;
            *(u16 *)(arg0 + 0x2B8) &= 0xFFDF;
            *(u32 *)arg0 |= 2;
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        if (*(u8 *)(p208 + 0x18) != 0x10) {
            *(u8 *)(p208 + 0x18) -= 1;
            *(u8 *)(p208 + 0x40) -= 1;
        }
        if (*(u32 *)(p208 + 0x40) & 1) {
            *(u32 *)(p208 + 0x18) += 0x10100;
            *(u32 *)(p208 + 0x40) += 0x10100;
            *(s8 *)(p208 + 0x1B) = 1;
        }
        if (*(s16 *)(arg0 + 0x1F4) != 0) {
            *(u16 *)(p208 + 4) += 5;
            *(u16 *)(p208 + 6) += 5;
            *(s16 *)(arg0 + 0x1F4) -= 1;
        }
        break;
    }
}

void ovl29_8016895c(void *arg0) {
    ((s32 (*)()) (&ovl29_D_801698c8)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl29_80168990(void) {

}

void ovl29_80168998(void) {

}

void ovl29_801689a0(void *arg0) {
    ((s32 (*)()) (&ovl29_D_801698c8)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl29_801689d4(void *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077adc();
    extern s32 func_80089d54();
    extern S_800c76b0 D_800c76b0;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        D_800c76b0.f19A5C |= 0x40;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
        func_80077adc(0x04000001, (unsigned char *)(arg0) + 0x28);
    case 1:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032dbc(arg0, (*(s32 *)((s8 *)(D_800c76b0.f19D40) + (0x28))), (*(s32 *)((s8 *)(D_800c76b0.f19D40) + (0x30))), 0x100);
        return;
    }
}

void ovl29_80168ab0(void *arg0) {
    ((s32 (*)()) (&ovl29_D_801698d0)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl29_80168ae4(Work29 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, SVECTOR *);
    extern void func_80077adc(s32, void *);
    extern u32 func_80089d54(Work29 *, s32, s32, s32);
    extern GameState_u7 D_800c76b0;

    SVECTOR vec;
    Part29 *p;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = 0x700;
        D_800c76b0.s18000.f1A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f06 = 1;
        arg0->f26F |= 0x80;
        func_80052bd0(30, 0);
        func_80052c6c(15, 120, 15);
    case 1:
        if (arg0->f1E8.b.b1 == 10) {
            func_80077adc(0x04030001, &arg0->f28);
            p = &arg0->f234[8];
            p->f00 |= 0x80;
            p->f130 = 0x30;
            p->f134 = 0x101030;
            p = arg0->f234;
            p->f130 = 0x60;
            p->f134 = 0x101030;
            p->f00 |= 0x80;
            func_80052c6c(10, 250, 0);
            func_80052d10(30, 250, 110, 10);
            func_80052c6c(40, 110, 40);
            func_80052bd0(8, 10);
            func_80052bd0(3, 20);
            func_80052bd0(2, 25);
            func_80052bd0(3, 30);
            func_80052bd0(3, 35);
            func_80052bd0(5, 40);
            func_80052bd0(3, 55);
            func_80052bd0(3, 70);
        }
        D_800c76b0.s18000.f1AE6 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        D_800c76b0.s18000.f1AE6 -= 0x800;
        arg0->f06 += func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f1E8.b.b1 >= 7 && !(arg0->f1E8.b.b1 & 3)) {
            p = arg0->f234;
            vec.vx = 200;
            vec.vy = 0x148 - (func_80033604() & 0xFF);
            vec.vz = 0x100 - ((func_80033604() & 0xFF) << 1);
            func_80037780(((func_80033604() & 0xFF) << 2) | 0x1000, arg0->f66, &p->f38, &vec);
        }
        if (arg0->f1E8.b.b1 == 0x59 || arg0->f1E8.b.b1 == 0x62) {
            func_80077f30(2, 0, arg0);
            p = arg0->f234;
            vec.vx = 0x80 - (func_80033604() & 0xFF);
            vec.vy = 0x148 - (func_80033604() & 0xFF);
            vec.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780(((func_80033604() & 0xFF) << 2) + 0x1000,
                          (func_80033604() & 0xFF) << 4,
                          &p->f38, &vec);
            vec.vx = 0x80 - (func_80033604() & 0xFF);
            vec.vy = 0x148 - (func_80033604() & 0xFF);
            vec.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780(((func_80033604() & 0xFF) << 2) | 0x11000,
                          (func_80033604() & 0xFF) << 4,
                          &p->f38, &vec);
            func_80052bd0(3, 0);
            func_80052c6c(6, 250, 0);
            if (arg0->f1E8.b.b1 == 0x62) {
                func_80052d10(60, 250, 0, 6);
            }
        }
        break;
    case 2:
        arg0->f1F4 = 30;
        arg0->f06 = 3;
    case 3:
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 4;
        }
        break;
    case 4:
        break;
    }
}

void ovl29_80168ee8(s32 arg0, s32 arg1) {
    s8 arr1[3] = { 2, 46, 54 };
    s8 arr2[15] = { 14, 23, 26, 28, 29, 30, 31, 32, 41, 42, 43, 44, 45, 46, 48 };
    s16 old_x, old_y;
    s32 v;

    old_x = ovl29_D_801697e6;
    old_y = ovl29_D_801697e8;

    if (ovl29_D_801697e0 > ovl29_D_801697ea) {
        ovl29_D_801697e6 = -1;
    }
    if (ovl29_D_801697e0 < ovl29_D_801697ea) {
        ovl29_D_801697e6 = 1;
    }
    if (ovl29_D_801697e1 > ovl29_D_801697eb) {
        ovl29_D_801697e8 = -1;
    }
    if (ovl29_D_801697e1 < ovl29_D_801697eb) {
        ovl29_D_801697e8 = 1;
    }
    if (-ovl29_D_801697e6 == old_x) {
        ovl29_D_801697e2 = (ovl29_D_801697e2 * 2) / 3;
    }
    if (-ovl29_D_801697e8 == old_y) {
        ovl29_D_801697e4 = (ovl29_D_801697e4 * 2) / 3;
    }
    if (ovl29_D_801697e0 == ovl29_D_801697ea) {
        v = ovl29_D_801697e2;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl29_D_801697e0 = ovl29_D_801697ea;
            ovl29_D_801697e6 = 0;
            ovl29_D_801697e2 = 0;
        }
    }
    if (ovl29_D_801697e1 == ovl29_D_801697eb) {
        v = ovl29_D_801697e4;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl29_D_801697e1 = ovl29_D_801697eb;
            ovl29_D_801697e8 = 0;
            ovl29_D_801697e4 = 0;
        }
    }
    old_x = ovl29_D_801697e0;
    old_y = ovl29_D_801697e1;
    ovl29_D_801697e2 += ovl29_D_801697e6;
    ovl29_D_801697e4 += ovl29_D_801697e8;
    ovl29_D_801697e0 += *((s8 *)&ovl29_D_801697e2 + 1);
    ovl29_D_801697e1 += *((s8 *)&ovl29_D_801697e4 + 1);
    if (ovl29_D_801697e0 > 8) {
        ovl29_D_801697e0 = 8;
    }
    if (ovl29_D_801697e0 < -8) {
        ovl29_D_801697e0 = -8;
    }
    if (ovl29_D_801697e1 > 8) {
        ovl29_D_801697e1 = 8;
    }
    if (ovl29_D_801697e1 < -8) {
        ovl29_D_801697e1 = -8;
    }
    { s16 dx = ovl29_D_801697e0 - old_x; s16 dy = ovl29_D_801697e1 - old_y; func_800341f4(arg1, dy, dx, D_800eb290); }
}

void ovl29_801691dc(void *arg0) {
    ovl29_D_801698d4[*(u8 *)((s8 *)(arg0) + 0x2BC)](arg0);
}

void ovl29_80169210(void) {

}

void ovl29_80169218(Work0 *arg0, Work1 *arg1) {
    extern u32 func_80033604(void);
    extern void func_80066288(void *, void *);

    switch (arg0->f2BD) {
    case 0:
        arg1->f120->fC += 0x400;
        if (arg1->f120->fC > 0x1000) {
            arg1->f120->fC = 0x1000;
            arg0->f2BD = 1;
            arg0->f2BE = 0;
            ovl29_D_801697eb = 7 - (func_80033604() & 0xFF) % 14U;
            ovl29_D_801697ea = 7 - (func_80033604() & 0xFF) % 14U;
        }
        break;
    case 1:
        arg1->f120->fC -= arg0->f2BE;
        arg0->f2BE += 100;
        if (arg1->f120->fC < 0) {
            arg1->f120->fC = 0;
            arg0->f2BC = 0;
            arg0->f2BD = 0;
            ovl29_D_801697eb = 0;
            ovl29_D_801697ea = 0;
        }
        break;
    }
    func_80066288(arg0, arg1);
}

void ovl29_80169378(Work *arg0, Sub *arg1) {
    extern u8 func_80033604(void);
    extern void func_80066288(Work *, Sub *);

    switch (arg0->f2BD) {
    case 0:
        arg1->f120->f0C += 0x400;
        if (arg1->f120->f0C > 0xC00) {
            arg1->f120->f0C = 0xC00;
            arg0->f2BD = 1;
            arg0->f2BE = 0;
            arg0->f2BB = 3;
        }
        break;
    case 1:
        arg1->f120->f0C -= 0x1F4;
        arg0->f2BE += 0x64;
        if (--arg0->f2BB == -1) {
            arg0->f2BB = 3;
            arg0->f2BD = 2;
        }
        break;
    case 2:
        arg1->f120->f0C += 0x1F4;
        arg0->f2BE -= 0x64;
        if (--arg0->f2BB == -1) {
            arg0->f2BB = 3;
            arg0->f2BD = 1;
        }
        break;
    }
    ovl29_D_801697eb = 7 - (func_80033604() % 15U);
    ovl29_D_801697ea = 7 - (func_80033604() % 15U);
    func_80066288(arg0, arg1);
}

void ovl29_80169528(void *arg0, s32 arg1) {
    s32 temp_s1;
    s32 temp_s2;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    func_800424ec(temp_s1, temp_s2 + 8, arg1);
    func_800424ec(arg1, temp_s2 + 0x180, arg1);
    func_800424ec(arg1, temp_s2 + 0x2F8, arg1);
    func_800424ec(arg1, temp_s2 + 0x5E8, arg1);
    func_800424ec(arg1, temp_s2 + 0x760, arg1);
    func_800424ec(arg1, temp_s2 + 0x8D8, arg1);
}

void ovl29_801695d0(void *arg0, s32 arg1) {
    s32 temp_s1;
    s32 temp_s2;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    func_800424ec(temp_s1, temp_s2 + 8, arg1);
    func_800424ec(arg1, temp_s2 + 0x180, arg1);
    func_800424ec(arg1, temp_s2 + 0x2F8, arg1);
    func_800424ec(arg1, temp_s2 + 0xD40, arg1);
    func_800424ec(arg1, temp_s2 + 0xEB8, arg1);
    func_800424ec(arg1, temp_s2 + 0x1030, arg1);
}
