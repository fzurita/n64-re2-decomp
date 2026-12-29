/* Merged Pure-C TU: ovl01/game/ovl01_mod_105 (32 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 b[8];
} U8x8;
typedef struct {
    u8 pad_0[2];
    u8 f_0x2;
    u8 f_0x3;
    u8 pad_4[4];
    u8 f_0x8;
    u8 f_0x9;
    u8 f_0xA;
    u8 f_0xB;
    s16 f_0xC;
    s16 f_0xE;
    s16 f_0x10;
    u8 pad_12[2];
    s32 f_0x14;
    u16 f_0x18;
    u8 pad_1A;
    s8 f_0x1B;
    u8 pad_1C[6];
    s16 f_0x22;
    s16 f_0x24;
    s16 f_0x26;
    s16 f_0x28;
    u8 pad_2A[0xA];
    s16 f_0x34;
    s16 f_0x36;
    s16 f_0x38;
} Obj3AA3C;
typedef struct {
    u8 pad_0[0x19A4C];
    s32 f_0x19A4C;
    s32 f_0x19A50;
    s32 f_0x19A54;
} SysC76B0;
typedef struct {
    u8 pad0[0x19C2A];
    u16 f_19c2a;
} S_800c76b0;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[4];
} S_70;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[9];
    u8 fB;
    u8 padC[0xC];
    u16 f18;
    u8 pad1A;
    u8 f1B;
    u8 pad1C[4];
    u8 f20;
    u8 f21;
    u8 pad22[8];
    u16 f2A;
    u8 pad2C[0x44];
    S_70 *f70;
} S_ebb94;
typedef struct {
    s8 f00;
    u8 pad01[3];
    u16 f04;
    u16 f06;
    u8 pad08[0xE];
    u16 f16;
    s16 f18;
    u8 pad1A[1];
    s8 f1B;
    u8 pad1C[0x26];
    s16 f42;
    u8 pad44[6];
    s16 f4A;
} Struct7C;
typedef struct M2cAutoStruct_func_8003b14c_var_v0 { s8 f_0x0; u8 pad_0[0x17]; s16 f_0x18; } M2cAutoStruct_func_8003b14c_var_v0;
typedef struct GlobalStruct_D_800ebb94 { u8 pad_0[0x1]; u8 f_0x1; u8 f_0x2; u8 f_0x3; u16 f_0x4; u16 f_0x6; s8 f_0x8; s8 f_0x9; s8 f_0xA; u8 f_0xB; s16 f_0xC; s16 f_0xE; s16 f_0x10; u16 f_0x12; u8 pad_1[0x2]; u16 f_0x16; u16 f_0x18; u8 pad_2[0x1]; s8 f_0x1B; u8 pad_3[0x2]; u8 f_0x1E; u8 f_0x1F; u8 f_0x20; u8 f_0x21; s16 f_0x22; u8 pad_4[0x6]; u16 f_0x2A; u16 f_0x2C; u16 f_0x2E; u16 f_0x30; u8 pad_5[0x2]; s16 f_0x34; s16 f_0x36; s16 f_0x38; u16 f_0x3A; u8 pad_6[0x6]; s16 f_0x42; u8 pad_7[0x2]; u16 f_0x46; u16 f_0x48; s16 f_0x4A; u8 pad_8[0x14]; s32 f_0x60; s32 f_0x64; u8 pad_9[0x4]; s32 f_0x6C; s32 f_0x70; u8 pad_A[0x4]; s32 f_0x78; } GlobalStruct_D_800ebb94;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u16 f04;
    u16 f06;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u16 f0C;
    u16 f0E;
    u16 f10;
    u16 f12;
    s32 f14;
    u16 f18;
    u8 pad1A[8];
    s16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u8 pad2A[0xA];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
} Obj3b2dc;
typedef struct {
    u8 pad0[0x19A4C];
    s32 f19A4C;
    s32 f19A50;
    s32 f19A54;
} Global3b2dc;
typedef struct {
    s8 unk0;
    u8 pad1[0x17];
    s16 unk18;
    u8 pad1A[0x1A];
    s16 unk34;
    s16 unk36;
    s16 unk38;
} S_800ebb94;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[5];
} S_70_u12;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x12];
    s32 f14;
    u16 f18;
    u8 pad1A;
    s8 f1B;
    u8 pad1C[4];
    u8 f20;
    u8 f21;
    u8 pad22[8];
    u16 f2A;
    u8 pad2C[8];
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[8];
    s16 f42;
    u8 pad44[0x2C];
    S_70_u12 *f70;
} S_ebb94_u12;
typedef struct {
    s8 f0;
    u8 pad1;
    u8 f2;
    u8 f3;
    u8 pad4[4];
    s8 f8;
    u8 pad9[3];
    s16 fC;
    u8 padE[6];
    s32 f14;
    s16 f18;
    u8 pad1A[0x1A];
    s16 f34;
    s16 f36;
    s16 f38;
} S_ebb94_u13;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 pad4[4];
    s8 f8;
    u8 pad9[3];
    s16 fC;
    u8 padE[0x14];
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
} S_800ebb94_u14;
typedef struct {
    u8 pad0[0x4A];
    s16 f4A;
    u8 pad4C[0x30];
} S_800ebda8;
typedef struct {
    u8 pad0[0x1B];
    s8 f1b;
    u8 pad1[2];
    u8 f1e;
    u8 pad2[0x42 - 0x1F];
    s16 f42;
} S3ba1c;
typedef struct {
    u8 pad0[1];
    s8 f1;
    u8 pad2[0x19];
    s8 f1B;
    u8 pad1C[6];
    s16 f22;
    u8 pad24[8];
    u8 f2C[0xE];
    u16 f3A;
    u8 pad3C[6];
    s16 f42;
    u8 pad44[0x28];
    s32 f6C;
    u8 pad70[0xC];
} Obj7C;
typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 pad03;
    u16 f04;
    u16 f06;
    u8 pad08[0x13];
    s8 f1B;
    u8 pad1C[2];
    u8 f1E;
    u8 pad1F[0x15];
    s16 f34;
    s16 f36;
    s16 f38;
} S_ebb94_u17;
typedef struct {
    u8 pad0[8];
    u8 f08;
} HitObj;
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
    u8 pad0[3]; u8 f3; u8 pad4[0x14]; u16 f18; u8 pad1A[6]; u8 f20; u8 f21; u8 pad22[0x4E]; u8 *f70;
} S_800ebb94_u18;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
    s16 fE;
    s16 f10;
    u16 f12;
    u8 pad14[0x2E];
    s16 f42;
    u8 pad44[6];
    s16 f4A;
} S_800ebb94_u19;
typedef struct {
    s8 f0;
    u8 pad[0x17];
    s16 f18;
} S_3bfb4;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    s16 f0E;
    s16 f10;
    u8 pad12[0x34 - 0x12];
    s32 f34;
    u16 f38;
    u16 pad3A;
    s32 f3C;
    u16 f40;
    union {
        s16 f42;
        struct {
            s8 pad42;
            s8 f43;
        } b;
    } u42;
    u8 pad44[6];
    s16 f4A;
} S_ebb94_u21;
typedef struct {
    u8 pad[2];
    u8 f2;
    u8 pad3[5];
} Elem70;
typedef struct {
    s32 f0;
    u8 pad4[4];
    s8 f8;
    s8 f9;
    u8 padA[2];
    s16 fC;
    s16 fE;
    u8 pad10[8];
    u16 f18;
    u8 pad1A[6];
    u8 f20;
    u8 f21;
    u8 pad22[0x4E];
    Elem70 *f70;
} S_800ebb94_u22;
typedef struct {
    u8 pad0[3];
    s8 f3;
    u8 pad4[4];
    s8 f8;
    u8 pad9[3];
    s16 fc;
} S_3c170;
typedef struct {
    u8 v[8];
} S8_3c1d8;
typedef struct {
    u8 pad0[0x22];
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
} S_800ebb94_u25;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[5];
} Sub3c3c0;
typedef struct {
    s8 f0;
    s8 f1;
    u8 pad2[0x14];
    u16 f16;
    u16 f18;
    u8 pad1A[6];
    u8 f20;
    u8 f21;
    u8 pad22[0x14];
    u16 f36;
    u8 pad38[0x38];
    Sub3c3c0 *f70;
} Unk3c3c0;
typedef struct {
    s32 vx, vy, vz;
} VECTOR_u29;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[9];
    s16 fC;
    s16 fE;
    s16 f10;
    u16 f12;
    u8 pad14[0x20];
    s16 f34;
    s16 f36;
    s16 f38;
} S_800ebb94_u29;
typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    u8 pad3[5];
    s8 f8;
    s8 f9;
    u8 padA[2];
    s16 fC;
    s16 fE;
    u8 pad10[2];
    u16 f12;
    u8 pad14[0x2E];
    s16 f42;
} S_ebb94_u31;

extern const U8x8 k_esp_grenade_fly_hitbox;
extern s32 k_gte_identity_mtx;
extern s32 g_sca_query_hit_flags;
extern S8_3c1d8 k_esp_flame_pool_hitbox;

extern void esp_update_world_pos(void);
extern s32 aot_get_water_height_at(s32, s32);
extern void esp_cmd_next_keyframe_rand(void);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern HitObj *wpn_check_radius_hit_players(s32 *, s32, s32);
extern void esp_cmd_stop_flame_pool_hit(void);
void esp_cmd_flame_pool_damage(void);

void esp_cmd_grenade_fly_check(void) {
    extern void esp_spawn_deferred(u32, s32, void *, void *);
    extern void esp_emit_dynamic_light(u8, u8, u8);
    extern s32 wpn_check_box_hit_enemies(s32 *, s32, void *, s32);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern SysC76B0 g_game_state;
    extern void (*k_esp_cmd_dispatch_table[])(s8);
    extern Obj3AA3C *g_esp_cur_slot;

    s32 sp10[3];
    U8x8 sp20 = k_esp_grenade_fly_hitbox;
    s32 h;
    s32 hit;

    h = aot_get_water_height_at(g_esp_cur_slot->f_0x34, g_esp_cur_slot->f_0x38);
    if (h != 0) {
        do { if (h < g_esp_cur_slot->f_0x36) goto hit_top; } while (0);
    }
    goto do_else;
hit_top:
    {
        g_esp_cur_slot->f_0x36 += 500;
        esp_spawn_deferred(0x1A051C00, g_esp_cur_slot->f_0x22, &k_gte_identity_mtx, &g_esp_cur_slot->f_0x34);
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f_0x2 + g_esp_cur_slot->f_0x1B](g_esp_cur_slot->f_0x1B);
    } return;
do_else:
    {
    g_esp_cur_slot->f_0xB--;
    sp10[0] = g_esp_cur_slot->f_0x34;
    sp10[1] = g_esp_cur_slot->f_0x36;
    sp10[2] = g_esp_cur_slot->f_0x38;
    esp_emit_dynamic_light(0xA0, 0x82, 0x3C);
    g_esp_cur_slot->f_0x14 = sca_query_floor_ceil_y(sp10, 2, 0x2000, 0) - 10;
    sp10[1] += 1000;
    hit = wpn_check_box_hit_enemies(sp10, g_esp_cur_slot->f_0x22, &sp20, g_esp_cur_slot->f_0x1B + 0x30009);
    sp10[1] -= 2000;
    hit += wpn_check_box_hit_enemies(sp10, g_esp_cur_slot->f_0x22, &sp20, g_esp_cur_slot->f_0x1B + 0x30009);
    if (hit != 0 || g_esp_cur_slot->f_0xB == 0) {
        g_esp_cur_slot->f_0x18 |= 0x80;
        g_game_state.f_0x19A4C = g_esp_cur_slot->f_0x34;
        g_game_state.f_0x19A50 = g_esp_cur_slot->f_0x36;
        g_game_state.f_0x19A54 = g_esp_cur_slot->f_0x38;
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f_0x2 + g_esp_cur_slot->f_0x1B](g_esp_cur_slot->f_0x1B);
    } else if (g_sca_query_hit_flags != 0) {
        g_esp_cur_slot->f_0xC -= (s8)g_esp_cur_slot->f_0x8;
        g_esp_cur_slot->f_0xE -= (s8)g_esp_cur_slot->f_0x9;
        g_esp_cur_slot->f_0x10 -= (s8)g_esp_cur_slot->f_0xA;
        g_esp_cur_slot->f_0x24 -= g_esp_cur_slot->f_0xC;
        g_esp_cur_slot->f_0x26 -= g_esp_cur_slot->f_0xE;
        g_esp_cur_slot->f_0x28 -= g_esp_cur_slot->f_0x10;
        g_esp_cur_slot->f_0xC -= (s8)g_esp_cur_slot->f_0x8;
        g_esp_cur_slot->f_0xE -= (s8)g_esp_cur_slot->f_0x9;
        g_esp_cur_slot->f_0x10 -= (s8)g_esp_cur_slot->f_0xA;
        g_esp_cur_slot->f_0x24 -= g_esp_cur_slot->f_0xC / 3;
        g_esp_cur_slot->f_0x26 -= g_esp_cur_slot->f_0xE / 3;
        g_esp_cur_slot->f_0x28 -= g_esp_cur_slot->f_0x10 / 3;
        esp_update_world_pos();
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f_0x3 + g_esp_cur_slot->f_0x1B](g_esp_cur_slot->f_0x1B);
    }
    }
}

void esp_cmd_init_floor_tracker(void) {
    extern s32 sca_query_floor_ceil_y();
    extern s32 g_esp_cur_slot;

    s32 sp10[3];
    sp10[0] = (s32) (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x34)));
    sp10[1] = (s32) (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x36)));
    sp10[2] = (s32) (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x38)));
    (*(s32 *)((s8 *)(g_esp_cur_slot) + (0x14))) = sca_query_floor_ceil_y(sp10, 2, 0x2000, 0);
    (*(u8 *)(g_esp_cur_slot)) = (u8) (*(u8 *)((s8 *)(g_esp_cur_slot) + (0xB)));
    (*(s8 *)((s8 *)(g_esp_cur_slot) + (1))) = 5;
}

void esp_cmd_init_grenade_round(void) {
    extern u8 actor_rand_u8(void);
    extern S_800c76b0 g_game_state;
    extern S_ebb94 *g_esp_cur_slot;

    s32 pad[6];

    g_esp_cur_slot->f1B = (u8)g_game_state.f_19c2a - 9;
    g_esp_cur_slot->f0 = 0x16;
    g_esp_cur_slot->f1 = 0xF;
    g_esp_cur_slot->f18 = 0xB403;
    g_esp_cur_slot->f2A |= 0x20;
    g_esp_cur_slot->f21 = 0x12;
    g_esp_cur_slot->f20 = ((S_70 *)((u32)g_esp_cur_slot->f70 + (u32)(g_esp_cur_slot->f21 << 3)))->f2;
    if ((g_game_state.f_19c2a & 0x1F) == 9) {
        g_esp_cur_slot->fB = (actor_rand_u8() % 3U) + 10;
    } else {
        S_ebb94 *p0 = g_esp_cur_slot;
        p0->fB = 0xF;
        if (((u32)p0 << 1) & 1U) {
            g_esp_cur_slot->fB = (u8)g_game_state.f_19c2a;
        }
    }
    esp_cmd_grenade_fly_check();
}

void esp_cmd_expand_width_step(void) {
    extern s32 g_esp_cur_slot;

    (*(u16 *)((s8 *)(g_esp_cur_slot) + (4))) = (u16) ((*(u16 *)((s8 *)(g_esp_cur_slot) + (4))) + 0x100);
}

void esp_cmd_fire_flame_lifecycle(void) {
    extern u32 actor_rand_u8(void);
    extern Struct7C *g_esp_cur_slot;

    if (g_esp_cur_slot->f4A != 0) {
        if (g_esp_cur_slot->f16 >= 16 && g_esp_cur_slot->f04 > 0x1000) {
            esp_cmd_flame_pool_damage();
        }
        g_esp_cur_slot->f16++;
    }
    switch (g_esp_cur_slot->f1B) {
    case 0:
        {
            Struct7C *p = g_esp_cur_slot;
            p->f00 = 0;
            p->f18 = 0;
        }
        return;
    case 1:
        if (g_esp_cur_slot->f42 != 0) {
            g_esp_cur_slot->f42--;
            g_esp_cur_slot->f04 = (g_esp_cur_slot->f04 * 990) / 1000;
            g_esp_cur_slot->f06 = (g_esp_cur_slot->f06 * 980) / 1000;
            return;
        }
        g_esp_cur_slot->f1B = 0;
        return;
    case 2:
        if (g_esp_cur_slot->f42 != 0) {
            g_esp_cur_slot->f42--;
            g_esp_cur_slot->f04 = (g_esp_cur_slot->f04 * 1009) / 1000;
            g_esp_cur_slot->f06 = (g_esp_cur_slot->f06 * 1002) / 1000;
            return;
        }
        g_esp_cur_slot->f1B = 1;
        g_esp_cur_slot->f42 = (u8)((u8)actor_rand_u8() % 11U) + 90;
        return;
    case 3:
        if (g_esp_cur_slot->f42 != 0) {
            g_esp_cur_slot->f42--;
            return;
        }
        g_esp_cur_slot->f1B = 2;
        g_esp_cur_slot->f42 = (actor_rand_u8() & 7) + 30;
        return;
    }
}

s32 esp_cmd_kill_on_wall_hit(void) {
    extern s32 sca_query_floor_ceil_y();
    extern GlobalStruct_D_800ebb94 *g_esp_cur_slot;

    s32 sp10[3];
    M2cAutoStruct_func_8003b14c_var_v0 *var_v0;
    sp10[0] = (s32) g_esp_cur_slot->f_0x34;
    sp10[1] = (s32) g_esp_cur_slot->f_0x36;
    sp10[2] = (s32) g_esp_cur_slot->f_0x38;
    sca_query_floor_ceil_y((s32) sp10, 2, 0x2000, 0);
    var_v0 = g_sca_query_hit_flags;
    if (var_v0 != 0) {
        var_v0 = (s32) g_esp_cur_slot;
        var_v0->f_0x0 = 0;
        var_v0->f_0x18 = 0;
    }
    return var_v0;
}

void esp_cmd_emit_smoke_trail(void) {
    extern s32 esp_spawn_deferred();
    extern s32 g_esp_cur_slot;

    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(g_esp_cur_slot) + (2)));
    if (temp_v0 != 0) {
        if (!(temp_v0 & 1)) {
            if (((*(s16 *)((s8 *)(g_esp_cur_slot) + (0x34))) + (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x36))) + (*(s16 *)((s8 *)(g_esp_cur_slot) + (0x38)))) != 0) {
                esp_spawn_deferred(((*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))) + 0xB00) | 0x03090000, 0, &k_gte_identity_mtx, g_esp_cur_slot + 0x34);
            }
        }
        (*(u8 *)((s8 *)(g_esp_cur_slot) + (2))) = (u8) ((*(u8 *)((s8 *)(g_esp_cur_slot) + (2))) - 1);
    }
}

void esp_cmd_spawn_hit_burst_a(void) {
    extern s32 esp_spawn_deferred();
    extern s32 g_esp_cur_slot;

    esp_spawn_deferred((((*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))) * 0x96) / 100) | 0x030B0000, 0, &k_gte_identity_mtx, g_esp_cur_slot + 0x34);
}

void esp_cmd_spawn_hit_burst_b(void) {
    extern s32 esp_spawn_deferred();
    extern s32 g_esp_cur_slot;

    esp_spawn_deferred(0x030A1800, 0, &k_gte_identity_mtx, g_esp_cur_slot + 0x34);
}

void esp_cmd_rocket_fly_check(void) {
    extern void esp_emit_dynamic_light(s32, s32, s32);
    extern s32 wpn_check_box_hit_enemies(s32 *, s32, s16 *, s32);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern Global3b2dc g_game_state;
    extern void (*k_esp_cmd_dispatch_table[])(void);
    extern Obj3b2dc *g_esp_cur_slot;

    s32 sp10[3];
    s16 sp20[4] = { -800, 0, 400, 200 };
    s32 temp_v0;

    {
        Obj3b2dc *p = g_esp_cur_slot;
        if (p->f34 > 32000 || p->f38 > 32000) {
            p->f00 = 0;
            p->f18 = 0;
        }
    }
    {
        Obj3b2dc *p = g_esp_cur_slot;
        if (p->f34 < -32000 || p->f38 < -32000) {
            p->f00 = 0;
            p->f18 = 0;
        }
    }
    sp10[0] = g_esp_cur_slot->f34;
    sp10[1] = g_esp_cur_slot->f36;
    sp10[2] = g_esp_cur_slot->f38;
    esp_emit_dynamic_light(0xA0, 0x82, 0x3C);
    if (wpn_check_box_hit_enemies(sp10, g_esp_cur_slot->f22, sp20, 0x30011) != 0) {
        g_game_state.f19A4C = g_esp_cur_slot->f34;
        g_game_state.f19A50 = g_esp_cur_slot->f36;
        g_game_state.f19A54 = g_esp_cur_slot->f38;
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f02]();
        return;
    }
    temp_v0 = sca_query_floor_ceil_y(sp10, 2, 0x2000, 0);
    sp10[1] = temp_v0;
    g_esp_cur_slot->f14 = temp_v0 - 10;
    if (wpn_check_box_hit_enemies(sp10, g_esp_cur_slot->f22, sp20, 0x20011) != 0) {
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f02]();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        Obj3b2dc *p = g_esp_cur_slot;
        p->f0C -= (s8)p->f08;
        p->f0E -= (s8)p->f09;
        p->f10 -= (s8)p->f0A;
        p->f24 -= p->f0C;
        p->f26 -= p->f0E;
        p->f28 -= p->f10;
        p->f0C -= (s8)p->f08;
        p->f0E -= (s8)p->f09;
        p->f10 -= (s8)p->f0A;
        p->f24 -= (s16)p->f0C / 3;
        p->f26 -= (s16)p->f0E / 3;
        p->f28 -= (s16)p->f10 / 3;
        esp_update_world_pos();
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f03]();
    }
}

void esp_cmd_kill_below_water(void) {
    extern S_800ebb94 *g_esp_cur_slot;

    s32 temp_v0;
    S_800ebb94 *p;

    temp_v0 = aot_get_water_height_at(g_esp_cur_slot->unk34, g_esp_cur_slot->unk38);
    if (temp_v0 != 0) {
        p = g_esp_cur_slot;
        if (temp_v0 < p->unk36) {
            p->unk0 = 0;
            p->unk18 = 0;
        }
    }
}

void esp_cmd_add_scale_delta(void) {
    extern s32 g_esp_cur_slot;

    (*(u16 *)((s8 *)(g_esp_cur_slot) + (4))) = (u16) ((*(u16 *)((s8 *)(g_esp_cur_slot) + (4))) + (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x12))));
    (*(u16 *)((s8 *)(g_esp_cur_slot) + (6))) = (u16) ((*(u16 *)((s8 *)(g_esp_cur_slot) + (6))) + (*(u16 *)((s8 *)(g_esp_cur_slot) + (0x14))));
}

void esp_cmd_init_burning_ember(void) {
    extern u8 actor_rand_u8(void);
    extern s32 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
    extern S_ebb94_u12 *g_esp_cur_slot;

    VECTOR vec;

    g_esp_cur_slot->f18 = 0xB003;
    g_esp_cur_slot->f2A |= 0x20;
    g_esp_cur_slot->f21 = actor_rand_u8() % 3U;
    g_esp_cur_slot->f20 = ((S_70_u12 *)((u32)g_esp_cur_slot->f70 + (u32)(g_esp_cur_slot->f21 << 3)))->f2;
    vec.vx = g_esp_cur_slot->f34;
    vec.vy = g_esp_cur_slot->f36;
    vec.vz = g_esp_cur_slot->f38;
    g_esp_cur_slot->f14 = sca_query_floor_ceil_y(&vec, 2, 0x2000, 0);
    g_esp_cur_slot->f0 = 0x3A;
    g_esp_cur_slot->f1 = 0x1C;
    g_esp_cur_slot->f1B = 2;
    g_esp_cur_slot->f42 = (u8)(actor_rand_u8() % 3U) + 8;
}

void esp_cmd_ember_bounce_check(void) {
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern void (*k_esp_cmd_dispatch_table[])(void);
    extern S_ebb94_u13 *g_esp_cur_slot;

    s32 vec[3];
    s32 h;

    h = aot_get_water_height_at(g_esp_cur_slot->f34, g_esp_cur_slot->f38);
    if (h != 0 && h < g_esp_cur_slot->f36) {
        g_esp_cur_slot->f18 = g_esp_cur_slot->f0 = 0;
    }
    if (g_esp_cur_slot->fC < 0) {
        g_esp_cur_slot->fC = g_esp_cur_slot->f8 = 0;
    }
    vec[0] = g_esp_cur_slot->f34;
    vec[1] = g_esp_cur_slot->f36 - 900;
    vec[2] = g_esp_cur_slot->f38;
    h = sca_query_floor_ceil_y(vec, 2, 0x2000, 0);
    vec[1] += 900;
    if (h < vec[1]) {
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f2]();
        return;
    }
    if (g_sca_query_hit_flags != 0) {
        if (h != g_esp_cur_slot->f14) {
            k_esp_cmd_dispatch_table[g_esp_cur_slot->f2]();
        } else {
            k_esp_cmd_dispatch_table[g_esp_cur_slot->f3]();
        }
    }
    g_esp_cur_slot->f14 = h;
}

void esp_cmd_fire_drop_trail(void) {
    extern u8 esp_spawn_deferred(s32, s32, void *, void *);
    extern void sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
    extern void (*k_esp_cmd_dispatch_table[])(void);
    extern S_800ebb94_u14 *g_esp_cur_slot;
    extern S_800ebda8 g_esp_slot_pool[];

    VECTOR vec;
    s16 v;
    u8 idx;

    v = g_esp_cur_slot->fC;
    if (v <= 0) {
        g_esp_cur_slot->fC = g_esp_cur_slot->f8 = 0;
    } else if (v >= 0x3D) {
        if ((u8)(g_esp_cur_slot->f2 % 15U) == 0) {
            idx = esp_spawn_deferred((((s32)(g_esp_cur_slot->f3A * 4)) / 5) | 0x05040000, g_esp_cur_slot->f22, &k_gte_identity_mtx, &g_esp_cur_slot->f34);
            if (idx < 0xFF) {
                g_esp_slot_pool[idx].f4A = 1;
            }
        }
    }
    g_esp_cur_slot->f2++;
    vec.vx = g_esp_cur_slot->f34;
    vec.vy = g_esp_cur_slot->f36 - 100;
    vec.vz = g_esp_cur_slot->f38;
    sca_query_floor_ceil_y(&vec, 2, 0x2000, 0);
    if (g_sca_query_hit_flags != 0) {
        k_esp_cmd_dispatch_table[g_esp_cur_slot->f3]();
    }
}

void esp_cmd_init_fire_pool_timer(void) {
    extern u32 actor_rand_u8(void);
    extern S3ba1c *g_esp_cur_slot;

    esp_cmd_next_keyframe_rand();
    if (g_esp_cur_slot->f1e == 4) {
        g_esp_cur_slot->f1b = 2;
        g_esp_cur_slot->f42 = (actor_rand_u8() & 7) + 2;
    } else {
        g_esp_cur_slot->f1b = 3;
        g_esp_cur_slot->f42 = ((u8)(actor_rand_u8() & 0xFF) % 6U) * 50 + 700;
    }
}

void esp_cmd_spawn_poison_chain(void) {
    extern u8 esp_spawn_deferred(u32, s16, s32, void *);
    extern Obj7C *g_esp_cur_slot;
    extern Obj7C g_esp_slot_pool[];

    if (g_esp_cur_slot->f42 >= 4) {
        if (g_esp_cur_slot->f1B != 0) {
            if (g_esp_cur_slot->f1B < 3) {
                u8 id = esp_spawn_deferred(g_esp_cur_slot->f3A | 0x0A000000, g_esp_cur_slot->f22, g_esp_cur_slot->f6C, g_esp_cur_slot->f2C);
                if (id < 0xFFU) {
                    g_esp_slot_pool[id].f1B = g_esp_cur_slot->f1B + 1;
                }
            }
        } else {
            u8 id = esp_spawn_deferred(g_esp_cur_slot->f3A | 0x0A000000, g_esp_cur_slot->f22, g_esp_cur_slot->f6C, g_esp_cur_slot->f2C);
            if (id < 0xFFU) {
                g_esp_slot_pool[id].f1B = 1;
                g_esp_slot_pool[id].f42 = 1;
            }
        }
        esp_cmd_init_floor_tracker();
        g_esp_cur_slot->f1 = 0x35;
    } else {
        g_esp_cur_slot->f42++;
    }
}

void esp_cmd_poison_cloud_hit(void) {
    extern GlobalC76B0 g_game_state;
    extern void (*k_esp_cmd_dispatch_table[])(void);
    extern S_ebb94_u17 *g_esp_cur_slot;

    s32 sp10[3];
    s32 pad[1];
    HitObj *hit;
    (void)&pad;

    sp10[0] = g_esp_cur_slot->f34;
    sp10[1] = g_esp_cur_slot->f36;
    sp10[2] = g_esp_cur_slot->f38;
    hit = wpn_check_radius_hit_players(sp10, 0x320, 0x14);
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
    if (g_esp_cur_slot->f1B < 20) {
        S_ebb94_u17 *p = g_esp_cur_slot;
        s32 v4 = p->f04;
        p->f04 = v4 + (v4 * 38) / 1000;
        p->f1B++;
    } else {
        g_esp_cur_slot->f04 += 0;
    }
    {
        S_ebb94_u17 *p = g_esp_cur_slot;
        s32 v6 = p->f06;
        p->f06 = v6 + v6 / 200;
    }
}

void esp_cmd_periodic_spark_blink(void) {
    extern u32 actor_rand_u8(void);
    extern S_800ebb94_u18 *g_esp_cur_slot;

    if (g_esp_cur_slot->f3 != 0) {
        S_800ebb94_u18 *p;
        g_esp_cur_slot->f3--;
        p = g_esp_cur_slot;
        if (p->f21 == 0x12) {
            u32 off;
            p->f21 = 0xB;
            p->f18 = 0x8000;
            off = g_esp_cur_slot->f21 * 8;
            g_esp_cur_slot->f20 = *(u8 *)(g_esp_cur_slot->f70 + off + 2);
        }
    } else {
        g_esp_cur_slot->f18 = 0xB803;
        g_esp_cur_slot->f3 = ((actor_rand_u8() & 0xFF) % 30U) + 0x3C;
    }
}

void esp_cmd_zigzag_drift_update(void) {
    extern u8 actor_rand_u8(void);
    extern S_800ebb94_u19 *g_esp_cur_slot;

    s16 tmp;
    if (g_esp_cur_slot->f12 != 0) {
        if (g_esp_cur_slot->fE < g_esp_cur_slot->f4A) {
            g_esp_cur_slot->fC = (s8)g_esp_cur_slot->f42 * ((u8)(actor_rand_u8() % 70) + 50);
            g_esp_cur_slot->f10 = (s8)g_esp_cur_slot->f42 * (u8)(actor_rand_u8() % 50);
            tmp = (u8)(actor_rand_u8() % 20) + 40;
            g_esp_cur_slot->f12 = 0;
            g_esp_cur_slot->fE = tmp;
            g_esp_cur_slot->f4A = -(tmp * 3) / 10;
            g_esp_cur_slot->f42 = (s8)((s8)g_esp_cur_slot->f42 * -1);
        }
    } else if (g_esp_cur_slot->fE <= 0) {
        g_esp_cur_slot->f12 = 1;
    }
}

void esp_cmd_kill_self(void) {
    extern S_3bfb4 *g_esp_cur_slot;

    S_3bfb4 *p = g_esp_cur_slot;
    p->f0 = 0;
    p->f18 = 0;
}

void esp_cmd_zigzag_drift_init(void) {
    extern u32 actor_rand_u8(void);
    extern S_ebb94_u21 *g_esp_cur_slot;

    S_ebb94_u21 *p;
    s32 v;

    g_esp_cur_slot->f0C = g_esp_cur_slot->u42.b.f43 * ((u8)((actor_rand_u8() & 0xFF) % 70U) + 50);
    g_esp_cur_slot->f10 = g_esp_cur_slot->u42.b.f43 * (u8)((actor_rand_u8() & 0xFF) % 50U);
    v = (u8)((actor_rand_u8() & 0xFF) % 20U) + 40;
    p = g_esp_cur_slot;
    p->u42.f42 = (s8)(p->u42.b.f43 * -1);
    p->f34 = p->f3C;
    p->f38 = p->f40;
    p->f0E = v;
    p->f4A = -(v * 3) / 10;
}

void esp_cmd_stop_and_set_frame6(void) {
    extern S_800ebb94_u22 *g_esp_cur_slot;

    S_800ebb94_u22 *p1;
    S_800ebb94_u22 *p2;

    *(s32 *)g_esp_cur_slot = 0;
    p1 = g_esp_cur_slot;
    p1->f9 = 0;
    p1->f8 = 0;
    p2 = g_esp_cur_slot;
    p2->f21 = 6;
    p2->fE = 0;
    p2->fC = 0;
    g_esp_cur_slot->f20 = ((Elem70 *)((u32)g_esp_cur_slot->f70 + (u32)(g_esp_cur_slot->f21 << 3)))->f2;
    g_esp_cur_slot->f18 &= 0xA001;
}

void esp_cmd_clear_horiz_vel(void) {
    extern S_3c170 *g_esp_cur_slot;

    S_3c170 *p = g_esp_cur_slot;
    p->f8 = 0;
    p->fc = 0;
    p->f3 = 0;
}

void esp_cmd_spawn_ripple_and_branch(void) {
    extern s32 esp_spawn_deferred();
    extern s32 g_esp_cur_slot;

    (*(s8 *)(g_esp_cur_slot)) = 0x54;
    (*(s8 *)((s8 *)(g_esp_cur_slot) + (1))) = 0;
    esp_spawn_deferred((*(u16 *)((s8 *)(g_esp_cur_slot) + (0x3A))) | 0x14000000, 0, &k_gte_identity_mtx, g_esp_cur_slot + 0x34);
}

void esp_cmd_flame_pool_damage(void) {
    extern s32 wpn_check_box_hit_enemies(s32 *, s32, S8_3c1d8 *, s32);
    extern S_800ebb94_u25 *g_esp_cur_slot;

    s32 sp10[3];
    S8_3c1d8 sp20;
    S_800ebb94_u25 *p = g_esp_cur_slot;

    sp20 = k_esp_flame_pool_hitbox;
    sp10[0] = p->f34;
    sp10[1] = p->f36 - 0x64;
    sp10[2] = p->f38;
    if (wpn_check_box_hit_enemies(sp10, p->f22, &sp20, 0x2002000A) != 0) {
        esp_cmd_stop_flame_pool_hit();
    }
}

void esp_cmd_spawn_blood_burst_a(void) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_deferred();
    extern s32 g_esp_cur_slot;

    esp_spawn_deferred(((*(u8 *)((s8 *)(g_esp_cur_slot) + (2))) << 0x10) | 0x09000800, (actor_rand_u8() & 0xFF) * 0x10, (*(s32 *)((s8 *)(g_esp_cur_slot) + (0x6C))), g_esp_cur_slot + 0x2C);
    esp_spawn_deferred((((*(u8 *)((s8 *)(g_esp_cur_slot) + (2))) + 1) << 0x10) | 0x09001000, (actor_rand_u8() & 0xFF) * 0x10, (*(s32 *)((s8 *)(g_esp_cur_slot) + (0x6C))), g_esp_cur_slot + 0x2C);
    esp_spawn_deferred((((*(u8 *)((s8 *)(g_esp_cur_slot) + (2))) + 2) << 0x10) | 0x09000C00, (actor_rand_u8() & 0xFF) * 0x10, (*(s32 *)((s8 *)(g_esp_cur_slot) + (0x6C))), g_esp_cur_slot + 0x2C);
    (*(s8 *)(g_esp_cur_slot)) = 0x2A;
}

void esp_cmd_spawn_blood_burst_b(void) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_deferred();
    extern s32 g_esp_cur_slot;

    esp_spawn_deferred((((*(u8 *)((s8 *)(g_esp_cur_slot) + (2))) + 3) << 0x10) | 0x09000C00, (actor_rand_u8() & 0xFF) * 0x10, (*(s32 *)((s8 *)(g_esp_cur_slot) + (0x6C))), g_esp_cur_slot + 0x2C);
    esp_spawn_deferred((((*(u8 *)((s8 *)(g_esp_cur_slot) + (2))) + 4) << 0x10) | 0x09000A00, (actor_rand_u8() & 0xFF) * 0x10, (*(s32 *)((s8 *)(g_esp_cur_slot) + (0x6C))), g_esp_cur_slot + 0x2C);
    (*(s8 *)(g_esp_cur_slot)) = 0;
}

void esp_cmd_stick_to_floor_frame30(void) {
    extern Unk3c3c0 *g_esp_cur_slot;

    Sub3c3c0 *p;

    g_esp_cur_slot->f0 = 0;
    g_esp_cur_slot->f1 = 0;
    g_esp_cur_slot->f36 = g_esp_cur_slot->f16;
    g_esp_cur_slot->f21 = 0x1E;
    p = g_esp_cur_slot->f70;
    p += g_esp_cur_slot->f21;
    g_esp_cur_slot->f20 = p->f2;
    g_esp_cur_slot->f18 &= ~2;
}

void esp_cmd_shell_bounce_floor(void) {
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_sfx_3d(s32, VECTOR_u29 *);
    extern S_800ebb94_u29 *g_esp_cur_slot;

    VECTOR_u29 v;
    u32 id;

    g_esp_cur_slot->f2 = 35;
    g_esp_cur_slot->fC = (g_esp_cur_slot->fC * 60) / 100;
    g_esp_cur_slot->fE = -(g_esp_cur_slot->fE * 40) / 100;
    g_esp_cur_slot->f10 = (actor_rand_u8() & 3) * 3;
    id = (g_esp_cur_slot->f12 << 16) | 1;
    v.vx = g_esp_cur_slot->f34;
    v.vy = g_esp_cur_slot->f36;
    v.vz = g_esp_cur_slot->f38;
    sndmgr_queue_sfx_3d(id, &v);
}

void esp_cmd_shell_bounce_wall(void) {
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_sfx_3d(u32, s32 *);
    extern GlobalStruct_D_800ebb94 *g_esp_cur_slot;

    s32 sp10[3];
    GlobalStruct_D_800ebb94 *p;
    u32 tmp;

    g_esp_cur_slot->f_0x3 = 0x23;
    g_esp_cur_slot->f_0xC *= -1;
    g_esp_cur_slot->f_0x10 = (actor_rand_u8() & 3) * 3;
    p = g_esp_cur_slot;
    tmp = (p->f_0x12 << 16) | 1;
    sp10[0] = p->f_0x34;
    sp10[1] = p->f_0x36;
    sp10[2] = p->f_0x38;
    sndmgr_queue_sfx_3d(tmp, sp10);
}

void esp_cmd_init_spark_arc(void) {
    extern u32 actor_rand_u8(void);
    extern S_ebb94_u31 *g_esp_cur_slot;

    g_esp_cur_slot->fE = g_esp_cur_slot->f2 = g_esp_cur_slot->f9 = 0;
    g_esp_cur_slot->f0 = 0x13;
    g_esp_cur_slot->f1 = 0x1D;
    g_esp_cur_slot->fC = 0xB4;
    g_esp_cur_slot->f8 = 0xF6 - ((actor_rand_u8() & 0xFF) % 11U);
    g_esp_cur_slot->f42 = (actor_rand_u8() & 7) + 0x26;
    g_esp_cur_slot->f12 &= ~1;
}
