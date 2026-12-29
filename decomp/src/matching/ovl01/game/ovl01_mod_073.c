/* Merged Pure-C TU: ovl01/game/ovl01_mod_172 (34 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} Mat5C5AC;
typedef struct {
    u8 pad0[0x8];
    u8 f08[0x30];
    u8 f38[0xD08];
    u8 fD40[0x178];
    u8 fEB8[0x178];
    u8 f1030[0x30];
    u8 f1060[0x18];
} Sub5C5AC;
typedef struct {
    u32 f00;
    u8 pad04[0x2];
    s16 f06;
    u8 f08;
    u8 pad09[0xB];
    u8 f14[0x14];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[0x4];
    u16 f1F0;
    u8 pad1F2[0x14];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Sub5C5AC *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x14];
    u32 *f274;
} Actor5C5AC;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
} Entry5C5AC;
typedef struct {
    s16 v[5];
} Arr5_5C5AC;
typedef struct {
    u8 pad0[0x1060];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x44C];
    u8 f14C8[0x18];
    s32 f14E0;
} Sub5CB40;
typedef struct Actor5CB40 {
    u8 pad0[0x6];
    s16 f06;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x7C];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[0x6];
    s32 f1E8;
    u8 pad1EC[0x4];
    u16 f1F0;
    u8 pad1F2[0x15];
    s8 f207;
    u8 pad208[0x2C];
    Sub5CB40 *f234;
    u8 pad238[0x18];
    struct Actor5CB40 *f250;
    u8 pad254[0x8];
    u8 f25C;
    u8 pad25D;
    s16 f25E;
} Actor5CB40;
typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x56];
    s32 f18268;
    u8 pad1826C[0x923C];
    s32 f214A8;
    u8 pad214AC[0x14C];
    s32 f215F8;
} Sys5CB40;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
} Entry5CB40;
typedef struct {
    u8 pad0[6];
    s16 f06;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
} Player5cf60;
typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x4C];
    u16 f1825E;
    u8 pad18260[8];
    s32 f18268;
    u8 pad1826C[0x17F0];
    s32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
    u8 pad19A7C[0x7A2C];
    s32 f214A8;
} G800c76b0;
typedef struct {
    s16 v[5];
} Tbl10;
typedef struct {
    s16 v[5];
} Init10;
typedef struct {
    s16 x, y, z;
} Vec3s_u5;
typedef struct {
    u8 f0, f1, f2;
} Entry3;
typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    u8 pad18211[0x1869];
    u16 f19A7A;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x1028];
    u8 f1028[0x38];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x44C];
    u8 f14C8[0x18];
    s32 f14E0;
} Sub234;
typedef struct {
    u32 f0;
    u8 pad4[2];
    union {
        s16 s;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f6;
    u8 f8;
    u8 pad9[0x5D];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
    u8 pad1F2[0x42];
    Sub234 *f234;
    u8 pad238[0x26];
    s16 f25E;
} Player5D;
typedef struct {
    u32 a, b;
} S8;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
} Entry5d700;
typedef struct {
    u8 pad[0x1AA];
    u16 f1AA;
} Arg5d700;
typedef struct {
    u8 pad0[0x18264];
    s32 f18264;
    u8 pad1[0x17F4];
    u32 f19A5C;
} S_800c76b0;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7;
    u8 f8;
    u8 pad9[0x1A1];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[8];
    u8 f1EA;
    u8 pad1EB[0x31];
    s32 f21C;
    s32 f220;
} Obj_5d7a0;
typedef struct {
    u8 pad[0x19A7A];
    u16 unk19A7A;
} S_800c76b0_u19;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
} S_800c76b0_u27;
typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} WorkObj;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u28;
typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} Arg_5dc24;
typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
} S_800c76b0_u28;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u29;
typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} Arg5dd40;
typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
} GlobalC76B0_u29;
typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
} S_800c76b0_u30;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u31;
typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} Arg5df98;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x86];
    u16 f19AE6;
} GlobalC76B0_u31;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u32;
typedef struct {
    u8 pad0[0x28];
    s32 f28[3];
    u8 pad34[0x1B5];
    u8 f1E9;
    u8 pad1EA[0x2A];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
} Arg5e0f8;
typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
} GlobalC76B0_u32;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u33;
typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} Arg5e2d8;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x86];
    u16 f19AE6;
} GlobalC76B0_u33;

extern s32 D_8011270c;
extern s32 D_801110e0;
extern s8 D_8010dc05;
extern s8 D_8010dc06;
extern s8 D_8010dc07;
extern s8 D_8010dc08;
extern Tbl10 D_800b90c0;
extern S8 D_80110370[][3];
extern u8 D_80111024[];
extern Entry5d700 D_80110f6c[];
extern void (*D_80110fd8[])(Obj_5d7a0 *, s32, s32, s32);

extern void func_80040e58(s16 *, void *);
extern void func_800424ec(void *, void *, void *);
extern void func_8004276c(void *, Vec3s *, Vec3s *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern u32 *func_800609e0(s32 *, s16, s16 *, s32);
extern void func_80069f1c(s32 *, s32, s32, s32);
extern void func_80032dbc(Actor5CB40 *, s32, s32, s32);
extern void func_8005bc04(Actor5CB40 *, s32);
extern s32 func_8008cce4(s32);
extern u8 func_8008d00c(void);
extern void func_80032b5c(Player5D *, s32);
extern void func_800334c8(Player5D *, s32, s32, s32);
extern void func_80059f1c(Player5D *, void *);
extern void func_8005ab10(Player5D *, void *);
extern void func_8005ab48(Player5D *, u32, void *);
extern void func_8005bdf4(Player5D *, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80033680(void *, s32, s32);
extern void func_8005f808(void *, s32);
void func_8005d700(void *arg0);

void func_8005c5ac(Actor5C5AC *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 func_80033604(void);
    extern void func_80037780(s32, s16, void *, Vec3s *);
    extern void func_8005c3e8(Actor5C5AC *);
    extern void func_80077adc(s32, s32 *);
    extern s32 func_80089d54(Actor5C5AC *, s32, s32, s32);
    extern const Arr5_5C5AC D_800b90ac;
    extern Entry5C5AC D_80110e24[];
    extern void (*D_8011102c[])(Actor5C5AC *);
    extern void (*D_80111078[])(Actor5C5AC *);

    Arr5_5C5AC arr1 = D_800b90ac;
    Mat5C5AC mat;
    Vec3s vec;
    s16 arr2[4] = { -200, 0, 250, 125 };
    u32 *hit;
    Sub5C5AC *sub;

    if (((u8 *)arg0)[7] == 0) {
        ((u8 *)arg0)[7] = 1;
        arg0->f1E8 = (arr1.v[arg0->f1F0 >> 13] << 24) + 0x700;
        D_8011102c[(arg0->f1AA & 0xFFF) - 1](arg0);
        arg0->f207 = 0;
        arg0->f206 = 0;
        arg0->f00 &= 0x1FFFFFFF;
        arg0->f00 |= (arg0->f1F0 & 0xE000) << 16;
    }
    if (!(arg3 & 0x100)) {
        if ((u32)(D_80110e24[(arg0->f1AA & 0xFFF) - 1].f2 & 0x7F) < ((u8 *)arg0)[0x1E9]) {
            arg0->f06 = 0x100;
            return;
        }
    }
    if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
        arg0->f06 = 0x100;
    }
    sub = arg0->f234;
    func_80040e58(&arg0->f64, arg0->f14);
    vec.x = 0;
    vec.z = 0x12C - ((((u8 *)arg0)[0x1E9] - 5) * 0xF);
    vec.y = 0;
    func_8004276c(arg0->f14, &vec, &vec);
    func_800424ec(arg0->f14, sub->f08, &mat);
    func_800424ec(&mat, sub->fD40, &mat);
    func_800424ec(&mat, sub->fEB8, &mat);
    func_800424ec(&mat, sub->f1030, &mat);
    if (arg0->f1A8 != 0) {
        if (arg0->f1A8 < arg0->f25E) {
            u8 st = ((u8 *)arg0)[0x1E9];
            if ((st < 6) && (st & 1)) {
                func_8005c3e8(arg0);
            }
        }
        if (arg0->f1A8 < mat.t[1]) {
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, &mat, NULL);
            if (arg0->f206 == 0) {
                arg0->f206 = 1;
                func_80077adc(0x01070001, &arg0->f28);
            }
        }
    }
    hit = NULL;
    if ((u32)(((u8 *)arg0)[0x1E9] - 7) < 5U) {
        s32 flags = 0x20001;
        mat.t[1] += 0xC8;
        if (arg0->f1F0 & 0x2000) {
            flags = 0x60001;
        }
        hit = func_800609e0(mat.t, arg0->f66, arr2, flags);
        if (hit != NULL) {
            arg0->f274 = hit;
        }
        mat.t[1] -= 0xC8;
    }
    mat.t[0] += vec.x;
    mat.t[2] += vec.z;
    func_80069f1c(mat.t, 0xA, 0x2080, 0);
    if (((u32)(((u8 *)arg0)[0x1E9] - 7) < 6U) && (D_8011270c != 0)) {
        arg0->f06 = 0x600;
        arg0->f1E8 = 0x10000300;
        func_80089d54(arg0, arg1, arg2, 0x400);
        func_80077adc(0x01000001, &arg0->f28);
        func_80052bd0(6, 0);
        func_80052c6c(3, 0xC8, 0);
        return;
    }
    if ((hit != NULL) && (hit != (u32 *)0xFF)) {
        func_80077adc(0x01060001, &arg0->f28);
        arg0->f207 = 2;
        func_80052c6c(8, 0xA0, 0);
    }
    if ((arg0->f207 != 0) && (arg0->f274 != NULL)) {
        Sub5C5AC *p = arg0->f234;
        vec.x = 0x32;
        vec.y = 0x64;
        vec.z = 0;
        func_80037780(((((*arg0->f274) >> 19) & 0x18) << 16) | 0xB50, arg0->f66, p->f1060, &vec);
        arg0->f207--;
    }
    if ((arg0->f08 == 0xD) && !(((u8 *)arg0)[0x1E9] & 7)) {
        s32 ang;
        sub = arg0->f234;
        vec.x = 0x100 - ((func_80033604() & 0xFF) * 2);
        vec.y = -0x2E8 - ((func_80033604() & 0xFF) * 2);
        vec.z = 0x100 - ((func_80033604() & 0xFF) * 2);
        ang = ((func_80033604() & 0xFF) * 2) - 0x900;
        func_80037780(0x01262000, arg0->f66 - ang, sub->f38, &vec);
    }
    D_80111078[(arg0->f1AA & 0xFFF) - 1](arg0);
}

void func_8005cad8(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}

void func_8005cb0c(void *arg0) {
    ((s32 (*)()) (&D_801110e0)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void func_8005cb40(Actor5CB40 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 func_80033604(void);
    extern void func_80037780(s32, s16, void *, Vec3s *);
    extern void func_8005c3e8(Actor5CB40 *);
    extern s32 func_80089d54(Actor5CB40 *, s32, s32, s32);
    extern Sys5CB40 D_800c76b0;
    extern Entry5CB40 D_80110e24[];

    Vec3s sp10;
    s32 sx;
    s32 sy;
    s32 wep;

    switch (((u8 *)arg0)[7]) {
    case 0:
        arg0->f1E8 = 0x09000700;
        ((u8 *)arg0)[7] = 1;
        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
        if ((arg0->f1AA & 0xFFF) == 1) {
            if ((D_800c76b0.f215F8 == 0x3000A) || (D_800c76b0.f215F8 == 0x60004)) {
                func_8005bc04(arg0, 0x7530);
            } else {
                func_8005bc04(arg0, 0x1388);
            }
        } else {
            func_8005bc04(arg0, 0);
        }
        arg0->f207 = 0;
        arg0->f1E0 = 0;
        arg0->f25C |= 0x12;

    case 1:
        if (arg0->f1A8 != 0) {
            if (arg0->f1A8 < arg0->f25E) {
                u8 st = ((u8 *)arg0)[0x1E9];
                if ((st < 6) && (st & 1)) {
                    func_8005c3e8(arg0);
                }
            }
            {
                Sub5CB40 *sub = arg0->f234;
                sp10.x = 0;
                sp10.y = 0x12C;
                sp10.z = 0;
                if (arg0->f1A8 < (sub->f1078 + 0x12C)) {
                    func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, sub->f1060, &sp10);
                }
                sub = arg0->f234;
                if (arg0->f1A8 < (sub->f14E0 + 0x12C)) {
                    func_80037780((((func_80033604() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, sub->f14C8, &sp10);
                }
            }
        }
        if (!(D_800c76b0.f214A8 & 1)) {
            Actor5CB40 *tgt = arg0->f250;
            if (tgt != arg0) {
                if ((arg0->f1AA & 0xFFF) != 0xD) {
                    func_80032dbc(arg0, tgt->f120, tgt->f128, 0xD8);
                } else {
                    func_80032dbc(arg0, tgt->f120, tgt->f128, 0x120);
                }
            }
        }
        if ((D_800c76b0.f18268 & 0x20) && (arg0->f207 == 0)) {
            func_8005bc04(arg0, 0xBB8);
            arg0->f207 = 1;
        }
        sx = D_800c76b0.f18210;
        if ((arg3 & 8) || (sx < D_8010dc06)) {
            arg0->f66 -= 0x20;
        }
        if ((arg3 & 2) || (D_8010dc05 < sx)) {
            arg0->f66 += 0x20;
        }
        ((u8 *)arg0)[7] += func_80089d54(arg0, arg1, arg2, 0x200);
        wep = arg0->f1AA & 0xFFF;
        if ((wep != 0xE) && (wep != 0x11)) {
            sy = D_800c76b0.f18211;
            if ((u32)(D_80110e24[wep - 1].f0 & 0x7F) < ((u8 *)arg0)[0x1E9]) {
                if ((arg3 & 0x20) || (sy < D_8010dc08)) {
                    arg0->f06 = 0x100;
                    arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
                    return;
                }
            }
            if (((u32)(D_80110e24[(arg0->f1AA & 0xFFF) - 1].f1 & 0x7F) < ((u8 *)arg0)[0x1E9]) &&
                ((arg3 & 0x10) || (D_8010dc07 < sy))) {
                arg0->f06 = 0x100;
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
                return;
            }
        }
        break;

    case 2:
        arg0->f06 = 0x100;
        break;
    }
}

void func_8005cf60(Player5cf60 *arg0, s32 arg1, s32 arg2, u32 arg3) {
    extern void func_80077adc(s32, void *);
    extern void func_80089d54(Player5cf60 *, s32, s32, s32);
    extern G800c76b0 D_800c76b0;

    Tbl10 tbl = D_800b90c0;
    u16 idx = arg0->f1F0 >> 13;
    s32 joy_x;

    if (((u8 *)arg0)[7] == 0) {
        if (((u32)arg0 << 1) & 1U) {
            idx = arg3;
        }
        ((u8 *)arg0)[7] = 1;
        arg0->f1E8 = (tbl.v[idx] << 24) + 0x700;
        D_800c76b0.f19A7A |= 0x18;
        if ((arg0->f1AA & 0xFFF) == 1) {
            D_800c76b0.f19A7A &= ~0x10;
        }
    }
    if (!(arg3 & 0x100)) {
        arg0->f06 = 0x300;
        return;
    }
    if ((arg0->f1AA & 0xFFF) != 0x11) {
        s32 joy_y = D_800c76b0.f18211;
        if ((arg3 & 0x10) || (D_8010dc07 < joy_y)) {
            if (!(arg0->f1F0 & 0x8000)) {
                ((u8 *)arg0)[7] = 0;
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
                return;
            }
        }
        if ((arg3 & 0x20) || (joy_y < D_8010dc08)) {
            if (!(arg0->f1F0 & 0x2000)) {
                ((u8 *)arg0)[7] = 0;
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
                return;
            }
        }
        if (!(arg3 & 0x30) && (D_8010dc07 >= joy_y) && (joy_y >= D_8010dc08)) {
            if (!(arg0->f1F0 & 0x4000)) {
                ((u8 *)arg0)[7] = 0;
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
                return;
            }
        }
    } else {
        D_800c76b0.f19A5C |= 0x40000;
    }
    if (!(D_800c76b0.f214A8 & 1)) {
        if (D_800c76b0.f1825E & 4) {
            arg0->f06 = 0x500;
        }
    }
    if (arg3 & 0x40) {
        if (func_8008cce4(arg0->f1AA & 0xFFF) != 0) {
            arg0->f06 = 0x200;
            return;
        }
        if (D_800c76b0.f18268 & 0x40) {
            if (func_8008d00c() != 0 && ((u32)((arg0->f1AA & 0xFFF) - 9) >= 3U)) {
                arg0->f06 = 0x400;
            } else {
                func_80077adc(0x01010001, &arg0->f28);
            }
        }
    }
    joy_x = D_800c76b0.f18210;
    if ((arg3 & 8) || (joy_x < D_8010dc06)) {
        arg0->f66 -= 0x40;
    }
    if ((arg3 & 2) || (D_8010dc05 < joy_x)) {
        arg0->f66 += 0x40;
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
}

void func_8005d2cc(Player5D *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s32, void *, Vec3s_u5 *);
    extern void func_8005c3e8(Player5D *);
    extern s32 func_80089d54(Player5D *, s32, s32, s32);
    extern Init10 D_800b90ac;
    extern GlobalC76B0 D_800c76b0;
    extern Entry3 D_80110e24[];
    extern void (*D_8011102c[])(Player5D *);
    extern void (*D_80111078[])(Player5D *);

    Init10 sp10 = D_800b90ac;
    Vec3s_u5 sp20;
    s32 stick;

    if (arg0->f6.b.lo == 0) {
        arg0->f6.b.lo = 1;
        arg0->f1E8 = (sp10.v[arg0->f1F0 >> 13] << 24) + 0x700;
        D_800c76b0.f19A7A |= 1;
        D_8011102c[(arg0->f1AA & 0xFFF) - 1](arg0);
        {
            s32 a2;
            if ((arg0->f8 == 8 || arg0->f8 == 10) && (a2 = arg0->f1AA & 0xFFF) == 2) {
                { u32 z = (u32)arg0; if ((z << 1) & 1U) { a2 = 0; } }
                func_8005bdf4(arg0, arg0->f234->f1078, a2);
            } else {
                func_8005bdf4(arg0, arg0->f234->f14E0, arg0->f1AA & 0xFFF);
            }
        }
        func_8005ab10(arg0, &D_80110370[arg0->f1AA & 0xFFF][D_80111024[arg0->f0 >> 29]]);
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
        func_80059f1c(arg0, arg0->f234->f1028);
        func_8005d700(arg0);
    }

    {
        s32 wpn = arg0->f1AA & 0xFFF;
        if (wpn < 9 || wpn >= 13) {
            u32 idx = wpn & 0xFFFF;
            func_8005ab48(arg0, ((idx - 1) << 16) | (arg0->f0 >> 29), &D_80110370[idx][D_80111024[arg0->f0 >> 29]]);
        }
    }

    stick = D_800c76b0.f18210;
    if ((arg3 & 8) || stick < D_8010dc06) {
        arg0->f66 -= 8;
    }
    if ((arg3 & 2) || D_8010dc05 < stick) {
        arg0->f66 += 8;
    }
    if ((arg3 & 0x100) == 0 && (u32)(D_80110e24[(arg0->f1AA & 0xFFF) - 1].f2 & 0x7F) < *((u8 *)arg0 + 0x1E9)) {
        arg0->f6.s = 0x100;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
        return;
    }

    {
        s32 wpn2 = arg0->f1AA & 0xFFF;
        if (wpn2 == 8 || wpn2 == 6) {
            func_800334c8(arg0, arg1, arg2, 0);
        }
    }
    if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
        arg0->f6.s = 0x100;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
    }
    if (arg0->f1A8 != 0) {
        if (arg0->f1A8 < arg0->f25E) {
            u8 t = *((u8 *)arg0 + 0x1E9);
            if (t < 6U && (t & 1)) {
                func_8005c3e8(arg0);
            }
        }
        {
            Sub234 *sub = arg0->f234;
            sp20.x = 0;
            sp20.y = 300;
            sp20.z = 0;
            if (arg0->f1A8 < sub->f1078 + 300) {
                func_80037780(((func_80033604() & 0xFF) * 4 + 0x60C) | 0x1A000000, arg0->f66, sub->f1060, &sp20);
            }
            sub = arg0->f234;
            if (arg0->f1A8 < sub->f14E0 + 200) {
                func_80037780(((func_80033604() & 0xFF) * 4 + 0x60C) | 0x1A000000, arg0->f66, sub->f14C8, &sp20);
            }
        }
    }
    func_80032b5c(arg0, 0);
    D_80111078[(arg0->f1AA & 0xFFF) - 1](arg0);
}

void func_8005d700(void *arg0) {
    Entry5d700 *p;
    u32 idx;

    p = &D_80110f6c[(u8)((*(u8 *)((s8 *)arg0 + 0x1AB)) - 2)];
    func_80052bd0(p->f0, 0);
    idx = (*(u16 *)((s8 *)arg0 + 0x1AA)) - 2;
    func_80052c6c(p->f1, D_80110f6c[idx].f2, 0);
    func_80052d10(p->f5, p->f3, p->f4, p->f1);
}

void func_8005d7a0(Obj_5d7a0 *arg0) {
    extern S_800c76b0 D_800c76b0;
    extern u8 D_80110e24[][3];

    D_800c76b0.f19A5C |= 0xC0;
    D_80110fd8[(arg0->f1AA & 0xFFF) - 1](arg0, arg0->f21C, arg0->f220, D_800c76b0.f18264);
    if (arg0->f1E0 == 0 && (arg0->f6 != 0 || arg0->f1EA == 0)) {
        func_80033680(arg0, 0, D_80110e24[(arg0->f1AA & 0xFFF) - 1][arg0->f8 & 1] >> 7);
    }
}

void func_8005d874(void) {

}

void func_8005d87c(void *arg0) {
    extern s32 func_8008cea0();

    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005d8a0(void *arg0) {
    extern s32 func_8008cea0();

    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005d8c4(void) {

}

void func_8005d8cc(void *arg0) {
    extern s32 func_8008cea0();

    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005d8f0(void *arg0) {
    extern s32 func_8008cea0();

    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005d914(void *arg0) {
    extern s32 func_8008cea0();

    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005d938(void *arg0) {
    extern s32 func_8008cea0();

    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005d95c(void *arg0) {
    extern s32 func_8008cea0();

    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005d980(void *arg0) {
    extern s32 func_8008cea0();

    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005d9a4(void *arg0) {
    extern s32 func_8008cea0();

    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005d9c8(void *arg0) {
    extern void func_8008cea0(u32, s32);
    extern S_800c76b0_u19 D_800c76b0;

    D_800c76b0.unk19A7A &= 0xFFFE;
    func_8005f808(arg0, 0);
    func_8005f808(arg0, 1);
    func_8005f808(arg0, 2);
    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005da58(void *arg0) {
    extern s32 func_8008cea0();

    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005da7c(void) {

}

void func_8005da84(void) {

}

void func_8005da8c(void) {

}

void func_8005da94(void *arg0) {
    extern s32 func_8008cea0();

    func_8008cea0((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void func_8005dab8(void) {

}

void func_8005dac0(void *arg0) {
    extern s32 func_80077adc();

    s32 temp_v1;

    temp_v1 = *(*(s32 **)((s8 *)(arg0) + (0x214)));
    if (temp_v1 & 0x100000) {
        func_80077adc((temp_v1 & 0xF0000) | 0x01000001, (unsigned char *)(arg0) + 0x28);
    }
}

void func_8005db08(WorkObj *arg0) {
    extern void func_80037780(s32, s32, void *, SVECTOR *);
    extern S_800c76b0_u27 D_800c76b0;

    SVECTOR sv;
    u8 *p;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 138;
        sv.vy = 615;
        sv.vz = 8;
        p += 0x1060;
        func_80037780(0x030A0E00, 0, p, &sv);
        func_80037780(0x01000E00, 0, p, &sv);
    }
    if (arg0->f1E9 == 3) {
        p = arg0->f234;
        sv.vx = 350;
        sv.vy = 40;
        sv.vz = -15;
        p += 0x1060;
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x02000700, (s16)(D_800c76b0.f19AE6 + 1300), p, &sv);
    }
}

void func_8005dc24(Arg_5dc24 *arg0) {
    extern void func_80037780(u32, s32, void *, SVECTOR_u28 *);
    extern S_800c76b0_u28 D_800c76b0;

    SVECTOR_u28 sv;
    u8 *p;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 0x8A;
        sv.vy = 0x267;
        sv.vz = 8;
        p += 0x1060;
        func_80037780(0x030A0E00, 0, p, &sv);
        func_80037780(0x01000E00, 0, p, &sv);
    }
    if (arg0->f1E9 == 3) {
        p = arg0->f234;
        sv.vx = 0xA0;
        sv.vy = 0xC8;
        sv.vz = 0x3C;
        p += 0x1060;
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x02000700, (s16)(D_800c76b0.f19AE6 + 0x514), p, &sv);
    }
}

void func_8005dd40(Arg5dd40 *arg0) {
    extern void func_80037780(s32, s16, void *, SVECTOR_u29 *);
    extern GlobalC76B0_u29 D_800c76b0;

    SVECTOR_u29 sv;
    u8 *p;
    u8 t;

    t = arg0->f1E9;
    if (t == 1 || t == 4 || t == 7) {
        p = arg0->f234;
        sv.vx = 0x78;
        sv.vy = 0x258;
        sv.vz = -0x8A;
        p += 0x1060;
        func_80037780(0x030A0D00, 0, p, &sv);
        func_80037780(0x01000D00, 0, p, &sv);
    }
    t = arg0->f1E9;
    if (t == 3 || t == 6 || t == 10) {
        p = arg0->f234;
        sv.vx = 0xA0;
        sv.vy = 0xC8;
        sv.vz = 0x3C;
        p += 0x1060;
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x02000700, (s16)(D_800c76b0.f19AE6 + 0x514), p, &sv);
    }
}

void func_8005de80(WorkObj *arg0) {
    extern void func_80037780(s32, s32, void *, SVECTOR *);
    extern S_800c76b0_u30 D_800c76b0;

    SVECTOR sv;
    u8 *p;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 110;
        sv.vy = 670;
        sv.vz = -10;
        p += 0x1060;
        func_80037780(0x030A1400, 0, p, &sv);
        func_80037780(0x01001D00, 0, p, &sv);
    }
    if (arg0->f1E9 == 4) {
        p = arg0->f234;
        sv.vx = 330;
        sv.vy = 50;
        sv.vz = 0;
        p += 0x1060;
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x02000900, (s16)(D_800c76b0.f19AE6 + 1684), p, &sv);
    }
}

void func_8005df98(Arg5df98 *arg0) {
    extern void func_80037780(s32, s16, void *, SVECTOR_u31 *);
    extern GlobalC76B0_u31 D_800c76b0;

    SVECTOR_u31 sv;
    u8 *p;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 0x82;
        sv.vy = 0x384;
        sv.vz = -0xA;
        p += 0x1060;
        func_80037780(0x030A1800, 0, p, &sv);
        func_80037780(0x01002000, 0, p, &sv);
        sv.vy = 0x44C;
        func_80037780(0x01023000, 0, p, &sv);
    }
    if (arg0->f1E9 == 4) {
        p = arg0->f234;
        sv.vx = 0x14A;
        sv.vy = 0x32;
        sv.vz = 0;
        p += 0x1060;
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x02000900, (s16)(D_800c76b0.f19AE6 + 0x694), p, &sv);
    }
    D_800c76b0.f19A5C &= ~0x80;
}

void func_8005e0f8(Arg5e0f8 *arg0) {
    extern void func_80037780(s32, s16, void *, SVECTOR_u32 *);
    extern void func_80077adc(u32, void *);
    extern GlobalC76B0_u32 D_800c76b0;

    SVECTOR_u32 sv;
    u8 *p;
    u32 flags;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 0x96;
        sv.vy = 0x514;
        sv.vz = 0;
        p += 0x1060;
        func_80037780(0x01001D00, 0, p, &sv);
        func_80037780(0x01041000, 0, p, &sv);
        func_80037780(0x030C1800, 0, p, &sv);
        sv.vy = 0x708;
        func_80037780(0x030E1000, 0, p, &sv);
        func_80037780(0x01025000, 0, p, &sv);
        sv.vy = 0x8FC;
        func_80037780(0x030E1D00, 0, p, &sv);
    }
    if (arg0->f1E9 == 26) {
        p = arg0->f234;
        sv.vx = 0xB8;
        sv.vy = 0x22E;
        sv.vz = -0x50;
        p += 0x1060;
        func_80037780(0x03080D00, 0, p, &sv);
        func_80037780(0x02020900, (s16)(D_800c76b0.f19AE6 + 0x514), p, &sv);
    }
    if (arg0->f1E9 == 27) {
        u8 *q = arg0->f234;
        sv.vx = 0xB8;
        sv.vy = 0x21A;
        sv.vz = -0x50;
        func_80037780(0x03080D00, 0, q + 0x1060, &sv);
    }
    flags = *arg0->f214;
    if (flags & 0x100000) {
        func_80077adc((flags & 0xF0000) | 0x01000001, arg0->f28);
    }
}

void func_8005e2d8(Arg5e2d8 *arg0) {
    extern void func_80037780(s32, s16, void *, SVECTOR_u33 *);
    extern GlobalC76B0_u33 D_800c76b0;

    SVECTOR_u33 sv;
    u8 *p;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 0x30C;
        sv.vy = 0x532;
        sv.vz = 0;
        p += 0x1060;
        func_80037780(0x01002900, 0, p, &sv);
        func_80037780(0x01041600, 0, p, &sv);
        func_80037780(0x01054000, 0, p, &sv);
        func_80037780(0x030C1600, 0, p, &sv);
        sv.vx = 0x3BF;
        sv.vy = 0x65E;
        func_80037780(0x030E0E00, 0, p, &sv);
        func_80037780(0x01041800, 0, p, &sv);
        sv.vx = 0x4E5;
        sv.vy = 0x852;
        func_80037780(0x030E1600, 0, p, &sv);
        func_80037780(0x01035900, 0, p, &sv);
        func_80037780(0x01041A00, 0, p, &sv);
        sv.vx = 0x646;
        sv.vy = 0xAAA;
        func_80037780(0x030E2000, 0, p, &sv);
    }
    if (arg0->f1E9 == 5) {
        p = arg0->f234;
        sv.vx = 0xB8;
        sv.vy = 0x22E;
        sv.vz = -0x50;
        p += 0x1060;
        func_80037780(0x03080D00, 0, p, &sv);
        func_80037780(0x02020900, (s16)(D_800c76b0.f19AE6 + 0x514), p, &sv);
    }
    if (arg0->f1E9 == 6) {
        u8 *q = arg0->f234;
        sv.vx = 0xB8;
        sv.vy = 0x21A;
        sv.vz = -0x50;
        func_80037780(0x03080D00, 0, q + 0x1060, &sv);
    }
    D_800c76b0.f19A5C &= ~0x80;
}
