/* Merged Pure-C TU: ovl01/game/ovl01_mod_168 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
} S_c76b0;
typedef struct {
    u8 pad0[0x1060];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x44C];
    u8 f14C8[0x18];
    s32 f14E0;
} Sub57c54;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u8 pad1AA[0x36];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x10];
    Sub57c54 *f234;
} Obj57c54;
typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
} Obj57c54_b;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    s32 f19A60;
} S_800c76b0;
typedef struct {
    u8 f0;
    u8 pad1[0x43];
    s32 f44;
} S_80131780;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } f4;
    u8 pad8[0x1D8];
    s32 f1E0;
    s32 f1E4;
    s32 f1E8;
} WorkObj;
typedef struct {
    s16 x, y, z, pad;
} SVec4;
typedef struct {
    u8 pad0[0x14];
    void *f14;
} Sub208;
typedef struct {
    u8 pad0[0x4C];
    s32 x, y, z;
} Part234;
typedef struct {
    u32 f0;
    union {
        s32 w;
        struct {
            u8 b4, b5, f6, b7;
        } s;
    } f4;
    u8 pad8[0xC];
    u8 mat14[0x18E];
    u8 f1A2;
    u8 pad1A3[0x45];
    union {
        s32 w;
        u8 b[4];
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    union {
        s16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207;
    Sub208 *f208;
    u8 pad20C[8];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[8];
    s32 f22C;
    s32 f230;
    Part234 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x3E];
    u16 f2AE;
} Obj57;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
} GlobalC76B0;
typedef struct {
    s32 x, y, z;
} Vec3i;
typedef struct {
    s32 f_0x0;
    u8 pad_04;
    s8 f_0x5;
    u8 f_0x6;
    u8 f_0x7;
    u8 f_0x8;
    u8 f_0x9;
    u8 pad_0A[0x22];
    s32 f_0x2C;
    u8 pad_30[0x36];
    u16 f_0x66;
    u8 pad_68[0x13A];
    u8 f_0x1A2;
    u8 pad_1A3[5];
    s16 f_0x1A8;
    u8 pad_1AA[0x36];
    s16 f_0x1E0;
    u8 pad_1E2[6];
    union {
        struct {
            s8 f_1E8;
            u8 f_1E9;
            s8 f_1EA;
            u8 f_1EB;
        } b;
        u32 w;
    } anim;
    u8 pad_1EC[0x28];
    s32 *f_0x214;
    u8 pad_218[4];
    s32 f_0x21C;
    s32 f_0x220;
    u8 pad_224[8];
    s32 f_0x22C;
    s32 f_0x230;
    u8 pad_234[0x2A];
    s16 f_0x25E;
    u8 pad_260[0xF];
    u8 f_0x26F;
    u8 pad_270[0x10];
    s32 f_0x280;
} Obj584DC;
typedef struct {
    u8 pad_0[0x19A5C];
    s32 f_0x19A5C;
    u8 pad_19A60[0x1A];
    u16 f_0x19A7A;
} SysC76B0;
typedef struct {
    u32 f00;
    u8 pad04[1];
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 pad0A[0x1E];
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f28;
    s32 f2C;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f30;
    u8 pad34[0xF0];
    s32 f124;
    u8 pad128[0xE];
    u16 f136;
    u8 pad138[2];
    u16 f13A;
    u8 pad13C[0x66];
    u8 f1A2;
    u8 pad1A3[5];
    s16 f1A8;
    u8 pad1AA[0xA];
    u16 f1B4;
    u16 f1B6;
    u8 pad1B8[0x28];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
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
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x24];
    s32 f22C;
    s32 f230;
    u8 pad234[0x2A];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x10];
    void *f280;
    u8 pad284[0xE4];
} Obj368;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
    u8 pad19A7C[0x74CC];
    Obj368 *f20F48;
} GlobalC76B0_u8;

extern s16 D_8010dcb0[];
extern u8 D_8012bfa8;
extern S_80131780 D_80131780;
extern Vec3i D_8010dcb8;
extern s32 D_800e1130;
extern Obj368 D_800e18f8[];

extern void func_80037780(u32, s32, void *, SVECTOR *);
extern void func_800551e0(void);
extern void func_80032bd8(Obj57 *, s32, s32);
extern void func_80032ef4(Obj57 *, s32, s32);
extern s32 func_80032f64(Obj57 *, s32, s32);
extern void func_800334c8(Obj57 *, s32, s32, s32);
extern void func_8004276c(void *, SVec4 *, SVec4 *);
extern s32 func_8004f774(void *, Obj368 *, u16, s32);
extern void func_80050eb8(Obj368 *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80069f1c(void *, u16, s32, s32);

void func_80057c54(Obj57c54 *arg0) {
    extern u8 func_80033604(void);
    extern void func_80077f30(s32, s32, Obj57c54 *);
    extern void func_80089d54(Obj57c54 *, s32, s32, s32);
    extern S_c76b0 D_800c76b0;

    SVECTOR sv;
    Sub57c54 *p;
    u32 bits;

    switch (arg0->f6) {
    case 0:
        {
            s32 v = D_8010dcb0[arg0->f1ED];
            arg0->f6 = 1;
            arg0->f1E0 = 0;
            arg0->f1E4 = 0;
            arg0->f1E8 = (v << 24) + 0x700;
            D_800c76b0.f19A5C &= ~0x80;
            D_800c76b0.f19A5C &= ~0x40;
        }
    case 1:
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        bits = *arg0->f214;
        if (bits & 0x4000) {
            func_80077f30(0, (((bits & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 2;
        }
        if (arg0->f1A8 != 0 && (((Obj57c54_b *)arg0)->f1E9 & 1)) {
            p = arg0->f234;
            sv.vx = 0;
            sv.vy = 300;
            sv.vz = 0;
            if (arg0->f1A8 < p->f1078 + 300) {
                func_80037780((func_80033604() * 4 + 0x60C) | 0x1A000000, arg0->f66, p->f1060, &sv);
            }
            p = arg0->f234;
            if (arg0->f1A8 < p->f14E0 + 300) {
                func_80037780((func_80033604() * 4 + 0x60C) | 0x1A000000, arg0->f66, p->f14C8, &sv);
            }
        }
        break;
    }
}

void func_80057e14(void) {

}

void func_80057e1c(WorkObj *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern S_800c76b0 D_800c76b0;

    switch (arg0->f4.b[2]) {
    case 0:
        arg0->f1E8 = 0x06000700;
        arg0->f4.b[2] = 1;
        arg0->f1E0 = 0;
        D_800c76b0.f19A5C |= 0xC0;
    case 1:
        arg0->f4.b[2] += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        D_8012bfa8 = 2;
        D_800c76b0.f19A5C |= 0x8000;
        D_80131780.f0 = 1;
        D_80131780.f44 = D_800c76b0.f19A60;
        arg0->f4.b[2] = 3;
        break;
    case 4:
        arg0->f1E8 = 0x06000700;
        arg0->f4.b[2] = 5;
    case 5:
        arg0->f4.b[2] += func_80089d54(arg0, arg1, arg2, 0x10200);
        break;
    case 6:
        func_800551e0();
        arg0->f4.w = 0x01000000;
        D_800c76b0.f19A5C &= ~0x80;
        D_800c76b0.f19A5C &= ~0x40;
        break;
    }
}

void func_80057f6c(void) {

}

void func_80057f74(Obj57 *arg0) {
    extern void func_80032b5c(Obj57 *, s32);
    extern void func_80077f30(s32, s32, Obj57 *);
    extern s32 func_80089d54(Obj57 *, s32, s32, s32);
    extern GlobalC76B0 D_800c76b0;

    u8 tbl[2] = { 0, 3 };
    SVec4 sp18;
    Part234 *p;
    s32 flags;
    sp18.pad = 0;
    sp18.z = 0;
    sp18.y = 0;
    sp18.x = 0;

    switch (arg0->f4.s.f6) {
        case 0:
            arg0->f1E8.w = 0x700;
            arg0->f4.s.f6 = 1;
            D_800c76b0.f19A5C |= 0x40;
            arg0->f26F |= 0x80;
            arg0->f0 |= 4;
        case 1:
            func_80032ef4(arg0, arg0->f1F4, 0x50);
            if (func_80032f64(arg0, arg0->f1F4, 0x28) == 0) {
                arg0->f4.s.f6 = 2;
                func_80032ef4(arg0, arg0->f1F4, 0x50);
            }
            func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
            break;
        case 2:
            arg0->f1E8.w = (tbl[arg0->f206] << 24) + 0x300;
            arg0->f4.s.f6 = 3;
            arg0->f1A2 += arg0->f1F6.b.lo;
            if (arg0->f206 != 0) {
                arg0->f1A2 = arg0->f1A2 - (arg0->f1F6.b.lo << 1);
            }
            arg0->f208->f14 = &D_8010dcb8;
            arg0->f1F4 = 0;
        case 3:
            func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
            if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x400) != 0) {
                arg0->f4.s.f6 = 4;
                arg0->f1E8.w = (tbl[arg0->f206] + 1) << 24;
                if (--arg0->f1F6.h == 0) {
                    arg0->f4.s.f6 = 5;
                    arg0->f1E8.w = (tbl[arg0->f206] + 2) << 24;
                }
            }
            func_80032bd8(arg0, 0, 0);
            if (arg0->f206 == 0) {
                arg0->f1F4 -= 0x14;
                arg0->f2AE += 0x14;
                if (arg0->f1F4 < -0xC8) {
                    arg0->f1F4 = -0xC8;
                    arg0->f2AE = 0xC8;
                }
            } else {
                arg0->f1F4 += 0x14;
                arg0->f2AE += 0x14;
                if (arg0->f1F4 > 0xC8) {
                    arg0->f1F4 = 0xC8;
                    arg0->f2AE = 0xC8;
                }
            }
            sp18.x = arg0->f1F4;
            goto do_xform;
        case 4:
            func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
            if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200) != 0) {
                if (--arg0->f1F6.h == 0) {
                    arg0->f4.s.f6 = 5;
                    arg0->f1E8.w = (tbl[arg0->f206] + 2) << 24;
                }
            }
            goto case45_tail;
        case 5:
            func_800334c8(arg0, arg0->f22C, arg0->f230, 0);
            if (func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200) != 0) {
                arg0->f4.s.f6 = 6;
            }
case45_tail:
            func_80032bd8(arg0, 0, 0);
            sp18.x = 0xC8;
            if (arg0->f206 == 0) {
                sp18.x = -0xC8;
            }
do_xform:
            func_8004276c(arg0->mat14, &sp18, &sp18);
            p = arg0->f234;
            D_8010dcb8.x = sp18.x + p->x;
            D_8010dcb8.y = sp18.y + p->y;
            D_8010dcb8.z = sp18.z + p->z;
            break;
        case 6:
            arg0->f1E8.w = 0x700;
            arg0->f4.s.f6 = 7;
            arg0->f1F4 = 0xC8;
            if (arg0->f206 == 0) {
                arg0->f1F4 = -0xC8;
            }
        case 7:
            if (arg0->f206 != 0) {
                arg0->f1F4 -= 0x32;
                arg0->f2AE -= 0x32;
                if (arg0->f1F4 < 0) {
                    arg0->f1F4 = 0;
                    arg0->f2AE = 0;
                }
            } else {
                arg0->f1F4 += 0x32;
                arg0->f2AE -= 0x32;
                if (arg0->f1F4 > 0) {
                    arg0->f1F4 = 0;
                    arg0->f2AE = 0;
                }
            }
            sp18.x = arg0->f1F4;
            func_8004276c(arg0->mat14, &sp18, &sp18);
            p = arg0->f234;
            D_8010dcb8.x = sp18.x + p->x;
            D_8010dcb8.y = sp18.y + p->y;
            D_8010dcb8.z = sp18.z + p->z;
            func_800334c8(arg0, arg0->f21C, arg0->f220, 0);
            func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
            func_80032b5c(arg0, 0);
            if (arg0->f1E8.b[1] >= 0xAU) {
                arg0->f0 &= ~8;
                func_800551e0();
                arg0->f4.w = 0x01000000;
                D_800c76b0.f19A5C &= ~0x40;
                arg0->f26F &= ~0x80;
                arg0->f0 &= ~4;
                arg0->f208->f14 = &arg0->f234->x;
            }
            break;
    }

    flags = *arg0->f214;
    if (flags & 0x4000) {
        func_80077f30(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        D_800c76b0.f19A7A |= 4;
    }
}

void func_800584d4(void) {

}

void func_800584dc(Obj584DC *arg0) {
    extern void func_80032b5c(Obj584DC *, s32);
    extern u32 func_80033604(void);
    extern void func_8004f634(void *, s32, s32, s32);
    extern void func_8005c3e8(Obj584DC *);
    extern void func_80077f30(s32, s32, Obj584DC *);
    extern s32 func_80089d54(Obj584DC *, s32, s32, s32);
    extern SysC76B0 D_800c76b0;

    switch (arg0->f_0x7) {
    case 0:
        arg0->f_0x7 = 1;
        arg0->anim.b.f_1E8 = 6;
        if (arg0->f_0x6 & 2) {
            arg0->anim.b.f_1E8 = 7;
        }
        arg0->anim.b.f_1EA = 7;
        arg0->anim.b.f_1E9 = 0;
        arg0->anim.w = 0x700;
        arg0->f_0x1E0 = 0x32;
        D_800c76b0.f_0x19A5C |= 0x40;
        arg0->f_0x0 |= 4;
    case 1:
        func_80089d54(arg0, arg0->f_0x21C, arg0->f_0x220, 0x200);
        if (arg0->f_0x66 & 0x200) {
            arg0->f_0x66 += (arg0->f_0x66 >> 2) & 0xFF;
        } else {
            arg0->f_0x66 -= (arg0->f_0x66 >> 2) & 0xFF;
        }
        if (!(arg0->f_0x66 & 0x3E0)) {
            arg0->f_0x66 &= 0xFF00;
            arg0->f_0x7 = 2;
            if (arg0->f_0x6 & 2) {
                arg0->f_0x5 = 9;
                arg0->f_0x7 = 0;
            }
        }
        return;
    case 2:
        arg0->f_0x7 = 3;
        arg0->anim.b.f_1E8 = 6;
        arg0->anim.b.f_1EA = 3;
    case 3:
        if (arg0->f_0x280 != 0) {
            func_8004f634(&D_800e1130, arg0->f_0x280, arg0->f_0x9 << 8, 4);
        }
        if (arg0->anim.b.f_1E9 == 0x11) {
            arg0->f_0x26F |= 0x80;
            arg0->f_0x1A2++;
            arg0->f_0x0 |= 8;
        }
        if (arg0->f_0x8 != 0xF) {
            if (arg0->anim.b.f_1E9 == 0x1D) {
                arg0->f_0x1E0 = 0x3E8;
                func_80032b5c(arg0, 0);
                arg0->f_0x2C -= 0x708;
                arg0->f_0x25E -= 0x708;
            }
            if (arg0->anim.b.f_1E9 == 0x31) {
                arg0->f_0x26F &= 0x7F;
                arg0->f_0x0 &= ~4;
                arg0->f_0x0 &= ~8;
            }
        } else {
            if (arg0->anim.b.f_1E9 == 0x39) {
                if (func_80033604() & 3) {
                    arg0->anim.w = 0x06560500;
                }
            }
            if (arg0->anim.b.f_1E9 == 0x63) {
                arg0->f_0x1E0 = 0x224;
                func_80032b5c(arg0, 0);
                arg0->f_0x2C -= 0x708;
                arg0->f_0x25E -= 0x708;
            }
            if (arg0->anim.b.f_1E9 == 0x77) {
                arg0->f_0x26F &= 0x7F;
                arg0->f_0x0 &= ~4;
                arg0->f_0x0 &= ~8;
            }
        }
        arg0->f_0x7 += func_80089d54(arg0, arg0->f_0x22C, arg0->f_0x230, 0x400);
        if (arg0->f_0x1A8 < arg0->f_0x25E) {
            if (arg0->anim.b.f_1E9 < 0xF && (arg0->anim.b.f_1E9 & 1)) {
                func_8005c3e8(arg0);
            }
        }
        break;
    case 4:
        if (arg0->f_0x280 != 0) {
            func_8004f634(&D_800e1130, arg0->f_0x280, arg0->f_0x9 << 8, 0x3E8);
        }
        arg0->f_0x5 = 0;
        arg0->f_0x6 = 0;
        arg0->f_0x7 = 0;
        D_800c76b0.f_0x19A5C &= ~0x40;
        return;
    }
    if (*arg0->f_0x214 & 0x4000) {
        func_80077f30(1, (((u32)(*arg0->f_0x214 & 0x2000) >> 13) * 3) + 4, arg0);
        D_800c76b0.f_0x19A7A |= 4;
    }
}

void func_80058850(void) {

}

void func_80058858(Obj368 *arg0) {
    extern void func_80032b5c(Obj368 *, s32);
    extern void func_8004f634(void *, void *, s32, s32);
    extern void func_8005c3e8(Obj368 *);
    extern void func_80077f30(s32, s32, Obj368 *);
    extern s32 func_80089d54(Obj368 *, s32, s32, s32);
    extern GlobalC76B0_u8 D_800c76b0;

    Obj368 *p;

    switch (arg0->f07) {
    case 0:
        arg0->f07 = 1;
        arg0->f1E8.w = 0x07000700;
        arg0->f00 |= 4;
    case 1:
        arg0->f07 += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200);
        if (arg0->f08 != 0xF) {
            if (arg0->f1E8.b.b1 == 0xE) {
                arg0->f07 = 2;
            }
        } else {
            if (arg0->f1E8.b.b1 == 0x1A) {
                arg0->f07 = 2;
            }
        }
        break;
    case 2:
        arg0->f07 = 3;
        arg0->f1E8.w = 0x08000000;
        arg0->f1E0 = 0x3E8;
        arg0->f1F4 = 0;
        arg0->f26F |= 0x80;
        arg0->f1F4 = 5;
        arg0->f2C += 0x226;
        if (arg0->f08 == 0xF) {
            arg0->f1E0 = 0x258;
            arg0->f1F4 = 3;
            arg0->f2C -= 0x190;
        }
        arg0->f1E4 = 0;
        func_80032b5c(arg0, 0);
        arg0->f207 = 0;
        arg0->f1A2--;
        arg0->f1B4 = arg0->f28.w.l;
        arg0->f1B6 = arg0->f30.w.l;
    case 3:
        arg0->f2C += arg0->f1F4++ * 30;
        arg0->f25E = func_80069f1c(&arg0->f28, arg0->f136, 0x8000, 0);
        arg0->f1A2 = arg0->f2C / -1800;
        for (p = D_800e18f8; p < D_800c76b0.f20F48; p++) {
            if (p->f00 & 1) {
                if (!(p->f00 & 2)) {
                    func_80050eb8(p);
                    if (func_8004f774(&arg0->f28, p, arg0->f136, 0) != 0) {
                        if (arg0->f25E == p->f124 - p->f13A) {
                            arg0->f280 = p;
                            break;
                        }
                    }
                }
            }
        }
        if (arg0->f280 != NULL) {
            func_8004f634(&D_800e1130, arg0->f280, arg0->f09 << 8, 0x30);
        }
        func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200);
        if (arg0->f1A8 < arg0->f25E) {
            if (arg0->f207 == 0) {
                arg0->f207 = -0x7B;
            }
        }
        if (arg0->f207 & 0x7F) {
            arg0->f207--;
            func_8005c3e8(arg0);
        }
        if (arg0->f25E - 0x12C < arg0->f2C) {
            arg0->f07 = 4;
            func_80052bd0(1, 0);
            func_80052c6c(6, 0x96, 0);
        }
        break;
    case 4:
        arg0->f07 = 5;
        arg0->f1E8.b.b0 = 9;
        if ((arg0->f06 & 0xC) >= 5) {
            arg0->f1E8.b.b0 = 7;
        }
        arg0->f2C = arg0->f25E;
        arg0->f26F &= 0x7F;
        arg0->f1E8.b.b1 = 4;
        arg0->f1E8.b.b2 = 7;
        arg0->f00 &= ~4;
        func_80077f30(1, 4, arg0);
        D_800c76b0.f19A7A |= 4;
    case 5:
        if (arg0->f1E8.b.b1 == 6) {
            func_80077f30(1, 7, arg0);
        }
        arg0->f1A2 = arg0->f2C / -1800;
        if (arg0->f280 != NULL) {
            func_8004f634(&D_800e1130, arg0->f280, arg0->f09 << 8, 0x30);
        }
        arg0->f07 += func_80089d54(arg0, arg0->f22C, arg0->f230, 0x200);
        break;
    case 6:
        D_800c76b0.f19A5C &= ~0x40;
        if (arg0->f280 != NULL) {
            func_8004f634(&D_800e1130, arg0->f280, arg0->f09 << 8, 0x3E8);
        }
        arg0->f05 = 0;
        arg0->f06 = 0;
        arg0->f07 = 0;
        break;
    }
}
