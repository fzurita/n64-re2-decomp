/* Merged Pure-C TU: ovl11/ovl11_mod_02 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR6;
typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } rno;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x28];
    u32 *f214;
    u8 pad218[0x1C];
    s32 f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
    u8 pad2B8[0x18];
    u8 f2D0;
    u8 pad2D1[4];
    u8 f2D5;
} Work11;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
    } s18000;
} GameState;
typedef struct {
    u8 a[8];
} Tbl8;
typedef struct {
    u8 b[6];
} Arr6;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[0x2];
    s16 f1E4;
    u8 pad1E6[0x2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x67];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
    u8 pad2B8[0x6];
    u8 f2BE;
    u8 f2BF;
    u8 pad2C0[0x15];
    u8 f2D5;
} Work;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x5E];
    u16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x40];
    u32 f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0xD];
    u32 *f214;
    s32 f218;
    u8 pad21C[0x10];
    s32 f22C;
    s32 f230;
    u8 pad234[0x3C];
    u16 f270;
    u16 f272;
    u8 pad274[0x40];
    u8 f2B4;
} Work_u4;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x19A];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0x58];
    s16 f260;
    s16 f262;
    u8 pad264[0xB];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[6];
    s8 f2BE;
    u8 f2BF;
    u8 pad2C0[0x15];
    u8 f2D5;
} Work_u6;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19C22 - 0x19AB4];
    u8 f19C22;
    u8 pad19C23[0x19CEF - 0x19C23];
    u8 f19CEF;
} GState;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    u8 f28[0x3E];
    u16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
    u8 pad1A3[0x46];
    u8 f1E9;
    u8 pad1EA[0xA2];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
} Work_u7;
typedef struct {
    u8 pad00[0x19A88];
    u8 f19A88;
    u8 pad19A89[0x199];
    u8 f19C22;
    u8 pad19C23[0xCC];
    u8 f19CEF;
} GState_u7;
typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x5E];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    u8 pad1F6[0xDF];
    u8 f2D5;
} Work_u8;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} GState_u8;
typedef struct {
    u8 b[8];
} Chunk8;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    s32 f00;
    s32 f04;
    u16 m[3][3];
    u8 pad1A[0x38 - 0x1A];
    Chunk32 mat;
    s32 f58;
    s16 f5C;
    u8 pad5E[2];
    s32 f60;
    u8 pad64[0x130 - 0x64];
    s16 f130[6];
    u8 pad13C[0x178 - 0x13C];
} Part178;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 f00;
    u8 pad04[0x1A];
    u16 f1E;
    u8 pad20[2];
    u16 f22;
    u8 pad24[2];
    u16 f26;
    s16 f28;
    s16 f2A;
    s16 f2C;
    s16 f2E;
    s16 f30;
    s16 f32;
    u8 pad34[4];
    u8 f38[0x7C];
    u32 fB4;
    u32 fB8;
    u32 fBC;
    u32 fC0;
    u8 padC4[0x4D];
    s8 f111;
    u8 pad112[0xC];
    s16 f11E;
    u8 pad120[0x58];
} Part11;
typedef struct {
    u32 flags;
    s32 routine_state;
    u8 enemy_id;
    u8 pad09[0x123];
    s16 col_w;
    s16 col_d;
    s16 col_off_x;
    s16 col_off_z;
    s16 col_y_min;
    s16 col_rad_a;
    s16 col_rad_b;
    s16 col_y_max;
    u8 pad13C[0x67];
    u8 part_count;
    s32 skel_data;
    u8 pad1A8[2];
    u16 spawn_type;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[1];
    s8 hit_zone_a;
    s8 hit_zone_b;
    s8 hit_zone_c;
    u8 pad1F0[2];
    u16 hp;
    u8 pad1F4[0x40];
    Part178 *parts;
    u8 pad238[0x2C];
    s16 dmg_timer_a;
    u8 pad266[2];
    s16 dmg_timer_b;
    u8 pad26A[1];
    u8 tex_variant_cfg;
    s16 dmg_flags;
    u8 pad26E[1];
    s8 stun_timer;
    u8 pad270[0xA];
    s16 model_scale;
    u8 pad27C[8];
    s32 col_layer;
    u8 pad288[0x2C];
    u8 gait_anim_id;
    s8 action_sub;
    s16 status_bits;
    u8 pad2B8[6];
    s8 posture_mode;
    s8 stagger_thresh;
    u8 pad2C0[0xC];
    s8 grab_flag_a;
    s8 grab_flag_b;
} ZombieRespawnActor;
typedef struct Work11_u1 Work11_u1;
struct Work11_u1 {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 phase;
        } bytes;
    } state;
    u8 f08;
    u8 pad09[0x5D];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x42];
    s8 f1EE;
    u8 pad1EF[0x18];
    s8 f207;
    u8 pad208[0x2C];
    Part11 *f234;
    u8 pad238[0x34];
    u16 f26C;
    u8 f26E;
    u8 pad26F[0x47];
    u16 f2B6;
    u8 pad2B8[6];
    u8 f2BE;
    s8 f2BF;
    u8 pad2C0[0x16];
    u8 f2D6;
};
typedef struct {
    u8 pad0[0x19A80];
    u32 f19A80;
    u8 f19A84;
    u8 pad19A85[0x24B];
    Work11_u1 *f19CD0;
    u8 pad19CD4[8];
    u8 f19CDC;
    u8 pad19CDD[0x12];
    u8 f19CEF;
    u8 pad19CF0[0x7C72];
    u8 f21962;
} GameState_u1;

extern const Tbl8 k_zombie_feast_anim_tbl;
extern Arr6 k_zombie_shove_anim_tbl;
extern s32 g_player_pos;
extern Chunk32 k_gte_identity_mtx;
extern u16 k_gte_identity_rot3x3[3][3];
extern Chunk8 k_zombie_respawn_gait_tbl;
extern u16 k_zombie_hp_normal_tbl[];
extern u32 g_player_state_word;
extern void (*k_zombie_damage_weapon_tbl[][9])(Work11_u1 *, s32, s32);
extern void (*k_zombie_damage_posture_tbl[])(Work11_u1 *, s32, s32);

extern u32 actor_rand_u8(void);
extern void actor_pin_foot_ik_anchor(Work11 *, s32, s32);
extern s16 actor_calc_turn_step_yaw(void *, s32, s32);
extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s32);
extern void t64rq_bind_secondary_tex_variant(void *, void *, s32);
extern void skelanim_rebuild_hierarchy(void *, s32);
extern void zombie_apply_burn_fx(Work11_u1 *);
extern void zombie_apply_acid_fx(Work11_u1 *);
extern void zombie_apply_char_fx(Work11_u1 *);
extern void zombie_spawn_spark_fx(Work11_u1 *);
extern void zombie_down_damage(Work11_u1 *, s32, s32);

void zombie_feast_update(Work11 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(Work11 *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, s32, SVECTOR6 *);
    extern void sndmgr_queue_actor_sfx(s32, Work11 *);
    extern s32 skelanim_step_euler_keyframe(Work11 *, s32, s32, s32);
    extern GameState g_game_state;

    Tbl8 tbl = k_zombie_feast_anim_tbl;
    SVECTOR6 vec;

    switch (arg0->rno.b.b2) {
    case 0:
        arg0->rno.b.b2 = 1;
        arg0->f1E8.w = (tbl.a[actor_rand_u8() & 7] << 24) + 0x700;
        arg0->f26F |= 0x80;
    case 1:
        arg0->rno.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->f1E8.b.b2 == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        if (*arg0->f214 & 0x10000) {
            s32 p = arg0->f234;
            vec.vx = 200;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(0x13D0, (actor_rand_u8() & 0xFF) << 4, p + 0xBF8, &vec);
        }
        if (!(arg0->f1AA & 0x4000)) {
            arg0->rno.b.b2 = 3;
        }
        break;
    case 2:
        arg0->f1E8.w = (tbl.a[actor_rand_u8() & 7] << 24) + 0x30000;
        arg0->rno.b.b2 = 1;
        break;
    case 3:
        arg0->rno.b.b2 = 4;
        arg0->f1E8.w = 0x15000F00;
        arg0->f2D0 = 2;
        arg0->f26F &= 0x7F;
        arg0->f2B6 |= 0x10;
        if (arg0->f2D5 == 0) {
            if (!(actor_rand_u8() & 1)) {
                if (actor_rand_u8() & 1) {
                    sndmgr_queue_actor_sfx(11, arg0);
                } else if (actor_rand_u8() & 1) {
                    sndmgr_queue_actor_sfx(10, arg0);
                }
            }
            arg0->f2D5 = 150;
        }
    case 4:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->rno.b.b2 = 5;
            arg0->f2B6 &= ~0x10;
        }
        break;
    case 5:
        arg0->rno.w = 0x01010000;
        arg0->f26F &= 0x7F;
        arg0->f2B6 &= ~0x10;
        break;
    case 6:
        arg0->rno.b.b2 = 7;
        arg0->f1E8.w = ((actor_rand_u8() & 7) << 16) + 0x15000F00;
    case 7:
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x10);
        arg0->rno.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10100);
        break;
    case 8:
        arg0->rno.b.b2 = 0;
        break;
    }
}

void zombie_shove_back_check(void) {

}

void zombie_shove_back_update(Work *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work *, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work *);
    extern s32 skelanim_step_euler_keyframe(Work *, s32, s32, s32);

    u8 tbl1[2][2] = { { 3, 3 }, { 4, 13 } };
    Arr6 tbl2 = k_zombie_shove_anim_tbl;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f206 = actor_rand_u8() & 1;
        arg0->f1E8.w = (tbl1[arg0->f207][arg0->f206] << 24) + ((actor_rand_u8() & 3) << 16);
        if (arg0->f207 != 0 && arg0->f206 != 0) {
            arg0->f1E8.b.b1 = (actor_rand_u8() & 3) + 0x14;
        }
        arg0->st.b.f06 = 1;
        arg0->f1E0 = 0x190;
        arg0->f1E4 = 0;
        arg0->f1F6 = 0;
        arg0->f1F4 = arg0->f207 * 0x800;
        arg0->f2B6 &= ~0x10;
        arg0->f2B6 |= 8;
        if (arg0->f2D5 == 0 && (actor_rand_u8() & 1)) {
            sndmgr_queue_actor_sfx(0xC, arg0);
            arg0->f2D5 = 0x96;
        }
    case 1:
        actor_apply_local_vel_xz(arg0, arg0->f1F4);
        arg0->f1E0 -= 0x1E;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
            arg0->f1F6++;
        }
        if (arg0->f1F6 == 1) {
            if (((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7) {
                arg0->st.w = 0x01050000;
                arg0->f2BF = (actor_rand_u8() & 0xF) + 0x10;
                arg0->f2B6 &= ~8;
                arg0->f206 = arg0->f207;
                arg0->f2B6 &= ~4;
                if (arg0->f206 != 0) {
                    arg0->f2B6 |= 4;
                }
                arg0->f1E8.w = (tbl2.b[arg0->f206] << 24) + ((arg0->f206 * 5 + 10) << 16) + 0xF00;
                arg0->st.b.f06 = 1;
                arg0->f2BE = 0;
                arg0->f207 = 0;
                arg0->f2B6 |= 0x202;
                arg0->f00 = (arg0->f00 & ~0x0C000000) | 0x04000000;
                arg0->f26F |= 0x80;
                arg0->f1AA |= 0x2000;
                if (arg0->f2D5 == 0) {
                    sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, arg0);
                    arg0->f2D5 = 0x96;
                }
                arg0->f1F4 = 0;
                break;
            }
        }
        arg0->st.b.f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        arg0->st.w = 0x01010000;
        arg0->f2B6 &= ~8;
        break;
    }
}

void zombie_window_break_check(void) {

}

void zombie_window_break_update(Work_u4 *arg0) {
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    u8 tbl[3] = { 0, 2, 4 };
    s16 r;

    arg0->f272 |= 0x4000;
    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8 = (arg0->f2B4 << 24) + ((actor_rand_u8() & 3) << 16) + 0xF00;
        arg0->st.b.f06 = 1;
        arg0->f206 = 0;
        if (arg0->f270 & 0x4000) {
            arg0->f206 = (actor_rand_u8() & 1) + 1;
        }
    case 1:
        skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x100);
        r = actor_calc_turn_step_yaw(arg0, arg0->f270 & 0xFFF, 0x20);
        arg0->f66 += r;
        if (r == 0) {
            arg0->st.b.f06 = 2;
        }
        break;
    case 2:
        arg0->f1E8 = ((tbl[arg0->f206] + (actor_rand_u8() & 1)) << 24) + ((actor_rand_u8() & 7) << 16) + 0xF00;
        arg0->st.b.f06 = 3;
        arg0->f1F4 = (actor_rand_u8() & 0x7F) + 0x3C;
    case 3:
        if (skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x100)) {
            arg0->f1E8 = ((tbl[arg0->f206] + (actor_rand_u8() & 1)) << 24) + ((actor_rand_u8() & 7) << 16) + 0xF00;
        }
        arg0->f272 &= 0x7FFF;
        if (*arg0->f214 & 0x10000) {
            arg0->f272 |= 0x8000;
        }
        if (--arg0->f1F4 == -1) {
            arg0->st.b.f06 = 4;
        }
        break;
    case 4:
        arg0->st.w = 0x01010000;
        break;
    }
}

void zombie_fall_down_check(void) {

}

void zombie_fall_down_update(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u6 *, s32);
    extern void actor_turn_toward_xz(Work_u6 *, s32, s32, s32);
    extern s16 actor_calc_turn_step_xz(Work_u6 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u6 *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u6 *);
    extern s32 skelanim_step_euler_keyframe(Work_u6 *, s32, s32, s32);
    extern GState g_game_state;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x0A000F00;
        arg0->f04.b.b2 = 1;
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x80);
        arg0->f1F4 = 0;
        arg0->f2BE = 0;
        arg0->f207 = 0;
        arg0->f2B6 = (arg0->f2B6 & ~4) | 2;
        arg0->f00 = (arg0->f00 & 0xF3FFFFFF) | 0x04000000;
        arg0->f26F |= 0x80;
        arg0->f1AA |= 0x2000;
        if (arg0->f2D5 == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xA : 0xB, arg0);
            arg0->f2D5 = 0x96;
        }
    case 1:
        if (++arg0->f1F4 & 1) {
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        } else {
            arg0->f1E0 >>= 2;
        }
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->f1E8.b.b1 >= 0x12) {
            if (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x100) == 0 &&
                arg0->f28C < 0x708U &&
                !(g_game_state.f19CEF & 0x80) &&
                arg0->f1A2 == g_game_state.f19C22) {
                arg0->f04.w = 0x01010000;
                arg0->f1AA = (arg0->f1AA & 0xFFC0) | 1;
                g_game_state.f19CEF |= 0x80;
            }
        } else {
            actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x10);
        }
        break;
    case 2:
        arg0->f04.w = 0x01050200;
        arg0->f2BF = (actor_rand_u8() & 0xF) + 0x10;
        arg0->f206 = 0;
        break;
    }
}

void zombie_quick_turn_check(Work_u7 *arg0) {
    extern GState_u7 g_game_state;

    u32 d = arg0->f28C;

    if (arg0->f04.b.b2 == 3 &&
        d < 0x514U &&
        !(g_game_state.f19CEF & 0x80) &&
        arg0->f1E9 < 0xBU &&
        arg0->f1A2 == g_game_state.f19C22 &&
        g_game_state.f19A88 != 0xF) {
        if (!(arg0->f2B6 & 0x20) &&
            actor_is_outside_yaw_cone(arg0->f28, &g_player_pos, (s16)(arg0->f66 + 0x100), 0x100) == 0) {
            arg0->f04.w = 0x01030000;
            g_game_state.f19CEF |= 0x80;
        }
        if (!(arg0->f2B6 & 0x40) &&
            actor_is_outside_yaw_cone(arg0->f28, &g_player_pos, (s16)(arg0->f66 - 0x100), 0x100) == 0) {
            arg0->f04.w = 0x01030000;
            g_game_state.f19CEF |= 0x80;
        }
    }
}

void zombie_quick_turn_update(Work_u8 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u8 *, s32);
    extern void actor_turn_toward_xz(Work_u8 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work_u8 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u8 *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u8 *);
    extern s32 skelanim_step_euler_keyframe(Work_u8 *, s32, s32, s32);
    extern GState_u8 g_game_state;

    switch (*((u8 *)&arg0->f04 + 2)) {
    case 0:
        arg0->f1E8 = 0x19000700;
        *((u8 *)&arg0->f04 + 2) = 1;
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
        arg0->f1F4 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0xBE);
        if (arg0->f2D5 == 0) {
            sndmgr_queue_actor_sfx(0xA, arg0);
            arg0->f2D5 = 0x96;
        }
        arg0->f1E0 = 0xB;
    case 1:
        if (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x140) == 0) {
            arg0->f1F4 = 0;
            *((u8 *)&arg0->f04 + 2) = 2;
        }
        arg0->f66 += arg0->f1F4;
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            *((u8 *)&arg0->f04 + 2) = 2;
        }
        break;
    case 2:
        arg0->f1E8 = 0x1B000700;
        *((u8 *)&arg0->f04 + 2) = 3;
    case 3:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f04 = 0x01010000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (*((u8 *)&arg0->f1E8 + 1) == 0x19) {
            arg0->f04 = 0x01010000;
        }
        break;
    }
}

void zombie_respawn_reset_check(void) {

}

void zombie_respawn_reset_update(ZombieRespawnActor *actor, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    s32 pad[2];
    Chunk8 sp18;
    s32 var_s1;
    Part178 *p;
    s32 cnt;
    s32 i, j;
    u32 f0;

    sp18 = k_zombie_respawn_gait_tbl;
    actor->routine_state = 0x01000000;
    skelanim_rebuild_hierarchy(actor, actor->skel_data);
    actor->dmg_flags = 0;
    actor->dmg_timer_b = 0;
    actor->dmg_timer_a = 0;
    actor->stun_timer = 0;
    actor->hp = k_zombie_hp_normal_tbl[actor_rand_u8() & 0xF];
    actor->hit_zone_a = 0xD;
    actor->hit_zone_b = 0xD;
    actor->hit_zone_c = 0xD;
    actor->gait_anim_id = sp18.b[actor_rand_u8() & 7];
    actor->status_bits = 0;
    actor->action_sub = 0;
    actor->posture_mode = 0;
    {
        u32 r;
        r = actor_rand_u8();
        f0 = 0x0C000001 | ((arg1 << 1) & 1);
        do { r &= 0xF; } while (0);
        actor->col_rad_a = 0x1F4;
        actor->col_rad_b = 0x1F4;
        actor->col_w = 0x1F4;
        actor->col_d = 0x1F4;
        actor->stagger_thresh = r + 0x10;
    }
    actor->col_layer = 1;
    actor->col_y_min = -0x5DC;
    actor->col_y_max = 0x5DC;
    actor->grab_flag_a = 0;
    actor->grab_flag_b = 0;
    actor->col_off_x = 0;
    actor->col_off_z = 0;
    actor->flags = f0;
    if (actor->enemy_id == 0x13) {
        actor->model_scale = 0xE66;
    }
    if (actor->enemy_id == 0x1E) {
        actor->model_scale = 0xE66;
    }
    actor->anim_state = 0x01000000;
    skelanim_step_euler_keyframe(actor, arg1, arg2, 0x100);
    if ((actor->spawn_type & 0x3F) == 6) {
        actor->routine_state = 0x01010000;
    }
    if (actor->enemy_id == 0x1F) {
        if (!(actor->tex_variant_cfg & 0xC0)) {
            var_s1 = (u8)((actor_rand_u8() & 0xFF) % 3U);
        }
        if (actor->tex_variant_cfg & 0x3F) {
            var_s1 = (actor->tex_variant_cfg & 0x3F) - 1;
        }
        p = actor->parts;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 1;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 2;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 3;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 4;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 5;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 6;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 7;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 9;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 10;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 12;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 13;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 16;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
    }
    p = actor->parts;
    cnt = actor->part_count;
    do {
        u16 *d;
        u16 *s;
        p->mat = k_gte_identity_mtx;
        d = &p->m[0][0];
        i = 2;
        s = &k_gte_identity_rot3x3[0][0];
        do {
            u16 *dp = d;
            u16 *sp;
            j = 2;
            sp = s;
            do {
                *dp++ = *sp++;
            } while (--j != -1);
            d += 3;
            s += 3;
        } while (--i != -1);
        p->f04 = 0;
        p->f58 = 0;
        p->f5C = 0;
        p->f00 = 1;
        p->f60 = 0x808080;
        p->f130[0] = 0;
        p->f130[1] = 0;
        p->f130[2] = 0;
        p->f130[3] = 0;
        p->f130[4] = 0;
        p->f130[5] = 0;
        p++;
        cnt--;
    } while (cnt != 0);
    actor->parts[15].f00 = 0;
    actor->parts[16].f00 = 0;
}

void zombie_vomit_check(void) {

}

void zombie_vomit_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 esp_spawn_basic();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x11000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xB;
        
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xA) {
            esp_spawn_basic(0x0A001000, (*(s16 *)((s8 *)(arg0) + (0x66))), (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBF8, 0);
            sndmgr_queue_actor_sfx(5, arg0);
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(s8 *)((s8 *)(arg0) + (0x2DA))) = 0x3C;
        }
        return;
    }
}

void zombie_climb_over_check(void) {

}

void zombie_climb_over_update(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
        skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x100);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
            return;
        }
        return;
    case 1:
        actor_extract_anim_root_delta(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0);
        if (skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050600;
            (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
            (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void zombie_damage_dispatch(Work11_u1 *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, Work11_u1 *);
    extern GameState_u1 g_game_state;

    SVECTOR vec;
    s32 lim;
    Part11 *p;
    Part11 *p15;

    if (g_game_state.f19A84 == 5 && g_game_state.f19CD0 == arg0) {
        g_game_state.f19CEF &= 0x7F;
        g_game_state.f19CDC &= 0xED;
        arg0->f00 &= ~0x1004;
        g_player_state_word = 0x01000000;
        g_game_state.f19A80 &= ~0x1004;
    }
    if (arg0->f1AA & 1) {
        k_zombie_damage_posture_tbl[arg0->state.bytes.sub - 1](arg0, arg1, arg2);
        return;
    }
    if (arg0->f2B6 & 0x10) {
        zombie_down_damage(arg0, arg1, arg2);
        return;
    }
    lim = 0;
    if ((arg0->f1AA & 0x40) && arg0->state.bytes.sub != 1) {
        lim = 0x17;
    }
    if (arg0->state.bytes.step == 0 && lim >= arg0->f2BF) {
        if (arg0->f2BE == 1 || arg0->state.bytes.sub == 1) {
            arg0->f2BE = 1;
            arg0->state.word = 0x01050000;
            arg0->f2BF = (actor_rand_u8() & 0xF) + 0x10;
            if ((u8)(arg0->f26E % 3) == 0) {
                p = &arg0->f234[1];
                vec.vx = 0;
                vec.vy = 800;
                vec.vz = 0;
                esp_spawn_basic(0x17D0, arg0->f66, &p->f38, &vec);
                return;
            }
            p = &arg0->f234[8];
            vec.vx = p->f1E;
            vec.vy = p->f22 + 500;
            vec.vz = p->f26;
            p = arg0->f234;
            esp_spawn_basic(0x1000, arg0->f66, &p->f38, &vec);
            return;
        }
        arg0->f2BE = 1;
    }
    if (arg0->f2B6 & 2) {
        arg0->f207 = 1;
        arg0->state.word = 0x01050600;
        if (arg0->state.bytes.sub == 10 && !(arg0->f1AA & 0x80)) {
            zombie_apply_burn_fx(arg0);
            arg0->f2B6 |= 0x800;
        }
        if (arg0->state.bytes.sub == 11) {
            zombie_apply_acid_fx(arg0);
        }
        if (arg0->state.bytes.sub == 9 && !(arg0->f1AA & 0x80)) {
            zombie_apply_char_fx(arg0);
        }
        if (arg0->state.bytes.sub == 14) {
            zombie_spawn_spark_fx(arg0);
        }
        if (arg0->state.bytes.sub == 16) {
            if (!(arg0->f1AA & 0x80) && arg0->f2D6 >= 9) {
                zombie_apply_burn_fx(arg0);
                arg0->f2B6 |= 0x800;
            }
            arg0->f2D6++;
        }
        return;
    }
    if (!(arg0->f2B6 & 0x60) && arg0->f1EE < 0 && (arg0->f26C & 0xC0)) {
        sndmgr_queue_actor_sfx(9, arg0);
        if (arg0->f26C & 0x80) {
            p = &arg0->f234[12];
            arg0->f2B6 |= 0x40;
        } else {
            p = &arg0->f234[9];
            arg0->f2B6 |= 0x20;
        }
        if ((actor_rand_u8() & 1) && arg0->f08 != 0x1E) {
            p15 = &arg0->f234[15];
            p->fB4 = p15->fB4;
            p->fBC = p15->fBC;
            p->fB8 = p15->fB8;
            p->fC0 = p15->fC0;
        }
        esp_spawn_basic(0x1F40, (actor_rand_u8() & 0xFF) << 4, &p->f38, NULL);
        p++;
        {
            u32 flg = p->f00;
            if (g_game_state.f21962 & 8) {
                flg |= 0x1062;
            }
            p->f00 = flg;
        }
        p->f28 = arg0->f66 + 0x800;
        p->f2C = 10;
        p->f2A = -200;
        p->f11E = 0;
        p->f111 = 50;
        p->f2E = 0;
        p->f30 = arg0->f66;
        p->f32 = 0x400;
        esp_spawn_basic(0x1B58, (actor_rand_u8() & 0xFF) << 4, &p->f38, NULL);
    }
    k_zombie_damage_weapon_tbl[arg0->state.bytes.sub - 1][arg0->f26E](arg0, arg1, arg2);
}
