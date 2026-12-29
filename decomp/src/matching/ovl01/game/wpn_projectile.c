/* Merged Pure-C TU: ovl01/game/ovl01_mod_174 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef enum BowgunBoltState {
    BOWGUN_BOLT_SPAWN             = 0,
    BOWGUN_BOLT_FLY               = 1,
    BOWGUN_BOLT_HIT_WALL_INIT     = 2,
    BOWGUN_BOLT_HIT_WALL_WOBBLE   = 3,
    BOWGUN_BOLT_DESPAWN           = 4,
    BOWGUN_BOLT_STUCK_ENEMY_INIT  = 5,
    BOWGUN_BOLT_STUCK_ENEMY_BLEED = 6
} BowgunBoltState;

typedef struct {
    u8 pad0[0x215F8];
    s32 stage_room_packed;
} GameStateStage;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    u16 x;
    u16 y;
    s16 z;
} Vec3us;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 tx;
    s32 ty;
    s32 tz;
} GteMatrix;
typedef struct BowgunActor BowgunActor;
typedef struct BowgunBoltPart BowgunBoltPart;
struct BowgunBoltPart {
    s32 flags;
    s32 rel_rot_0;
    s32 rel_mtx;
    u8 pad0C[0x10];
    s32 rel_tx;
    s32 rel_ty;
    s32 rel_tz;
    u8 pad28[0x10];
    GteMatrix mat;
    u8 pad58[0xC];
    void *parent_mtx;
    u8 pad68[0xA9];
    s8 wobble_dir;
    s8 water_splash_done;
    u8 pad113[3];
    s16 hitbox_yaw;
    u8 pad118[4];
    s16 timer;
    u16 impact_y;
    u8 pad120[4];
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[2];
    void *parent_part;
    u8 state;
    u8 hit_bone_idx;
    u16 flight_yaw;
    BowgunActor *hit_enemy;
    u8 pad138[0x40];
};
struct BowgunActor {
    u32 flags;
    u8 pad04[4];
    u8 actor_id;
    u8 pad09[0x1D7];
    u16 hit_vel_x;
    u16 hit_vel_y;
    u16 hit_vel_z;
    u8 pad1E6[0x4E];
    BowgunBoltPart *parts_work;
    u8 pad238[0x64];
    BowgunBoltPart *stuck_bolt_part;
};
typedef struct {
    s16 a[4];
} Arr4s;
typedef union {
    s32 l;
    struct {
        s16 h;
        s16 l;
    } s;
} S32Split;
typedef struct {
    S32Split x;
    s32 y;
    S32Split z;
} PosVec;
typedef struct {
    s16 off_x;
    s16 off_z;
    s16 half_w;
    s16 half_d;
} HitBox;
typedef struct {
    u32 dmg_packed;
    u32 stun_flags;
    u8 pad08[0x0C];
} DmgEntry;
typedef struct EnemyHitObj {
    u32 flags;
    union {
        u32 l;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } state;
    u8 actor_id;
    u8 pad09[0x1F];
    S32Split pos_x;
    s32 pos_y;
    S32Split pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0xB8];
    u8 world_mtx[0x14];
    s16 center_y_off;
    u8 pad136[4];
    u16 half_height;
    u8 pad13C[0x66];
    u8 floor_no;
    u8 pad1A3[7];
    u16 status_flags;
    u8 pad1AC[0x46];
    s16 hp;
    u8 pad1F4[0x78];
    u16 hit_dir_flags;
    u8 hit_zone;
    u8 invuln_timer;
    u8 pad270[0x1A];
    s16 hit_radius_bonus;
    u8 pad28C[0x0C];
    u32 prev_state;
} EnemyHitObj;
typedef struct {
    u8 pad00[0x18288];
    EnemyHitObj *player_actor;
    EnemyHitObj **enemy_list_end;
    u8 pad18290[0x17E6];
    u8 enemy_count;
} GameStateEnemyHit;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;
typedef struct {
    u32 flags;
    s32 state;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x100];
    s16 center_y_off;
    u8 pad136[4];
    u16 half_height;
    u8 pad13C[0x6E];
    u16 status_flags;
    u8 pad1AC[0x46];
    s16 hp;
    u8 pad1F4[0x78];
    u16 hit_dir_flags;
    u8 pad26E;
    u8 invuln_timer;
} PlayerHitWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flags;
    u8 pad19A60[0x2D8];
    PlayerHitWork *player_ptrs[2];
    u8 pad19D40[0x7C20];
    u16 partner_hp;
} GameStatePlayerHit;
typedef struct {
    u8 pad0[0x18210];
    s8 analog_stick_x;
    s8 analog_stick_y;
    u8 pad18212[0x4C];
    u16 pad_held;
    u8 pad18260[0x8];
    u32 pad_trigger;
    u8 pad1826C[0x180E];
    u16 weapon_status_flags;
    u8 pad19A7C[0x7A2C];
    u32 config_flags;
} GameStateAim;
typedef struct {
    u8 pad0[6];
    union {
        s16 h;
        struct {
            u8 state;
            u8 sub_state;
        } b;
    } state_sub;
    u8 pad08[0x20];
    s16 pos_x;
    u8 pad2A[0x3C];
    u16 rot_y;
    u8 pad68[0x142];
    u16 weapon_id_flags;
    u8 pad1AC[0x3C];
    s32 anim_seq_state;
    u8 pad1EC[4];
    union {
        u16 raw;
        struct {
            u16 top : 3;
            u16 rest : 13;
        } bf;
    } aim_pose_flags;
} PlayerAimWork;

extern Arr4s k_wpn_bowgun_bolt_hitbox;
extern GteMatrix k_gte_identity_mtx;
extern s32 k_wpn_bowgun_bone_mask;
extern s32 k_wpn_bowgun_room409_bounds;
extern s32 g_sca_query_floor_y;
extern s32 g_sca_query_hit_flags;
extern EnemyHitObj *g_enemy_ptr_list[];
extern DmgEntry *g_wpn_em_dmg_table_ptrs[];
extern s32 k_wpn_auto_state_table;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;

extern s32 actor_point_in_xz_rect(s32 *, void *);
extern u32 actor_rand_u8(void);
extern void esp_spawn_basic(u32, s16, void *, Vec3s *);
extern void gte_rot_matrix_yxz(void *, GteMatrix *);
extern void gte_mul_matrix_asm(GteMatrix *, GteMatrix *);
extern void gte_mul_matrix0_asm(GteMatrix *, GteMatrix *, GteMatrix *);
extern void gte_apply_matrix_sv_asm(GteMatrix *, Vec3s *, Vec3s *);
extern void mirror_calc_rel_matrix(void *, GteMatrix *, void *);
extern BowgunActor *wpn_find_homing_enemy(s32 *, s16, s32, s32);
extern void sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s16 aot_get_water_height_at(s32, s32);
extern s32 gte_ratan(s32);
s32 wpn_test_obb_hit_pos(PosVec *, s16, void *, HitBox *);
s16 actor_atan2_xz(s16, s16, s16, s16);
extern s32 pl_apply_damage(s32, s32);
extern void skelanim_step_euler_keyframe(PlayerAimWork *, s32, s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);
s32 wpn_step_angle_toward(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void wpn_vec_to_yaw_pitch(Vec3s *arg0, Vec3s *arg1);
s32 wpn_atan2_12bit(s32 arg0, s32 arg1);
EnemyHitObj *wpn_check_box_hit_enemies(PosVec *arg0, s32 arg1_in, HitBox *arg2, u32 arg3);
s32 wpn_find_nearest_enemy_bone(s32 arg0, s32 arg1, u8 *arg2);

void wpn_bowgun_update_bolts(BowgunActor *arg0) {
    extern u32 gte_sqrt_u32(s32);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern GameStateStage g_game_state;

    Vec3s v1;
    Vec3s v2;
    GteMatrix mat;
    Vec3s v3;
    Vec3s pad_v3;
    Vec3s v4;
    Vec3us v5;
    Arr4s sp60 = k_wpn_bowgun_bolt_hitbox;
    u16 sp68;
    s32 i = 6;
    u8 flag = 1;
    s16 scale = 0x1000;
    BowgunBoltPart *p = &arg0->parts_work[20];
    BowgunBoltPart *tp;
    BowgunBoltPart *tp2;
    u32 part_idx;

    do {
        if (p->state != 0xFF) {
            switch (p->state) {
            case BOWGUN_BOLT_SPAWN:
                p->flags |= 0x8040;
                p->state = 1;
                p[1].flags |= 0x8000;
                p->flags |= 0x400;
                p->scale_x = scale;
                p->scale_y = 0x2000;
                p[1].scale_y = 0x2000;
                p->scale_z = scale;
                p[1].scale_x = scale;
                p[1].scale_z = scale;
                p->timer = 0xA;
                p->wobble_dir = 0;
                p->water_splash_done = 0;
                p[1].flags |= 0x400;
                v1.x = 0;
                v1.z = 0x14 - ((actor_rand_u8() & 1) * 0x28);
                if (p->rel_tz == -0x64) {
                    v1.x = 0x64;
                    v1.z = 0x1E - ((actor_rand_u8() & 1) * 0x3C);
                }
                if (p->rel_tz == 0x64) {
                    v1.x = -0x64;
                    v1.z = 0x1E - ((actor_rand_u8() & 1) * 0x3C);
                }
                v1.y = 0;
                gte_rot_matrix_yxz(&v1, &mat);
                gte_mul_matrix_asm(&p->mat, &mat);
                sca_query_floor_ceil_y(&p->mat.tx, 0xC8, 0x2000, 0);
                if (g_sca_query_hit_flags != 0) {
                    p->state = 2;
                    return;
                }
                flag = 0;
                /* fallthrough */
            case BOWGUN_BOLT_FLY:
                {
                    BowgunActor *tgt;
                    s16 water;
                    v1.x = 0;
                    v1.y = 0x320;
                    v1.z = 0;
                    gte_apply_matrix_sv_asm(&p->mat, &v1, &v2);
                    p->mat.tx += v2.x;
                    p->mat.ty += v2.y;
                    p->mat.tz += v2.z;
                    if (flag == 0) {
                        p->mat.tx -= v2.x;
                        p->mat.ty -= v2.y;
                        p->mat.tz -= v2.z;
                    }
                    wpn_vec_to_yaw_pitch(&v2, &v5);
                    p->flight_yaw = v5.y;
                    if (p->rel_tz == 0) {
                        tgt = wpn_find_homing_enemy(&p->mat.tx, (s16)v5.y, 0x2710, 0x320);
                    } else {
                        tgt = wpn_find_homing_enemy(&p->mat.tx, (s16)v5.y, 0xBB8, 0x320);
                    }
                    part_idx = (u16)wpn_find_nearest_enemy_bone(tgt, &p->mat, &k_wpn_bowgun_bone_mask);
                    tp2 = &tgt->parts_work[part_idx];
                    v3.x = (tp2->mat.tx - p->mat.tx) >> 3;
                    v3.y = (tp2->mat.ty - p->mat.ty) >> 3;
                    v3.z = (tp2->mat.tz - p->mat.tz) >> 3;
                    wpn_vec_to_yaw_pitch(&v3, &v4);
                    if (tgt != arg0 && p->timer != 0) {
                        u16 *p68 = &sp68;
                        wpn_step_angle_toward(v4.y, (s16)v5.y, 0x18, p68);
                        v5.y = sp68;
                        wpn_step_angle_toward(v4.z, v5.z, 0x40, p68);
                        v5.z = sp68;
                        gte_rot_matrix_yxz(&v5, &p->mat);
                        p->timer--;
                    }
                    sca_query_floor_ceil_y(&p->mat.tx, 0x64, 0x2000, 0);
                    if (g_sca_query_hit_flags != 0) {
                        p->state = 2;
                    }
                    if (p->mat.ty < g_sca_query_floor_y) {
                        p->state = 2;
                    }
                    if ((u32)(p->mat.tx + 0x7530) > 0xEA60U) {
                        p->state = 2;
                        p->wobble_dir = 1;
                    }
                    if ((u32)(p->mat.ty + 0x7530) > 0xEA60U) {
                        p->state = 2;
                        p->wobble_dir = 1;
                    }
                    if ((u32)(p->mat.tz + 0x7530) > 0xEA60U) {
                        p->state = 2;
                        p->wobble_dir = 1;
                    }
                    p->hit_enemy = wpn_check_box_hit_enemies(&p->mat.tx, p->hitbox_yaw, &sp60, 0xC);
                    if (p->hit_enemy != NULL) {
                        part_idx = (u16)wpn_find_nearest_enemy_bone(p->hit_enemy, &p->mat, &k_wpn_bowgun_bone_mask);
                    }
                    water = aot_get_water_height_at(p->mat.tx, p->mat.tz);
                    if (water != 0) {
                        if (water < p->mat.ty) {
                            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, NULL);
                            v1.y = 0xC8;
                            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, &v1);
                            v1.y = 0x190;
                            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, &v1);
                            v1.y = 0x258;
                            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, &v1);
                        }
                        if (p->water_splash_done == 0 && water < p->mat.ty) {
                            p->water_splash_done = 1;
                            v1.x = p->mat.tx;
                            v1.y = water;
                            v1.z = p->mat.tz;
                            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x418) | 0x1A050000, 0, &k_gte_identity_mtx, &v1);
                        }
                    }
                    if (p->hit_enemy != NULL) {
                        p->state = 5;
                        p->hit_bone_idx = part_idx;
                        p->hit_enemy->stuck_bolt_part = p;
                        if (p->hit_enemy->actor_id == 0x21) {
                            p->hit_enemy->hit_vel_x = v2.x;
                            p->hit_enemy->hit_vel_y = v2.y;
                            p->hit_enemy->hit_vel_z = v2.z;
                        }
                    }
                }
                break;
            case BOWGUN_BOLT_HIT_WALL_INIT:
                p->flags &= ~0x400;
                p[1].flags &= ~0x400;
                if (p->wobble_dir == 0) {
                    sndmgr_queue_sfx_3d(0x010A0001, &p->mat.tx);
                }
                p->timer = 0x14;
                p->state = 3;
                p->wobble_dir = -1;
                p[1].flags = 0;
                p->impact_y = p->mat.ty;
                v1.x = 0;
                v1.y = 0x190;
                v1.z = 0;
                gte_apply_matrix_sv_asm(&p->mat, &v1, &v2);
                v1.x = p->mat.tx += v2.x;
                v1.y = p->mat.ty += v2.y;
                v1.z = p->mat.tz += v2.z;
                /* fallthrough */
            case BOWGUN_BOLT_HIT_WALL_WOBBLE:
                v1.x = 0;
                v1.y = p->timer * (p->wobble_dir << 3);
                v1.z = p->timer * (p->wobble_dir << 3);
                gte_rot_matrix_yxz(&v1, &mat);
                gte_mul_matrix0_asm(&p->mat, &mat, &p->mat);
                p->wobble_dir *= -1;
                if (--p->timer == -1) {
                    p->state = 4;
                }
                if (g_game_state.stage_room_packed == 0x40009 && actor_point_in_xz_rect(&p->mat.tx, &k_wpn_bowgun_room409_bounds) == 0) {
                    p->mat.ty -= 0xB4;
                }
                break;
            case BOWGUN_BOLT_DESPAWN:
                p->flags = 0;
                p[1].flags = 0;
                p->state = 0xFF;
                tp = &arg0->parts_work[11];
                p->parent_mtx = &tp->mat;
                p->parent_part = tp;
                p->flags |= 0x40;
                p->rel_tx = 0xC8;
                p->rel_ty = 0x390;
                p->rel_tz = 0;
                break;
            case BOWGUN_BOLT_STUCK_ENEMY_INIT:
                {
                    u32 dist;
                    u32 dist2;
                    p->flags &= ~0x400;
                    p->timer = 0x4B;
                    p[1].flags &= ~0x400;
                    if (p->hit_enemy->actor_id == 0x36 || p->hit_enemy->actor_id == 0x23) {
                        p->timer = 0xA;
                    }
                    p->state = 6;
                    p->wobble_dir = -1;
                    p->impact_y = p->mat.ty;
                    {
                        tp2 = &p->hit_enemy->parts_work[p->hit_bone_idx];
                        v3.x = tp2->mat.tx - p->mat.tx;
                        v3.y = tp2->mat.ty - p->mat.ty;
                        v3.z = tp2->mat.tz - p->mat.tz;
                    }
                    wpn_vec_to_yaw_pitch(&v3, &v4);
                    gte_rot_matrix_yxz(&v4, &p->mat);
                    dist = gte_sqrt_u32(v3.x * v3.x + v3.z * v3.z);
                    dist2 = gte_sqrt_u32(dist * dist + v3.y * v3.y);
                    v1.x = 0;
                    v1.y = (dist2 >> 2) * 3;
                    v1.z = 0;
                    gte_apply_matrix_sv_asm(&p->mat, &v1, &v2);
                    p->mat.tx += v2.x;
                    p->mat.ty += v2.y;
                    p->mat.tz += v2.z;
                    sndmgr_queue_sfx_3d(0x010F0001, &p->mat.tx);
                    tp = &p->hit_enemy->parts_work[p->hit_bone_idx];
                    mirror_calc_rel_matrix(&tp->mat, &p->mat, &p->rel_mtx);
                    p->parent_mtx = &tp->mat;
                    p->parent_part = tp;
                    p->flags &= ~0x40;
                    if (!(p->hit_enemy->flags & 0x10000)) {
                        tp = &p->hit_enemy->parts_work[p->hit_bone_idx];
                        v1.x = p->rel_tx;
                        v1.y = p->rel_ty;
                        v1.z = p->rel_tz;
                        esp_spawn_basic((((p->hit_enemy->flags >> 19) & 0x18) << 16) | 0x1BB8, (s16)(p->flight_yaw - 0x800), &tp->mat, &v1);
                    }
                }
                /* fallthrough */
            case BOWGUN_BOLT_STUCK_ENEMY_BLEED:
                if (--p->timer == -1) {
                    p->state = 4;
                }
                if (!(p->timer & 3)) {
                    if (!(p->hit_enemy->flags & 0x10000)) {
                        tp = &p->hit_enemy->parts_work[p->hit_bone_idx];
                        v1.x = p->rel_tx;
                        v1.y = p->rel_ty;
                        v1.z = p->rel_tz;
                        esp_spawn_basic((((p->hit_enemy->flags >> 19) & 0x18) << 16) | (((actor_rand_u8() & 0xFF) + 0x200) * 2), (s16)(p->flight_yaw - 0x800), &tp->mat, &v1);
                    }
                }
                break;
            }
        }
        do { p += 2; } while (0);
    } while (--i != 0);
}

s32 wpn_step_angle_toward(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 temp_a1;
    s16 var_v1;
    s32 temp_t0;

    temp_t0 = (arg2 + (arg0 - arg1)) & 0xFFF;
    temp_a1 = arg1 - arg2;
    if (temp_t0 < ((s32) (arg2 << 0x10) >> 0xF)) {
        (*(s16 *)(arg3)) = (s16) arg0;
        return 0;
    }
    var_v1 = temp_a1;
    if ((u32) temp_t0 < 0x801U) {
        var_v1 = temp_a1 + (arg2 * 2);
    }
    (*(s16 *)(arg3)) = var_v1;
    return 1;
}

void wpn_vec_to_yaw_pitch(Vec3s *arg0, Vec3s *arg1) {
    extern s32 gte_sqrt_u32(s32);

    s16 r1;
    s16 r2;

    r1 = wpn_atan2_12bit(arg0->x, arg0->z);
    r2 = (wpn_atan2_12bit(gte_sqrt_u32(arg0->x * arg0->x + arg0->z * arg0->z), -arg0->y) - 0x400) & 0xFFF;
    arg1->x = 0;
    arg1->y = r1;
    arg1->z = r2;
}

s32 wpn_atan2_12bit(s32 arg0, s32 arg1) {
    s32 ret;
    s32 ang;

    ret = 0x400;
    if (arg1 > 0) {
        ret = 0xC00;
    }
    if (arg0 != 0) {
        ang = gte_ratan((arg1 << 0xC) / arg0);
        if (arg0 < 0) {
            return (0x800 - ang) & 0xFFF;
        }
        return (0x1000 - ang) & 0xFFF;
    }
    if ((((u32)arg1) << 1) & 1U) {
        s32 d0 = arg1 ^ 3;
        ret += d0;
    }
    return ret;
}

EnemyHitObj *wpn_check_box_hit_enemies(PosVec *arg0, s32 arg1_in, HitBox *arg2, u32 arg3) {
    extern GameStateEnemyHit g_game_state;

    GameStateEnemyHit *g = &g_game_state;
    EnemyHitObj *ret = 0;
    EnemyHitObj **pp;
    u32 sh;
    u8 one = 1;
    u8 active;
    s16 arg1;

    active = g->enemy_count;
    arg1 = arg1_in;
    if (active == 0) {
        return 0;
    }

    pp = g_enemy_ptr_list;
    sh = arg3 >> 28;
    do {
        EnemyHitObj *o = *pp;
        if ((o->flags & 1) && o->invuln_timer == 0 && o->hp >= 0 && !(o->status_flags & 0xC000)) {
            s32 y0;
            o->hit_dir_flags &= 0xFF00;
            y0 = o->pos_y + o->center_y_off + 100;
            if ((u32)(y0 + o->half_height - arg0->y) < (u32)((o->half_height + 100) * 2)) {
                arg2->half_d += o->hit_radius_bonus >> 2;
                arg2->half_w += o->hit_radius_bonus >> 2;
                if (wpn_test_obb_hit_pos(arg0, arg1, o->world_mtx, arg2) != 0) {
                    u16 flg = o->hit_dir_flags | 1;
                    ret = o;
                    ret->hit_dir_flags = flg;
                    if (arg3 & 0x10000) {
                        DmgEntry *dmg;
                        dmg = g_wpn_em_dmg_table_ptrs[ret->actor_id - 0x10];
                        dmg += (arg3 & 0xFFFF) - 1;
                        ret->hp -= (dmg->dmg_packed >> (sh * 10)) & 0x3FF;
                        if (ret->state.l != 0x020C0000) {
                            ret->prev_state = ret->state.l;
                        }
                        ret->state.l = 0x02000000;
                        if (ret->hp < 0) {
                            ret->state.l = 0x03000000;
                        }
                        ret->hit_zone = one;
                        if (arg3 & 0x20000) {
                            s32 half = ret->center_y_off >> 1;
                            if (ret->pos_y + half < arg0->y) {
                                ret->hit_zone = 0;
                            }
                            if (ret->flags & 0x10000000) {
                                if (arg0->y < ret->pos_y + half * 2 + half) {
                                    ret->hit_zone = 2;
                                }
                            }
                        }
                        ret->state.b.b1 = arg3;
                        ret->hit_zone += sh * 3;
                        ret->invuln_timer &= 0x80;
                        ret->invuln_timer |= (dmg->stun_flags >> 9) & 0x7F;
                        {
                            s32 ang = actor_atan2_xz(arg0->x.s.l, arg0->z.s.l, ret->pos_x.s.l, ret->pos_z.s.l);
                            ang -= ret->rot_y;
                            if (((ang + 0x400) & 0xFFF) < 0x800) {
                                ret->hit_dir_flags |= 0x20;
                            }
                            if (((ang + 0x600) & 0xFFF) < 0x400) {
                                ret->hit_dir_flags |= 0x40;
                            }
                            if (((ang - 0x200) & 0xFFF) < 0x400) {
                                ret->hit_dir_flags |= 0x80;
                            }
                        }
                    } else {
                        break;
                    }
                } else {
                    arg2->half_d -= o->hit_radius_bonus >> 2;
                    arg2->half_w -= o->hit_radius_bonus >> 2;
                }
            }
        }
        pp++;
        if (((u32)ret << 1) & 1U) {
            pp++;
        }
    } while (pp != g->enemy_list_end);

    if (arg3 & 0x10000) {
        return ret;
    }
    if (ret != 0) {
        DmgEntry *dmg;
        dmg = g_wpn_em_dmg_table_ptrs[ret->actor_id - 0x10];
        dmg += (arg3 & 0xFFFF) - 1;
        ret->hp -= (dmg->dmg_packed >> (sh * 10)) & 0x3FF;
        if (ret->state.l != 0x020C0000 && ret->state.l != 0x30C00000) {
            ret->prev_state = ret->state.l;
        }
        ret->state.l = 0x02000000;
        if (ret->hp < 0) {
            ret->state.l = 0x03000000;
        }
        ret->hit_zone = 1;
        if (arg3 & 0x20000) {
            s32 half = ret->center_y_off >> 1;
            if (ret->pos_y + half < arg0->y) {
                ret->hit_zone = 0;
            }
            if (ret->flags & 0x10000000) {
                if (arg0->y < ret->pos_y + half * 2 + half) {
                    ret->hit_zone = 2;
                }
            }
        }
        if (arg3 & 0x40000) {
            if (ret->floor_no == g_game_state.player_actor->floor_no) {
                ret->hit_zone = 0;
            }
        }
        ret->state.b.b1 = arg3;
        ret->hit_zone += sh * 3;
        ret->invuln_timer &= 0x80;
        ret->invuln_timer |= (dmg->stun_flags >> 9) & 0x7F;
        {
            s32 ang = actor_atan2_xz(arg0->x.s.l, arg0->z.s.l, ret->pos_x.s.l, ret->pos_z.s.l);
            ang -= ret->rot_y;
            if (((ang + 0x400) & 0xFFF) < 0x800) {
                ret->hit_dir_flags |= 0x20;
            }
            if (((ang + 0x600) & 0xFFF) < 0x400) {
                ret->hit_dir_flags |= 0x40;
            }
            if (((ang - 0x200) & 0xFFF) < 0x400) {
                ret->hit_dir_flags |= 0x80;
            }
        }
        return ret;
    }
    return 0;
}

PlayerHitWork *wpn_check_radius_hit_players(VECTOR *arg0, u32 arg1, s32 arg2) {
    extern u32 gte_sqrt_u32(s32);
    extern GameStatePlayerHit g_game_state;

    PlayerHitWork *pl;
    PlayerHitWork **pp;
    s32 i;
    PlayerHitWork *ret;
    s32 cnt;
    s32 dx, dz;

    ret = NULL;
    i = 0;
    cnt = 1;
    if (g_game_state.status_flags & 0x10000000) {
        cnt = 2;
    }
    pp = g_game_state.player_ptrs;
    do {
        pl = *pp;
        if (!(pl->flags & 1) || pl->invuln_timer != 0 || pl->hp < 0 || (pl->status_flags & 0xC000)) {
            pp++;
            i++;
        } else {
            pl->hit_dir_flags &= 0xFF00;
            if ((u32)((pl->pos_y + pl->center_y_off + pl->half_height) - arg0->y) < (u32)(pl->half_height * 2)) {
                dx = arg0->x - pl->pos_x;
                dz = arg0->z - pl->pos_z;
                if (gte_sqrt_u32(dx * dx + dz * dz) < arg1) {
                    ret = pl;
                    ret->state = 0x02000000;
                    if (i != 0) {
                        ret->hp -= arg2;
                        g_game_state.partner_hp -= arg2;
                        if (ret->hp < 0) {
                            ret->state = 0x03000000;
                        }
                    } else if (pl_apply_damage(arg2, 0) == 2) {
                        ret->state = 0x03000000;
                    }
                }
            }
            i++;
            pp++;
        }
    } while (--cnt != 0);
    if (((u32)arg0 << 1) & 1U) {
        pp = (PlayerHitWork **)((u32)pp + (u32)arg0);
        pp = (PlayerHitWork **)((u32)pp + (u32)arg0);
        pp = (PlayerHitWork **)((u32)pp + (u32)arg0);
        i += (s32)arg0;
        i += (s32)arg0;
        i += (s32)arg0;
        if (pp && i) ret = NULL;
    }
    return ret;
}

s32 wpn_find_nearest_enemy_bone(s32 arg0, s32 arg1, u8 *arg2) {
    extern s32 gte_sqrt_u32();

    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s7;
    u32 temp_v1;
    u32 var_s4;
    u8 *var_s1;
    void *temp_a0;

    var_s4 = 0x7FFFFFFF;
    if ((u8) (*(u8 *)((s8 *)(arg0) + (8))) < 0x10U) {
        return 0;
    }
    var_s3 = 4;
    var_s1 = &arg2[((*(u8 *)((s8 *)(arg0) + (8))) * 8) - 0x80];
    var_s2 = 0;
    do {
        temp_a0 = (void *)(*(s32 *)((s8 *)(arg0) + (0x234)) + (*var_s1 * 0x178));
        var_s0 = (*(s32 *)((s8 *)(temp_a0) + (0x50))) - (*(s32 *)((s8 *)(arg1) + (0x18)));
        if (var_s0 < 0) {
            var_s0 = -var_s0;
        }
        temp_v0 = (*(s32 *)((s8 *)(temp_a0) + (0x4C))) - (*(s32 *)((s8 *)(arg1) + (0x14)));
        temp_v0_2 = (*(s32 *)((s8 *)(temp_a0) + (0x54))) - (*(s32 *)((s8 *)(arg1) + (0x1C)));
        temp_v1 = var_s0 + gte_sqrt_u32((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2));
        if (temp_v1 < var_s4) {
            var_s4 = temp_v1;
            var_s7 = *var_s1 | (var_s2 << 0x10);
        }
        var_s1 += 2;
        var_s3 -= 1;
        var_s2 += 1;
    } while (var_s3 != 0);
    return var_s7;
}

void wpn_dispatch_auto_weapon_state(void *arg0) {
    ((s32 (*)()) (&k_wpn_auto_state_table)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void wpn_action_hold_aim_heavy(PlayerAimWork *arg0, s32 arg1, s32 arg2, u32 arg3) {
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern GameStateAim g_game_state;

    s16 tbl[5] = { 0, 18, 12, 0, 15 };
    u16 idx = arg0->aim_pose_flags.raw >> 13;

    if (arg0->state_sub.b.sub_state == 0) {
        if (((u32)arg0 << 1) & 1U) {
            idx = arg3;
        }
        arg0->state_sub.b.sub_state = 1;
        arg0->anim_seq_state = (tbl[idx] << 24) + 0x700;
        g_game_state.weapon_status_flags |= 0x18;
    }

    if (!(arg3 & 0x100)) {
        arg0->state_sub.h = 0x300;
        return;
    }

    if ((arg0->weapon_id_flags & 0xFFF) != 0xE && (arg0->weapon_id_flags & 0xFFF) != 0x12) {
        s32 sy = g_game_state.analog_stick_y;
        if ((arg3 & 0x10) || k_analog_stick_deadzone_pos_y < sy) {
            if (!(arg0->aim_pose_flags.raw & 0x8000)) {
                arg0->state_sub.b.sub_state = 0;
                idx = (arg0->aim_pose_flags.raw & 0x1FFF) | 0x8000;
                arg0->aim_pose_flags.raw = idx;
                return;
            }
        }
        if ((arg3 & 0x20) || sy < k_analog_stick_deadzone_neg_y) {
            if (!(arg0->aim_pose_flags.raw & 0x2000)) {
                arg0->state_sub.b.sub_state = 0;
                arg0->aim_pose_flags.raw = (arg0->aim_pose_flags.raw & 0x1FFF) | 0x2000;
                return;
            }
        }
        if (!(arg3 & 0x30) && k_analog_stick_deadzone_pos_y >= sy && sy >= k_analog_stick_deadzone_neg_y && !(arg0->aim_pose_flags.raw & 0x4000)) {
            arg0->state_sub.b.sub_state = 0;
            arg0->aim_pose_flags.raw = (arg0->aim_pose_flags.raw & 0x1FFF) | 0x4000;
            return;
        }
    }

    if (!(g_game_state.config_flags & 1)) {
        if (g_game_state.pad_held & 4) {
            arg0->state_sub.h = 0x500;
        }
    }

    if (arg3 & 0x40) {
        if (statmenu_has_weapon_ammo(arg0->weapon_id_flags & 0xFFF) != 0) {
            arg0->state_sub.h = 0x200;
            return;
        }
        if (g_game_state.pad_trigger & 0x40) {
            if (statmenu_can_reload_equipped()) {
                arg0->state_sub.h = 0x400;
            } else {
                sndmgr_queue_sfx_3d(0x01010001, &arg0->pos_x);
            }
        }
    }

    {
        s32 sx = g_game_state.analog_stick_x;
        if ((arg3 & 8) || sx < k_analog_stick_deadzone_neg_x) {
            arg0->rot_y -= 0x40;
        }
        if ((arg3 & 2) || k_analog_stick_deadzone_pos_x < sx) {
            arg0->rot_y += 0x40;
        }
    }

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
}
