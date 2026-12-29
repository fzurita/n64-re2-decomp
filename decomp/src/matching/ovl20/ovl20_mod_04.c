/* Merged Pure-C TU: ovl20/ovl20_mod_04 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A76];
        u8 f1A76;
    } s18000;
} GameState;
typedef struct {
    u8 pad[0x19A5C];
    s32 unk19A5C;
} S_800c76b0;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1D8];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x70];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} GlobalC76B0;

extern s8 ovl20_D_80167fca;
extern s8 ovl20_D_80167fcb;
extern s32 ovl20_D_801682d0;
extern s32 ovl20_D_801682d8;
extern s32 D_800eb290;
extern s8 ovl20_D_80167fc0;
extern s8 ovl20_D_80167fc1;
extern s16 ovl20_D_80167fc2;
extern s16 ovl20_D_80167fc4;
extern s16 ovl20_D_80167fc6;
extern s16 ovl20_D_80167fc8;

extern u8 *func_80031ff0(s32);
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern s32 func_80035b84(void *);
extern s32 func_80037780();
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80077d18();
extern s32 func_8008a994();
extern void ovl20_80164d40(void *);
extern void ovl20_80164e20(void *);
extern void ovl20_80164f00(void *);
extern void ovl20_80165038(void *);
extern s32 ovl20_8016524c();
extern f32 func_80077adc();
extern void func_800341f4(s32, s16, s16, s32);

void ovl20_80166e9c(u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern GameState D_800c76b0;

    SVECTOR sp10;
    s16 tbl[8] = { 31, 40, 22, -20, -30, 10, 22, 0 };
    u8 *p208 = *(u8 **)(arg0 + 0x208);
    u8 *p;
    s32 cnt;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        func_80035b84(arg0);
        *(s32 *)(arg0 + 0x1E8) = 0x07003F00;
        if (*(u16 *)(arg0 + 0x2BA) & 0x200) {
            *(u8 *)(arg0 + 0x1E9) = 0x32;
            func_800334c8(arg0, arg1, arg2, 0);
        }
        *(u8 *)(arg0 + 6) = 1;
        *(s8 *)(arg0 + 0x207) = 0;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        if (*(u16 *)(arg0 + 0x2BA) & 2) {
            *(u16 *)(arg0 + 0x2BA) &= ~2;
            *(s8 *)(arg0 + 0x207) = 1;
        }
        if (*(u8 *)(arg0 + 5) == 9) {
            ovl20_80164f00(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0x11) {
            ovl20_80165038(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xA) {
            ovl20_80164d40(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xB) {
            ovl20_80164e20(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl20_8016524c(arg0, 1);
        }
        if ((u32)(*(u8 *)(arg0 + 5) - 5) < 2U && *(u8 *)(arg0 + 0x2BF) == 0) {
            *(u8 *)(arg0 + 0x2BF) = 1;
        }
        if (*(u8 *)(arg0 + 5) == 0x10) {
            ovl20_80164d40(arg0);
        }
        *(u16 *)(arg0 + 0x2BA) |= 0x4000;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_8008a994(arg0, arg1, arg2, 0x40) != 0) {
            s32 i;
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = 0x0E003F00;
            *(s16 *)(arg0 + 0x1F4) = 0;
            *(s8 *)(arg0 + 0x206) = (func_80033604() & 0x1F) + 8;
            p = *(u8 **)(arg0 + 0x234);
            cnt = 0x17;
            i = 0;
            do {
                if (*(s8 *)(arg0 + 0x207) == 0 || (u32)(i - 9) >= 4U) {
                    *(u32 *)p |= 0x2000;
                    *(s16 *)(p + 0x124) = 0x1000;
                    *(s16 *)(p + 0x126) = 0x1000;
                    *(s16 *)(p + 0x128) = 0x1000;
                }
                i++;
                p += 0x178;
            } while (--cnt != 0);
            *(u32 *)(*(u8 **)(arg0 + 0x234) + 0x178) &= ~0x2000;
            *(s8 *)(arg0 + 0x207) = -1;
            func_80077d18(0xC, arg0);
        }
        func_80032b5c(arg0, 0);
        if (!(*(u8 *)(arg0 + 0x1E9) & 0xF)) {
            ovl20_D_80167fca = 3 - ((func_80033604() & 0xFF) % 6U);
            ovl20_D_80167fcb = 0xF - ((func_80033604() & 0xFF) % 30U);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x31) {
            func_80052c6c(8, 0x96, 5);
        }
        break;
    case 2:
        func_8008a994(arg0, arg1, arg2, 0x40);
        if (*(u16 *)(arg0 + 0x136) >= 0x12DU) {
            *(u16 *)(arg0 + 0x136) -= 6;
            *(u16 *)(arg0 + 0x138) -= 6;
            *(u16 *)(arg0 + 0x12C) -= 6;
            *(u16 *)(arg0 + 0x12E) -= 6;
            *(u16 *)(arg0 + 0x156) -= 3;
            *(u16 *)(arg0 + 0x158) -= 3;
            *(u16 *)(arg0 + 0x14C) -= 3;
            *(u16 *)(arg0 + 0x14E) -= 3;
            *(u16 *)(arg0 + 0x176) -= 3;
            *(u16 *)(arg0 + 0x178) -= 3;
            *(u16 *)(arg0 + 0x16C) -= 3;
            *(u16 *)(arg0 + 0x16E) -= 3;
        }
        if (*(s16 *)(arg0 + 0x1F4) == 0x3C) {
            *(s32 *)(arg0 + 0x1E8) = 0x0F003F00;
        }
        if (*(s16 *)(arg0 + 0x1F4) == 0x78) {
            *(s32 *)(arg0 + 0x1E8) = 0x10003F00;
        }
        p = *(u8 **)(arg0 + 0x234);
        if (*(s16 *)(p + 0x126) >= 0x15) {
            cnt = 0x17;
            do {
                if (*(s16 *)(p + 0x126) >= 0x15) {
                    *(s16 *)(p + 0x126) -= 7;
                    *(u16 *)(p + 0x124) -= 4;
                    *(u16 *)(p + 0x128) -= 4;
                }
                p += 0x178;
            } while (--cnt != 0);
        }
        p = *(u8 **)(arg0 + 0x234) + 0x178;
        *(u16 *)(*(u8 **)(p + 0x120) + 0x10) += 0xA;
        if (*(s8 *)(arg0 + 0x206) == 0) {
            *(s8 *)(arg0 + 0x207) = 0;
            *(s8 *)(arg0 + 0x206) = (func_80033604() & 0x1F) + 0xC;
        } else {
            *(s8 *)(arg0 + 0x206) -= 1;
        }
        {
            u8 idx = *(u8 *)(arg0 + 0x207);
            if (idx != 0xFF) {
                *(u16 *)(*(u8 **)(p + 0x120) + 0x10) -= tbl[(s8)idx] * 2;
                *(s8 *)(arg0 + 0x207) += 1;
                if (*(s8 *)(arg0 + 0x207) >= 8) {
                    *(s8 *)(arg0 + 0x207) = -1;
                }
            }
        }
        if ((*(u32 *)(p208 + 0x18) & 0xFF0000) != 0x100000) {
            *(u32 *)(p208 + 0x18) -= 0x10000;
            *(u32 *)(p208 + 0x18) += 0x01000100;
            *(u16 *)(p208 + 4) += 5;
            *(u16 *)(p208 + 6) += 5;
        }
        if (*(s16 *)(*(u8 **)(p + 0x120) + 0x10) >= 0x1001) {
            *(u16 *)(*(u8 **)(p + 0x120) + 0x10) = 0x1000;
            *(u8 *)(arg0 + 6) = 3;
        }
        if ((s16)(*(s16 *)(arg0 + 0x1F4) % 3) == 0) {
            if ((*(u32 *)(p + 0x60) & 0xFF) != 0x40) {
                *(u32 *)(p + 0x60) += 0xFFFEFFFF;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF00) != 0x6000) {
                *(u32 *)(p + 0x60) -= 0x100;
            }
            if ((*(u32 *)(p + 0x1D8) & 0xFF) != 0x40) {
                *(u32 *)(p + 0x1D8) += 0xFFFEFFFF;
            }
            if ((*(u32 *)(p + 0x1D8) & 0xFF00) != 0x6000) {
                *(u32 *)(p + 0x1D8) -= 0x100;
            }
            if ((*(u32 *)(p + 0x4C8) & 0xFF) != 0x40) {
                *(u32 *)(p + 0x4C8) += 0xFFFEFFFF;
            }
            if ((*(u32 *)(p + 0x4C8) & 0xFF00) != 0x6000) {
                *(u32 *)(p + 0x4C8) -= 0x100;
            }
            sp10.vx = 0x400 - ((func_80033604() & 0xFF) * 8);
            sp10.vy = -0xC8;
            sp10.vz = 0x400 - ((func_80033604() & 0xFF) * 8);
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x830) | 0x90000, (func_80033604() & 0xFF) * 0x10, p + 0x38, &sp10);
        }
        *(s16 *)(arg0 + 0x1F4) += 1;
        if ((((u32)arg0) << 1) & 1U) {
            *(s16 *)(arg0 + 0x1F4) = 0;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 7)) {
            ovl20_D_80167fca = 3 - ((func_80033604() & 0xFF) % 6U);
            ovl20_D_80167fcb = 0xF - ((func_80033604() & 0xFF) % 30U);
        }
        break;
    case 3: {
        s32 n;
        s16 cnt16;
        u16 tmp;
        *(u32 *)arg0 |= 2;
        p = *(u8 **)(arg0 + 0x234);
        cnt = 0x17;
        do {
            *(s32 *)p = 0;
            p += 0x178;
        } while (--cnt != 0);
        *(s32 *)(*(u8 **)(arg0 + 0x234) + 0x178) = 1;
        n = 4 - D_800c76b0.s18000.f1A76;
        if (n < 0) {
            cnt16 = 0;
        } else {
            cnt16 = n;
        }
        while (--cnt16 != -1) {
            u8 *e = func_80031ff0(0x27);
            *(s32 *)(e + 0x28) = *(s32 *)(arg0 + 0x28);
            *(s32 *)(e + 0x2C) = *(s32 *)(arg0 + 0x2C);
            *(s32 *)(e + 0x30) = *(s32 *)(arg0 + 0x30);
            *(s16 *)(e + 0x66) = (func_80033604() & 0xFF) * 0x10;
            *(s16 *)(e + 0x1AA) = 3;
        }
        *(u8 *)(arg0 + 6) = 4;
        *(s16 *)(arg0 + 0x1F4) = 0x1F4;
        tmp = *(u16 *)(*(u8 **)(*(u8 **)(arg0 + 0x234) + 0x298) + 0x10);
        ovl20_D_80167fca = 0;
        ovl20_D_80167fcb = 0xA;
        *(u16 *)(arg0 + 0x1F6) = tmp;
    }
    case 4: {
        u8 idx;
        p = *(u8 **)(arg0 + 0x234) + 0x178;
        if (*(s8 *)(arg0 + 0x206) == 0) {
            *(s8 *)(arg0 + 0x207) = 0;
            *(s8 *)(arg0 + 0x206) = (func_80033604() & 0x3F) + 0x10;
        } else {
            *(s8 *)(arg0 + 0x206) -= 1;
        }
        idx = *(u8 *)(arg0 + 0x207);
        if (idx != 0xFF) {
            *(s16 *)(*(u8 **)(p + 0x120) + 0x10) = *(u16 *)(arg0 + 0x1F6) + tbl[(s8)idx] * 3;
            *(s8 *)(arg0 + 0x207) += 1;
            if (*(s8 *)(arg0 + 0x207) >= 8) {
                *(s8 *)(arg0 + 0x207) = -1;
            }
        }
        *(s16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x1F4) == -1) {
            *(u8 *)(arg0 + 6) = 5;
            *(u16 *)(arg0 + 0x2BA) &= 0xFEFF;
        }
        break;
    }
    case 5:
        break;
    }
}

void ovl20_801677c8(void *arg0) {
    ((s32 (*)()) (&ovl20_D_801682d0)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl20_801677fc(void) {

}

void ovl20_80167804(void) {

}

void ovl20_8016780c(void *arg0) {
    ((s32 (*)()) (&ovl20_D_801682d0)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl20_80167840(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80089d54();
    extern S_800c76b0 D_800c76b0;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (5))) << 0x18) + 0x300);
        D_800c76b0.unk19A5C |= 0x40;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
            func_80077adc(0x04000001, (unsigned char *)(arg0) + 0x28);
        } else {
            func_80077adc(0x04010001, (unsigned char *)(arg0) + 0x28);
        }

    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
            D_800c76b0.unk19A5C &= ~0x40;
        }
        func_80032b5c(arg0, 0);
        return;
    }
}

void ovl20_8016796c(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GlobalC76B0 D_800c76b0;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x01060300;
        *((u8 *)arg0 + 6) = 1;
        arg0->f1E0 = 800;
        arg0->f1E4 = 0;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
    case 1:
        *((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 150;
        if (arg0->f1E0 < 300) {
            arg0->f1E0 = 300;
        }
        break;
    case 2:
        arg0->f1E8 = 0x02000300;
        *((u8 *)arg0 + 6) = 3;
    case 3:
        *((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 20;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        arg0->f4 = 0x01000000;
        arg0->f25C = 1;
        arg0->f26F &= 0x7F;
        D_800c76b0.f19A5C &= ~0x40;
        break;
    }
    func_80032b5c(arg0, 0x800);
}

void ovl20_80167ae4(void *arg0) {
    ((s32 (*)()) (&ovl20_D_801682d8)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl20_80167b18(s32 arg0, s32 arg1) {
    s8 arr1[17] = { 16, 12, 48, 52, 53, 54, 55, 56, 57, 58, 59, 60, 63, -110, -109, -102, -98 };
    s8 arr2[13] = { 12, 1, 9, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26 };
    s16 old_x, old_y;
    s32 v;

    old_x = ovl20_D_80167fc6;
    old_y = ovl20_D_80167fc8;

    if (ovl20_D_80167fc0 > ovl20_D_80167fca) {
        ovl20_D_80167fc6 = -1;
    }
    if (ovl20_D_80167fc0 < ovl20_D_80167fca) {
        ovl20_D_80167fc6 = 1;
    }
    if (ovl20_D_80167fc1 > ovl20_D_80167fcb) {
        ovl20_D_80167fc8 = -1;
    }
    if (ovl20_D_80167fc1 < ovl20_D_80167fcb) {
        ovl20_D_80167fc8 = 1;
    }
    if (-ovl20_D_80167fc6 == old_x) {
        ovl20_D_80167fc2 = (ovl20_D_80167fc2 * 2) / 3;
    }
    if (-ovl20_D_80167fc8 == old_y) {
        ovl20_D_80167fc4 = (ovl20_D_80167fc4 * 2) / 3;
    }
    if (ovl20_D_80167fc0 == ovl20_D_80167fca) {
        v = ovl20_D_80167fc2;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl20_D_80167fc0 = ovl20_D_80167fca;
            ovl20_D_80167fc6 = 0;
            ovl20_D_80167fc2 = 0;
        }
    }
    if (ovl20_D_80167fc1 == ovl20_D_80167fcb) {
        v = ovl20_D_80167fc4;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl20_D_80167fc1 = ovl20_D_80167fcb;
            ovl20_D_80167fc8 = 0;
            ovl20_D_80167fc4 = 0;
        }
    }
    old_x = ovl20_D_80167fc0;
    old_y = ovl20_D_80167fc1;
    ovl20_D_80167fc2 += ovl20_D_80167fc6;
    ovl20_D_80167fc4 += ovl20_D_80167fc8;
    ovl20_D_80167fc0 += *((s8 *)&ovl20_D_80167fc2 + 1);
    ovl20_D_80167fc1 += *((s8 *)&ovl20_D_80167fc4 + 1);
    if (ovl20_D_80167fc0 > 3) {
        ovl20_D_80167fc0 = 3;
    }
    if (ovl20_D_80167fc0 < -3) {
        ovl20_D_80167fc0 = -3;
    }
    if (ovl20_D_80167fc1 > 15) {
        ovl20_D_80167fc1 = 15;
    }
    if (ovl20_D_80167fc1 < -15) {
        ovl20_D_80167fc1 = -15;
    }
    {
        s16 dx = ovl20_D_80167fc0 - old_x;
        s16 dy = ovl20_D_80167fc1 - old_y;
        func_800341f4(arg1, dy, dx, D_800eb290);
    }
}
