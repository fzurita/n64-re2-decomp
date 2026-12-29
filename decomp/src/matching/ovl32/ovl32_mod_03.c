/* Merged Pure-C TU: ovl32/ovl32_mod_03 (24 TUs, profile=gcc281_o2_asn64) */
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
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x32];
        u16 f1AE6;
        u8 pad1AE8[0x1CC];
        u8 *f1CB4;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x21];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[8];
    s16 f200;
    u8 pad202[2];
    s16 f204;
    u8 pad206[0x56];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x86];
    u16 f19AE6;
} GlobalC76B0;
typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x68];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
    u8 pad19C74[0x7B];
    u8 f19CEF;
} GState;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    u8 pad0E[0xA];
    s16 f18;
} Sub120;
typedef struct {
    u8 pad00[0x120];
    Sub120 *f120;
} Arg1;
typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x1EA];
    s16 f1F2;
    u8 pad1F4[0x98];
    u32 f28C;
    u8 pad290[0x24];
    s8 f2B4;
    u8 f2B5;
    u8 pad2B6;
    s8 f2B7;
    s16 f2B8;
    s16 f2BA;
    u8 pad2BC[6];
    u16 f2C2;
    u8 pad2C4;
    u8 f2C5;
} Work_u12;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A84];
        u8 f1A84;
        u8 f1A85;
        u8 pad1A86[0x1EC];
        s16 f1C72;
        u8 pad1C74[0x40];
        u8 *f1CB4;
        u8 pad1CB8[0x18];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u13;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
    u8 padE[0xA];
    s16 f18;
} Sub120_u15;
typedef struct {
    u8 pad0[0x120];
    Sub120_u15 *f120;
} Work2;
typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad2[1];
    s8 f3;
    s16 f4;
    s16 f6;
    s8 f8;
} Sub2B4;
typedef struct {
    u8 pad0[0x2B4];
    Sub2B4 f2B4;
} Work_u15;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    u8 pad0E[0xA];
    s16 f18;
} SubObj;
typedef struct {
    u8 pad0[0x120];
    SubObj *f120;
} Arg1Work;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x7D];
    u8 f2B5;
    u8 pad2B6[1];
    u8 f2B7;
    u16 f2B8;
    s16 f2BA;
} EnemyWork;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
    u8 padE[0xA];
    s16 f18;
} Sub120_u17;
typedef struct {
    u8 pad0[0x120];
    Sub120_u17 *f120;
} Work2_u17;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x7D];
    u8 f2B5;
    u8 pad2B6[1];
    s8 f2B7;
    s16 f2B8;
    s16 f2BA;
} Work_u17;
typedef struct {
    u8 pad[0x19D44];
    s32 *unk19D44;
    s32 *unk19D48;
    s32 *unk19D4C;
    s32 *unk19D50;
} S_800c76b0;
typedef struct {
    u8 pad[0x19D38];
    void *f19D38[16];
} S_800c76b0_u19;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk_19A5C;
} GlobalC76B0_u20;
typedef struct {
    s8 f00;
    s8 f01;
    s8 f02;
    s8 f03;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[8];
    u8 f14;
    s8 f15;
    s8 f16;
    s8 f17;
    s8 f18;
    u8 pad19[3];
} Item32;
typedef struct {
    u8 pad0[0x178];
} Part32;
typedef struct {
    u8 pad0[0x234];
    Part32 *parts;
} Work32;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u23;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x140];
} Part;
typedef struct {
    u8 pad00[0x66];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0x4A];
    Part *f234;
    u8 pad238[0x8A];
    u16 f2C2;
} Work_u23;

extern s32 D_800e9028;
extern SVECTOR ovl32_D_8016700c[];
extern s32 ovl32_D_8016702c;
extern s32 ovl32_D_80167030;
extern s32 ovl32_D_8016731c;
extern s32 ovl32_D_80167388;
extern void (*ovl32_D_80167400[])(void *, void *);
extern s32 D_800e1134;
extern s32 D_800e1158;
extern s16 ovl32_D_80167418[];
extern s32 D_800eb290;

extern s32 func_80032d14(s32, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 func_8004276c();
extern s32 func_80052d10();
extern void ovl32_801623b0(void *, s32, s32);
extern s32 ovl32_80163974();
extern s32 ovl32_80163bbc();
extern void ovl32_80163ddc(void *);
extern s32 ovl32_80163e98();
extern void ovl32_8016464c(void *, s32, s32);
extern void func_80032ef4(void *, s32, s32);
extern void func_8003331c(void *, s32, s32, s32);
extern void func_80077adc(s32, void *);
extern s32 func_80036008();
extern s32 func_80036290();
extern s32 func_80036734();
extern s32 func_800424ec();
extern s32 func_800666ec();
extern s32 func_80032e74(Work_u12 *, s32, s32, s32);
extern s32 func_80033024();
extern void func_800341f4(Part32 *, s16, s16, s32);
void ovl32_801667c0(s32 arg0, s32 arg1);
void ovl32_8016698c(u8 arg0, s8 arg1, s8 arg2);

void ovl32_80164750(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80037780();
    extern void func_80040e58(void *, void *);
    extern void func_80052bd0(s32, s32);
    extern void func_80052c6c(s32, s32, s32);
    extern s32 func_80077d18();
    extern u32 func_800844e4(u32);
    extern s32 func_80089d54();
    extern GameState D_800c76b0;

    SVECTOR sp10;
    SVECTOR sp18;
    MATRIX sp20;
    u8 sp40[8];
    u8 *p;
    s32 cnt;
    s32 tmp;
    s32 i;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        s32 flag;
        sp18.vx = 0;
        sp18.vz = 0;
        sp18.vy = D_800c76b0.s18000.f1AE6;
        func_80040e58(&sp18, &sp20);
        sp18.vx = 0x1000;
        sp18.vy = 0;
        func_8004276c(&sp20, &sp18, &sp18);
        flag = 0;
        if (sp18.vx < -0x40) {
            u8 c = *(u8 *)(arg0 + 5);
            if (c != 0x10 && (c < 9 || c >= 0xD)) {
                s32 px = D_800c76b0.s18000.f1AA8 - 0xC6F;
                s32 dz = (s32)(sp18.vz * (*(s32 *)(arg0 + 0x28) - px)) / sp18.vx;
                sp10.vz = dz;
                sp10.vx = *(u16 *)(arg0 + 0x2A) + 0xC6F;
                sp10.vy = -0x578;
                if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) == 0) {
                    sp18.vy = -0x2BC;
                }
                if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) == 2) {
                    sp18.vy = -0x7D0;
                }
                sp10.vz += (u16)D_800c76b0.s18000.f1AB0;
                if (sp10.vz >= -0x5013) {
                    sp10.vz = -0x5014;
                }
                if (sp10.vz < -0x6590) {
                    sp10.vz = -0x6590;
                }
                if (*(u8 *)(arg0 + 5) == 1) {
                    sp10.vz = *(u16 *)(D_800c76b0.s18000.f1CB4 + 0x107E);
                }
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), 0, &D_800e9028, &sp10);
                sp10.vx += 0x1F4;
                sp10.vz = (u16)sp10.vz - ((func_80033604() & 0xFF) - 0x80U);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0), 0, &D_800e9028, &sp10);
                if (sp10.vz < -0x57E4) {
                    if (sp10.vz >= -0x5DBF) {
                        flag = 1;
                    }
                }
            }
        }
        tmp = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), (s16)D_800c76b0.s18000.f1AA8, (s16)D_800c76b0.s18000.f1AB0);
        if (flag == 1) {
            sp10.vx = *(u16 *)(arg0 + 0x142) + 0x1F4;
            sp10.vy = *(u16 *)(arg0 + 0x146);
            sp10.vz = *(u16 *)(arg0 + 0x14A);
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x1FA0, (s16)tmp, &D_800e9028, &sp10);
            sp18.vx += 0x1F4;
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x1FA0) | 0x10000, (s16)tmp, &D_800e9028, &sp10);
            if (*(u8 *)(arg0 + 5) != 1) {
                func_80077d18(8, arg0);
            }
        }
        if (*(u8 *)(arg0 + 5) == 9 || *(u8 *)(arg0 + 5) == 0x11) {
            ovl32_80163ddc(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xA) {
            ovl32_80163974(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xB) {
            ovl32_80163bbc(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl32_80163e98(arg0);
        }
        *(u8 *)(arg0 + 0x2C1) = 0xF0;
        if (*(u16 *)(arg0 + 0x2C2) & 2) {
            *(s16 *)(arg0 + 0x1F2) = 0;
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            *(u16 *)(arg0 + 0x2C2) |= 4;
            if (*(u8 *)(arg0 + 4) == 1) {
                ovl32_801623b0(arg0, arg1, arg2);
                return;
            }
            ovl32_8016464c(arg0, arg1, arg2);
            return;
        }
        *(s16 *)(arg0 + 0x1F2) = -1;
        *(s32 *)(arg0 + 0x1E8) = 0x06001F00;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x270) |= 2;
        func_80077d18(0xA, arg0);
        p = *(u8 **)(arg0 + 0x234);
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        cnt = 7;
        do {
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, 0);
            p += 0x178;
        } while (--cnt != 0);
        *(s8 *)(arg0 + 0x2B4) = 5;
        *(s8 *)(arg0 + 0x2B5) = 0;
        *(u8 *)(arg0 + 0x207) = 0;
        *(u8 *)(arg0 + 0x25C) |= 2;
        func_80077d18(0xD, arg0);
        func_80052c6c(0xFA, 0xB4, 0);
        func_80052d10(0x96, 0xB4, 0, 0xFA);
        func_80052d10(0xA, 0xB4, 0xDC, 0x14);
        func_80052d10(0xA, 0xDC, 0xB4, 0x1E);
        func_80052d10(0xA, 0xB4, 0xDC, 0x28);
        func_80052d10(0xA, 0xDC, 0xB4, 0x32);
        func_80052d10(0xA, 0xB4, 0xDC, 0x41);
        func_80052d10(0xA, 0xDC, 0xB4, 0x4B);
        func_80052d10(0xA, 0xB4, 0xDC, 0xE6);
        func_80052d10(0xA, 0xDC, 0xB4, 0xF0);
    }
    case 1: {
        s32 idx;
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = 0x07001F00;
            *(u16 *)(arg0 + 0x1F4) = 0xFA;
        }
        idx = *(s8 *)(arg0 + 0x207) >> 4;
        if (idx < 3) {
            s32 next = idx + 1;
            s32 d0, d1, d2;
            sp10.vx = ovl32_D_8016700c[idx].vx;
            sp10.vy = ovl32_D_8016700c[idx].vy;
            sp10.vz = ovl32_D_8016700c[idx].vz;
            sp18.vx = ovl32_D_8016700c[next].vx - ovl32_D_8016700c[idx].vx;
            sp18.vy = ovl32_D_8016700c[next].vy - ovl32_D_8016700c[idx].vy;
            sp18.vz = ovl32_D_8016700c[next].vz - ovl32_D_8016700c[idx].vz;
            d0 = sp18.vx / 16;
            sp18.vx = (*(u8 *)(arg0 + 0x207) & 0xF) * d0;
            d1 = sp18.vy / 16;
            sp18.vy = (*(u8 *)(arg0 + 0x207) & 0xF) * d1;
            d2 = sp18.vz / 16;
            sp18.vz = (*(u8 *)(arg0 + 0x207) & 0xF) * d2;
            sp10.vx += sp18.vx;
            sp10.vy += sp18.vy;
            sp10.vz += sp18.vz;
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x328, &sp10);
            *(u8 *)(arg0 + 0x207) += 1;
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x3C) {
            *(u8 *)(arg0 + 0x207) = 0;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((*(u8 *)(arg0 + 0x2C4) >> i) & 1) && !((*(u8 *)(arg0 + 0x2C4) >> (i + 4)) & 1)) {
                    sp40[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                ovl32_801667c0(sp40[(func_80033604() & 0xFF) % n], 0xE01);
                func_80052bd0(3, 0);
                func_80052c6c(0xF, 0xFA, 0);
            }
        }
        break;
    }
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(s32 *)(arg0 + 0x1E8) = 0x06001F00;
            if (!(func_80033604() & 3)) {
                *(s32 *)(arg0 + 0x1E8) = 0x08001F00;
            }
        }
        *(s16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x1F4) == -1) {
            u8 *base;
            *(u8 *)(arg0 + 6) = 3;
            *(u16 *)(arg0 + 0x2C2) |= 8;
            ovl32_8016698c(0, 0, 0);
            ovl32_8016698c(1, 0, 0);
            base = *(u8 **)(arg0 + 0x234);
            *(u32 *)(base + 0x2F0) |= 0x400;
            p = base + 0x2F0;
            *(s16 *)(p + 0x124) = 0x1000;
            *(s16 *)(p + 0x126) = 0x1000;
            *(s16 *)(p + 0x128) = 0x1000;
            *(s32 *)(arg0 + 0x1E8) = 0x0A001F00;
            func_80052c6c(5, 0xC8, 0);
            func_80052d10(0xC8, 0xC8, 0, 5);
            func_80052bd0(3, 0);
            func_80052bd0(3, 5);
            func_80052bd0(2, 0xF);
            func_80052bd0(3, 0x3C);
            func_80052bd0(3, 0x41);
            func_80052bd0(2, 0x4B);
            func_80052bd0(3, 0x5A);
            func_80052bd0(3, 0x5F);
            func_80052bd0(2, 0x69);
            func_80052bd0(2, 0x6E);
            func_80052bd0(2, 0x73);
            func_80052bd0(1, 0x78);
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((*(u8 *)(arg0 + 0x2C4) >> i) & 1) && !((*(u8 *)(arg0 + 0x2C4) >> (i + 4)) & 1)) {
                    sp40[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                ovl32_801667c0(sp40[(func_80033604() & 0xFF) % n], 0xE01);
                func_80052bd0(3, 0);
                func_80052c6c(0xF, 0xFA, 0);
            }
        }
        break;
    case 3:
        if (!(*(u16 *)(arg0 + 0x1F4) & 1)) {
            *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        }
    case 4: {
        s16 val;
        s32 y;
        *(s16 *)(arg0 + 0x1F4) += 1;
        if (*(u16 *)(arg0 + 0x1F4) & 1) {
            p = *(u8 **)(arg0 + 0x234);
            if ((*(u32 *)(p + 0x60) & 0xFF) != 0x30) {
                *(u32 *)(p + 0x60) -= 1;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF00) != 0x3000) {
                *(u32 *)(p + 0x60) -= 0x100;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF0000) != 0x400000) {
                *(u32 *)(p + 0x60) -= 0x10000;
            }
            *(u32 *)(p + 0xCC) = func_800844e4(*(u32 *)(p + 0x60)) | 0xFF;
            p = *(u8 **)(arg0 + 0x234) + 0x2F0;
            if ((*(u32 *)(p + 0x60) & 0xFF) != 0x30) {
                *(u32 *)(p + 0x60) -= 1;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF00) != 0x3000) {
                *(u32 *)(p + 0x60) -= 0x100;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF0000) != 0x400000) {
                *(u32 *)(p + 0x60) -= 0x10000;
            }
            *(u32 *)(p + 0xCC) = func_800844e4(*(u32 *)(p + 0x60)) | 0xFF;
        }
        p = *(u8 **)(arg0 + 0x234) + 0x2F0;
        val = *(s16 *)(*(u8 **)(p + 0x120) + 0x14);
        tmp = 0x10;
        if (val >= 0xC01) {
            tmp = 4;
        } else if (val >= 0x801) {
            tmp = 8;
        } else if (val >= 0x401) {
            tmp = 0xC;
        }
        *(s16 *)(*(u8 **)(p + 0x120) + 0x14) += tmp;
        if (*(s16 *)(*(u8 **)(p + 0x120) + 0x14) >= 0x1001) {
            *(u8 *)(arg0 + 6) = 5;
        }
        y = 0x1194 - ((s32)(*(s16 *)(*(u8 **)(p + 0x120) + 0x14) * 0xB86) / 4096);
        *(s32 *)(p + 0x20) = y;
        *(s32 *)(arg0 + 0x2C) = 0x1194 - y;
        break;
    }
    case 5:
        break;
    }
}

void ovl32_80165308(void *arg0) {
    ((s32 (*)()) (&ovl32_D_8016702c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl32_8016533c(void) {

}

void ovl32_80165344(void) {

}

void ovl32_8016534c(void *arg0) {
    ((s32 (*)()) (&ovl32_D_8016702c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl32_80165380(void) {

}

void ovl32_80165388(void) {

}

void ovl32_80165390(void *arg0) {
    ((s32 (*)()) (&ovl32_D_80167030)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl32_801653c4(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GlobalC76B0 D_800c76b0;

    s32 pad[2];

    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = 0x700;
        arg0->f6 = 1;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
        func_80077adc(0x04010001, &arg0->f28);
    case 1:
        arg0->f28 += (arg0->f200 - arg0->f28) >> 1;
        arg0->f30 += (arg0->f204 - arg0->f30) >> 1;
        func_80032ef4(arg0, arg0->f1F6, 0x100);
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (*((u8 *)arg0 + 0x1E9) == 8) {
            arg0->f6 = 2;
            arg0->f66 = arg0->f1F6;
            func_80077adc(0x04010001, &arg0->f28);
        }
        break;
    case 2:
        D_800c76b0.f19AE6 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        D_800c76b0.f19AE6 -= 0x800;
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f6 = 3;
        }
        break;
    }
}

s32 ovl32_80165568(s32 arg0, s32 arg1) {
    return func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl32_D_80167388, func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &ovl32_D_8016731c, arg1));
}

void ovl32_801655b4(void *arg0) {
    extern s32 func_80040e58();

    s32 pad[8];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;

    temp_s1 = (s32)((unsigned char *)(arg0) + 0x14);
    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s1);
    temp_s1_2 = temp_s0 + 0x38;
    func_800424ec(temp_s1, temp_s0 + 8, temp_s1_2);
    func_800424ec(temp_s1_2, temp_s0 + 0x180, temp_s0 + 0x1B0);
    func_800424ec(temp_s1_2, temp_s0 + 0x2F8, temp_s0 + 0x328);
    func_800424ec(temp_s1_2, temp_s0 + 0x470, temp_s0 + 0x4A0);
    func_80036290(arg0, temp_s0, &ovl32_D_8016731c);
    func_80036290(arg0, temp_s0, &ovl32_D_80167388);
    func_80036734(arg0, temp_s0);
}

void ovl32_80165670(void *arg0, void *arg1) {
    ovl32_D_80167400[(*(u8 *)((s8 *)(arg0) + (0x2B4)))](arg0, arg1);
    func_800666ec(arg0, arg1, (*(s32 *)((s8 *)(arg1) + (0xB4))), (*(s32 *)((s8 *)(arg1) + (0x120))));
}

void ovl32_801656cc(Work_u12 *arg0, Arg1 *arg1) {
    extern void func_80059e00(s32, s32);
    extern GState D_800c76b0;

    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = (func_80033604() & 0x1F) + 0xB4;
        arg0->f2BA = 6;
        arg0->f2B7 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->f0C += arg0->f2BA;
        if (arg0->f2BA < 0xA2 && arg0->f2B7 == 0) {
            arg0->f2BA += 6;
            if (arg0->f2BA >= 0xA2) {
                arg0->f2B7 = 1;
                arg0->f2BA = 0xA2;
            }
        }
        if (arg1->f120->f0C > 8000) {
            arg0->f2BA -= 6;
            if (arg0->f2BA < 0) {
                arg0->f2B5 = 2;
                arg0->f2BA = 8;
                arg0->f2B7 = 0;
            }
        }
        break;
    case 2:
        arg1->f120->f0C -= arg0->f2BA;
        if (arg0->f2BA < 0xC0 && arg0->f2B7 == 0) {
            arg0->f2BA += 8;
            if (arg0->f2BA >= 0xC0) {
                arg0->f2B7 = 1;
                arg0->f2BA = 0xC0;
            }
        }
        if (arg1->f120->f0C < -0x224) {
            arg0->f2BA -= 8;
            if (arg0->f2BA < 0) {
                arg0->f2B5 = 1;
                arg0->f2BA = 6;
                arg0->f2B7 = 0;
            }
        }
        break;
    default:
        return;
    }

    if (arg0->f28C < 0x1770U && arg0->f2C5 == 0 &&
        func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x80) == 0 &&
        D_800c76b0.f19CEF == 0 && !(arg0->f2C2 & 4)) {
        arg0->f2B4 = 1;
        arg0->f2B5 = 0;
        if (D_800c76b0.f19C72 <= 0 && arg0->f1F2 >= 0) {
            arg0->f04 = 0x01040000;
            func_80059e00(0x1F4, 0);
            D_800c76b0.f19CEF |= 0x80;
            arg0->f2B4 = 4;
            arg0->f2B5 = 0;
            D_800c76b0.f19A3C |= 0x100;
        }
    }
}

void ovl32_80165940(u8 *arg0, u8 *arg1) {
    extern s32 func_80037780();
    extern s32 func_80052bd0();
    extern s32 func_80052c6c();
    extern s32 func_80059e00();
    extern s32 func_80077d18();
    extern GameState_u13 D_800c76b0;

    SVECTOR sp10;

    switch (*(u8 *)(arg0 + 0x2B5)) {
    case 0:
        *(u8 *)(arg0 + 0x2B5) = 1;
        *(u16 *)(arg0 + 0x2B8) = 0;
        *(u16 *)(arg0 + 0x2BA) = 0;
        *(s8 *)(arg0 + 0x2B7) = 0;
    case 1:
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) != 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) >>= 1;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) -= *(s16 *)(arg0 + 0x2B8);
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) < -0xFD0) {
            *(u8 *)(arg0 + 0x2B5) = 2;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) += *(s16 *)(arg0 + 0x2B8) >> 1;
        *(u16 *)(arg0 + 0x2B8) += 0x20;
        break;
    case 2:
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) += *(s16 *)(arg0 + 0x2B8);
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) > 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0xC) = 0;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) += *(s16 *)(arg0 + 0x2B8);
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) >= 0x15C5) {
            *(u8 *)(arg0 + 0x2B5) = 3;
            *(u16 *)(arg0 + 0x2BA) = 0xF;
            func_80077d18(6, arg0);
        }
        *(s32 *)(arg0 + 0x28) += *(s16 *)(arg0 + 0x2B8) >> 3;
        if (*(s32 *)(arg0 + 0x28) >= 0x2EE1) {
            *(s32 *)(arg0 + 0x28) -= *(s16 *)(arg0 + 0x2B8) >> 3;
        }
        if ((*(s16 *)(arg0 + 0x2B8) >> 3) >= 0xB) {
            *(s8 *)(arg0 + 0x2C1) = 4;
        }
        *(s16 *)(arg0 + 0x150) += 0x1F4;
        if (*(s16 *)(arg0 + 0x150) >= 0xE75) {
            *(s16 *)(arg0 + 0x150) = 0xE74;
        }
        *(s32 *)(arg0 + 0x140) += 0x384;
        if (func_80033024(arg0 + 0x140, &D_800e1158, 0x5DC) != 0 &&
            (D_800c76b0.s18000.f1CEF == 0 ||
             (*(s8 *)(arg0 + 0x2B7) == 0 && D_800c76b0.s18000.f1C72 >= 0 &&
              D_800c76b0.s18000.f1A84 == 5 && D_800c76b0.s18000.f1A85 < 2))) {
            func_80059e00(0x28, 1);
            if ((((u32)arg1) << 1) & 1U) {
                func_80052bd0(0, (s32)arg1);
            }
            D_800e1134 = 0x02020000;
            D_800c76b0.s18000.f1CD0 = arg0;
            D_800c76b0.s18000.f1CEF |= 0x80;
            *(s8 *)(arg0 + 0x2B7) = 0xA;
            func_80077d18(0xE, arg0);
            func_80052bd0(8, 0);
            func_80052c6c(0xA, 0xFA, 4);
        }
        *(s32 *)(arg0 + 0x140) -= 0x384;
        *(u16 *)(arg0 + 0x2B8) += 0x100;
        break;
    case 3:
        if (--(*(s16 *)(arg0 + 0x2BA)) == -1) {
            *(u8 *)(arg0 + 0x2B5) = 4;
        }
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) = (*(u16 *)(*(u8 **)(arg1 + 0x120) + 0x18) + 0x40) - ((*(u16 *)(arg0 + 0x2BA) & 1) << 8);
        break;
    case 4:
        *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) -= 0x40;
        *(s32 *)(arg0 + 0x140) += 0x384;
        if (func_80033024(arg0 + 0x140, &D_800e1158, 0xBB8) != 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) -= 0x20;
        }
        *(s32 *)(arg0 + 0x140) -= 0x384;
        if (*(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) < 0) {
            *(s16 *)(*(u8 **)(arg1 + 0x120) + 0x18) = 0;
            *(s8 *)(arg0 + 0x2B4) = 0;
            *(u8 *)(arg0 + 0x2B5) = 0;
            *(s8 *)(arg0 + 0x2C5) = 5;
        }
        *(s16 *)(arg0 + 0x150) -= 0xF;
        if (*(s16 *)(arg0 + 0x150) < 0x898) {
            *(s16 *)(arg0 + 0x150) = 0x898;
        }
        break;
    }
    if (*(s8 *)(arg0 + 0x2B7) != 0) {
        u8 *p1 = *(u8 **)(arg0 + 0x234);
        u8 *p2;
        *(u8 *)(arg0 + 0x2B7) -= 1;
        sp10.vx = 0x4B0;
        sp10.vy = ((func_80033604() & 0xFF) * 2) + 0x38;
        sp10.vz = (func_80033604() & 0xFF) + 0x80;
        p1 += 0x618;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x2770), *(s16 *)(arg0 + 0x66), p1, &sp10);
        sp10.vx = 0x578;
        sp10.vy = ((func_80033604() & 0xFF) * 2) + 0x38;
        sp10.vz = (func_80033604() & 0xFF) + 0x80;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x2770), *(s16 *)(arg0 + 0x66), p1, &sp10);
        p2 = D_800c76b0.s18000.f1CB4;
        sp10.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
        sp10.vy = 0;
        sp10.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x17D0), 0, p2 + 0x38, &sp10);
    }
}

void ovl32_80165e18(void *arg0, void *arg1) {
    u8 temp_v1;
    void *temp_a0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2B5)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) = 0x24U;
        (*(u8 *)((s8 *)(arg0) + (0x2B7))) = 0xAU;
        (*(u8 *)((s8 *)(arg0) + (0x2BC))) = 0xAU;
        (*(s16 *)((s8 *)(arg0) + (0x2BA))) = 1;
    case 1:
        temp_a0 = (*(s32 **)((s8 *)(arg1) + (0x120)));
        (*(u16 *)((s8 *)(temp_a0) + (0x10))) += (*(u16 *)((s8 *)(arg0) + (0x2B8)));
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) -= (*(s16 *)((s8 *)(arg0) + (0x2BA))) * 4;
        if (--(*(s8 *)((s8 *)(arg0) + (0x2B7))) == -1) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = (*(u8 *)((s8 *)(arg0) + (0x2BC)));
            (*(u8 *)((s8 *)(arg0) + (0x2BC))) -= 1;
            (*(s16 *)((s8 *)(arg0) + (0x2BA))) *= -1;
            if ((*(s8 *)((s8 *)(arg0) + (0x2B7))) == 0) {
                (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 0;
                (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0U;
            }
        }
        break;
    }
}

void ovl32_80165edc(Work_u15 *arg0, Work2 *arg1) {
    switch (arg0->f2B4.f1) {
    case 0:
        arg0->f2B4.f1 = 1;
        arg0->f2B4.f4 = (func_80033604() & 0x1F) + 0x1E;
        arg0->f2B4.f6 = 6;
        arg0->f2B4.f3 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->fC += arg0->f2B4.f6;
        if (arg0->f2B4.f6 < 0xA2 && arg0->f2B4.f3 == 0) {
            arg0->f2B4.f6 += 6;
            if (arg0->f2B4.f6 >= 0xA2) {
                arg0->f2B4.f3 = 1;
                arg0->f2B4.f6 = 0xA2;
            }
        }
        if (arg1->f120->fC >= 0x2135) {
            arg0->f2B4.f6 -= 6;
            if (arg0->f2B4.f6 < 0) {
                arg0->f2B4.f1 = 2;
                arg0->f2B4.f6 = 8;
                arg0->f2B4.f3 = 0;
            }
        }
        break;
    case 2:
        arg1->f120->fC -= arg0->f2B4.f6;
        if (arg0->f2B4.f6 < 0xC0 && arg0->f2B4.f3 == 0) {
            arg0->f2B4.f6 += 8;
            if (arg0->f2B4.f6 >= 0xC0) {
                arg0->f2B4.f3 = 1;
                arg0->f2B4.f6 = 0xC0;
            }
        }
        if (arg1->f120->fC < -0x418) {
            arg0->f2B4.f6 -= 8;
            if (arg0->f2B4.f6 < 0) {
                arg0->f2B4.f1 = 1;
                arg0->f2B4.f6 = 6;
                arg0->f2B4.f3 = 0;
            }
        }
        if ((u16)(arg1->f120->fC - 1) < 0x7FFU) {
            arg0->f2B4.f1 = 6;
        }
        if (arg0->f2B4.f4 != 0) {
            arg0->f2B4.f4--;
        }
        break;
    case 3:
        arg0->f2B4.f3 = (func_80033604() & 3) + 7;
        arg0->f2B4.f1 = 4;
        arg0->f2B4.f6 = 0;
    case 4:
        arg1->f120->fC -= 0x858;
        if (--arg0->f2B4.f6 == -1) {
            arg0->f2B4.f6 = 2;
            arg0->f2B4.f1 = 5;
        }
        break;
    case 5:
        {
            Sub2B4 *p = &arg0->f2B4;
            arg1->f120->fC += 0x2C8;
            if ((p->f6 = arg0->f2B4.f6 - 1) == -1) {
                arg0->f2B4.f1 = 4;
                arg0->f2B4.f6 = 0;
                if ((p->f3 = arg0->f2B4.f3 - 1) == -1) {
                    arg0->f2B4.f1 = 0;
                }
            }
        }
        break;
    case 6:
        arg0->f2B4.f8 = 0;
        arg0->f2B4.f1 = 7;
    case 7:
        arg1->f120->fC = 0x1F40 - ovl32_D_80167418[arg0->f2B4.f8] * 0x18;
        if (++arg0->f2B4.f8 == 0x6E) {
            arg0->f2B4.f1 = 6;
        }
        break;
    }
}

void ovl32_801661ec(EnemyWork *arg0, Arg1Work *arg1) {
    extern void func_80037780(s32, s16, u8 *, SVec *);
    extern void func_80052bd0(s32, s32);
    extern void func_80052c6c(s32, s32, s32);
    extern void func_80077d18(s32, void *);

    SVec sv;
    u8 *p234;

    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = 0;
        arg0->f2BA = 0;
        arg0->f2B7 = 0;
        func_80052bd0(0x1E, 0);
        func_80052c6c(0x23, 0xFA, 0xF);
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
            arg0->f2B8 = 0x400;
        }
        arg1->f120->f0C -= arg0->f2B8;
        if (arg1->f120->f0C < -0xFD0) {
            arg0->f2B5 = 2;
        }
        arg0->f2B8 += 0x20;
        break;
    case 2:
        arg1->f120->f0C += arg0->f2B8;
        if (arg1->f120->f0C >= 0x2711) {
            arg0->f2B5 = 3;
            arg0->f2B7 = (func_80033604() & 0x3F) + 0x40;
            arg0->f2B8 = 0;
            arg0->f2BA = (func_80033604() & 0xFF) + ((func_80033604() & 0xFF) << 1) + ((func_80033604() & 0xFF) << 2) + ((func_80033604() & 0xFF) << 3) + ((func_80033604() & 0xFF) << 4);
            func_80077d18((func_80033604() & 1) ? 6 : 0xE, arg0);
            p234 = arg0->f234;
            sv.x = 0;
            sv.y = 0x100 - ((func_80033604() & 0xFF) << 1);
            sv.z = 0x100 - ((func_80033604() & 0xFF) << 1);
            p234 += 0x618;
            func_80037780(((func_80033604() & 0xFF) << 2) + 0x1FA0, arg0->f66, p234, &sv);
            sv.x = 0;
            sv.y = 0x100 - ((func_80033604() & 0xFF) << 1);
            sv.z = 0x100 - ((func_80033604() & 0xFF) << 1);
            func_80037780((((func_80033604() & 0xFF) << 2) + 0x1FA0) | 0x10000, arg0->f66, p234, &sv);
            func_80052bd0((func_80033604() & 3) + 2, func_80033604() & 3);
            func_80052c6c((func_80033604() & 3) + 3, 0xFA, func_80033604() & 3);
        }
        break;
    case 3:
        arg1->f120->f0C -= arg0->f2B8;
        if (arg1->f120->f0C < arg0->f2BA) {
            arg0->f2B5 = 2;
            arg0->f2B8 = ((func_80033604() & 0xFF) << 2) + 0x800;
        }
        arg0->f2B8 += (s8)arg0->f2B7;
        break;
    }
}

void ovl32_80166500(Work_u17 *arg0, Work2_u17 *arg1) {
    extern void func_80037780(s32, s32, void *, SVECTOR *);

    SVECTOR sv;
    s32 s4;
    u32 r1;
    u32 r2;
    u8 *p;

    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = 0;
        arg0->f2BA = 0;
        arg0->f2B7 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->fC -= arg0->f2B8;
        if (arg1->f120->fC < -0xFD0) {
            arg0->f2B5 = 2;
        }
        arg0->f2B8 += 0x20;
        break;
    case 2:
        arg1->f120->fC += 0x20 + ((s32)((func_80033604() & 0xFF) << 2) * (1 - ((arg0->f2BA & 1) << 1)));
        if (arg1->f120->fC > 0x1F40) {
            arg1->f120->fC = 0x1F40;
        }
        if (arg1->f120->fC < -0x1388) {
            arg1->f120->fC = -0x1388;
        }
        if (++arg0->f2BA > 300) {
            arg0->f2B5 = 3;
        }
        s4 = 0x1FA0;
        if (arg0->f2BA > 150) {
            s4 = 0x17D0;
        }
        if (arg0->f2BA > 250) {
            s4 = 0xFD0;
        }
        if (arg0->f2BA & 1) {
            p = arg0->f234;
            sv.vx = 0x80 - (func_80033604() & 0xFF);
            sv.vy = 0x80 - (func_80033604() & 0xFF);
            sv.vz = 0x80 - (func_80033604() & 0xFF);
            r1 = func_80033604();
            r2 = func_80033604();
            func_80037780((((r1 & 1) + (r2 & 0x10)) << 16) | (s4 + ((func_80033604() & 0xFF) << 2)), arg0->f66, p + 0x618, &sv);
        }
        break;
    case 3:
        arg1->f120->fC += 0x40;
        if (arg1->f120->fC > 12000) {
            arg0->f2B5 = 4;
        }
        break;
    case 4:
        arg1->f120->fC -= 0x80;
        if (arg1->f120->fC < 0) {
            arg0->f2B5 = 5;
        }
        break;
    case 5:
        break;
    }
}

void ovl32_8016676c(void) {
    extern s32 func_800844e4();
    extern S_800c76b0 D_800c76b0;

    S_800c76b0 *g = &D_800c76b0;
    s32 temp_v0;

    temp_v0 = func_800844e4();
    g->unk19D44[1] = temp_v0;
    g->unk19D48[1] = temp_v0;
    g->unk19D4C[1] = temp_v0;
    g->unk19D50[1] = temp_v0;
}

void ovl32_801667c0(s32 arg0, s32 arg1) {
    extern s32 func_800844e4();
    extern S_800c76b0_u19 D_800c76b0;

    void *p = D_800c76b0.f19D38[arg0 + 3];
    *(s32 *)((u8 *)p + 4) = func_800844e4(arg1);
}

void ovl32_8016680c(void *arg0) {
    extern s32 func_80052c6c();
    extern GlobalC76B0_u20 D_800c76b0;

    *(u8 *)((s8 *)arg0 + 0x2BF) &= 0xFE;
    *(u8 *)((s8 *)arg0 + 0x2C0) &= 0xFE;
    if (*(u8 *)((s8 *)arg0 + 0x2C1) != 0) {
        *(u8 *)((s8 *)arg0 + 0x2C1) -= 1;
        *(u8 *)((s8 *)arg0 + 0x2BF) |= 1;
        func_80052c6c(3, 0x64, 0);
        func_80052d10(0x14, 0x64, 0, 3);
    }
    if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0x79) {
        *(u8 *)((s8 *)arg0 + 0x2C0) |= 1;
        func_80052c6c(3, 0x96, 0);
        func_80052d10(0x1E, 0x96, 0, 3);
    }
    if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0x15) {
        *(u8 *)((s8 *)arg0 + 0x2BF) |= 1;
        func_80052c6c(3, 0x64, 0);
        func_80052d10(0x14, 0x64, 0, 3);
    }
    if (*(u8 *)((s8 *)arg0 + 0x2BF) == 0) {
        D_800c76b0.unk_19A5C &= ~8;
    } else {
        D_800c76b0.unk_19A5C |= 8;
    }
    if (*(u8 *)((s8 *)arg0 + 0x2C0) == 0) {
        D_800c76b0.unk_19A5C &= ~4;
    } else {
        D_800c76b0.unk_19A5C |= 4;
    }
}

void ovl32_8016698c(u8 arg0, s8 arg1, s8 arg2) {
    extern u8 ovl32_D_80166f54;

    void *temp_v1;

    temp_v1 = (arg0 * 0x1C) + &ovl32_D_80166f54;
    (*(s8 *)((s8 *)(temp_v1) + (2))) = arg1;
    (*(s8 *)((s8 *)(temp_v1) + (3))) = arg2;
}

static inline s32 my_abs(s32 x) {
    return x < 0 ? -x : x;
}

void ovl32_801669b4(Work32 *arg0, u8 arg1) {
    extern Item32 ovl32_D_80166f54[];

    Item32 *p = &ovl32_D_80166f54[arg1];
    s16 old08 = p->f08;
    s16 old0A = p->f0A;
    Part32 *part = &arg0->parts[p->f14];
    s16 dx;
    s16 dy;

    if (p->f00 > p->f02) {
        p->f08 = -1;
    }
    if (p->f00 < p->f02) {
        p->f08 = 1;
    }
    if (p->f01 > p->f03) {
        p->f0A = -1;
    }
    if (p->f01 < p->f03) {
        p->f0A = 1;
    }
    if (-p->f08 == old08) {
        p->f04 = (p->f04 * 2) / 3;
    }
    if (-p->f0A == old0A) {
        p->f06 = (p->f06 * 2) / 3;
    }
    if (p->f00 == p->f02) {
        if (my_abs(p->f04) < 3) {
            p->f00 = p->f02;
            p->f08 = 0;
            p->f04 = 0;
        }
    }
    if (p->f01 == p->f03) {
        if (my_abs(p->f06) < 3) {
            p->f01 = p->f03;
            p->f0A = 0;
            p->f06 = 0;
        }
    }
    { u8 t = p->f00; old08 = (s8)t; old0A = p->f01; p->f04 += p->f08; p->f06 += p->f0A; p->f00 = t + p->f04; }
    p->f01 += p->f06;
    if (p->f00 > p->f15) {
        p->f00 = p->f15;
    }
    if (p->f00 < p->f16) {
        p->f00 = p->f16;
    }
    if (p->f01 > p->f17) {
        p->f01 = p->f17;
    }
    if (p->f01 < p->f18) {
        p->f01 = p->f18;
    }
    dx = p->f00 - old08;
    dy = p->f01 - old0A;
    func_800341f4(part, dy, dx, D_800eb290);
}

void ovl32_80166c40(Work_u23 *arg0) {
    extern void func_80037780(s32, s32, void *, SVECTOR_u23 *);

    SVECTOR_u23 sv;
    Part *p;

    if (!(arg0->f2C2 & 4)) {
        return;
    }
    if (!(arg0->f2C2 & 2)) {
        return;
    }
    sv.vx = 0x80 - (func_80033604() & 0xFF);
    sv.vy = 0x80 - (func_80033604() & 0xFF);
    sv.vz = 0x80 - (func_80033604() & 0xFF);
    if ((arg0->f1E9 & 7) == 0) {
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[0].f38, &sv);
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[4].f38, &sv);
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[5].f38, &sv);
    }
    if ((arg0->f1E9 & 7) == 4) {
        p = arg0->f234;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[6].f38, &sv);
        p = arg0->f234;
        sv.vx += 0x4B0;
        sv.vy += 0x190;
        func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[1].f38, &sv);
    }
}
