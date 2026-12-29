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

extern Unaligned16 k_esp_explosion_hitboxes;
extern s32 k_gte_identity_mtx;
extern void (*k_esp_cmd_dispatch_table[])(void);
extern s32 g_sca_query_hit_flags;
extern SVECTOR k_esp_gas_hit_box;
extern Unaligned8 k_esp_flamethrower_hitbox;
extern s32 g_common_flags;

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
    extern ObjEbb94 *g_esp_cur_slot;

    VECTOR pos;
    Unaligned16 buf = k_esp_explosion_hitboxes;
    void *ptr;

    pos.x = g_esp_cur_slot->f34;
    pos.y = g_esp_cur_slot->f36;
    pos.z = g_esp_cur_slot->f38;

    switch (g_esp_cur_slot->f12) {
    case 0:
        g_esp_cur_slot->f12 = 1;
        g_esp_cur_slot->f18 = 0x8403;
        g_esp_cur_slot->f00 = 0;
        g_esp_cur_slot->f01 = 0x31;
        sndmgr_queue_sfx_3d(0x01130001, &pos);
        if (!(g_esp_cur_slot->f18 & 0x80)) {
            wpn_check_box_hit_enemies(&pos, g_esp_cur_slot->f22, buf.raw[0], 0x1002000B);
            pos.y += 0x708;
            wpn_check_box_hit_enemies(&pos, g_esp_cur_slot->f22, buf.raw[0], 0x1002000B);
        } else {
            wpn_check_box_hit_enemies(&pos, g_esp_cur_slot->f22, buf.raw[1], 0x1002000B);
            pos.y += 0x708;
            wpn_check_box_hit_enemies(&pos, g_esp_cur_slot->f22, buf.raw[1], 0x1002000B);
        }
        {
            ObjEbb94 *p = g_esp_cur_slot;
            if (p->f0B == 0xFF) {
                p->f0E = 0xF0;
                p->f08 = 0;
                p->f0C = 0;
                p->f36 -= 0x1D6;
                g_esp_cur_slot->f09 = 0;
            } else {
                p->f08 = -0x17;
                p->f0C = 0;
                p->f0E = 0xF0;
                g_esp_cur_slot->f09 = 0;
            }
        }
        esp_spawn_deferred(0x030F2000, g_esp_cur_slot->f22, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        esp_spawn_deferred(0x040C2000, g_esp_cur_slot->f22, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        esp_spawn_deferred(0x041D1800, g_esp_cur_slot->f22, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        break;
    case 1:
        g_esp_cur_slot->f12 = 2;
        if (g_esp_cur_slot->f0B == 0xFF) {
            g_esp_cur_slot->f36 -= 0x258;
        }
        esp_spawn_deferred(0x031F2000, g_esp_cur_slot->f22, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        if (g_esp_cur_slot->f0B == 0xFF) {
            g_esp_cur_slot->f36 -= 0x1D6;
        }
        break;
    case 2:
        g_esp_cur_slot->f12 = 3;
        if (g_esp_cur_slot->f0B == 0xFF) {
            g_esp_cur_slot->f36 -= 0x258;
        }
        esp_spawn_deferred(0x03142000, g_esp_cur_slot->f22, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        break;
    case 3:
        g_esp_cur_slot->f12 = 4;
        if (g_esp_cur_slot->f0B == 0xFF) {
            g_esp_cur_slot->f36 -= 0x258;
        }
        esp_spawn_deferred(0x040D2800, g_esp_cur_slot->f22, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        break;
    case 4:
        if (g_esp_cur_slot->f0B == 0xFF) {
            g_esp_cur_slot->f36 -= 0x258;
        }
        esp_spawn_deferred(0x030F2000, g_esp_cur_slot->f22, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        {
            ObjEbb94 *p = g_esp_cur_slot;
            p->f01 = 0;
            p->f00 = 0;
            p->f18 = 0;
        }
        break;
    }
}

void esp_cmd_stop_flame_pool_hit(void) {
    extern S_3d144 *g_esp_cur_slot;

    S_3d144 *p;
    g_esp_cur_slot->f2 = 0x40;
    p = g_esp_cur_slot;
    p->f8 = 0;
    p->f3 = 0;
    p->fc = 0;
    g_esp_cur_slot->f12 &= ~2;
}

void esp_cmd_acid_drop_impact(void) {
    extern s32 esp_spawn_deferred();
    extern f32 sndmgr_queue_sfx_3d();
    extern S_3d178 *g_esp_cur_slot;

    s32 sp10[3];
    S_3d178 *p;
    sp10[0] = g_esp_cur_slot->f34;
    sp10[1] = g_esp_cur_slot->f36;
    sp10[2] = g_esp_cur_slot->f38;
    sndmgr_queue_sfx_3d(0x03060001, sp10);
    esp_spawn_deferred(0x030F1400, 0, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
    p = g_esp_cur_slot;
    p->f9 = 0;
    p->f8 = 0;
    g_esp_cur_slot->fe = 0;
    g_esp_cur_slot->fc = 0;
    g_esp_cur_slot->f0 = 0;
}

void esp_cmd_acid_splash_settle(void) {
    extern s32 esp_spawn_deferred();
    extern f32 sndmgr_queue_sfx_3d();
    extern S_800ebb94 *g_esp_cur_slot;

    s32 sp10[3];
    sp10[0] = g_esp_cur_slot->unk34;
    sp10[1] = g_esp_cur_slot->unk36;
    sp10[2] = g_esp_cur_slot->unk38;
    sndmgr_queue_sfx_3d(0x03040001, sp10);
    g_esp_cur_slot->unk21 = 0xD;
    g_esp_cur_slot->unk20 = 2;
    esp_spawn_deferred(0x030F2800, 0, &k_gte_identity_mtx, &g_esp_cur_slot->unk34);
    g_esp_cur_slot->unk8 = g_esp_cur_slot->unk9 = 0;
    g_esp_cur_slot->unkE = 0;
    g_esp_cur_slot->unkC = 0;
    g_esp_cur_slot->unk18 = 0xB001;
    g_esp_cur_slot->unk0 = 0;
}

void esp_cmd_acid_proj_fly_check(void) {
    extern HitObj *wpn_check_radius_hit_players(s32 *, s32, s32);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern S_ebb94 *g_esp_cur_slot;

    s32 sp10[3];
    s32 v;
    HitObj *hit;

    sp10[0] = g_esp_cur_slot->f34;
    sp10[1] = g_esp_cur_slot->f36;
    sp10[2] = g_esp_cur_slot->f38;
    v = aot_get_water_height_at(g_esp_cur_slot->f34, g_esp_cur_slot->f38);
    if (v != 0 && v < g_esp_cur_slot->f36) {
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f02]();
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
            k_esp_cmd_dispatch_table[g_esp_cur_slot->f02]();
            return;
        }
        if (g_sca_query_hit_flags != 0) {
            if (v != g_esp_cur_slot->f14) {
                k_esp_cmd_dispatch_table[g_esp_cur_slot->f02]();
            } else {
                k_esp_cmd_dispatch_table[g_esp_cur_slot->f03]();
            }
        }
        g_esp_cur_slot->f14 = v;
    }
}

void esp_cmd_init_acid_floor_track(void) {
    extern s32 g_esp_cur_slot;

    esp_cmd_init_floor_tracker();
    (*(s8 *)((s8 *)(g_esp_cur_slot) + (1))) = 0x38;
    (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x46))) = (u16) (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x12)));
}

void esp_cmd_stretch_tall_narrow(void) {
    extern S_ebb94_u6 *g_esp_cur_slot;

    S_ebb94_u6 *p = g_esp_cur_slot;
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
    extern GlobalC76B0 g_game_state;
    extern S_ebb94_u7 *g_esp_cur_slot;

    s32 sp10[3];
    s32 pad[1];
    HitObj_u7 *hit;
    s32 y;
    (void)&pad;

    sp10[0] = g_esp_cur_slot->f34;
    sp10[1] = g_esp_cur_slot->f36;
    sp10[2] = g_esp_cur_slot->f38;
    hit = wpn_check_radius_hit_players(sp10, 0x258, 0x14);
    if (hit != NULL) {
        if (hit->f08 < 0x10U) {
            if (g_esp_cur_slot->f1E & 8) {
                g_game_state.f19D34 = 0x1518;
                g_game_state.f19D36 = 0x1E;
                g_game_state.f19CEF |= 0x80;
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(0xE, 0xB4, 0x3C, 0);
        } else if (g_esp_cur_slot->f1E & 8) {
            g_game_state.f2195F |= 1;
        }
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f02]();
        return;
    }
    y = aot_get_water_height_at(g_esp_cur_slot->f34, g_esp_cur_slot->f38);
    if (y != 0 && y < g_esp_cur_slot->f36) {
        esp_spawn_deferred(0x030F2800, 0, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f02]();
        return;
    }
    sp10[0] = g_esp_cur_slot->f34;
    sp10[1] = g_esp_cur_slot->f36 + 700;
    sp10[2] = g_esp_cur_slot->f38;
    y = sca_query_floor_ceil_y(sp10, 2, 0x2000, 0);
    if (y < sp10[1]) {
        esp_spawn_deferred(0x030F2800, 0, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f02]();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        if (y != g_esp_cur_slot->f14) {
            k_esp_cmd_dispatch_table[g_esp_cur_slot->f02]();
        } else {
            k_esp_cmd_dispatch_table[g_esp_cur_slot->f03]();
        }
    }
    g_esp_cur_slot->f14 = y;
}

void esp_cmd_acid_puddle_shrink(void) {
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern S_ebb94_u8 *g_esp_cur_slot;

    s32 sp10[3];
    s32 pad[1];
    s32 v;
    (void)&pad;

    v = aot_get_water_height_at(g_esp_cur_slot->f34, g_esp_cur_slot->f38);
    if (v != 0 && v < g_esp_cur_slot->f36) {
        g_esp_cur_slot->f09 = 0;
        g_esp_cur_slot->f0E = 0;
        g_esp_cur_slot->f36 = v;
    }
    sp10[0] = g_esp_cur_slot->f34;
    sp10[1] = g_esp_cur_slot->f36;
    sp10[2] = g_esp_cur_slot->f38;
    if (sca_query_floor_ceil_y(sp10, 2, 0x2000, 0) < sp10[1]) {
        g_esp_cur_slot->f09 = 0;
        g_esp_cur_slot->f0E = 0;
    }
    if (g_esp_cur_slot->f06 >= 0x1001U) {
        S_ebb94_u8 *p;
        s32 v4;
        s32 v6;
        g_esp_cur_slot->f00 = 0;
        g_esp_cur_slot->f01 = 0x39;
        p = g_esp_cur_slot;
        v4 = p->f04;
        v6 = p->f06;
        p->f04 = v4 + v4 / 10;
        p->f06 = v6 - (v6 * 300) / 1000;
    } else {
        S_ebb94_u8 *p = g_esp_cur_slot;
        s32 v3a = p->f3A;
        p->f04 = 0x1100;
        p->f06 = 0xA00;
        p->f3A = v3a + (v3a * 30) / 100;
        esp_cmd_acid_splash_settle();
    }
}

void esp_cmd_smoke_puff_lifecycle(void) {
    extern u8 actor_rand_u8(void);
    extern S_800ebb94_u9 *g_esp_cur_slot;

    switch (g_esp_cur_slot->f1B) {
    case 0:
        g_esp_cur_slot->f18 = g_esp_cur_slot->f0 = 0;
        break;
    case 1:
        if (g_esp_cur_slot->f42 != 0) {
            g_esp_cur_slot->f42--;
            g_esp_cur_slot->f4 = (g_esp_cur_slot->f4 * 880) / 1000;
            g_esp_cur_slot->f6 = (g_esp_cur_slot->f6 * 800) / 1000;
        } else {
            g_esp_cur_slot->f1B = 0;
        }
        break;
    case 2:
        if (g_esp_cur_slot->f42 != 0) {
            g_esp_cur_slot->f42--;
            g_esp_cur_slot->f4 = (g_esp_cur_slot->f4 * 1010) / 1000;
            g_esp_cur_slot->f6 = (g_esp_cur_slot->f6 * 1007) / 1000;
        } else {
            g_esp_cur_slot->f1B = 1;
            g_esp_cur_slot->f42 = (actor_rand_u8() & 1) + 2;
        }
        break;
    }
}

void esp_cmd_init_smoke_puff_timer(void) {
    extern s32 actor_rand_u8();
    extern s32 esp_cmd_next_keyframe_rand();
    extern s32 g_esp_cur_slot;

    esp_cmd_next_keyframe_rand();
    (*(s8 *)((s8 *)(g_esp_cur_slot) + (0x1B))) = 2;
    (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x42))) = (s16) ((actor_rand_u8() & 3) + 0xA);
}

void esp_cmd_grow_scale_step(void) {
    extern s32 g_esp_cur_slot;

    (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))) = (u16) ((*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))) + 0x87);
}

void esp_cmd_gas_hit_player_check(void) {
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern TargetObj *wpn_check_radius_hit_players(VECTOR_u12 *, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, VECTOR_u12 *);
    extern S_800ebb94_u12 *g_esp_cur_slot;

    VECTOR_u12 v;
    SVECTOR s = k_esp_gas_hit_box;
    TargetObj *p;

    if (g_esp_cur_slot->f21 >= 6) {
        v.vx = g_esp_cur_slot->f34;
        v.vy = g_esp_cur_slot->f36;
        v.vz = g_esp_cur_slot->f38;
        p = wpn_check_radius_hit_players(&v, 500, 5);
        if (p != NULL) {
            sndmgr_queue_sfx_3d(0x031D0001, &v);
            esp_spawn_deferred(0x030F2000, g_esp_cur_slot->f22, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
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
    extern S_ebb94_u13 *g_esp_cur_slot;
    extern S_ebda8 g_esp_slot_pool[];
    extern u8 g_gameloop_muzzle_flash_flag[1];

    SVECTOR_u13 pos;
    s32 pad[4];
    s32 i;
    S_ebda8 *p;
    u32 idx;

    g_gameloop_muzzle_flash_flag[0] = 1;
    pos.vx = g_esp_cur_slot->f2C;
    pos.vy = g_esp_cur_slot->f2E;
    pos.vz = g_esp_cur_slot->f30;
    i = 19;
    do {
        i--;
        idx = esp_spawn_deferred(0x06042000, g_esp_cur_slot->f22, &g_esp_cur_slot->f4C, &pos);
        if (idx < 0xFFU) {
            p = &g_esp_slot_pool[idx];
            p->f46 = (u8)(actor_rand_u8() % 50U) * 40 - 1000;
            p->f48 = (actor_rand_u8() & 2) ? 0x400 : 0xC00;
        } else {
            i = 0;
        }
        pos.vy += 432;
    } while (i != 0);
    g_esp_cur_slot->f18 = g_esp_cur_slot->f0 = g_esp_cur_slot->f1 = 0;
}

void esp_cmd_hide_on_wall_hit(void) {
    extern s32 sca_query_floor_ceil_y();
    extern s32 g_esp_cur_slot;

    s32 sp10[3];
    sp10[0] = (s32) (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x34)));
    sp10[1] = (s32) (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x36)));
    sp10[2] = (s32) (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x38)));
    sca_query_floor_ceil_y(sp10, 2, 0x80, 1);
    if (g_sca_query_hit_flags != 0) {
        (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x18))) = (u16) ((*(u16 *)((s8 *)(g_esp_cur_slot) + (0x18))) & 0xDFFF);
    }
}

void esp_cmd_stop_vertical_motion(void) {
    extern S3dd8c *g_esp_cur_slot;

    S3dd8c *p = g_esp_cur_slot;
    p->f09 = 0;
    p->f02 = 0;
    p->f0e = 0;
    p->f36 = p->f16;
    g_esp_cur_slot->f01 = 0;
    g_esp_cur_slot->f12 &= 0xFFFE;
}

void esp_cmd_periodic_drip_cycle(void) {
    extern u8 actor_rand_u8(void);
    extern S_ebb94_u16 *g_esp_cur_slot;

    if (g_esp_cur_slot->f3 != 0) {
        g_esp_cur_slot->f3--;
        if (g_esp_cur_slot->f3 == 0) {
            g_esp_cur_slot->f18 |= 0x2003;
            g_esp_cur_slot->f4 = g_esp_cur_slot->f6 = g_esp_cur_slot->f3A - (u8)(actor_rand_u8() % 10U) * 10;
        }
    } else if (g_esp_cur_slot->f21 == g_esp_cur_slot->f2) {
        g_esp_cur_slot->f21 = g_esp_cur_slot->fB;
        g_esp_cur_slot->f20 = ((S_70 *)((u32)g_esp_cur_slot->f70 + (u32)(g_esp_cur_slot->f21 << 3)))->f2;
        g_esp_cur_slot->f18 &= ~0x2003;
        g_esp_cur_slot->f3 = (actor_rand_u8() % 50U) + 50;
    }
}

void esp_cmd_check_player_y_stretch(void) {
    extern S_800c76b0 g_game_state;
    extern S_ebb94_u17 *g_esp_cur_slot;

    s32 pad[1];
    s32 v;

    if (g_game_state.f_19aac + g_game_state.f_19bb4 - 1000 < g_esp_cur_slot->f36) {
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f2]();
        return;
    }
    if (g_esp_cur_slot->f1B < 20) {
        g_esp_cur_slot->f4 += (g_esp_cur_slot->f4 * 38) / 1000;
        g_esp_cur_slot->f1B++;
    } else {
        u16 t = g_esp_cur_slot->f4;
        if (((u32)t << 1) & 1U) {
            g_esp_cur_slot->f4 = t;
            k_esp_cmd_dispatch_table[0]();
        }
    }
    v = g_esp_cur_slot->f6;
    g_esp_cur_slot->f6 = v + v / 200;
}

void esp_cmd_surface_splash_spawn(void) {
    extern u8 esp_spawn_deferred(s32, s32, void *, void *);
    extern s32 aot_get_water_height_at(s32, s32);
    extern S3dfe4Obj *g_esp_cur_slot;
    extern S3dfe4Item g_esp_slot_pool[];

    s32 y = aot_get_water_height_at(g_esp_cur_slot->f34, g_esp_cur_slot->f38);
    s32 idx;

    if (g_esp_cur_slot->f36 < y) {
        S3dfe4Obj *p = g_esp_cur_slot;
        p->f01 = 0;
        p->f00 = 0;
        p->f18 = 0;
        idx = esp_spawn_deferred(((g_esp_cur_slot->f3a * 0x8C) / 100) | 0x0F010000, g_esp_cur_slot->f22, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        if (idx < 0xFF) {
            g_esp_slot_pool[idx].f02 = 3;
        }
    }
}

#define SET_ANIM(id) \
    g_esp_cur_slot->f21 = (id); \
    _t70 = (Anim3e0b4 *)g_esp_cur_slot->f70; \
    _t70 += g_esp_cur_slot->f21; \
    g_esp_cur_slot->f20 = _t70->f2;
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
    extern Ent3e0b4 *g_esp_cur_slot;

    VECTOR_u19 vec;
    s32 y;
    Anim3e0b4 *_t70;

    if (g_esp_cur_slot->f21 == 10) {
        SET_ANIM(6);
    }
    if (col_point_vs_actors(&g_esp_cur_slot->f34, 150, 1 << (s16)(g_esp_cur_slot->f36 / -1800)) != 0) {
        if (y == 2) {
            pad_rumble_add_ramp(4, 120, 20, 0);
        }
        SET_ANIM(11);
        {
            Ent3e0b4 *p = g_esp_cur_slot;
            p->f1 = 0;
            p->f0 = 0;
            p->f6 = 0x1000;
        }
        g_esp_cur_slot->fE = 0;
        g_esp_cur_slot->f9 = 0;
        {
            u32 a = (g_esp_cur_slot->f3A + ((actor_rand_u8() & 7) << 7)) | 0x1A000000;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, sub_s16(g_esp_cur_slot->f22, (u8)((u8)r % 10) * 12 - 624), &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        }
        {
            u32 a = (g_esp_cur_slot->f3A + ((actor_rand_u8() & 7) << 7)) | 0x1A000000;
            u32 r = actor_rand_u8();
            esp_spawn_deferred(a, add_s16(g_esp_cur_slot->f22, (u8)((u8)r % 10) * 12 + 3472), &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        }
    } else {
        g_esp_cur_slot->f6 += 120;
        y = aot_get_water_height_at(g_esp_cur_slot->f34, g_esp_cur_slot->f38);
        if (y != 0 && y < g_esp_cur_slot->f36) {
            SET_ANIM(11);
            {
                Ent3e0b4 *p = g_esp_cur_slot;
                p->f1 = 0;
                p->f0 = 0;
                p->f6 = 0x1000;
            }
            g_esp_cur_slot->fE = 0;
            g_esp_cur_slot->f9 = 0;
        }
        vec.vx = g_esp_cur_slot->f34;
        vec.vy = g_esp_cur_slot->f36;
        vec.vz = g_esp_cur_slot->f38;
        y = sca_query_floor_ceil_y(&vec, 2, 0x2000, 1);
        if (y < g_esp_cur_slot->f36) {
            SET_ANIM(8);
            {
                Ent3e0b4 *p = g_esp_cur_slot;
                p->f1 = 0;
                p->f0 = 0;
            }
            g_esp_cur_slot->fE = 0;
            g_esp_cur_slot->f9 = 0;
            g_esp_cur_slot->f36 = y;
        }
    }
}

static inline u32 bit_or(u32 a, u32 b) { return a | b; }

void esp_cmd_continuous_blood_spray(void) {
    extern u8 actor_rand_u8(void);
    extern void esp_spawn_deferred(u32, s32, s32, void *);
    extern Obj3E3F4 *g_esp_cur_slot;

    u8 s4 = g_esp_cur_slot->f_0x1E & 0xF8;
    Obj3E3F4 *p;
    u32 id;

    switch (g_esp_cur_slot->f_0x2) {
    case 0:
        g_esp_cur_slot->f_0x18 = 0x8002;
        g_esp_cur_slot->f_0x2 = 1;
        g_esp_cur_slot->f_0x3 = 0x5A;
    case 1:
        p = g_esp_cur_slot;
        if (p->f_0x3 != 0) {
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, g_esp_cur_slot->f_0x3A | 0x26000000), (s16)(g_esp_cur_slot->f_0x22 + ((u8)(actor_rand_u8() % 30U)) * 0x190), g_esp_cur_slot->f_0x6C, &g_esp_cur_slot->f_0x2C);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, g_esp_cur_slot->f_0x3A | 0x26000000), (s16)(g_esp_cur_slot->f_0x22 + ((u8)(actor_rand_u8() % 30U)) * 0x190), g_esp_cur_slot->f_0x6C, &g_esp_cur_slot->f_0x2C);
            esp_spawn_deferred(bit_or((((u8)(actor_rand_u8() % 3U)) + s4) << 16, g_esp_cur_slot->f_0x3A | 0x26000000), (s16)(g_esp_cur_slot->f_0x22 + ((u8)(actor_rand_u8() % 30U)) * 0x190), g_esp_cur_slot->f_0x6C, &g_esp_cur_slot->f_0x2C);
            if (g_esp_cur_slot->f_0x3 < 0x41) {
                g_esp_cur_slot->f_0x3A = (g_esp_cur_slot->f_0x3A * 955) / 1000;
            }
            g_esp_cur_slot->f_0x3--;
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
    extern G800c76b0 g_game_state;
    extern ObjEbb94_u21 *g_esp_cur_slot;
    extern u8 g_gameloop_muzzle_flash_flag;

    VECTOR pos;
    Unaligned8 buf = k_esp_flamethrower_hitbox;
    s32 hit;
    s32 y;

    g_gameloop_muzzle_flash_flag = 1;
    g_esp_cur_slot->f02--;
    if (g_esp_cur_slot->f02 == 0) {
        g_esp_cur_slot->f09 = -10;
    }
    if (g_esp_cur_slot->f03 != 0) {
        if (g_esp_cur_slot->f02 == 3) {
            esp_spawn_deferred(0x040C2000, 0, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
            if (hit == 2) {
                esp_spawn_deferred(((((u8)actor_rand_u8() % 5U) & 0xFF) * 100 + 0x2100) | 0x05060000, 0, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
            }
        }
        return;
    }
    pos.x = g_esp_cur_slot->f34;
    pos.y = g_esp_cur_slot->f36;
    pos.z = g_esp_cur_slot->f38;
    hit = 0;
    y = aot_get_water_height_at(g_esp_cur_slot->f34, g_esp_cur_slot->f34);
    if (y != 0 && y < g_esp_cur_slot->f36) {
        g_esp_cur_slot->f3A = (g_esp_cur_slot->f3A * 65) / 100;
        esp_spawn_deferred(0x030F2000, hit, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        hit = 3;
    }
    if (wpn_check_box_hit_enemies(&pos, g_esp_cur_slot->f22, &buf, 0x20010) != 0) {
        g_game_state.f19A4C = g_esp_cur_slot->f34;
        g_game_state.f19A50 = g_esp_cur_slot->f36;
        g_game_state.f19A54 = g_esp_cur_slot->f38;
        hit = 2;
    }
    if (sca_query_floor_ceil_y(&pos, 2, 0x2000, 0) < pos.y) {
        hit = 1;
    }
    if (g_sca_query_hit_flags != 0) {
        g_esp_cur_slot->f3A = (g_esp_cur_slot->f3A * 70) / 100;
        hit = 1;
    }
    if (hit != 0) {
        g_esp_cur_slot->f08 = g_esp_cur_slot->f0C = 0;
        g_esp_cur_slot->f09 = 0;
        g_esp_cur_slot->f21 = 12;
        { u8 *t = (u8 *)g_esp_cur_slot->f70 + (g_esp_cur_slot->f21 << 3); g_esp_cur_slot->f20 = t[2]; }
        g_esp_cur_slot->f0E = 20;
        g_esp_cur_slot->f02 = 6;
        g_esp_cur_slot->f03 = 1;
    }
}

void esp_cmd_water_stream_prewarm(void) {
    extern u32 esp_spawn_deferred(u32, s32, void *, void *);
    extern void esp_cmd_next_keyframe(void);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern s32 aot_get_water_height_at(s32, s32);
    extern Struct7C *g_esp_cur_slot;
    extern Struct7C g_esp_slot_pool[];

    s32 sp10[3];
    Struct7C *saved;
    s32 i;
    s32 j;
    u32 idx;
    s32 h1;
    s32 h2;

    esp_cmd_next_keyframe();
    saved = g_esp_cur_slot;
    i = 1;
    do {
        i++;
        if (!(i & 3)) {
            idx = esp_spawn_deferred(saved->f3A | 0x1C020000, saved->f22, &k_gte_identity_mtx, saved->f2C) & 0xFF;
            if (idx < 0xFF) {
                g_esp_cur_slot = &g_esp_slot_pool[idx];
                j = i;
                do {
                    esp_step_active_slot(1);
                    g_esp_cur_slot->f12 = 0;
                    j--;
                } while (j != 0);
                g_esp_cur_slot->f18 = 0xB003;
                g_esp_cur_slot->f12 = 6;
                g_esp_cur_slot->f00 = 0;
                g_esp_cur_slot->f01 = 0x44;
                sp10[0] = g_esp_cur_slot->f34;
                sp10[1] = g_esp_cur_slot->f36;
                sp10[2] = g_esp_cur_slot->f38;
                h1 = aot_get_water_height_at(g_esp_cur_slot->f34, g_esp_cur_slot->f38);
                h2 = sca_query_floor_ceil_y(sp10, 2, 0x2000, 1);
                if (h1 != 0) {
                    if (h1 < g_esp_cur_slot->f36) {
                        Struct7C *p;
                        g_esp_cur_slot->f21 = 10;
                        p = g_esp_cur_slot;
                        p->f01 = 0;
                        p->f00 = 0;
                        p->f06 = 0x1000;
                        g_esp_cur_slot->f0E = 0;
                        g_esp_cur_slot->f09 = 0;
                        i = 0;
                    }
                } else {
                    if (h2 < g_esp_cur_slot->f36) {
                        Struct7C *p;
                        g_esp_cur_slot->f21 = 10;
                        p = g_esp_cur_slot;
                        p->f01 = 0;
                        p->f00 = 0;
                        p->f06 = 0x1000;
                        g_esp_cur_slot->f0E = 0;
                        g_esp_cur_slot->f09 = 0;
                        i = 0;
                    }
                }
            } else {
                i = 0;
            }
        }
    } while (i != 0);
    g_esp_cur_slot = saved;
    saved->f00 = 0x55;
    saved->f18 = 0x8000;
    g_esp_cur_slot->f01 = 0;
}

void esp_cmd_jitter_scale_and_rot(void) {
    extern u8 actor_rand_u8(void);
    extern void esp_cmd_next_keyframe(void);
    extern S_800ebb94_u23 *g_esp_cur_slot;

    esp_cmd_next_keyframe();
    g_esp_cur_slot->f4 += (u8)(actor_rand_u8() % 5) << 9;
    g_esp_cur_slot->f21 += actor_rand_u8() & 1;
    g_esp_cur_slot->f20 = *(u8 *)(g_esp_cur_slot->f70 + (g_esp_cur_slot->f21 << 3) + 2);
    g_esp_cur_slot->f44 = g_esp_cur_slot->f12 + (u8)(actor_rand_u8() % 5) * 3;
    g_esp_cur_slot->f46 = g_esp_cur_slot->f14 + (u8)(actor_rand_u8() % 5) * 3;
    g_esp_cur_slot->f2 = 4;
}

void esp_cmd_slow_down_at_frame(void) {
    extern S_800ebb94_u24 *g_esp_cur_slot;

    if (g_esp_cur_slot->f21 == g_esp_cur_slot->f2) {
        S_800ebb94_u24 *p;
        g_esp_cur_slot->f9 = -1;
        g_esp_cur_slot->f8 = -3;
        p = g_esp_cur_slot;
        p->f0 = 0;
        p->fC /= 2;
    }
}

void esp_cmd_radial_splash_burst_10(void) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_deferred(u32, s16, s32, void *);
    extern S_ebb94_u25 *g_esp_cur_slot;

    s32 i = 10;
    u32 flags;
    S_ebb94_u25 *p;

    flags = (g_esp_cur_slot->f1e & 0xF8) << 16;
    do {
        u8 r;
        S_ebb94_u25 *q;
        u32 a0;
        i--;
        p = g_esp_cur_slot;
        do {
        } while (0);
        r = (actor_rand_u8() & 0xFF) % 30U;
        q = g_esp_cur_slot;
        a0 = q->f3a | 0x1A000000;
        esp_spawn_deferred(
            flags | a0,
            q->f22 + (s16)(r * 400),
            q->f6c,
            &q->f2c
        );
    } while (i != 0);
    p = g_esp_cur_slot;
    p->f01 = 0;
    p->f00 = 0;
    p->f18 = 0;
}

void esp_cmd_room_flag_steam_jet(void) {
    extern u8 esp_spawn_deferred(u32, s16, s32, void *);
    extern S_eff *g_esp_cur_slot;
    extern S_eff g_esp_slot_pool[];

    u32 id;
    S_eff *e;

    if (bitflag_test(&g_common_flags, 0x76) != 0) {
        if (++g_esp_cur_slot->f14 >= 0x5B) {
            S_eff *p = g_esp_cur_slot;
            p->f1 = 0;
            p->f0 = 0;
            p->f18 = 0;
        } else if ((u16)(g_esp_cur_slot->f12 % 5) == 0) {
            g_esp_cur_slot->f4 = (g_esp_cur_slot->f4 * 80) / 100;
            id = esp_spawn_deferred((g_esp_cur_slot->f1C << 24) | 0x10000 | g_esp_cur_slot->f3A, g_esp_cur_slot->f22, g_esp_cur_slot->f6C, &g_esp_cur_slot->f2C);
            if (id < 0xFF) {
                e = (S_eff *)((u32)(id * sizeof(S_eff)) + (u32)g_esp_slot_pool);
                e->f18 = 0xB803;
                e->f4 = g_esp_cur_slot->f4;
            }
        }
    } else {
        g_esp_cur_slot->f18 = 0x8000;
        if ((u16)(g_esp_cur_slot->f12 % 5) == 0) {
            u32 id2 = esp_spawn_deferred((g_esp_cur_slot->f1C << 24) | 0x10000 | g_esp_cur_slot->f3A, g_esp_cur_slot->f22, g_esp_cur_slot->f6C, &g_esp_cur_slot->f2C);
            if (id2 < 0xFF) {
                e = (S_eff *)((u32)(id2 * sizeof(S_eff)) + (u32)g_esp_slot_pool);
                e->f18 = 0xB803;
            }
        }
    }
    g_esp_cur_slot->f12++;
}

void esp_cmd_poison_aura_hit_check(void) {
    extern void esp_spawn_deferred(s32, s32, void *, s16 *);
    extern u8 *wpn_check_radius_hit_players(s32 *, s32, s32);
    extern S3efbcG g_game_state;
    extern S3efbcObj *g_esp_cur_slot;

    s32 sp10[3];
    u8 *p;

    sp10[0] = g_esp_cur_slot->f34[0];
    sp10[1] = g_esp_cur_slot->f34[1];
    sp10[2] = g_esp_cur_slot->f34[2];
    p = wpn_check_radius_hit_players(sp10, 0x12C, 5);
    if (p != NULL) {
        if (p[8] < 0x10U) {
            g_game_state.f19d34 = 0x1518;
            g_game_state.f19d36 = 0x1E;
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(0xE, 0xB4, 0x3C, 0);
        } else {
            g_game_state.f2195f |= 1;
        }
        esp_spawn_deferred(0x030F2000, g_esp_cur_slot->f22, &k_gte_identity_mtx, g_esp_cur_slot->f34);
    }
}

void esp_cmd_tiered_splash_burst_6(void) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_deferred(s32, s16, void *, s16 *);
    extern S3f0a0 *g_esp_cur_slot;

    s16 pos[4];
    u32 base_hi;
    s32 off;

    base_hi = g_esp_cur_slot->f1E & 0xF8;
    pos[0] = g_esp_cur_slot->f2C;
    pos[1] = g_esp_cur_slot->f2E;
    pos[2] = g_esp_cur_slot->f30;

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p;
        s32 q;
        base_hi <<= 16;
        p = (((s32)(g_esp_cur_slot->f3A * 60) / 100) + r) | 0x1A000000;
        q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - 0x270;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->f22 - off), g_esp_cur_slot->f6C, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(g_esp_cur_slot->f3A * 60) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + 0xD90;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->f22 + off), g_esp_cur_slot->f6C, pos);
    }

    {
        s32 tmp = g_esp_cur_slot->f3A;
        pos[1] += tmp / 15;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(g_esp_cur_slot->f3A * 80) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - 0x270;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->f22 - off), g_esp_cur_slot->f6C, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (((s32)(g_esp_cur_slot->f3A * 80) / 100) + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + 0xD90;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->f22 + off), g_esp_cur_slot->f6C, pos);
    }

    {
        s32 tmp = g_esp_cur_slot->f3A;
        pos[1] += tmp / 15;
    }

    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (g_esp_cur_slot->f3A + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) - 0x270;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->f22 - off), g_esp_cur_slot->f6C, pos);
    }
    {
        s32 r = (actor_rand_u8() & 7) << 7;
        s32 p = (g_esp_cur_slot->f3A + r) | 0x1A000000;
        s32 q = base_hi | p;
        off = ((u8)((u8)actor_rand_u8() % 10U) * 12) + 0xD90;
        esp_spawn_deferred(q, (s16)(g_esp_cur_slot->f22 + off), g_esp_cur_slot->f6C, pos);
    }

    {
        S3f0a0 *obj = g_esp_cur_slot;
        obj->f1 = 0;
        obj->f0 = 0;
        obj->f18 = 0;
    }
}

void esp_cmd_rand_keyframe_scale_vel(void) {
    extern void esp_cmd_next_keyframe_rand(void);
    extern S3f4fc *g_esp_cur_slot;

    esp_cmd_next_keyframe_rand();
    g_esp_cur_slot->f8 = (g_esp_cur_slot->f8 * g_esp_cur_slot->f3a) / 3000;
    g_esp_cur_slot->f9 = (g_esp_cur_slot->f9 * g_esp_cur_slot->f3a) / 3000;
    g_esp_cur_slot->fa = (g_esp_cur_slot->fa * g_esp_cur_slot->f3a) / 3000;
    g_esp_cur_slot->fc = (g_esp_cur_slot->fc * g_esp_cur_slot->f3a) / 3000;
    g_esp_cur_slot->fe = (g_esp_cur_slot->fe * g_esp_cur_slot->f3a) / 3000;
    g_esp_cur_slot->f10 = (g_esp_cur_slot->f10 * g_esp_cur_slot->f3a) / 3000;
}

void esp_cmd_moth_dust_hit_check(void) {
    extern void esp_spawn_deferred(u32, s32, void *, SVECTOR_u30 *);
    extern HitObj_u30 *wpn_check_radius_hit_players(VECTOR_u30 *, s32, s32);
    extern void sndmgr_queue_sfx_3d(u32, VECTOR_u30 *);
    extern Struct7C_u30 *g_esp_cur_slot;

    VECTOR_u30 vec;
    SVECTOR_u30 sv;
    HitObj_u30 *hit;

    if (g_esp_cur_slot->f1B == 3) {
        g_esp_cur_slot->f04 = (g_esp_cur_slot->f04 * 93) / 100;
        g_esp_cur_slot->f06 = (g_esp_cur_slot->f06 * 98) / 100;
        return;
    }
    g_esp_cur_slot->f04 = (g_esp_cur_slot->f04 * 103) / 100;
    vec.vx = g_esp_cur_slot->f3C;
    vec.vy = g_esp_cur_slot->f3E;
    vec.vz = g_esp_cur_slot->f40;
    hit = wpn_check_radius_hit_players(&vec, 600, 5);
    if (hit != NULL) {
        if (g_esp_cur_slot->f1B == 0) {
            g_esp_cur_slot->f1B |= 0x80;
            vec.vx = g_esp_cur_slot->f34;
            vec.vy = g_esp_cur_slot->f36;
            vec.vz = g_esp_cur_slot->f38;
            sndmgr_queue_sfx_3d(0x031D0001, &vec);
            sv.vx = (s16)vec.vx - hit->f2A;
            sv.vy = (s16)vec.vy - hit->f2E;
            sv.vz = (s16)vec.vz - hit->f32;
            esp_spawn_deferred(0x030F1000, 0, hit->f14, &sv);
        }
        {
            Struct7C_u30 *p = g_esp_cur_slot;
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
    extern S_ebb94_u31 *g_esp_cur_slot;

    VECTOR_u31 v1;
    VECTOR_u31 v2;

    g_esp_cur_slot->f4 = 0x1000;
    g_esp_cur_slot->f6 = 0x1000;
    g_esp_cur_slot->f21 = 10;
    g_esp_cur_slot->f20 = ((S_70 *)((u32)g_esp_cur_slot->f70 + (u32)(g_esp_cur_slot->f21 << 3)))->f2;
    g_esp_cur_slot->fC = g_esp_cur_slot->f8 = 0;
    g_esp_cur_slot->fE = g_esp_cur_slot->f9 = 0;
    g_esp_cur_slot->f1 = 0;
    switch (g_esp_cur_slot->f1B & 0x7F) {
    case 0:
        g_esp_cur_slot->f1B = 3;
        g_esp_cur_slot->f48 = 0;
        if (!(g_esp_cur_slot->f1B & 0x80)) {
            v1.vx = g_esp_cur_slot->f34;
            v1.vy = g_esp_cur_slot->f36;
            v1.vz = g_esp_cur_slot->f38;
            v2.vx = g_esp_cur_slot->f24;
            v2.vy = g_esp_cur_slot->f26;
            v2.vz = g_esp_cur_slot->f28;
            sndmgr_queue_sfx_3d(0x031D0001, &v1);
            esp_spawn_deferred(0x04091800, g_esp_cur_slot->f22, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
        }
        break;
    case 1:
        g_esp_cur_slot->f1B = 3;
        g_esp_cur_slot->f44 = 0x400;
        g_esp_cur_slot->f46 = 0x800;
        g_esp_cur_slot->f48 = 0;
        break;
    case 2:
        g_esp_cur_slot->f1B = 3;
        g_esp_cur_slot->f44 = 0xC00;
        g_esp_cur_slot->f46 = 0x800;
        g_esp_cur_slot->f48 = 0;
        break;
    }
}

void esp_cmd_spawn_dual_wing_dust(void) {
    extern s32 esp_spawn_deferred();
    extern s32 esp_cmd_next_keyframe();
    extern s32 g_esp_cur_slot;
    extern s32 g_esp_slot_pool;

    u32 temp_a0;
    u32 temp_a0_2;
    void *temp_v1;
    void *temp_v1_2;

    esp_cmd_next_keyframe();
    (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x46))) = 0x800;
    (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x48))) = 0x82;
    temp_a0 = esp_spawn_deferred(((*(u8 *)((s8 *)(g_esp_cur_slot) + (0x1C))) << 0x18) | ((*(u8 *)((s8 *)(g_esp_cur_slot) + (0x1E))) << 0x10) | (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))), (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x22))), (*(s32 *)((s8 *)(g_esp_cur_slot) + (0x6C))), g_esp_cur_slot + 0x2C) & 0xFF;
    if (temp_a0 < 0xFFU) {
        temp_v1 = (s32 *)((unsigned char *)&g_esp_slot_pool + (temp_a0 * 0x7C));
        (*(s8 *)(temp_v1)) = 1;
        (*(s8 *)((s8 *)(temp_v1) + (0x1B))) = 1;
        (*(s16 *)((s8 *)(temp_v1) + (0x44))) = 0x400;
        (*(s16 *)((s8 *)(temp_v1) + (0x46))) = 0x768;
        (*(s16 *)((s8 *)(temp_v1) + (0x48))) = 0xFC4;
    }
    temp_a0_2 = esp_spawn_deferred(((*(u8 *)((s8 *)(g_esp_cur_slot) + (0x1C))) << 0x18) | ((*(u8 *)((s8 *)(g_esp_cur_slot) + (0x1E))) << 0x10) | (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))), (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x22))), (*(s32 *)((s8 *)(g_esp_cur_slot) + (0x6C))), g_esp_cur_slot + 0x2C) & 0xFF;
    if (temp_a0_2 < 0xFFU) {
        temp_v1_2 = (s32 *)((unsigned char *)&g_esp_slot_pool + (temp_a0_2 * 0x7C));
        (*(s8 *)(temp_v1_2)) = 1;
        (*(s8 *)((s8 *)(temp_v1_2) + (0x1B))) = 2;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x44))) = 0xC00;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x46))) = 0x898;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x48))) = 0xFC4;
    }
}
