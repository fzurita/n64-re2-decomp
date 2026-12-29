/* Merged Pure-C TU: ovl12/ovl12_mod_11 (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A5C];
    s32 f19A5C;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x2BA];
    u8 f2BA;
    u8 pad2BB[0xD];
    u8 f2C8;
} Obj_ovl12_801668fc;
typedef struct {
    u8 pad0[7];
    u8 f7;
} SubWork;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x16];
    s16 f4E;
    u8 pad50[2];
    s16 f52;
    u8 pad54[2];
    s16 f56;
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x7C];
    SubWork sub;
} Work;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
} Entry6;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct {
    u8 pad[0x19D3C];
    void *f19D3C;
} S_800c76b0;
typedef struct {
    u8 pad[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0_u3;
typedef struct {
    u8 pad0[0x19A78];
    u16 unk19A78;
    u8 pad1[0x19C22 - 0x19A7A];
    u8 unk19C22;
} S_800c76b0_u4;
typedef struct {
    u8 pad[0x19A78];
    u16 unk19A78;
} S_800c76b0_u5;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19D3C - 0x19A60];
    s32 *f19D3C;
} S_c76b0;

extern s32 D_800e9028;
extern Entry6 ovl12_D_80166f7c[];

extern s32 ovl12_801666f8(void *, s32);
extern u32 func_80033604(void);
extern void func_80037780(u32, s16, void *, SVec *);

u8 ovl12_801668fc(Obj_ovl12_801668fc *arg0) {
    extern GlobalC76B0 D_800c76b0;

    if (arg0->f2C8 != 0) {
        return 0;
    }
    do {
        if (ovl12_801666f8(arg0, 0) != 0) {
            return arg0->f2BA;
        }
        if ((D_800c76b0.f19A5C & 0x10000000) && ovl12_801666f8(arg0, 1) != 0) {
            return arg0->f2BA;
        }
    } while (0);
    return 0;
}

void ovl12_80166980(Work *arg0, u8 arg1, u8 arg2) {
    extern Work D_800e1130;

    SVec vec;
    SubWork *sub = &arg0->sub;
    Entry6 *ent;
    Work *p;
    Part *part;
    s32 ang;
    u8 r;
    u8 flags;
    u32 type;

    if (sub->f7 != 0) {
        ent = &ovl12_D_80166f7c[arg2];
        if (arg2 == 4) {
            p = &D_800e1130;
        } else {
            p = arg0;
        }
        r = func_80033604();
        part = (Part *)p->f234;
        part += (arg1 & 0x7F);
        ang = p->f66 + (r & ((ent->f2 << 1) - 1)) - ent->f2;
        flags = ent->f0;
        type = flags & 0x7F;
        if (flags & 0x80) {
            vec.x = 0;
            vec.y = 0;
            vec.z = 0;
            func_80037780((type << 24) | (ent->f1 << 16) | ent->f4, ang, part->f38, &vec);
        } else {
            vec.x = part->f4E;
            vec.y = part->f52;
            vec.z = part->f56;
            func_80037780((type << 24) | (ent->f1 << 16) | ent->f4, ang, &D_800e9028, &vec);
        }
        sub->f7--;
    }
}

void ovl12_80166ac8(s32 arg0, s32 arg1) {
    extern S_800c76b0 D_800c76b0;
    extern s32 D_800e1130;

    u8 *p;

    if (arg0 != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = (u8 *)&D_800e1130;
    }
    p[4] = 2;
    p[5] = arg1 + 2;
    p[6] = 0;
    p[7] = 0;
    p[0x26F] |= 0x80;
}

void ovl12_80166b1c(s32 arg0) {
    extern S_800c76b0_u3 D_800c76b0;
    extern s32 D_800e1130;

    s32 *var_v1;

    if (arg0 != 0) {
        var_v1 = D_800c76b0.unk19D3C;
    } else {
        var_v1 = &D_800e1130;
    }
    (*(s8 *)((s8 *)(var_v1) + (4))) = 3;
    (*(s8 *)((s8 *)(var_v1) + (5))) = 0;
    (*(s8 *)((s8 *)(var_v1) + (6))) = 0;
    (*(s8 *)((s8 *)(var_v1) + (7))) = 0;
}

void ovl12_80166b60(void *arg0) {
    extern S_800c76b0_u4 D_800c76b0;

    if (D_800c76b0.unk19C22 != (*(u8 *)((s8 *)(arg0) + (0x1A2)))) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 9;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        D_800c76b0.unk19A78 &= 0xFFDF;
    }
}

void ovl12_80166ba0(s32 arg0) {
    extern S_800c76b0_u5 D_800c76b0;

    if (D_800c76b0.unk19A78 & 0x40) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xB;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

s32 *ovl12_80166bd4(void *arg0) {
    extern S_c76b0 D_800c76b0;
    extern s32 D_800e1130;

    s32 *var_a2;
    s32 temp_a1;

    var_a2 = &D_800e1130;
    *(s8 *)((s8 *)arg0 + 0x2C3) = 0;
    if (D_800c76b0.f19A5C & 0x10000000) {
        if ((*(s32 *)((s8 *)arg0 + 0x290) & 0xC0000000) == 0x40000000) {
            var_a2 = D_800c76b0.f19D3C;
            *(s8 *)((s8 *)arg0 + 0x2C3) = 1;
        }
        temp_a1 = *(s32 *)((s8 *)arg0 + 0x290);
        if (((temp_a1 & 0xC0000000) == (s32)0x80000000)
            && ((u32)(temp_a1 & 0x3FFFFFFF) < *(u32 *)((s8 *)arg0 + 0x28C))
            && (*(s16 *)((s8 *)D_800c76b0.f19D3C + 0x1F2) >= 0x15)) {
            var_a2 = D_800c76b0.f19D3C;
            *(s8 *)((s8 *)arg0 + 0x2C3) = 1;
        }
    }
    return var_a2;
}
