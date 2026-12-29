/* Merged Pure-C TU: ovl01/game/ovl01_mod_107 (33 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 raw[2][8];
} Unaligned16;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;
typedef struct {
    s8 f00;
    s8 f01;
    u8 pad02[6];
    s8 f08;
    s8 f09;
    u8 pad0A;
    u8 f0B;
    s16 f0C;
    s16 f0E;
    u8 pad10[2];
    u16 f12;
    u8 pad14[4];
    u16 f18;
    u8 pad1A[8];
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
} ObjEbb94;
typedef struct {
    u8 pad0[2];
    s8 f2;
    s8 f3;
    u8 pad4[4];
    s8 f8;
    u8 pad9[3];
    s16 fc;
    u8 pade[4];
    u16 f12;
} S_3d144;
typedef struct {
    s32 f0;
    u8 pad4[4];
    s8 f8;
    s8 f9;
    u8 pada[2];
    s16 fc;
    s16 fe;
    u8 pad10[0x24];
    s16 f34;
    s16 f36;
    s16 f38;
} S_3d178;
typedef struct {
    s32 unk0;
    u8 pad4[4];
    s8 unk8;
    s8 unk9;
    u8 padA[2];
    s16 unkC;
    s16 unkE;
    u8 pad10[8];
    u16 unk18;
    u8 pad1A[6];
    s8 unk20;
    s8 unk21;
    u8 pad22[0x12];
    s16 unk34;
    s16 unk36;
    s16 unk38;
} S_800ebb94;
typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 f03;
    u8 pad04[0x10];
    s32 f14;
    u8 pad18[0x1C];
    s16 f34;
    s16 f36;
    s16 f38;
} S_ebb94;
typedef struct {
    s32 f00;
    u8 pad04[4];
    u8 f08;
} HitObj;
typedef struct {
    u8 pad0[4];
    u16 f04;
    u16 f06;
    u8 pad08[0x13];
    s8 f1b;
} S_ebb94_u6;
typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 f03;
    u8 pad04[0x10];
    s32 f14;
    u8 pad18[6];
    u8 f1E;
    u8 pad1F[0x15];
    s16 f34;
    s16 f36;
    s16 f38;
} S_ebb94_u7;
typedef struct {
    u8 pad0[8];
    u8 f08;
} HitObj_u7;
typedef struct {
    u8 pad0[0x19CEF];
    u8 f19CEF;
    u8 pad19CF0[0x44];
    s16 f19D34;
    s8 f19D36;
    u8 pad19D37[0x7C28];
    u8 f2195F;
} GlobalC76B0;
typedef struct {
    s8 f00;
    s8 f01;
    u8 pad02[2];
    u16 f04;
    u16 f06;
    u8 pad08[1];
    s8 f09;
    u8 pad0A[4];
    s16 f0E;
    u8 pad10[0x24];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
} S_ebb94_u8;
typedef struct {
    s8 f0;
    u8 pad1[3];
    u16 f4;
    u16 f6;
    u8 pad8[0x10];
    s16 f18;
    u8 pad1A;
    s8 f1B;
    u8 pad1C[0x26];
    s16 f42;
} S_800ebb94_u9;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s32 vx, vy, vz;
} VECTOR_u12;
typedef struct {
    u8 pad0[0x21];
    u8 f21;
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
} S_800ebb94_u12;
typedef struct {
    u8 pad0[8];
    u8 f8;
} TargetObj;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u13;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x16];
    u16 f18;
    u8 pad1A[8];
    s16 f22;
    u8 pad24[8];
    s16 f2C;
    s16 f2E;
    s16 f30;
    u8 pad32[0x1A];
    s32 f4C;
} S_ebb94_u13;
typedef struct {
    u8 pad0[0x46];
    s16 f46;
    s16 f48;
    u8 pad4A[0x32];
} S_ebda8;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 pad03[6];
    u8 f09;
    u8 pad0a[4];
    s16 f0e;
    u8 pad10[2];
    u16 f12;
    u8 pad14[2];
    u16 f16;
    u8 pad18[0x1e];
    u16 f36;
} S3dd8c;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[5];
} S_70;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
    u8 pad8[3];
    u8 fB;
    u8 padC[0xC];
    u16 f18;
    u8 pad1A[6];
    u8 f20;
    u8 f21;
    u8 pad22[0x18];
    u16 f3A;
    u8 pad3C[0x34];
    S_70 *f70;
} S_ebb94_u16;
typedef struct {
    u8 pad0[0x19AAC];
    s32 f_19aac;
    u8 pad1[0x104];
    s16 f_19bb4;
} S_800c76b0;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3;
    u16 f4;
    u16 f6;
    u8 pad8[0x13];
    s8 f1B;
    u8 pad1C[0x1A];
    s16 f36;
} S_ebb94_u17;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad0[0x16];
    u16 f18;
    u8 pad1[0x22 - 0x1A];
    s16 f22;
    u8 pad2[0x34 - 0x24];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3a;
} S3dfe4Obj;
typedef struct {
    u8 pad0[2];
    s8 f02;
    u8 pad1[0x7C - 3];
} S3dfe4Item;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR_u19;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[5];
} Anim3e0b4;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[4];
    u16 f6;
    u8 pad8;
    u8 f9;
    u8 padA[4];
    u16 fE;
    u8 pad10[0x10];
    u8 f20;
    u8 f21;
    u16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
    u8 pad3C[0x34];
    u8 (*f70)[8];
} Ent3e0b4;
typedef struct {
    u8 f_0x0;
    u8 f_0x1;
    u8 f_0x2;
    u8 f_0x3;
    u8 pad_04[0x14];
    u16 f_0x18;
    u8 pad_1A[0x4];
    u8 f_0x1E;
    u8 pad_1F[0x3];
    u16 f_0x22;
    u8 pad_24[0x8];
    s32 f_0x2C;
    u8 pad_30[0xA];
    u16 f_0x3A;
    u8 pad_3C[0x30];
    s32 f_0x6C;
} Obj3E3F4;
typedef struct {
    u8 raw[8];
} Unaligned8;
typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 pad3[5];
} Entry8;
typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 f03;
    u8 pad4[4];
    s8 f08;
    s8 f09;
    u8 padA[2];
    s16 f0C;
    s16 f0E;
    u8 pad10[0x10];
    u8 f20;
    u8 f21;
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
    u8 pad3C[0x34];
    Entry8 *f70;
} ObjEbb94_u21;
typedef struct {
    u8 pad0[0x19A4C];
    s32 f19A4C;
    s32 f19A50;
    s32 f19A54;
} G800c76b0;
typedef struct {
    s8 f00;
    s8 f01;
    u8 pad02[4];
    s16 f06;
    u8 pad08;
    s8 f09;
    u8 pad0A[4];
    s16 f0E;
    u8 pad10[2];
    s16 f12;
    u8 pad14[4];
    u16 f18;
    u8 pad1A[7];
    s8 f21;
    s16 f22;
    u8 pad24[8];
    u8 f2C[8];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
    u8 pad3C[0x40];
} Struct7C;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3;
    u16 f4;
    u8 pad6[0xC];
    u16 f12;
    u16 f14;
    u8 pad16[0xA];
    u8 f20;
    u8 f21;
    u8 pad22[0x22];
    s16 f44;
    s16 f46;
    u8 pad48[0x28];
    u32 f70;
} S_800ebb94_u23;
typedef struct {
    s8 f0;
    u8 pad1;
    u8 f2;
    u8 pad3[5];
    s8 f8;
    s8 f9;
    u8 padA[2];
    s16 fC;
    u8 padE[0x13];
    u8 f21;
} S_800ebb94_u24;
typedef struct {
    s8 f00;
    s8 f01;
    u8 pad02[0x16];
    s16 f18;
    u8 pad1a[4];
    u8 f1e;
    u8 pad1f[3];
    s16 f22;
    u8 pad24[8];
    u16 f2c;
    u8 pad2e[0xC];
    u16 f3a;
    u8 pad3c[0x30];
    s32 f6c;
} S_ebb94_u25;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    u16 f4;
    u8 pad6[0xC];
    u16 f12;
    u16 f14;
    u8 pad16[2];
    u16 f18;
    u8 pad1A[2];
    u8 f1C;
    u8 pad1D[5];
    s16 f22;
    u8 pad24[8];
    u8 f2C[0xE];
    u16 f3A;
    u8 pad3C[0x30];
    s32 f6C;
    u8 pad70[0xC];
} S_eff;
typedef struct {
    u8 pad0[0x19D34];
    s16 f19d34;
    s8 f19d36;
    u8 pad1[0x2195F - 0x19D37];
    u8 f2195f;
} S3efbcG;
typedef struct {
    u8 pad0[0x22];
    s16 f22;
    u8 pad1[0x34 - 0x24];
    s16 f34[3];
} S3efbcObj;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x16];
    s16 f18;
    u8 pad1A[4];
    u8 f1E;
    u8 pad1F[3];
    s16 f22;
    u8 pad24[8];
    s16 f2C;
    s16 f2E;
    s16 f30;
    u8 pad32[8];
    u16 f3A;
    u8 pad3C[0x30];
    void *f6C;
} S3f0a0;
typedef struct {
    u8 pad0[8];
    s8 f8;
    s8 f9;
    s8 fa;
    u8 pad1[1];
    s16 fc;
    s16 fe;
    s16 f10;
    u8 pad2[0x3A - 0x12];
    u16 f3a;
} S3f4fc;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR_u30;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u30;
typedef struct {
    s8 f00;
    s8 f01;
    u8 pad02[2];
    u16 f04;
    u16 f06;
    u8 pad08[0x10];
    s16 f18;
    u8 pad1A[1];
    s8 f1B;
    u8 pad1C[0x18];
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[2];
    s16 f3C;
    s16 f3E;
    s16 f40;
} Struct7C_u30;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0xB];
    u8 f14[0x16];
    s16 f2A;
    u8 pad2C[2];
    s16 f2E;
    u8 pad30[2];
    s16 f32;
} HitObj_u30;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR_u31;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s16 f4;
    s16 f6;
    s8 f8;
    s8 f9;
    u8 padA[2];
    s16 fC;
    s16 fE;
    u8 pad10[0xB];
    s8 f1B;
    u8 pad1C[4];
    u8 f20;
    u8 f21;
    s16 f22;
    s16 f24;
    s16 f26;
    s16 f28;
    u8 pad2A[0xA];
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0xA];
    s16 f44;
    s16 f46;
    s16 f48;
    u8 pad4A[0x26];
    S_70 *f70;
} S_ebb94_u31;

extern Unaligned16 D_800b8774;
extern s32 D_800e9028;
extern void (*D_800eb9b0[])(void);
extern s32 D_8011270c;
extern SVECTOR D_800b8740;
extern Unaligned8 D_800b879c;
extern s32 D_800e8ce0;

extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 esp_cmd_init_floor_tracker();
extern s32 col_point_vs_actors(s16 *, s32, s32);
extern void esp_step_active_slot(s32);
extern s32 bitflag_test(void *, s32);

void esp_cmd_acid_round_explosion(void) {
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern void wpn_check_box_hit_enemies(VECTOR *, s32, void *, s32);
    extern void sndmgr_queue_sfx_3d(s32, VECTOR *);
    extern ObjEbb94 *D_800ebb94;

    VECTOR pos;
    Unaligned16 buf = D_800b8774;
    void *ptr;

    pos.x = D_800ebb94->f34;
    pos.y = D_800ebb94->f36;
    pos.z = D_800ebb94->f38;

    switch (D_800ebb94->f12) {
    case 0:
        D_800ebb94->f12 = 1;
        D_800ebb94->f18 = 0x8403;
        D_800ebb94->f00 = 0;
        D_800ebb94->f01 = 0x31;
        sndmgr_queue_sfx_3d(0x01130001, &pos);
        if (!(D_800ebb94->f18 & 0x80)) {
            wpn_check_box_hit_enemies(&pos, D_800ebb94->f22, buf.raw[0], 0x1002000B);
            pos.y += 0x708;
            wpn_check_box_hit_enemies(&pos, D_800ebb94->f22, buf.raw[0], 0x1002000B);
        } else {
            wpn_check_box_hit_enemies(&pos, D_800ebb94->f22, buf.raw[1], 0x1002000B);
            pos.y += 0x708;
            wpn_check_box_hit_enemies(&pos, D_800ebb94->f22, buf.raw[1], 0x1002000B);
        }
        {
            ObjEbb94 *p = D_800ebb94;
            if (p->f0B == 0xFF) {
                p->f0E = 0xF0;
                p->f08 = 0;
                p->f0C = 0;
                p->f36 -= 0x1D6;
                D_800ebb94->f09 = 0;
            } else {
                p->f08 = -0x17;
                p->f0C = 0;
                p->f0E = 0xF0;
                D_800ebb94->f09 = 0;
            }
        }
        esp_spawn_deferred(0x030F2000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        esp_spawn_deferred(0x040C2000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        esp_spawn_deferred(0x041D1800, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        break;
    case 1:
        D_800ebb94->f12 = 2;
        if (D_800ebb94->f0B == 0xFF) {
            D_800ebb94->f36 -= 0x258;
        }
        esp_spawn_deferred(0x031F2000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        if (D_800ebb94->f0B == 0xFF) {
            D_800ebb94->f36 -= 0x1D6;
        }
        break;
    case 2:
        D_800ebb94->f12 = 3;
        if (D_800ebb94->f0B == 0xFF) {
            D_800ebb94->f36 -= 0x258;
        }
        esp_spawn_deferred(0x03142000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        break;
    case 3:
        D_800ebb94->f12 = 4;
        if (D_800ebb94->f0B == 0xFF) {
            D_800ebb94->f36 -= 0x258;
        }
        esp_spawn_deferred(0x040D2800, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        break;
    case 4:
        if (D_800ebb94->f0B == 0xFF) {
            D_800ebb94->f36 -= 0x258;
        }
        esp_spawn_deferred(0x030F2000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        {
            ObjEbb94 *p = D_800ebb94;
            p->f01 = 0;
            p->f00 = 0;
            p->f18 = 0;
        }
        break;
    }
}

void esp_cmd_stop_flame_pool_hit(void) {
    extern S_3d144 *D_800ebb94;

    S_3d144 *p;
    D_800ebb94->f2 = 0x40;
    p = D_800ebb94;
    p->f8 = 0;
    p->f3 = 0;
    p->fc = 0;
    D_800ebb94->f12 &= ~2;
}

void esp_cmd_acid_drop_impact(void) {
    extern s32 esp_spawn_deferred();
    extern f32 sndmgr_queue_sfx_3d();
    extern S_3d178 *D_800ebb94;

    s32 sp10[3];
    S_3d178 *p;
    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36;
    sp10[2] = D_800ebb94->f38;
    sndmgr_queue_sfx_3d(0x03060001, sp10);
    esp_spawn_deferred(0x030F1400, 0, &D_800e9028, &D_800ebb94->f34);
    p = D_800ebb94;
    p->f9 = 0;
    p->f8 = 0;
    D_800ebb94->fe = 0;
    D_800ebb94->fc = 0;
    D_800ebb94->f0 = 0;
}

void esp_cmd_acid_splash_settle(void) {
    extern s32 esp_spawn_deferred();
    extern f32 sndmgr_queue_sfx_3d();
    extern S_800ebb94 *D_800ebb94;

    s32 sp10[3];
    sp10[0] = D_800ebb94->unk34;
    sp10[1] = D_800ebb94->unk36;
    sp10[2] = D_800ebb94->unk38;
    sndmgr_queue_sfx_3d(0x03040001, sp10);
    D_800ebb94->unk21 = 0xD;
    D_800ebb94->unk20 = 2;
    esp_spawn_deferred(0x030F2800, 0, &D_800e9028, &D_800ebb94->unk34);
    D_800ebb94->unk8 = D_800ebb94->unk9 = 0;
    D_800ebb94->unkE = 0;
    D_800ebb94->unkC = 0;
    D_800ebb94->unk18 = 0xB001;
    D_800ebb94->unk0 = 0;
}

void esp_cmd_acid_proj_fly_check(void) {
    extern HitObj *wpn_check_radius_hit_players(s32 *, s32, s32);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern S_ebb94 *D_800ebb94;

    s32 sp10[3];
    s32 v;
    HitObj *hit;

    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36;
    sp10[2] = D_800ebb94->f38;
    v = aot_get_water_height_at(D_800ebb94->f34, D_800ebb94->f38);
    if (v != 0 && v < D_800ebb94->f36) {
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    v = sca_query_floor_ceil_y(sp10, 2, 0x2000, 0);
    hit = wpn_check_radius_hit_players(sp10, 0x1F4, 5);
    if (hit != NULL) {
        s32 a0 = 0x03060000;
        if (hit->f00 & 0x2000) {
            a0 = 0x03160000;
        }
        sndmgr_queue_sfx_3d(a0 | 1, sp10);
        if (hit->f08 < 0x10U) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(0xE, 0xB4, 0x3C, 0);
        }
    } else {
        if (v < sp10[1]) {
            D_800eb9b0[D_800ebb94->f02]();
            return;
        }
        if (D_8011270c != 0) {
            if (v != D_800ebb94->f14) {
                D_800eb9b0[D_800ebb94->f02]();
            } else {
                D_800eb9b0[D_800ebb94->f03]();
            }
        }
        D_800ebb94->f14 = v;
    }
}

void esp_cmd_init_acid_floor_track(void) {
    extern s32 D_800ebb94;

    esp_cmd_init_floor_tracker();
    (*(s8 *)((s8 *)(D_800ebb94) + (1))) = 0x38;
    (*(u16 *)((s8 *)(D_800ebb94) + (0x46))) = (u16) (*(u16 *)((s8 *)(D_800ebb94) + (0x12)));
}

void esp_cmd_stretch_tall_narrow(void) {
    extern S_ebb94_u6 *D_800ebb94;

    S_ebb94_u6 *p = D_800ebb94;
    s32 dummy[1];
    (void)&dummy;

    if (p->f1b < 20) {
        s32 v4 = p->f04;
        s32 v6;
        p->f04 = v4 - v4 / 20;
        p->f1b++;
        v6 = p->f06;
        p->f06 = v6 + (v6 * 90) / 1000;
    } else {
        s32 v4 = p->f04;
        s32 v6;
        p->f04 = v4 - v4 / 200;
        v6 = p->f06;
        p->f06 = v6 + v6 / 100;
    }
}

void esp_cmd_acid_glob_hit_check(void) {
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern HitObj_u7 *wpn_check_radius_hit_players(s32 *, s32, s32);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern GlobalC76B0 D_800c76b0;
    extern S_ebb94_u7 *D_800ebb94;

    s32 sp10[3];
    s32 pad[1];
    HitObj_u7 *hit;
    s32 y;
    (void)&pad;

    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36;
    sp10[2] = D_800ebb94->f38;
    hit = wpn_check_radius_hit_players(sp10, 0x258, 0x14);
    if (hit != NULL) {
        if (hit->f08 < 0x10U) {
            if (D_800ebb94->f1E & 8) {
                D_800c76b0.f19D34 = 0x1518;
                D_800c76b0.f19D36 = 0x1E;
                D_800c76b0.f19CEF |= 0x80;
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(0xE, 0xB4, 0x3C, 0);
        } else if (D_800ebb94->f1E & 8) {
            D_800c76b0.f2195F |= 1;
        }
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    y = aot_get_water_height_at(D_800ebb94->f34, D_800ebb94->f38);
    if (y != 0 && y < D_800ebb94->f36) {
        esp_spawn_deferred(0x030F2800, 0, &D_800e9028, &D_800ebb94->f34);
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36 + 700;
    sp10[2] = D_800ebb94->f38;
    y = sca_query_floor_ceil_y(sp10, 2, 0x2000, 0);
    if (y < sp10[1]) {
        esp_spawn_deferred(0x030F2800, 0, &D_800e9028, &D_800ebb94->f34);
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    if (D_8011270c != 0) {
        if (y != D_800ebb94->f14) {
            D_800eb9b0[D_800ebb94->f02]();
        } else {
            D_800eb9b0[D_800ebb94->f03]();
        }
    }
    D_800ebb94->f14 = y;
}

void esp_cmd_acid_puddle_shrink(void) {
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern S_ebb94_u8 *D_800ebb94;

    s32 sp10[3];
    s32 pad[1];
    s32 v;
    (void)&pad;

    v = aot_get_water_height_at(D_800ebb94->f34, D_800ebb94->f38);
    if (v != 0 && v < D_800ebb94->f36) {
        D_800ebb94->f09 = 0;
        D_800ebb94->f0E = 0;
        D_800ebb94->f36 = v;
    }
    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36;
    sp10[2] = D_800ebb94->f38;
    if (sca_query_floor_ceil_y(sp10, 2, 0x2000, 0) < sp10[1]) {
        D_800ebb94->f09 = 0;
        D_800ebb94->f0E = 0;
    }
    if (D_800ebb94->f06 >= 0x1001U) {
        S_ebb94_u8 *p;
        s32 v4;
        s32 v6;
        D_800ebb94->f00 = 0;
        D_800ebb94->f01 = 0x39;
        p = D_800ebb94;
        v4 = p->f04;
        v6 = p->f06;
        p->f04 = v4 + v4 / 10;
        p->f06 = v6 - (v6 * 300) / 1000;
    } else {
        S_ebb94_u8 *p = D_800ebb94;
        s32 v3a = p->f3A;
        p->f04 = 0x1100;
        p->f06 = 0xA00;
        p->f3A = v3a + (v3a * 30) / 100;
        esp_cmd_acid_splash_settle();
    }
}

void esp_cmd_smoke_puff_lifecycle(void) {
    extern u8 actor_rand_u8(void);
    extern S_800ebb94_u9 *D_800ebb94;

    switch (D_800ebb94->f1B) {
    case 0:
        D_800ebb94->f18 = D_800ebb94->f0 = 0;
        break;
    case 1:
        if (D_800ebb94->f42 != 0) {
            D_800ebb94->f42--;
            D_800ebb94->f4 = (D_800ebb94->f4 * 880) / 1000;
            D_800ebb94->f6 = (D_800ebb94->f6 * 800) / 1000;
        } else {
            D_800ebb94->f1B = 0;
        }
        break;
    case 2:
        if (D_800ebb94->f42 != 0) {
            D_800ebb94->f42--;
            D_800ebb94->f4 = (D_800ebb94->f4 * 1010) / 1000;
            D_800ebb94->f6 = (D_800ebb94->f6 * 1007) / 1000;
        } else {
            D_800ebb94->f1B = 1;
            D_800ebb94->f42 = (actor_rand_u8() & 1) + 2;
        }
        break;
    }
}

void esp_cmd_init_smoke_puff_timer(void) {
    extern s32 actor_rand_u8();
    extern s32 esp_cmd_next_keyframe_rand();
    extern s32 D_800ebb94;

    esp_cmd_next_keyframe_rand();
    (*(s8 *)((s8 *)(D_800ebb94) + (0x1B))) = 2;
    (*(s16 *)((s8 *)(D_800ebb94) + (0x42))) = (s16) ((actor_rand_u8() & 3) + 0xA);
}

void esp_cmd_grow_scale_step(void) {
    extern s32 D_800ebb94;

    (*(u16 *)((s8 *)(D_800ebb94) + (0x3A))) = (u16) ((*(u16 *)((s8 *)(D_800ebb94) + (0x3A))) + 0x87);
}

void esp_cmd_gas_hit_player_check(void) {
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern TargetObj *wpn_check_radius_hit_players(VECTOR_u12 *, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, VECTOR_u12 *);
    extern S_800ebb94_u12 *D_800ebb94;

    VECTOR_u12 v;
    SVECTOR s = D_800b8740;
    TargetObj *p;

    if (D_800ebb94->f21 >= 6) {
        v.vx = D_800ebb94->f34;
        v.vy = D_800ebb94->f36;
        v.vz = D_800ebb94->f38;
        p = wpn_check_radius_hit_players(&v, 500, 5);
        if (p != NULL) {
            sndmgr_queue_sfx_3d(0x031D0001, &v);
            esp_spawn_deferred(0x030F2000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
            if (p->f8 < 16) {
                pad_rumble_add_small(8, 0);
                pad_rumble_add_ramp(14, 180, 60, 0);
            }
        }
    }
}

void esp_cmd_spawn_electric_column(void) {
    extern u8 actor_rand_u8(void);
    extern u8 esp_spawn_deferred(s32, s32, void *, SVECTOR_u13 *);
    extern S_ebb94_u13 *D_800ebb94;
    extern S_ebda8 D_800ebda8[];
    extern u8 D_80131781[1];

    SVECTOR_u13 pos;
    s32 pad[4];
    s32 i;
    S_ebda8 *p;
    u32 idx;

    D_80131781[0] = 1;
    pos.vx = D_800ebb94->f2C;
    pos.vy = D_800ebb94->f2E;
    pos.vz = D_800ebb94->f30;
    i = 19;
    do {
        i--;
        idx = esp_spawn_deferred(0x06042000, D_800ebb94->f22, &D_800ebb94->f4C, &pos);
        if (idx < 0xFFU) {
            p = &D_800ebda8[idx];
            p->f46 = (u8)(actor_rand_u8() % 50U) * 40 - 1000;
            p->f48 = (actor_rand_u8() & 2) ? 0x400 : 0xC00;
        } else {
            i = 0;
        }
        pos.vy += 432;
    } while (i != 0);
    D_800ebb94->f18 = D_800ebb94->f0 = D_800ebb94->f1 = 0;
}

void esp_cmd_hide_on_wall_hit(void) {
    extern s32 sca_query_floor_ceil_y();
    extern s32 D_800ebb94;

    s32 sp10[3];
    sp10[0] = (s32) (*(s16 *)((s8 *)(D_800ebb94) + (0x34)));
    sp10[1] = (s32) (*(s16 *)((s8 *)(D_800ebb94) + (0x36)));
    sp10[2] = (s32) (*(s16 *)((s8 *)(D_800ebb94) + (0x38)));
    sca_query_floor_ceil_y(sp10, 2, 0x80, 1);
    if (D_8011270c != 0) {
        (*(u16 *)((s8 *)(D_800ebb94) + (0x18))) = (u16) ((*(u16 *)((s8 *)(D_800ebb94) + (0x18))) & 0xDFFF);
    }
}

void esp_cmd_stop_vertical_motion(void) {
    extern S3dd8c *D_800ebb94;

    S3dd8c *p = D_800ebb94;
    p->f09 = 0;
    p->f02 = 0;
    p->f0e = 0;
    p->f36 = p->f16;
    D_800ebb94->f01 = 0;
    D_800ebb94->f12 &= 0xFFFE;
}

void esp_cmd_periodic_drip_cycle(void) {
    extern u8 actor_rand_u8(void);
    extern S_ebb94_u16 *D_800ebb94;

    if (D_800ebb94->f3 != 0) {
        D_800ebb94->f3--;
        if (D_800ebb94->f3 == 0) {
            D_800ebb94->f18 |= 0x2003;
            D_800ebb94->f4 = D_800ebb94->f6 = D_800ebb94->f3A - (u8)(actor_rand_u8() % 10U) * 10;
        }
    } else if (D_800ebb94->f21 == D_800ebb94->f2) {
        D_800ebb94->f21 = D_800ebb94->fB;
        D_800ebb94->f20 = ((S_70 *)((u32)D_800ebb94->f70 + (u32)(D_800ebb94->f21 << 3)))->f2;
        D_800ebb94->f18 &= ~0x2003;
        D_800ebb94->f3 = (actor_rand_u8() % 50U) + 50;
    }
}

void esp_cmd_check_player_y_stretch(void) {
    extern S_800c76b0 D_800c76b0;
    extern S_ebb94_u17 *D_800ebb94;

    s32 pad[1];
    s32 v;

    if (D_800c76b0.f_19aac + D_800c76b0.f_19bb4 - 1000 < D_800ebb94->f36) {
        D_800eb9b0[D_800ebb94->f2]();
        return;
    }
    if (D_800ebb94->f1B < 20) {
        D_800ebb94->f4 += (D_800ebb94->f4 * 38) / 1000;
        D_800ebb94->f1B++;
    } else {
        u16 t = D_800ebb94->f4;
        if (((u32)t << 1) & 1U) {
            D_800ebb94->f4 = t;
            D_800eb9b0[0]();
        }
    }
    v = D_800ebb94->f6;
    D_800ebb94->f6 = v + v / 200;
}

void esp_cmd_surface_splash_spawn(void) {
    extern u8 esp_spawn_deferred(s32, s32, void *, void *);
    extern s32 aot_get_water_height_at(s32, s32);
    extern S3dfe4Obj *D_800ebb94;
    extern S3dfe4Item D_800ebda8[];

    s32 y = aot_get_water_height_at(D_800ebb94->f34, D_800ebb94->f38);
    s32 idx;

    if (D_800ebb94->f36 < y) {
        S3dfe4Obj *p = D_800ebb94;
        p->f01 = 0;
        p->f00 = 0;
        p->f18 = 0;
        idx = esp_spawn_deferred(((D_800ebb94->f3a * 0x8C) / 100) | 0x0F010000, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        if (idx < 0xFF) {
            D_800ebda8[idx].f02 = 3;
        }
    }
}

#define SET_ANIM(id) \
    D_800ebb94->f21 = (id); \
    _t70 = (Anim3e0b4 *)D_800ebb94->f70; \
    _t70 += D_800ebb94->f21; \
    D_800ebb94->f20 = _t70->f2;
static __inline__ s16 sub_s16(u16 a, s32 b) {
    return a - b;
}

static __inline__ s16 add_s16(u16 a, s32 b) {
    return a + b;
}

void esp_cmd_water_drop_actor_hit(void) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_deferred(u32, s16, void *, s16 *);
    extern s32 sca_query_floor_ceil_y(VECTOR_u19 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s16, s16);
    extern Ent3e0b4 *D_800ebb94;

    VECTOR_u19 vec;
    s32 y;
    Anim3e0b4 *_t70;

    if (D_800ebb94->f21 == 10) {
        SET_ANIM(6);
    }
    if (col_point_vs_actors(&D_800ebb94->f34, 150, 1 << (s16)(D_800ebb94->f36 / -1800)) != 0) {
        if (y == 2) {
            pad_rumble_add_ramp(4, 120, 20, 0);
        }
        SET_ANIM(11);
        {
            Ent3e0b4 *p = D_800ebb94;
            p->f1 = 0;
            p->f0 = 0;
            p->f6 = 0x1000;
        }
        D_800ebb94->fE = 0;
        D_800ebb94->f9 = 0;
        {
            u32 a = (D_800ebb94->f3A + ((actor_rand_u8() & 7) << 7)) | 0x1A000000;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, sub_s16(D_800ebb94->f22, (u8)((u8)r % 10) * 12 - 624), &D_800e9028, &D_800ebb94->f34);
        }
        {
            u32 a = (D_800ebb94->f3A + ((actor_rand_u8() & 7) << 7)) | 0x1A000000;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, add_s16(D_800ebb94->f22, (u8)((u8)r % 10) * 12 + 3472), &D_800e9028, &D_800ebb94->f34);
        }
    } else {
        D_800ebb94->f6 += 120;
        y = aot_get_water_height_at(D_800ebb94->f34, D_800ebb94->f38);
        if (y != 0 && y < D_800ebb94->f36) {
            SET_ANIM(11);
            {
                Ent3e0b4 *p = D_800ebb94;
                p->f1 = 0;
                p->f0 = 0;
                p->f6 = 0x1000;
            }
            D_800ebb94->fE = 0;
            D_800ebb94->f9 = 0;
        }
        vec.vx = D_800ebb94->f34;
        vec.vy = D_800ebb94->f36;
        vec.vz = D_800ebb94->f38;
        y = sca_query_floor_ceil_y(&vec, 2, 0x2000, 1);
        if (y < D_800ebb94->f36) {
            SET_ANIM(8);
            {
                Ent3e0b4 *p = D_800ebb94;
                p->f1 = 0;
                p->f0 = 0;
            }
            D_800ebb94->fE = 0;
            D_800ebb94->f9 = 0;
            D_800ebb94->f36 = y;
        }
    }
}

static inline u32 bit_or(u32 a, u32 b) { return a | b; }

void esp_cmd_continuous_blood_spray(void) {
    extern u8 actor_rand_u8(void);
    extern void esp_spawn_deferred(u32, s32, s32, void *);
    extern Obj3E3F4 *D_800ebb94;

    u8 s4 = D_800ebb94->f_0x1E & 0xF8;
    Obj3E3F4 *p;
    u32 id;

    switch (D_800ebb94->f_0x2) {
    case 0:
        D_800ebb94->f_0x18 = 0x8002;
        D_800ebb94->f_0x2 = 1;
        D_800ebb94->f_0x3 = 0x5A;
    case 1:
        p = D_800ebb94;
        if (p->f_0x3 != 0) {
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, D_800ebb94->f_0x3A | 0x26000000), (s16)(D_800ebb94->f_0x22 + ((u8)(actor_rand_u8() % 30U)) * 0x190), D_800ebb94->f_0x6C, &D_800ebb94->f_0x2C);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, D_800ebb94->f_0x3A | 0x26000000), (s16)(D_800ebb94->f_0x22 + ((u8)(actor_rand_u8() % 30U)) * 0x190), D_800ebb94->f_0x6C, &D_800ebb94->f_0x2C);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, D_800ebb94->f_0x3A | 0x26000000), (s16)(D_800ebb94->f_0x22 + ((u8)(actor_rand_u8() % 30U)) * 0x190), D_800ebb94->f_0x6C, &D_800ebb94->f_0x2C);
            if (D_800ebb94->f_0x3 < 0x41) {
                D_800ebb94->f_0x3A = (D_800ebb94->f_0x3A * 955) / 1000;
            }
            D_800ebb94->f_0x3--;
        } else {
            p->f_0x1 = 0;
            p->f_0x0 = 0;
            p->f_0x18 = 0;
        }
        break;
    }
}

void esp_cmd_flamethrower_jet_hit(void) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern s32 wpn_check_box_hit_enemies(VECTOR *, s32, Unaligned8 *, s32);
    extern s32 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern G800c76b0 D_800c76b0;
    extern ObjEbb94_u21 *D_800ebb94;
    extern u8 D_80131781;

    VECTOR pos;
    Unaligned8 buf = D_800b879c;
    s32 hit;
    s32 y;

    D_80131781 = 1;
    D_800ebb94->f02--;
    if (D_800ebb94->f02 == 0) {
        D_800ebb94->f09 = -10;
    }
    if (D_800ebb94->f03 != 0) {
        if (D_800ebb94->f02 == 3) {
            esp_spawn_deferred(0x040C2000, 0, &D_800e9028, &D_800ebb94->f34);
            if (hit == 2) {
                esp_spawn_deferred(((((u8)actor_rand_u8() % 5U) & 0xFF) * 100 + 0x2100) | 0x05060000, 0, &D_800e9028, &D_800ebb94->f34);
            }
        }
        return;
    }
    pos.x = D_800ebb94->f34;
    pos.y = D_800ebb94->f36;
    pos.z = D_800ebb94->f38;
    hit = 0;
    y = aot_get_water_height_at(D_800ebb94->f34, D_800ebb94->f34);
    if (y != 0 && y < D_800ebb94->f36) {
        D_800ebb94->f3A = (D_800ebb94->f3A * 65) / 100;
        esp_spawn_deferred(0x030F2000, hit, &D_800e9028, &D_800ebb94->f34);
        hit = 3;
    }
    if (wpn_check_box_hit_enemies(&pos, D_800ebb94->f22, &buf, 0x20010) != 0) {
        D_800c76b0.f19A4C = D_800ebb94->f34;
        D_800c76b0.f19A50 = D_800ebb94->f36;
        D_800c76b0.f19A54 = D_800ebb94->f38;
        hit = 2;
    }
    if (sca_query_floor_ceil_y(&pos, 2, 0x2000, 0) < pos.y) {
        hit = 1;
    }
    if (D_8011270c != 0) {
        D_800ebb94->f3A = (D_800ebb94->f3A * 70) / 100;
        hit = 1;
    }
    if (hit != 0) {
        D_800ebb94->f08 = D_800ebb94->f0C = 0;
        D_800ebb94->f09 = 0;
        D_800ebb94->f21 = 12;
        { u8 *t = (u8 *)D_800ebb94->f70 + (D_800ebb94->f21 << 3); D_800ebb94->f20 = t[2]; }
        D_800ebb94->f0E = 20;
        D_800ebb94->f02 = 6;
        D_800ebb94->f03 = 1;
    }
}

void esp_cmd_water_stream_prewarm(void) {
    extern u32 esp_spawn_deferred(u32, s32, void *, void *);
    extern void esp_cmd_next_keyframe(void);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern Struct7C *D_800ebb94;
    extern Struct7C D_800ebda8[];

    s32 sp10[3];
    Struct7C *saved;
    s32 i;
    s32 j;
    u32 idx;
    s32 h1;
    s32 h2;

    esp_cmd_next_keyframe();
    saved = D_800ebb94;
    i = 1;
    do {
        i++;
        if (!(i & 3)) {
            idx = esp_spawn_deferred(saved->f3A | 0x1C020000, saved->f22, &D_800e9028, saved->f2C) & 0xFF;
            if (idx < 0xFF) {
                D_800ebb94 = &D_800ebda8[idx];
                j = i;
                do {
                    esp_step_active_slot(1);
                    D_800ebb94->f12 = 0;
                    j--;
                } while (j != 0);
                D_800ebb94->f18 = 0xB003;
                D_800ebb94->f12 = 6;
                D_800ebb94->f00 = 0;
                D_800ebb94->f01 = 0x44;
                sp10[0] = D_800ebb94->f34;
                sp10[1] = D_800ebb94->f36;
                sp10[2] = D_800ebb94->f38;
                h1 = aot_get_water_height_at(D_800ebb94->f34, D_800ebb94->f38);
                h2 = sca_query_floor_ceil_y(sp10, 2, 0x2000, 1);
                if (h1 != 0) {
                    if (h1 < D_800ebb94->f36) {
                        Struct7C *p;
                        D_800ebb94->f21 = 10;
                        p = D_800ebb94;
                        p->f01 = 0;
                        p->f00 = 0;
                        p->f06 = 0x1000;
                        D_800ebb94->f0E = 0;
                        D_800ebb94->f09 = 0;
                        i = 0;
                    }
                } else {
                    if (h2 < D_800ebb94->f36) {
                        Struct7C *p;
                        D_800ebb94->f21 = 10;
                        p = D_800ebb94;
                        p->f01 = 0;
                        p->f00 = 0;
                        p->f06 = 0x1000;
                        D_800ebb94->f0E = 0;
                        D_800ebb94->f09 = 0;
                        i = 0;
                    }
                }
            } else {
                i = 0;
            }
        }
    } while (i != 0);
    D_800ebb94 = saved;
    saved->f00 = 0x55;
    saved->f18 = 0x8000;
    D_800ebb94->f01 = 0;
}

void esp_cmd_jitter_scale_and_rot(void) {
    extern u8 actor_rand_u8(void);
    extern void esp_cmd_next_keyframe(void);
    extern S_800ebb94_u23 *D_800ebb94;

    esp_cmd_next_keyframe();
    D_800ebb94->f4 += (u8)(actor_rand_u8() % 5) << 9;
    D_800ebb94->f21 += actor_rand_u8() & 1;
    D_800ebb94->f20 = *(u8 *)(D_800ebb94->f70 + (D_800ebb94->f21 << 3) + 2);
    D_800ebb94->f44 = D_800ebb94->f12 + (u8)(actor_rand_u8() % 5) * 3;
    D_800ebb94->f46 = D_800ebb94->f14 + (u8)(actor_rand_u8() % 5) * 3;
    D_800ebb94->f2 = 4;
}

void esp_cmd_slow_down_at_frame(void) {
    extern S_800ebb94_u24 *D_800ebb94;

    if (D_800ebb94->f21 == D_800ebb94->f2) {
        S_800ebb94_u24 *p;
        D_800ebb94->f9 = -1;
        D_800ebb94->f8 = -3;
        p = D_800ebb94;
        p->f0 = 0;
        p->fC /= 2;
    }
}

void esp_cmd_radial_splash_burst_10(void) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_deferred(u32, s16, s32, void *);
    extern S_ebb94_u25 *D_800ebb94;

    s32 i = 10;
    u32 flags;
    S_ebb94_u25 *p;

    flags = (D_800ebb94->f1e & 0xF8) << 16;
    do {
        u8 r;
        S_ebb94_u25 *q;
        u32 a0;
        i--;
        p = D_800ebb94;
        do {
        } while (0);
        r = (actor_rand_u8() & 0xFF) % 30U;
        q = D_800ebb94;
        a0 = q->f3a | 0x1A000000;
        esp_spawn_deferred(
            flags | a0,
            q->f22 + (s16)(r * 400),
            q->f6c,
            &q->f2c
        );
    } while (i != 0);
    p = D_800ebb94;
    p->f01 = 0;
    p->f00 = 0;
    p->f18 = 0;
}

void esp_cmd_room_flag_steam_jet(void) {
    extern u8 esp_spawn_deferred(u32, s16, s32, void *);
    extern S_eff *D_800ebb94;
    extern S_eff D_800ebda8[];

    u32 id;
    S_eff *e;

    if (bitflag_test(&D_800e8ce0, 0x76) != 0) {
        if (++D_800ebb94->f14 >= 0x5B) {
            S_eff *p = D_800ebb94;
            p->f1 = 0;
            p->f0 = 0;
            p->f18 = 0;
        } else if ((u16)(D_800ebb94->f12 % 5) == 0) {
            D_800ebb94->f4 = (D_800ebb94->f4 * 80) / 100;
            id = esp_spawn_deferred((D_800ebb94->f1C << 24) | 0x10000 | D_800ebb94->f3A, D_800ebb94->f22, D_800ebb94->f6C, &D_800ebb94->f2C);
            if (id < 0xFF) {
                e = (S_eff *)((u32)(id * sizeof(S_eff)) + (u32)D_800ebda8);
                e->f18 = 0xB803;
                e->f4 = D_800ebb94->f4;
            }
        }
    } else {
        D_800ebb94->f18 = 0x8000;
        if ((u16)(D_800ebb94->f12 % 5) == 0) {
            u32 id2 = esp_spawn_deferred((D_800ebb94->f1C << 24) | 0x10000 | D_800ebb94->f3A, D_800ebb94->f22, D_800ebb94->f6C, &D_800ebb94->f2C);
            if (id2 < 0xFF) {
                e = (S_eff *)((u32)(id2 * sizeof(S_eff)) + (u32)D_800ebda8);
                e->f18 = 0xB803;
            }
        }
    }
    D_800ebb94->f12++;
}

void esp_cmd_poison_aura_hit_check(void) {
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern u8 *wpn_check_radius_hit_players(s32 *, s32, s32);
    extern S3efbcG D_800c76b0;
    extern S3efbcObj *D_800ebb94;

    s32 sp10[3];
    u8 *p;

    sp10[0] = D_800ebb94->f34[0];
    sp10[1] = D_800ebb94->f34[1];
    sp10[2] = D_800ebb94->f34[2];
    p = wpn_check_radius_hit_players(sp10, 0x12C, 5);
    if (p != NULL) {
        if (p[8] < 0x10U) {
            D_800c76b0.f19d34 = 0x1518;
            D_800c76b0.f19d36 = 0x1E;
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(0xE, 0xB4, 0x3C, 0);
        } else {
            D_800c76b0.f2195f |= 1;
        }
        esp_spawn_deferred(0x030F2000, D_800ebb94->f22, &D_800e9028, D_800ebb94->f34);
    }
}

void esp_cmd_tiered_splash_burst_6(void) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_deferred(s32, s16, void *, s16 *);
    extern S3f0a0 *D_800ebb94;

    s16 pos[4];
    u32 base_hi;
    s32 off;

    base_hi = D_800ebb94->f1E & 0xF8;
    pos[0] = D_800ebb94->f2C;
    pos[1] = D_800ebb94->f2E;
    pos[2] = D_800ebb94->f30;

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p;
        s32 q;
        base_hi <<= 16;
        p = (((s32)(D_800ebb94->f3A * 60) / 100) + r) | 0x1A000000;
        q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - 0x270;
        esp_spawn_deferred(q, (s16)(D_800ebb94->f22 - off), D_800ebb94->f6C, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(D_800ebb94->f3A * 60) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + 0xD90;
        esp_spawn_deferred(q, (s16)(D_800ebb94->f22 + off), D_800ebb94->f6C, pos);
    }

    {
        s32 tmp = D_800ebb94->f3A;
        pos[1] += tmp / 15;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(D_800ebb94->f3A * 80) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - 0x270;
        esp_spawn_deferred(q, (s16)(D_800ebb94->f22 - off), D_800ebb94->f6C, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(D_800ebb94->f3A * 80) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + 0xD90;
        esp_spawn_deferred(q, (s16)(D_800ebb94->f22 + off), D_800ebb94->f6C, pos);
    }

    {
        s32 tmp = D_800ebb94->f3A;
        pos[1] += tmp / 15;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (D_800ebb94->f3A + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - 0x270;
        esp_spawn_deferred(q, (s16)(D_800ebb94->f22 - off), D_800ebb94->f6C, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (D_800ebb94->f3A + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + 0xD90;
        esp_spawn_deferred(q, (s16)(D_800ebb94->f22 + off), D_800ebb94->f6C, pos);
    }

    {
        S3f0a0 *obj = D_800ebb94;
        obj->f1 = 0;
        obj->f0 = 0;
        obj->f18 = 0;
    }
}

void esp_cmd_rand_keyframe_scale_vel(void) {
    extern void esp_cmd_next_keyframe_rand(void);
    extern S3f4fc *D_800ebb94;

    esp_cmd_next_keyframe_rand();
    D_800ebb94->f8 = (D_800ebb94->f8 * D_800ebb94->f3a) / 3000;
    D_800ebb94->f9 = (D_800ebb94->f9 * D_800ebb94->f3a) / 3000;
    D_800ebb94->fa = (D_800ebb94->fa * D_800ebb94->f3a) / 3000;
    D_800ebb94->fc = (D_800ebb94->fc * D_800ebb94->f3a) / 3000;
    D_800ebb94->fe = (D_800ebb94->fe * D_800ebb94->f3a) / 3000;
    D_800ebb94->f10 = (D_800ebb94->f10 * D_800ebb94->f3a) / 3000;
}

void esp_cmd_moth_dust_hit_check(void) {
    extern void esp_spawn_deferred(u32, s32, void *, SVECTOR_u30 *);
    extern HitObj_u30 *wpn_check_radius_hit_players(VECTOR_u30 *, s32, s32);
    extern void sndmgr_queue_sfx_3d(u32, VECTOR_u30 *);
    extern Struct7C_u30 *D_800ebb94;

    VECTOR_u30 vec;
    SVECTOR_u30 sv;
    HitObj_u30 *hit;

    if (D_800ebb94->f1B == 3) {
        D_800ebb94->f04 = (D_800ebb94->f04 * 93) / 100;
        D_800ebb94->f06 = (D_800ebb94->f06 * 98) / 100;
        return;
    }
    D_800ebb94->f04 = (D_800ebb94->f04 * 103) / 100;
    vec.vx = D_800ebb94->f3C;
    vec.vy = D_800ebb94->f3E;
    vec.vz = D_800ebb94->f40;
    hit = wpn_check_radius_hit_players(&vec, 600, 5);
    if (hit != NULL) {
        if (D_800ebb94->f1B == 0) {
            D_800ebb94->f1B |= 0x80;
            vec.vx = D_800ebb94->f34;
            vec.vy = D_800ebb94->f36;
            vec.vz = D_800ebb94->f38;
            sndmgr_queue_sfx_3d(0x031D0001, &vec);
            sv.vx = (s16)vec.vx - hit->f2A;
            sv.vy = (s16)vec.vy - hit->f2E;
            sv.vz = (s16)vec.vz - hit->f32;
            esp_spawn_deferred(0x030F1000, 0, hit->f14, &sv);
        }
        {
            Struct7C_u30 *p = D_800ebb94;
            p->f01 = 0;
            p->f00 = 0;
            p->f18 = 0;
        }
        if (hit->f08 < 16) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(14, 180, 60, 0);
        }
    }
}

void esp_cmd_moth_dust_settle(void) {
    extern void esp_spawn_deferred(s32, s32, void *, void *);
    extern void sndmgr_queue_sfx_3d(s32, VECTOR_u31 *);
    extern S_ebb94_u31 *D_800ebb94;

    VECTOR_u31 v1;
    VECTOR_u31 v2;

    D_800ebb94->f4 = 0x1000;
    D_800ebb94->f6 = 0x1000;
    D_800ebb94->f21 = 10;
    D_800ebb94->f20 = ((S_70 *)((u32)D_800ebb94->f70 + (u32)(D_800ebb94->f21 << 3)))->f2;
    D_800ebb94->fC = D_800ebb94->f8 = 0;
    D_800ebb94->fE = D_800ebb94->f9 = 0;
    D_800ebb94->f1 = 0;
    switch (D_800ebb94->f1B & 0x7F) {
    case 0:
        D_800ebb94->f1B = 3;
        D_800ebb94->f48 = 0;
        if (!(D_800ebb94->f1B & 0x80)) {
            v1.vx = D_800ebb94->f34;
            v1.vy = D_800ebb94->f36;
            v1.vz = D_800ebb94->f38;
            v2.vx = D_800ebb94->f24;
            v2.vy = D_800ebb94->f26;
            v2.vz = D_800ebb94->f28;
            sndmgr_queue_sfx_3d(0x031D0001, &v1);
            esp_spawn_deferred(0x04091800, D_800ebb94->f22, &D_800e9028, &D_800ebb94->f34);
        }
        break;
    case 1:
        D_800ebb94->f1B = 3;
        D_800ebb94->f44 = 0x400;
        D_800ebb94->f46 = 0x800;
        D_800ebb94->f48 = 0;
        break;
    case 2:
        D_800ebb94->f1B = 3;
        D_800ebb94->f44 = 0xC00;
        D_800ebb94->f46 = 0x800;
        D_800ebb94->f48 = 0;
        break;
    }
}

void esp_cmd_spawn_dual_wing_dust(void) {
    extern s32 esp_spawn_deferred();
    extern s32 esp_cmd_next_keyframe();
    extern s32 D_800ebb94;
    extern s32 D_800ebda8;

    u32 temp_a0;
    u32 temp_a0_2;
    void *temp_v1;
    void *temp_v1_2;

    esp_cmd_next_keyframe();
    (*(s16 *)((s8 *)(D_800ebb94) + (0x46))) = 0x800;
    (*(s16 *)((s8 *)(D_800ebb94) + (0x48))) = 0x82;
    temp_a0 = esp_spawn_deferred(((*(u8 *)((s8 *)(D_800ebb94) + (0x1C))) << 0x18) | ((*(u8 *)((s8 *)(D_800ebb94) + (0x1E))) << 0x10) | (*(u16 *)((s8 *)(D_800ebb94) + (0x3A))), (*(s16 *)((s8 *)(D_800ebb94) + (0x22))), (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C) & 0xFF;
    if (temp_a0 < 0xFFU) {
        temp_v1 = (s32 *)((unsigned char *)&D_800ebda8 + (temp_a0 * 0x7C));
        (*(s8 *)(temp_v1)) = 1;
        (*(s8 *)((s8 *)(temp_v1) + (0x1B))) = 1;
        (*(s16 *)((s8 *)(temp_v1) + (0x44))) = 0x400;
        (*(s16 *)((s8 *)(temp_v1) + (0x46))) = 0x768;
        (*(s16 *)((s8 *)(temp_v1) + (0x48))) = 0xFC4;
    }
    temp_a0_2 = esp_spawn_deferred(((*(u8 *)((s8 *)(D_800ebb94) + (0x1C))) << 0x18) | ((*(u8 *)((s8 *)(D_800ebb94) + (0x1E))) << 0x10) | (*(u16 *)((s8 *)(D_800ebb94) + (0x3A))), (*(s16 *)((s8 *)(D_800ebb94) + (0x22))), (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C) & 0xFF;
    if (temp_a0_2 < 0xFFU) {
        temp_v1_2 = (s32 *)((unsigned char *)&D_800ebda8 + (temp_a0_2 * 0x7C));
        (*(s8 *)(temp_v1_2)) = 1;
        (*(s8 *)((s8 *)(temp_v1_2) + (0x1B))) = 2;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x44))) = 0xC00;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x46))) = 0x898;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x48))) = 0xFC4;
    }
}
