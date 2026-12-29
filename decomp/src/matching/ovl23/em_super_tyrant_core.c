/* Merged Pure-C TU: ovl23/ovl23_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[0x18270];
    s32 gib_timer_flag;
} SuperTyrantGibGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s32 be_flg;
    u8 pad04[0x18];
    u8 local_mtx[0x1C];
    u8 world_mtx[0x20];
    u8 rot_vec[4];
    u16 rot_z;
    u8 pad5E[0x11A];
} SuperTyrantGibPart;
typedef struct {
    u8 pad00[0x234];
    SuperTyrantGibPart *parts;
} SuperTyrantGibWork;
typedef struct {
    u16 part_id;
    s16 yaw_ofs;
    u16 horiz_vel;
    u16 horiz_accel;
    u16 vert_vel;
    s16 air_frames;
    s16 spin_vel;
    s16 spin_accel;
    s16 flip_side;
    s16 blood_active;
} SuperTyrantGibInitState;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    u8 *parts;
} SuperTyrantGibUpdateWork;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x14];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[0x11A];
} SuperTyrantGibUpdatePart;
typedef struct {
    u16 part_id;
    s16 yaw_ofs;
    s16 horiz_vel;
    s16 horiz_accel;
    s16 vert_vel;
    s16 air_frames;
    s16 spin_vel;
    s16 spin_accel;
    s16 flip_side;
    s16 pad;
} SuperTyrantGibState;
typedef struct {
    u16 part_id;
    u8 pad[0x10];
    s16 blood_active;
} SuperTyrantGibBloodEntry;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u32 flags;
    u8 pad04[0x48];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} SuperTyrantPlacePart;
typedef struct {
    u8 pad00[0x1A2];
    u8 col_floor_idx;
    u8 pad1A3[0x91];
    SuperTyrantPlacePart *parts;
} SuperTyrantPlaceWork;
typedef struct {
    u16 id;
    u8 pad[18];
} SuperTyrantGibIdEntry;
typedef struct {
    u8 pad[0x19AAA];
    u16 pl_pos_x_lo;
    u8 pad19AAC[6];
    u16 pl_pos_z_lo;
} SuperTyrantClawGameState;
typedef union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } h;
} PosWord;
typedef struct {
    u8 pad0[0x4C];
    PosWord world_x;
    PosWord world_y;
    PosWord world_z;
    u8 pad58[0x120];
} SuperTyrantClawPart;
typedef struct {
    u8 pad0[0x28];
    PosWord pos_x;
    PosWord pos_y;
    PosWord pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x181];
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 hit_confirmed;
    u8 pad1F6[0x3E];
    u8 *parts;
    u8 pad238[0x54];
    u32 player_dist;
    u8 pad290[0x38];
    s16 prev_claw_x;
    s16 prev_claw_z;
} SuperTyrantClawWork;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct { u8 p0[0x2A]; s16 x; u8 p2[6]; s16 z; u8 p3[0x32]; u16 rot_y; } SuperTyrantAngleWork;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0xC];
    s16 morph_weight;
} SuperTyrantHeartMorph;
typedef struct {
    u8 pad0[0x120];
    SuperTyrantHeartMorph *morph_data;
    u8 pad124[0x54];
} SuperTyrantHeartPart;
typedef struct {
    u8 pad0[0x234];
    SuperTyrantHeartPart *parts;
    u8 pad238[0x82];
    s8 heart_phase;
} SuperTyrantHeartWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SuperTyrantEspVec;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x16];
    u16 world_x_lo;
    u16 pad50;
    u16 world_y_lo;
    u16 pad54;
    u16 world_z_lo;
    u8 pad58[0x120];
} SuperTyrantEspPart;
typedef struct {
    u8 pad00[0x234];
    SuperTyrantEspPart *parts;
} SuperTyrantEspWork;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x206];
    u8 hit_zone;
} SuperTyrantBloodWork;
typedef struct {
    u8 pad00[6];
    s16 yaw_ofs;
    s32 part_idx;
} SuperTyrantHitBloodEntry;
typedef struct {
    u8 pad[0x18264];
    u32 status_flags;
} SuperTyrantBleedGameState;
typedef struct {
    u8 pad[4];
    s32 routine_word;
    u8 pad2[0x248];
    s32 attacker_ptr;
} SuperTyrantStaggerPlayer;
typedef struct { u8 pad[8]; u16 part_idx; u16 flags; } SuperTyrantSparkFxEntry;
typedef struct {
    u8 pad[6];
    s16 esp_param;
    s32 part_idx;
} SuperTyrantBodyFlameEntry;
typedef struct {
    s32 be_flg;
    u8 pad4[0x5C];
    s32 tint_rgb;
    u8 pad64[0xCC];
    s16 char_rot_y;
    s16 char_ofs_y;
    s16 char_ofs_z;
    s16 char_param_0;
    u16 char_flags;
    s16 pad13A;
    s16 char_param_1;
    u8 pad13E[0x3A];
} SuperTyrantCharPart;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad68[0x1CC];
    SuperTyrantCharPart *parts;
} SuperTyrantCharWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SuperTyrantFrontPosVec;
typedef struct {
    s16 x, y, z, pad;
} SuperTyrantKnockbackVec;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x1AC];
    u8 vel_x;
} SuperTyrantKnockbackWork;
typedef struct {
    u8 pad0[0x1827C];
    u8 *room_lights_ptr;
    u8 pad1[0x18538 - 0x18280];
    u8 frame_toggle;
    u8 pad2[0x215FC - 0x18539];
    s16 light_slot_idx;
} SuperTyrantAuraGameState;
typedef struct {
    u8 pad0[0x18264];
    u32 status_flags;
    u8 pad18268[0x17F4];
    u32 event_flags;
    u32 scenario_flags;
    u8 pad19A64[0x46];
    s16 pl_pos_x_lo;
    u8 pad19AAC[0x6];
    s16 pl_pos_z_lo;
    u8 pad19AB4[0x32];
    u16 pl_rot_y;
    u8 pad19AE8[0x142];
    u16 pl_weapon_id;
} SuperTyrantUpdateGameState;
typedef struct SuperTyrantUpdateWork {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } x;
    s32 y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x170];
    s32 anim_data_ptr;
    u8 pad1A8[0x2];
    u16 status_flags;
    u8 pad1AC[0x46];
    s16 hp;
    u8 pad1F4[0x24];
    s32 bone_data_ptr;
    u8 pad21C[0x53];
    u8 hit_cooldown;
    u8 pad270[0x4];
    s16 enraged_flag;
    s16 far_chase_flag;
    u8 pad278[0x40];
    u16 ai_flags;
    u8 pad2BA[0x2];
    void (*fx_cb_primary)(struct SuperTyrantUpdateWork *);
    void (*fx_cb_secondary)(struct SuperTyrantUpdateWork *);
    u8 pad2C4[0x2];
    s8 attack_cooldown;
    u8 pad2C7[0x9];
    u16 dash_timer;
    u8 aura_light_active;
} SuperTyrantUpdateWork;
typedef struct {
    u8 pad0[0x18304];
    void *pl_grab_cb;
    u8 pad18308[0x1734];
    u32 game_flags;
} SuperTyrantInitGameState;
typedef struct {
    u32 be_flg;
    s32 routine_word;
    u8 pad8[0x20];
    u8 pos_x[0x104];
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_ofs_z;
    s16 col_rad_x;
    s16 col_rad_y;
    s16 col_rad_z;
    s16 col_floor;
    s16 col_ceil;
    u8 pad13C[0xAC];
    s32 anim_state;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x14];
    u8 shadow_work[0x55];
    s8 floor_id;
    u8 pad25E[6];
    s16 ai_var_0;
    u8 pad266[2];
    s16 ai_var_1;
    u8 pad26A[2];
    s16 ai_var_2;
    u8 pad26E[2];
    s16 ai_var_3;
    s16 ai_var_4;
    s16 enraged_flag;
    s16 far_chase_flag;
    u8 pad278[0xC];
    s32 scale_param;
    u8 pad288[2];
    s16 sight_range;
    u8 pad28C[0x2C];
    s16 ai_flags;
    s8 heart_phase;
    u8 pad2BB[1];
    s32 fx_cb_primary;
    s32 fx_cb_secondary;
    s8 fx_step_a;
    s8 fx_step_b;
    s8 attack_cooldown;
    u8 pad2C7[9];
    s16 dash_timer;
    s8 aura_light_active;
} SuperTyrantInitWork;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } routine;
    u8 pad08[0x258];
    s16 route_target_x;
    s16 route_target_z;
    u8 pad264[0x12];
    s16 far_chase_flag;
    u8 pad278[0x14];
    u32 player_dist;
    u8 pad290[0x36];
    s8 attack_cooldown;
    s8 prev_player_ang;
    u8 pad2C8[8];
    u16 dash_timer;
} SuperTyrantChaseWork;
typedef struct {
    u8 pad0[0x19C72];
    s16 pl_hp;
} SuperTyrantChaseGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} SuperTyrantSwipeOfsVec;
typedef struct {
    s32 vx, vy, vz;
} SuperTyrantSwipeTargetPos;
typedef struct {
    u8 pad0[0x19A60];
    u32 scenario_flags;
    u8 pad19A64[0x44];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
    u8 pad19AB4[0x102];
    u16 pl_hit_radius;
    u8 pad19BB8[0xBA];
    s16 pl_hp;
} SuperTyrantSwipeGameState;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x181];
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 hit_confirmed;
    u8 pad1F6[0x96];
    u32 player_dist;
    u8 pad290[0x28];
    u16 ai_flags;
    u8 pad2BA[0xC];
    s8 attack_cooldown;
    u8 pad2C7[0x9];
    s16 dash_timer;
} SuperTyrantSwipeWork;

extern s32 k_gte_identity_mtx;
extern s32 g_player_state_word;
extern u32 g_super_tyrant_heart_pulse_step;
extern SuperTyrantHitBloodEntry k_super_tyrant_hit_blood_tbl[];
extern s32 g_super_tyrant_bleed_hit_zone_word;
extern u8 g_super_tyrant_bleed_hit_zone;
extern s32 g_super_tyrant_bleed_saved_zone;
extern SuperTyrantSparkFxEntry k_super_tyrant_spark_fx_tbl[];
extern SuperTyrantSparkFxEntry *g_super_tyrant_spark_fx_cursor;
extern SuperTyrantBodyFlameEntry k_super_tyrant_body_flame_tbl[];
extern s32 g_player_pos;
extern void (*k_super_tyrant_main_state_tbl[])(SuperTyrantUpdateWork *, s32, s32);
extern u16 k_super_tyrant_easy_hp_bonus;
extern u16 k_super_tyrant_normal_hp_bonus;
extern s32 k_super_tyrant_move_think_tbl;
extern s32 k_super_tyrant_move_exec_tbl;
extern SuperTyrantSwipeOfsVec k_super_tyrant_claw_swipe_ofs;

extern void camutil_extract_euler_angles(void *, void *, void *, SVECTOR *);
extern s32 sca_check_actor_collision(VECTOR *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void gte_comp_matrix_asm();
extern s32 pl_apply_damage();
extern void morph_anim_eval_part_and_bones(void *, void *);
extern void actor_turn_toward_yaw();
extern s32 esp_spawn_ext();
extern void actor_trigger_anim_sfx(SuperTyrantUpdateWork *);
extern void col_resolve_actor_all(SuperTyrantUpdateWork *);
extern void col_check_actor_bg(SuperTyrantUpdateWork *, s32);
extern void blk_path_update_enemy_route(SuperTyrantUpdateWork *, void *, s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void super_tyrant_player_grab_update(void);
extern s32 em_util_reset_anim_on_state();
extern void em_util_move_toward_xz(void *, SuperTyrantSwipeTargetPos *, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, SuperTyrantSwipeWork *);
void super_tyrant_set_part_tint(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void super_tyrant_init_gibs(SuperTyrantGibWork *arg0) {
    extern u32 actor_rand_u8(void);
    extern SuperTyrantGibGameState g_game_state;
    extern SuperTyrantGibInitState g_super_tyrant_gib_states[];

    u32 i;
    SuperTyrantGibInitState *p;
    SuperTyrantGibPart *part;
    SVECTOR sv;

    g_game_state.gib_timer_flag = 0x2DE4;
    for (i = 0; i < 15; i++) {
        p = &g_super_tyrant_gib_states[i];
        part = &arg0->parts[p->part_id];
        part->be_flg |= 0x40;
        p->yaw_ofs = (actor_rand_u8() & 0xFF) * 0x10;
        p->horiz_vel += (u32)((s8)actor_rand_u8() / 2);
        p->vert_vel += (s8)actor_rand_u8();
        p->spin_vel = ((s8)actor_rand_u8()) * 2;
        p->spin_accel = 0;
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0;
        camutil_extract_euler_angles(part->local_mtx, part->rot_vec, part->world_mtx, &sv);
        part->rot_z &= 0xFFF;
        p->flip_side = (part->rot_z >= 0x400 && part->rot_z < 0xC00);
        p->air_frames = 0;
    }
}

void super_tyrant_update_gibs(SuperTyrantGibUpdateWork *arg0) {
    extern void camutil_rotate_vec_y();

    extern s32 gte_rot_matrix_yxz();
    extern SuperTyrantGibState g_super_tyrant_gib_states[];

    SVECTOR sp10;
    u32 i;
    SuperTyrantGibUpdatePart *p;

    for (i = 0; i < 15; i++) {
        u8 *base = arg0->parts;
        SuperTyrantGibState *d = &g_super_tyrant_gib_states[i];
        s16 t = ++d->air_frames;
        s32 cur = ((t * 98) * t) / 20;
        s32 prev = (((t - 1) * 98) * (t - 1)) / 20;
        d->vert_vel += cur - prev;
        p = (SuperTyrantGibUpdatePart *)(base + d->part_id * 0x178);
        if (p->world_y >= 0) {
            s32 ang;
            d->horiz_vel = d->horiz_vel / 20;
            d->vert_vel = d->vert_vel / -28;
            p->world_y = 0;
            d->air_frames = 0;
            ang = p->rot_z & 0xFFF;
            p->rot_z = ang;
            if (ang < 0x400 || ang >= 0xC00) {
                d->spin_accel = (ang < 0x400) ? 10 : -10;
            } else {
                d->spin_accel = (ang > 0x800) ? 10 : -10;
            }
        }
        p->rot_z += d->spin_vel;
        d->spin_vel += d->spin_accel;
        p->rot_z &= 0xFFF;
        {
            s16 side = (p->rot_z >= 0x400 && p->rot_z < 0xC00);
            if (d->spin_accel != 0) {
                if (side != d->flip_side) {
                    d->spin_vel = d->spin_vel / -20;
                }
            } else {
                d->flip_side = side;
            }
        }
        if (d->spin_vel < 10 && p->rot_z >= 0x3F7 && p->rot_z < 0x40A) {
            d->spin_vel = 0;
            d->spin_accel = 0;
        }
        if (d->spin_vel < 10 && p->rot_z >= 0xBF7 && p->rot_z < 0xC0A) {
            d->spin_vel = 0;
            d->spin_accel = 0;
        }
        sp10.vx = d->horiz_vel;
        sp10.vz = 0;
        camutil_rotate_vec_y((s16)(arg0->rot_y + d->yaw_ofs), &sp10, &sp10);
        p->world_x += sp10.vx;
        p->world_y += d->vert_vel;
        p->world_z += sp10.vz;
        gte_rot_matrix_yxz(&p->rot_x, p->world_mtx);
        d->horiz_vel += d->horiz_accel;
    }
}

void super_tyrant_spawn_gib_blood(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic();
    extern SuperTyrantGibBloodEntry g_super_tyrant_gib_states[];

    s16 sp10[3];
    SuperTyrantGibBloodEntry *p;
    u8 *temp_s1;
    u32 i;

    i = 0;
    p = g_super_tyrant_gib_states;
    for (; i < 15; i++, p++) {
        temp_s1 = (*(u8 **)((s8 *)(arg0) + (0x234))) + p->part_id * 0x178;
        if (p->blood_active != 0) {
            sp10[2] = 0;
            sp10[1] = 0;
            sp10[0] = 0;
            esp_spawn_basic(0x040E2000, (actor_rand_u8() & 0xFF) * 0x10, temp_s1 + 0x38, sp10);
        }
    }
}

void super_tyrant_place_gibs(SuperTyrantPlaceWork *arg0, s16 arg1, s16 arg2) {
    extern SuperTyrantGibIdEntry g_super_tyrant_gib_states[];

    s32 pad[2];
    VECTOR v;
    u32 i;
    SuperTyrantPlacePart *p;

    for (i = 0; i < 15; i++) {
        s32 x = arg1 + 14547;
        s32 z = arg2 + 14636;
        p = &arg0->parts[g_super_tyrant_gib_states[i].id];
        p->world_x = x + p->world_x;
        p->world_z = z + p->world_z;
        v.vx = p->world_x;
        v.vy = 0;
        v.vz = p->world_z;
        if (sca_check_actor_collision(&v, 0, 1 << arg0->col_floor_idx, 0x400) != 0) {
            p->flags = 0;
        }
        super_tyrant_set_part_tint(arg0, g_super_tyrant_gib_states[i].id, 0x40, 0x40, 0x40);
    }
}

s32 super_tyrant_check_claw_hit(SuperTyrantClawWork *arg0, s32 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5) {
    extern s16 actor_atan2_xz(s32, s32, s32, s32);
    extern void esp_spawn_basic(u32, s32, void *, SVec *);
    extern SuperTyrantClawGameState g_game_state;
    extern SuperTyrantClawWork g_player_actor;

    SVec vec;
    SuperTyrantClawWork *pl = &g_player_actor;
    SuperTyrantClawPart *part;
    s16 old_x, old_z;
    s32 dx, dz;
    u32 dist;
    s32 a0, a1, tmp;
    s32 pa;
    u32 half, d1;

    old_x = arg0->prev_claw_x;
    old_z = arg0->prev_claw_z;
    part = (SuperTyrantClawPart *)((u32)(arg1 * 0x178) + (u32)arg0->parts);
    arg0->prev_claw_x = part->world_x.h.lo;
    arg0->prev_claw_z = part->world_z.h.lo;
    if (arg0->anim_frame < arg2 || arg0->anim_frame > arg3) {
        return 0;
    }
    dist = gte_sqrt_u32((arg0->pos_x.l - part->world_x.l) * (arg0->pos_x.l - part->world_x.l) + (arg0->pos_z.l - part->world_z.l) * (arg0->pos_z.l - part->world_z.l));
    dist += gte_sqrt_u32((arg0->pos_x.l - old_x) * (arg0->pos_x.l - old_x) + (arg0->pos_z.l - old_z) * (arg0->pos_z.l - old_z));
    d1 = dist + 500;
    dist = d1 + arg5;
    half = dist >> 1;
    if (arg0->hit_confirmed == 0 && arg0->player_dist < half) {
        a0 = actor_atan2_xz(arg0->pos_x.h.lo, arg0->pos_z.h.lo, old_x, old_z);
        a1 = actor_atan2_xz(arg0->pos_x.h.lo, arg0->pos_z.h.lo, part->world_x.h.lo, part->world_z.h.lo);
        if (a1 < a0) {
            tmp = a0;
            a0 = a1;
            a1 = tmp;
        }
        a1 = (a1 - a0) & 0xFFF;
        if (a1 >= 0x800) {
            a0 = a1 + a0 - 0x1000;
            a1 = 0x1000 - a1;
        }
        a0 -= arg4;
        a1 += arg4 * 2;
        pa = (actor_atan2_xz(arg0->pos_x.h.lo, arg0->pos_z.h.lo, pl->pos_x.h.lo, pl->pos_z.h.lo) - a0) & 0xFFF;
        if (pa > 0 && pa < a1) {
            vec.x = g_game_state.pl_pos_x_lo;
            vec.y = part->world_y.h.lo;
            vec.z = g_game_state.pl_pos_z_lo;
            esp_spawn_basic(0x62800, arg0->rot_y, &k_gte_identity_mtx, &vec);
            arg0->hit_confirmed = 1;
            return 1;
        }
    }
    return 0;
}

s32 super_tyrant_angle_to_player(SuperTyrantAngleWork *arg0) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern SuperTyrantAngleWork g_player_actor;
 s16 d; s16 r; d = (actor_atan2_xz(arg0->x, arg0->z, g_player_actor.x, g_player_actor.z) - arg0->rot_y) & 0xFFF; r = d; if (d > 0x800) r = d | 0xF000; { s32 t; do { t = (s16)r; } while (0); return (s16)t; } }

void super_tyrant_unused_stub(void) {

}

typedef struct {
    u8 pad00[0x08];
    u8 local_mtx[0x44];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} SuperTyrantFootPart;

typedef struct {
    u8 pad00[0x14];
    u8 root_mtx[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    SuperTyrantFootPart *parts;
} SuperTyrantFootActor;

void super_tyrant_anchor_foot_pos(SuperTyrantFootActor *arg0, s32 arg1) {
    extern void gte_rot_matrix_yxz();

    MATRIX mtx;
    SuperTyrantFootPart *p;
    void *m;

    m = arg0->root_mtx;
    p = arg0->parts;
    gte_rot_matrix_yxz(arg0->rot, m);
    gte_comp_matrix_asm(m, p->local_mtx, &mtx);
    p = &p[arg1 * 17 + 3];
    gte_comp_matrix_asm(&mtx, p[-2].local_mtx, &mtx);
    gte_comp_matrix_asm(&mtx, p[-1].local_mtx, &mtx);
    gte_comp_matrix_asm(&mtx, p[0].local_mtx, &mtx);
    arg0->pos_x -= mtx.t[0] - p->world_x;
    arg0->pos_z -= mtx.t[2] - p->world_z;
}

void super_tyrant_damage_player(void *arg0) {
    if (pl_apply_damage(arg0, 0) & 2) {
        g_player_state_word = 0x03000000;
    }
}

enum SuperTyrantHeartPhase {
    STYR_HEART_INIT       = 0,
    STYR_HEART_EXPAND_IN  = 1,
    STYR_HEART_EXPAND_OUT = 2,
    STYR_HEART_SHRINK_IN  = 3,
    STYR_HEART_SHRINK_OUT = 4
};

enum SuperTyrantBleedTick {
    STYR_BLEED_TICK_START  = 0,
    STYR_BLEED_TICK_BURST1 = 4,
    STYR_BLEED_TICK_BURST2 = 7,
    STYR_BLEED_TICK_FINAL  = 10
};

enum SuperTyrantClawSwipeStep {
    STYR_SWIPE_INIT   = 0,
    STYR_SWIPE_ACTIVE = 1,
    STYR_SWIPE_FINISH = 2
};

void super_tyrant_update_heart_pulse(SuperTyrantHeartWork *arg0) {
    SuperTyrantHeartPart *part = &arg0->parts[5];

    switch (arg0->heart_phase) {
    case STYR_HEART_INIT:
        g_super_tyrant_heart_pulse_step = 0;
        arg0->heart_phase++;
    case STYR_HEART_EXPAND_IN:
        part->morph_data->morph_weight = (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / 100U;
        morph_anim_eval_part_and_bones(arg0, part);
        if (++g_super_tyrant_heart_pulse_step == 10) {
            arg0->heart_phase++;
        }
        break;
    case STYR_HEART_EXPAND_OUT:
        if (--g_super_tyrant_heart_pulse_step == 0) {
            arg0->heart_phase++;
        }
        part->morph_data->morph_weight = 0x1000 - (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / 100U;
        morph_anim_eval_part_and_bones(arg0, part);
        break;
    case STYR_HEART_SHRINK_IN:
        part->morph_data->morph_weight = 0x1000 - (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / 100U;
        morph_anim_eval_part_and_bones(arg0, part);
        if (++g_super_tyrant_heart_pulse_step == 10) {
            arg0->heart_phase++;
        }
        break;
    case STYR_HEART_SHRINK_OUT:
        if (--g_super_tyrant_heart_pulse_step == 0) {
            arg0->heart_phase = 1;
        }
        part->morph_data->morph_weight = (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / 100U;
        morph_anim_eval_part_and_bones(arg0, part);
        break;
    }
}

u32 super_tyrant_roll_flinch_bag(s32 arg0, u32 *arg1, u32 *arg2) {
    extern s32 actor_rand_u8();

    u32 temp_s0;
    u32 temp_v0;
    u32 temp_v1;
    u32 temp_v1_2;

    temp_v1_2 = *arg1;
    if ((temp_v1_2 >= 0x21U) || (temp_v0 = temp_v1_2 - 1, *arg1 = temp_v0, (temp_v0 == 0))) {
        temp_s0 = arg0 & 0xFF;
        *arg1 = temp_s0;
        *arg2 = 0x80000000U >> ((u32) (actor_rand_u8() & 0xFF) % temp_s0);
    }
    temp_v1 = *arg2;
    *arg2 = temp_v1 * 2;
    return temp_v1 >> 0x1F;
}

void super_tyrant_spawn_world_esp(SuperTyrantEspWork *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern void gte_apply_matrix_sv_asm(void *, s32, SuperTyrantEspVec *);

    extern void esp_spawn_basic(s32, s32, void *, SuperTyrantEspVec *);

    SuperTyrantEspVec sv;
    SuperTyrantEspPart *p;

    p = &arg0->parts[arg5];
    gte_apply_matrix_sv_asm(p->world_mtx, arg6, &sv);
    sv.vx += p->world_x_lo;
    sv.vy += p->world_y_lo;
    sv.vz += p->world_z_lo;
    esp_spawn_basic((arg1 << 24) | (arg2 << 16) | arg3, (s16)arg4, &k_gte_identity_mtx, &sv);
}

void super_tyrant_spawn_part_esp(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern s32 esp_spawn_basic();

    esp_spawn_basic((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s16)arg4, (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg5 * 0x178) + 0x38, arg6);
}

void super_tyrant_spawn_hit_blood(SuperTyrantBloodWork *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern s32 actor_rand_u8(void);

    extern u8 actor_same_facing_hemi(SuperTyrantBloodWork *, void *);
    extern s32 g_player_actor;

    s32 base;
    u32 n;
    SuperTyrantHitBloodEntry *e;

    base = 0;
    n = 36;
    if (arg5 & 2) {
        if (actor_same_facing_hemi(arg0, &g_player_actor)) {
            base = 18;
        }
        n = 18;
    }
    if (arg5 & 1) {
        n = 6;
        base += (u8)(arg0->hit_zone % 3) * 6;
    }
    while (arg1--) {
        e = &k_super_tyrant_hit_blood_tbl[base + (u32)(actor_rand_u8() & 0xFF) % n];
        if (arg5 & 4) {
            super_tyrant_spawn_part_esp(arg0, arg2, arg3, arg4, arg0->rot_y + e->yaw_ofs, e->part_idx, e);
        } else {
            super_tyrant_spawn_world_esp(arg0, arg2, arg3, arg4, arg0->rot_y + e->yaw_ofs, e->part_idx, e);
        }
    }
}

void super_tyrant_tick_bleed_fx(void *arg0) {
    extern SuperTyrantBleedGameState g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2C4)));
    switch (temp_v1) {
    case STYR_BLEED_TICK_START:
        g_super_tyrant_bleed_hit_zone_word = (s32) (*(u8 *)((s8 *)(arg0) + (0x26E)));
        super_tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x2000, 3);
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = super_tyrant_tick_bleed_fx;
        (*(u8 *)((s8 *)(arg0) + (0x2C4)))++;
        return;
    case STYR_BLEED_TICK_BURST1:
    case STYR_BLEED_TICK_BURST2:
    case STYR_BLEED_TICK_FINAL:
        g_super_tyrant_bleed_saved_zone = (s32) (*(u8 *)((s8 *)(arg0) + (0x26E)));
        (*(u8 *)((s8 *)(arg0) + (0x26E))) = g_super_tyrant_bleed_hit_zone;
        if (g_game_state.status_flags & 0x40) {
            super_tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1800, 3);
        }
        (*(u8 *)((s8 *)(arg0) + (0x26E))) = (*(u8 *)((s8 *)(&g_super_tyrant_bleed_saved_zone) + (3)));
        if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0xA) {
            (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = NULL;
        }
    default:
        (*(u8 *)((s8 *)(arg0) + (0x2C4)))++;
        return;
    }
}

void super_tyrant_stagger_player(s32 arg0) {
    extern s32 actor_same_facing_hemi();
    extern SuperTyrantStaggerPlayer g_player_actor;

    SuperTyrantStaggerPlayer *p = &g_player_actor;
    p->attacker_ptr = arg0;
    p->routine_word = 0x02000000;
    ((u8 *)p)[5] += actor_same_facing_hemi(arg0, p);
}

typedef struct {
    u8 pad00[4];
    union {
        s32 state_word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 step;
            u8 substep;
        } bytes;
    } state;
    u8 pad08[0x20];
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_x;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_y;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x1BC];
    s32 hit_param_a;
    s32 hit_param_b;
    u8 pad22C[0x24];
    void *attacker;
} SuperTyrantPlayerRef;

void super_tyrant_knockback_player(SuperTyrantPlayerRef *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 actor_same_facing_hemi();
    extern SuperTyrantPlayerRef g_player_actor;

    SuperTyrantPlayerRef *pl;

    pl = &g_player_actor;
    pl->state.state_word = 0x05010000;
    if (actor_same_facing_hemi(arg0, pl) & 0xFF) {
        actor_turn_toward_yaw(pl, arg0->rot_y, 0x200);
        pl->state.bytes.sub_state++;
    } else {
        actor_turn_toward_yaw(pl, (s16) ((u16) arg0->rot_y - 0x800), 0x200);
    }
    pl->attacker = arg0;
    pl->hit_param_a = arg0->hit_param_a;
    pl->hit_param_b = arg0->hit_param_b;
}

void super_tyrant_tick_spark_fx(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();

    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0) {
        g_super_tyrant_spark_fx_cursor = k_super_tyrant_spark_fx_tbl;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = super_tyrant_tick_spark_fx;
        (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
        return;
    }
    do {
        if (!(g_super_tyrant_spark_fx_cursor->flags & 2)) {
            temp_s0 = temp_s3 + (g_super_tyrant_spark_fx_cursor->part_idx * 0x178) + 0x38;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1400) | 0x06000000, 0, temp_s0, g_super_tyrant_spark_fx_cursor);
        }
    } while ((g_super_tyrant_spark_fx_cursor++)->flags & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0x15) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
}

void super_tyrant_spawn_body_flames(void *arg0) {
    u32 i;
    s32 base = (*(s32 *)((s8 *)(arg0) + (0x234)));

    for (i = 0; i < 14; i++) {
        esp_spawn_ext(
            k_super_tyrant_body_flame_tbl[i].esp_param | 0x05030000,
            ((*(s16 *)((s8 *)(arg0) + (0x66))) << 0x10) | (i + 0x90),
            base + (k_super_tyrant_body_flame_tbl[i].part_idx * 0x178) + 0x38,
            &k_super_tyrant_body_flame_tbl[i]
        );
    }
}

void super_tyrant_char_part(SuperTyrantCharWork *arg0, s32 arg1) {
    SuperTyrantCharPart *p = &arg0->parts[arg1];
    u16 rot;

    p->be_flg |= 0x4A;
    rot = arg0->rot_y;
    p->char_flags = 0x8000;
    p->char_ofs_z = 0;
    p->char_ofs_y = -10;
    p->char_param_0 = 0;
    p->char_param_1 = 0;
    p->tint_rgb = 0x202038;
    p->char_rot_y = rot + 0x800;
}

void super_tyrant_scale_sound_up(void) {
    extern s16 g_mirror_normal_disp_table[];

    u32 i;
    for (i = 0; i < 30; i++) {
        g_mirror_normal_disp_table[i] *= 6;
    }
}

void super_tyrant_scale_sound_down(void) {
    extern u16 g_mirror_normal_disp_table[];

    u32 i;
    for (i = 0; i < 30; i++) {
        g_mirror_normal_disp_table[i] = (s16)g_mirror_normal_disp_table[i] / 6;
    }
}

void super_tyrant_set_part_tint(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void *temp_v1;

    temp_v1 = (arg1 * 0x178) + (*(s32 *)((s8 *)(arg0) + (0x234)));
    (*(s32 *)((s8 *)(temp_v1) + (0x60))) = (s32) (((*(s32 *)((s8 *)(temp_v1) + (0x60))) & 0xFF000000) | ((arg4 << 0x10) | (arg3 << 8) | arg2));
}

void super_tyrant_position_player_front(SuperTyrantPlayerRef *arg0, s32 arg1) {
    extern s32 actor_atan2_xz();
    extern void camutil_rotate_vec_y();
    extern SuperTyrantPlayerRef g_player_actor;

    SuperTyrantFrontPosVec sv;
    SuperTyrantPlayerRef *pl;
    s16 z;
    s16 az;

    pl = &g_player_actor;
    sv.vx = arg1;
    sv.vy = 0;
    sv.vz = 0;
    camutil_rotate_vec_y(arg0->rot_y, &sv, &sv);
    sv.vx += arg0->pos_x.half.lo;
    az = arg0->pos_z.half.lo;
    pl->pos_x.full = sv.vx;
    z = sv.vz + az;
    pl->pos_z.full = z;
    sv.vz = z;
    pl->rot_y = actor_atan2_xz(pl->pos_x.half.lo, pl->pos_z.half.lo, arg0->pos_x.half.lo, arg0->pos_z.half.lo) - 0x32;
}

void super_tyrant_apply_knockback_vel(SuperTyrantKnockbackWork *arg0, s16 arg1) {
    extern void gte_rot_matrix_yxz(SuperTyrantKnockbackVec *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, void *, SuperTyrantKnockbackVec *);

    SuperTyrantKnockbackVec vec;
    MATRIX mat;

    vec.y = arg1;
    vec.x = 0;
    vec.z = 0;
    gte_rot_matrix_yxz(&vec, &mat);
    gte_apply_matrix_sv_asm(&mat, &arg0->vel_x, &vec);
    arg0->pos_x += vec.x;
    arg0->pos_z += vec.z;
}

typedef struct {
    u8 pad00[3];
    u8 flags;
    u8 pad04[6];
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 pad0D[0x0F];
    u16 pos_x;
    s16 pos_y;
    u16 pos_z;
    u8 pad22[4];
    s16 range;
} SuperTyrantAuraLight;

typedef struct {
    u8 pad00[0x2C];
    SuperTyrantAuraLight *lights;
} SuperTyrantRoomLights;

void super_tyrant_update_aura_light(SuperTyrantPlayerRef *arg0) {
    extern SuperTyrantAuraGameState g_game_state;

    SuperTyrantAuraLight *light;

    light = ((SuperTyrantRoomLights *)g_game_state.room_lights_ptr)->lights + g_game_state.light_slot_idx;
    if (g_game_state.frame_toggle != 0) {
        light->color_r = 0xC8;
        light->color_g = 0x5F;
        light->color_b = 0;
        light->range = 0x2710;
    } else {
        light->color_r = 0xAA;
        light->color_g = 0x46;
        light->color_b = 0;
        light->range = 0x1B58;
    }
    light->flags = 0;
    light->pos_x = (u16)arg0->pos_x.half.lo;
    light->pos_y = (u16)arg0->pos_y.half.lo - 0x1194;
    light->pos_z = (u16)arg0->pos_z.half.lo;
}

void super_tyrant_update(SuperTyrantUpdateWork *arg0) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern SuperTyrantUpdateGameState g_game_state;

    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (g_game_state.scenario_flags & 0x20000000) {
        return;
    }
    if (arg0->hit_cooldown & 0x7F) {
        arg0->hit_cooldown--;
    }
    if (g_game_state.pl_weapon_id == 0x11) {
        arg0->hit_cooldown |= 0x80;
    } else {
        arg0->hit_cooldown &= ~0x80;
    }
    if ((arg0->ai_flags & 2) && (g_game_state.event_flags & 0x40000) && statmenu_has_weapon_ammo(g_game_state.pl_weapon_id & 0xFFF) != 0) {
        g_game_state.event_flags &= ~0x40000;
        if (!(arg0->status_flags & 0x4000)) {
            s16 ang = (actor_atan2_xz(g_game_state.pl_pos_x_lo, g_game_state.pl_pos_z_lo, arg0->x.s.lo, arg0->z.s.lo) - g_game_state.pl_rot_y) & 0xFFF;
            if (ang > 0x800) {
                ang |= 0xF000;
            }
            if (g_game_state.status_flags & 0x40) {
                s32 d = ang;
                if (d < 0) {
                    d = -d;
                }
                if (d < 0x12C) {
                    arg0->state.w = 0x03000000;
                    g_game_state.status_flags &= ~0x40;
                }
            }
        }
    }
    arg0->far_chase_flag = 0;
    k_super_tyrant_main_state_tbl[arg0->state.b.b0](arg0, arg0->anim_data_ptr, arg0->bone_data_ptr);
    if (!(arg0->ai_flags & 4)) {
        super_tyrant_update_heart_pulse(arg0);
    }
    if (arg0->aura_light_active != 0) {
        super_tyrant_update_aura_light(arg0);
    }
    actor_trigger_anim_sfx(arg0);
    if (arg0->fx_cb_primary != NULL) {
        arg0->fx_cb_primary(arg0);
    }
    if (arg0->fx_cb_secondary != NULL) {
        arg0->fx_cb_secondary(arg0);
    }
    col_resolve_actor_all(arg0);
    col_check_actor_bg(arg0, 0x400);
    if (arg0->hp < 0x4E20) {
        arg0->enraged_flag = 1;
    }
    if (arg0->hp < 0x2710) {
        arg0->hp = 0x2710;
    }
    if (arg0->attack_cooldown > 0) {
        arg0->attack_cooldown--;
    }
    arg0->dash_timer++;
}

void super_tyrant_init(SuperTyrantInitWork *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern SuperTyrantInitGameState g_game_state;

    g_game_state.pl_grab_cb = (void *)super_tyrant_player_grab_update;
    arg0->routine_word = 0x01080000;
    arg0->anim_state = 0;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
    arg0->floor_id = 5;
    arg0->ai_var_2 = 0;
    arg0->ai_var_1 = 0;
    arg0->ai_var_0 = 0;
    arg0->be_flg |= 0x1C000000;
    if (g_game_state.game_flags & 0x20) {
        arg0->hp = k_super_tyrant_easy_hp_bonus + 20000;
    } else {
        arg0->hp = k_super_tyrant_normal_hp_bonus + 20000;
    }
    arg0->ai_flags = 2;
    arg0->scale_param = 1;
    arg0->heart_phase = 0;
    arg0->col_rad_y = -1800;
    arg0->fx_step_a = 0;
    arg0->fx_step_b = 0;
    arg0->fx_cb_primary = 0;
    arg0->fx_cb_secondary = 0;
    arg0->attack_cooldown = 0;
    arg0->dash_timer = 0;
    arg0->aura_light_active = 0;
    arg0->ai_var_3 = 0;
    arg0->ai_var_4 = 0;
    arg0->enraged_flag = 0;
    arg0->far_chase_flag = 0;
    arg0->col_ofs_z = 0;
    arg0->col_rad_x = 0;
    arg0->col_ofs_x = 1000;
    arg0->col_ceil = 1800;
    arg0->col_rad_z = 1000;
    arg0->col_ofs_y = 1000;
    arg0->col_floor = 1000;
    arg0->sight_range = 800;
    super_tyrant_spawn_body_flames(arg0);
    shadow_alloc_slot(arg0->shadow_work, 0, 0x02EE0226, 0, arg0->pos_x);
}

void super_tyrant_move(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&k_super_tyrant_move_think_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    ((s32 (*)(void *, s32, s32)) (&k_super_tyrant_move_exec_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    em_util_reset_anim_on_state(arg0, (*(s32 *)((s8 *)(arg0) + (0x2B4))));
    (*(s32 *)((s8 *)(arg0) + (0x2B4))) = (s32) (*(s32 *)((s8 *)(arg0) + (4)));
}

void super_tyrant_idle_think(void) {

}

void super_tyrant_idle_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x050A0000;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
    }
}

void super_tyrant_chase_think(void) {

}

static inline s32 iabs(s32 x) {
    return x < 0 ? -x : x;
}

void super_tyrant_chase_exec(SuperTyrantChaseWork *arg0) {
    extern s32 actor_rand_u8(void);

    extern void actor_turn_toward_xz(SuperTyrantChaseWork *, s32, s32, s32);
    extern void em_util_step_anim_move_xz(SuperTyrantChaseWork *, s32, s32, s32);
    extern SuperTyrantChaseGameState g_game_state;

    s16 ang = super_tyrant_angle_to_player(arg0);

    if (arg0->player_dist >= 0xAF1U) {
        arg0->far_chase_flag = 1;
    }
    if (g_game_state.pl_hp < 0) {
        arg0->routine.w = 0x01060000;
        return;
    }
    if (arg0->dash_timer >= 0xDDU && iabs(ang) < 0x12C && arg0->player_dist >= 0xDADU) {
        arg0->routine.w = 0x01040000;
        arg0->dash_timer = 0;
    } else if (g_game_state.pl_hp >= 0 && arg0->attack_cooldown == 0) {
        u32 dist = 0x8FC;
        if ((actor_rand_u8() & 0x3F) == 1) {
            dist = 0xA28;
        }
        if (g_game_state.pl_hp < 0x51) {
            dist = 0x76C;
        }
        if (arg0->player_dist < dist) {
            if (g_game_state.pl_hp >= 0x29) {
                if (iabs(ang) < 0x190) {
                    if (arg0->prev_player_ang < ang && (u32)(actor_rand_u8() & 3) < 3U) {
                        arg0->routine.w = 0x01030000;
                    } else if (ang < 0x8C && (u32)(actor_rand_u8() & 3) < 3U) {
                        arg0->routine.w = 0x01020000;
                    } else {
                        arg0->routine.w = 0x01030000;
                    }
                } else {
                    goto far_check;
                }
            } else {
                arg0->routine.w = 0x01030000;
            }
        } else {
        far_check:
            dist = 0x1964;
            if ((actor_rand_u8() & 0x3F) == 0x17) {
                dist = 0x157C;
            }
            if (arg0->player_dist > dist && arg0->player_dist < 0x1D4CU && iabs(ang) < 0x12C && arg0->attack_cooldown == 0) {
                arg0->routine.w = 0x01040000;
            } else {
                actor_turn_toward_xz(arg0, arg0->route_target_x, arg0->route_target_z, 0x20);
            }
        }
    }
    if (arg0->routine.b.b2 == 0) {
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        actor_turn_toward_xz(arg0, arg0->route_target_x, arg0->route_target_z, 0x20);
    }
    arg0->prev_player_ang = ang;
}

void super_tyrant_claw_swipe_think(void) {

}

void super_tyrant_claw_swipe_exec(SuperTyrantSwipeWork *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(SuperTyrantSwipeWork *, s32, s32, s32);
    extern void camutil_rotate_vec_y(s16, SuperTyrantSwipeOfsVec *, SuperTyrantSwipeOfsVec *);
    extern SuperTyrantSwipeGameState g_game_state;
    extern s32 g_player_actor;

    SuperTyrantSwipeOfsVec sv = k_super_tyrant_claw_swipe_ofs;
    SuperTyrantSwipeTargetPos pos;
    s32 ang;

    ang = super_tyrant_angle_to_player(arg0);
    switch (arg0->state.b.b2) {
    case STYR_SWIPE_INIT:
        arg0->hit_confirmed = 0;
        arg0->anim_frame = 0;
        arg0->state.b.b2++;
    case STYR_SWIPE_ACTIVE:
        if (super_tyrant_check_claw_hit(arg0, 0xA, 0xE, 0x13, 0xC8, g_game_state.pl_hit_radius) != 0) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(0xD, 0xC8, 0x28, 2);
            super_tyrant_stagger_player(arg0);
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->attack_cooldown = 0x1E;
            if (!(arg0->ai_flags & 8)) {
                arg0->dash_timer = 0;
                super_tyrant_damage_player(0xF);
            }
        }
        arg0->state.b.b2 += em_util_step_anim_move_xz(arg0, 2, 0xF, 0);
        actor_turn_toward_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 0x10);
        if (arg0->ai_flags & 8) {
            g_game_state.scenario_flags |= 0x01000000;
            if (arg0->hit_confirmed != 0 && (u16)(ang + 0x95) < 0x1C1U && arg0->player_dist < 0x708) {
                actor_turn_toward_xz(&g_player_actor, arg0->pos_x, arg0->pos_z, 0x80);
                camutil_rotate_vec_y(arg0->rot_y, &sv, &sv);
                pos.vx = arg0->pos_x + sv.vx;
                pos.vz = arg0->pos_z + sv.vz;
                em_util_move_toward_xz(&g_player_pos, &pos, 0x96);
            }
        }
        if (arg0->anim_frame == 0x14) {
            if (arg0->hit_confirmed != 0 && g_game_state.pl_hp >= 0 && (u16)(ang + 0x95) < 0x1C1U && arg0->player_dist < 0x708) {
                arg0->state.w = 0x01050000;
            }
            if (arg0->anim_frame == 0x14 && (arg0->ai_flags & 8)) {
                arg0->state.w = 0x01050000;
            }
        }
        break;
    case STYR_SWIPE_FINISH:
        arg0->state.w = 0x01010000;
        break;
    }
}

void super_tyrant_double_slash_think(void) {

}
