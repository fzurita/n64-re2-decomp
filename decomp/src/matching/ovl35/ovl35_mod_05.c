/* Merged Pure-C TU: ovl35/ovl35_mod_05 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A5C];
    s32 unk19A5C;
    u8 pad1[0x2DC];
    s32 *unk19D3C;
} S_800c76b0;
typedef struct {
    u8 pad[0x19D3C];
    u8 *f19D3C;
} S_800c76b0_u2;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19A80 - 0x19A60];
    s32 f19A80;
    u8 pad2[0x19D3C - 0x19A84];
    s32 f19D3C;
} S_c76b0;
typedef struct {
    u8 pad[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0_u4;
typedef struct {
    u8 pad[0x19D3C];
    u8 *f19D3C;
} S_c76b0_u5;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x19D3C];
    void *unk_19D3C;
} GlobalC76B0;
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u16 unk_2;
    u16 unk_4;
} Entry6;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Ovl35Tbl1;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Entry35;

extern s32 D_800e9028;
extern s16 ovl35_D_801668ac[];

extern s32 func_80032e74();
extern s32 func_80033144();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80059e00();
extern f32 func_80077d18();
extern s32 func_80080e00();
extern s32 func_80032d14();
extern s32 func_80040e58();
extern s32 func_8004276c();
void ovl35_801661d8(s32 arg0, s32 arg1);
void ovl35_8016622c(s32 arg0);
void ovl35_801664b0(void *arg0, s32 arg1, SVECTOR *arg2, s32 arg3);

void ovl35_80165ea0(s32 arg0, void *arg1) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg1) + (7)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg1) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg1) + (2))) = -0x100;
        (*(s16 *)((s8 *)(arg1) + (4))) = -0x100;

    case 1:
        (*(s16 *)((s8 *)(arg1) + (2))) += 0x200;
        if ((*(s16 *)((s8 *)(arg1) + (2))) >= 0x300) {
            (*(u8 *)((s8 *)(arg1) + (7))) = 2U;
            (*(s16 *)((s8 *)(arg1) + (2))) = 0x300;
        }
        break;
    case 2:
        (*(s16 *)((s8 *)(arg1) + (2))) -= 0x200;
        if ((*(s16 *)((s8 *)(arg1) + (2))) < -0xFF) {
            (*(u8 *)((s8 *)(arg1) + (7))) = 1U;
            (*(s16 *)((s8 *)(arg1) + (2))) = -0x100;
        }
        break;
    }
    (*(u16 *)((s8 *)(arg1) + (4))) = (*(u16 *)((s8 *)(arg1) + (2)));
}

s32 *ovl35_80165f44(void *arg0) {
    extern S_800c76b0 D_800c76b0;
    extern s32 D_800e1130;

    s32 *var_a2;
    s32 temp_a1;

    var_a2 = &D_800e1130;
    (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 0;
    if (D_800c76b0.unk19A5C & 0x10000000) {
        temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x290)));
        if (((temp_a1 & 0xC0000000) == 0x40000000) && ((u32) (temp_a1 & 0x3FFFFFFF) < (u32) (*(u32 *)((s8 *)(arg0) + (0x28C))))) {
            var_a2 = D_800c76b0.unk19D3C;
            (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 1;
        }
    }
    return var_a2;
}

s32 ovl35_80165fb4(void *arg0, s32 arg1, s32 arg2, s16 arg3) {
    extern S_800c76b0_u2 D_800c76b0;
    extern u8 D_800e1130[];

    u8 *target;
    s32 dist;
    s32 res;

    if (arg1 != 0) {
        target = D_800c76b0.f19D3C;
        dist = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        target = D_800e1130;
        dist = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    res = func_80032e74(arg0, (*(s32 *)(target + 0x28)), (*(s32 *)(target + 0x30)), arg3);
    if ((dist < arg2) && (res == 0)) {
        if ((*(s16 *)(target + 0x1F2)) >= 0) {
            if (!((*(u8 *)(target + 0x26F)) & 0x80)) {
                return 1;
            }
        }
    }
    return 0;
}

s32 ovl35_80166074(s32 arg0) {
    extern S_c76b0 D_800c76b0;
    extern s32 D_800e1130;

    if (ovl35_80165fb4(arg0, 0, 0x73A, 0x180) != 0) {
        func_80077d18(4, arg0);
        if (func_80059e00(0x14, 0) != 2) {
            ovl35_801661d8(0, func_80033144(arg0, (s32)&D_800e1130) & 0xFF);
            func_80052bd0(3, 0);
            func_80052c6c(8, 0xFA, 0);
            return 1;
        }
        ovl35_8016622c(0);
        D_800c76b0.f19A80 |= 2;
        return 2;
    }
    if ((D_800c76b0.f19A5C & 0x10000000) && (ovl35_80165fb4(arg0, 1, 0x73A, 0x180) != 0)) {
        func_80077d18(4, arg0);
        if (func_80080e00(0x14, 0, 0) != 2) {
            ovl35_801661d8(1, func_80033144(arg0, D_800c76b0.f19D3C) & 0xFF);
            return 1;
        }
        ovl35_8016622c(1);
        return 2;
    }
    return 0;
}

void ovl35_801661d8(s32 arg0, s32 arg1) {
    extern S_800c76b0_u4 D_800c76b0;
    extern s32 D_800e1130;

    s32 *var_a0;

    if (arg0 != 0) {
        var_a0 = D_800c76b0.unk19D3C;
    } else {
        var_a0 = &D_800e1130;
    }
    (*(s8 *)((s8 *)(var_a0) + (4))) = 2;
    (*(s8 *)((s8 *)(var_a0) + (5))) = arg1 + 2;
    (*(s8 *)((s8 *)(var_a0) + (6))) = 0;
    (*(s8 *)((s8 *)(var_a0) + (7))) = 0;
    (*(u8 *)((s8 *)(var_a0) + (0x26F))) |= 0x80;
}

void ovl35_8016622c(s32 arg0) {
    extern S_c76b0_u5 D_800c76b0;
    extern u8 D_800e1130[];

    u8 *var_v1;
    if (arg0 != 0) {
        var_v1 = D_800c76b0.f19D3C;
    } else {
        var_v1 = D_800e1130;
    }
    var_v1[4] = 3;
    var_v1[5] = 0;
    var_v1[6] = 0;
    var_v1[7] = 0;
}

void ovl35_80166270(void *arg0, s32 arg1, u8 arg2) {
    extern s32 func_80037780();
    extern GlobalC76B0 D_800c76b0;
    extern s32 D_800e1130;
    extern Entry6 ovl35_D_80166858[];

    SVECTOR sp10;
    s32 a1;
    void *v0;
    u8 *a0;
    Entry6 *s0;
    u8 flag;
    u32 id;

    void *p;
    s0 = &ovl35_D_80166858[arg2];
    p = (void *)((u32)arg0 | (((u32)arg0 << 1) & 1U));
    if (*(u8 *)((s8 *)p + 0x2B4) != 0) {
        v0 = D_800c76b0.unk_19D3C;
    } else {
        v0 = &D_800e1130;
    }
    a1 = (s16)func_80032d14(
        *(s16 *)((s8 *)arg0 + 0x2A),
        *(s16 *)((s8 *)arg0 + 0x32),
        *(s16 *)((s8 *)v0 + 0x2A),
        *(s16 *)((s8 *)v0 + 0x32));
    a0 = *(u8 **)((s8 *)p + 0x234) + (arg1 & 0xFF) * 0x178;
    flag = s0->unk_0;
    id = flag & 0x7F;
    if (!(flag & 0x80)) {
        sp10.vx = *(s16 *)(a0 + 0x4E);
        sp10.vy = *(s16 *)(a0 + 0x52);
        sp10.vz = *(s16 *)(a0 + 0x56);
        func_80037780((id << 0x18) | ((s0->unk_1 + s0->unk_2) << 0x10) | s0->unk_4, a1, &D_800e9028, &sp10);
    } else {
        sp10.vz = 0;
        sp10.vy = 0;
        sp10.vx = 0;
        func_80037780((id << 0x18) | ((s0->unk_1 + s0->unk_2) << 0x10) | s0->unk_4, a1, a0 + 0x38, &sp10);
    }
}

void ovl35_801663a4(void *arg0, s32 arg1, s32 arg2) {
    extern void func_80037780();
    extern Ovl35Tbl1 ovl35_D_80166858[];

    SVECTOR sv1;
    SVECTOR sv2;
    s16 *q;
    s32 idx;
    Ovl35Tbl1 *t1;
    s32 id;
    u8 *p;

    q = &ovl35_D_801668ac[arg2 * 4];
    idx = *q++;
    id = arg1 & 0x7F;
    t1 = &ovl35_D_80166858[id];
    p = *(u8 **)((u8 *)arg0 + 0x234) + idx * 0x178;
    if (!(arg1 & 0x80)) {
        sv1.vx = *q++;
        sv1.vy = *q++;
        sv1.vz = *q;
        func_80037780(((t1->b0 & 0x7F) << 24) | ((t1->b1 + t1->h2) << 16) | t1->h4, *(s16 *)((u8 *)arg0 + 0x66), p + 0x38, &sv1);
    } else {
        sv1.vx = *(s16 *)(p + 0x4E);
        sv1.vy = *(s16 *)((u8 *)arg0 + 0x25E);
        sv1.vz = *(s16 *)(p + 0x56);
        sv2.vx = q[0];
        sv2.vy = 0;
        sv2.vz = q[2];
        ovl35_801664b0(arg0, id, &sv1, &sv2);
    }
}

void ovl35_801664b0(void *arg0, s32 arg1, SVECTOR *arg2, s32 arg3) {
    extern s32 func_80037780();
    extern Entry35 ovl35_D_80166858[];

    SVECTOR sv;
    MATRIX mat;
    Entry35 *temp_s0;

    temp_s0 = &ovl35_D_80166858[arg1 & 0x7F];
    func_80040e58((unsigned char *)(arg0) + 0x64, &mat);
    func_8004276c(&mat, arg3, &sv);
    sv.vx += arg2->vx;
    sv.vy += arg2->vy;
    sv.vz += arg2->vz;
    func_80037780(((temp_s0->b0 & 0x7F) << 0x18) | ((temp_s0->b1 + temp_s0->h2) << 0x10) | temp_s0->h4, (*(s16 *)((s8 *)(arg0) + (0x66))), &D_800e9028, &sv);
}

void ovl35_801665a0(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x320;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x3E8;
        (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x320;
        (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x578;
        return;
    }
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x7D0;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 4;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 4;
}
