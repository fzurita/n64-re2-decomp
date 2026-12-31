/* game/weapons/wpn_projectile.c (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Bowgun bolt part layout, flags, physics, and effect constants */
#define BOWGUN_BOLT_COUNT               6
#define BOWGUN_BOLT_PART_START          20
#define BOWGUN_OWNER_PART_IDX           11

#define BOLT_FLAG_DETACHED              0x0040
#define BOLT_FLAG_TRAIL                 0x0400
#define BOLT_FLAG_ACTIVE                0x8000

#define BOLT_SCALE_Y                    0x2000
#define BOLT_HOMING_FRAMES              10
#define BOLT_WALL_WOBBLE_FRAMES         20
#define BOLT_STUCK_LIFETIME_DEFAULT     75
#define BOLT_STUCK_LIFETIME_SHORT       10

#define BOLT_CENTER_SPREAD_HALF         20
#define BOLT_CENTER_SPREAD_RANGE        40
#define BOLT_SIDE_OFFSET_Z              100
#define BOLT_SIDE_YAW_OUT               100
#define BOLT_SIDE_SPREAD_HALF           30
#define BOLT_SIDE_SPREAD_RANGE          60

#define BOLT_SPAWN_WALL_CHECK_RADIUS    200
#define BOLT_FLIGHT_WALL_CHECK_RADIUS   100
#define BOLT_WALL_CHECK_HEIGHT          0x2000
#define BOLT_FLIGHT_SPEED               800
#define BOLT_HOMING_RANGE_CENTER        10000
#define BOLT_HOMING_RANGE_SIDE          3000
#define BOLT_HOMING_CONE_WIDTH          800
#define BOLT_HOMING_YAW_STEP            24
#define BOLT_HOMING_PITCH_STEP          64
#define BOLT_WORLD_BOUND_HALF           30000
#define BOLT_WORLD_BOUND_SPAN_U         60000U
#define BOLT_WALL_EMBED_DEPTH           400
#define BOLT_STAGE4_ROOM09_ID           0x00040009
#define BOLT_ROOM409_SINK_STEP          180
#define BOLT_QUIVER_REL_X               200
#define BOLT_QUIVER_REL_Y               912

#define BOLT_WATER_ESP_SCALE_BASE       0x0418
#define BOLT_WATER_TRAIL_ESP_ID         0x1A000000
#define BOLT_WATER_SPLASH_ESP_ID        0x1A050000
#define BOLT_WATER_TRAIL_Y_1            200
#define BOLT_WATER_TRAIL_Y_2            400
#define BOLT_WATER_TRAIL_Y_3            600

#define BOLT_SFX_WALL_HIT               0x010A0001
#define BOLT_SFX_ENEMY_HIT              0x010F0001
#define BOLT_BLOOD_SPRAY_ESP_LOW        0x1BB8
#define BOLT_BLOOD_DRIP_SCALE_BASE      0x0200

/* Weapon hit-detection, enemy flags, and damage table constants */
#define WPN_ANGLE_HALF_TURN_PLUS_ONE_U  0x0801U
#define ACTOR_STATUS_UNHITTABLE_MASK    0xC000
#define HIT_DIR_KEEP_HIGH_MASK          0xFF00
#define HIT_DIR_FLAG_FRONT              0x20
#define HIT_DIR_FLAG_RIGHT              0x40
#define HIT_DIR_FLAG_LEFT               0x80
#define WPN_HIT_Y_MARGIN                100
#define WPN_HIT_FLAG_PIERCE             0x00010000
#define WPN_HIT_FLAG_CHECK_HEIGHT       0x00020000
#define WPN_HIT_FLAG_FLOOR_LOW_ZONE     0x00040000
#define WPN_DMG_VALUE_MASK              0x03FF
#define WPN_DMG_FIELD_BITS              10
#define RE2_RTN_DAMAGE_SPECIAL          RE2_BE4(0x020C0000)
#define RE2_RTN_DEAD_SPECIAL            RE2_BE4(0x30C00000)
#define ENEMY_FLAG_NO_BLOOD             0x00010000
#define ENEMY_FLAG_HAS_UPPER_ZONE       0x10000000
#define ENEMY_BLOOD_TYPE_SHIFT          19
#define ENEMY_BLOOD_TYPE_MASK           0x18
#define GAME_STATUS_PARTNER_ACTIVE      0x10000000
#define EM_ID_MIN_U                     0x10U
#define WPN_BONE_MASK_BASE_OFF          0x80

/* Heavy-weapon aiming state, pad bitmasks, and pose flags */
#define WPN_AIM_SEQ_BASE_FLAGS          0x0700
#define WPN_STATUS_AIMING_HEAVY         0x0018
#define WPN_ID_MASK                     0x0FFF
#define WPN_STATE_FIRE                  RE2_BE2(0x0200)
#define WPN_STATE_LOWER_AIM             RE2_BE2(0x0300)
#define WPN_STATE_RELOAD                RE2_BE2(0x0400)
#define WPN_STATE_QUICK_TURN            RE2_BE2(0x0500)
#define WPN_PAD_RIGHT                   0x0002
#define WPN_PAD_QUICK_TURN              0x0004
#define WPN_PAD_LEFT                    0x0008
#define WPN_PAD_UP                      0x0010
#define WPN_PAD_DOWN                    0x0020
#define WPN_PAD_VERT_MASK               (WPN_PAD_UP | WPN_PAD_DOWN)
#define WPN_PAD_FIRE                    0x0040
#define WPN_PAD_AIM                     0x0100
#define AIM_POSE_KEEP_MASK              0x1FFF
#define AIM_POSE_DOWN_BIT               0x2000
#define AIM_POSE_MID_BIT                0x4000
#define AIM_POSE_UP_BIT                 0x8000
#define WPN_SFX_DRY_FIRE                0x01010001
#define WPN_HEAVY_AIM_TURN_STEP         0x0040
#define WPN_AIM_ANIM_STEP_SPEED         0x0200
#define WPN_AIM_ANIM_DOWN               18
#define WPN_AIM_ANIM_MID                12
#define WPN_AIM_ANIM_UP                 15

typedef enum BowgunBoltState {
    BOWGUN_BOLT_SPAWN             = 0,
    BOWGUN_BOLT_FLY               = 1,
    BOWGUN_BOLT_HIT_WALL_INIT     = 2,
    BOWGUN_BOLT_HIT_WALL_WOBBLE   = 3,
    BOWGUN_BOLT_DESPAWN           = 4,
    BOWGUN_BOLT_STUCK_ENEMY_INIT  = 5,
    BOWGUN_BOLT_STUCK_ENEMY_BLEED = 6
} BowgunBoltState;

typedef union {
    Re2GameState gs;
    s32 words[0x215FC / 4];
} WpnGameStateWords;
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
    s32 tx;
    s32 ty;
    s32 tz;
} GteMatrix;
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
    RE2_PTR_CELL(void) parent_mtx;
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
    RE2_PTR_CELL(void) parent_part;
    u8 state;
    u8 hit_bone_idx;
    u16 flight_yaw;
    RE2_PTR_CELL(Re2Actor) hit_enemy;
    u8 pad138[0x40];
};
typedef struct {
    s16 a[4];
} Arr4s;
typedef union {
    s32 l;
    struct {
        RE2_BE_PAIR(s16 h, s16 l);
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
    s16 high_top;
    s16 high_bot;
    s16 mid_top;
    s16 mid_bot;
    s16 low_top;
    s16 low_bot;
} DmgEntry;
typedef RE2_PTR_CELL(Re2Actor) Re2ActorPtrCell;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;
typedef union {
    u16 raw;
    struct {
        RE2_BE_PAIR(u16 top : 3, u16 rest : 13);
    } bf;
} WpnAimPoseFlags;

typedef void (*WpnAutoStateFn)(Re2Actor *, s32, s32, s32);

extern Arr4s k_wpn_bowgun_bolt_hitbox;
extern GteMatrix k_gte_identity_mtx;
extern s32 k_wpn_bowgun_bone_mask;
extern s32 k_wpn_bowgun_room409_bounds;
extern s32 g_sca_query_floor_y;
extern s32 g_sca_query_hit_flags;
extern RE2_PTR_CELL(Re2Actor) g_enemy_ptr_list[];
extern RE2_PTR_CELL(DmgEntry) g_wpn_em_dmg_table_ptrs[];
extern RE2_FPTR_CELL(WpnAutoStateFn) k_wpn_auto_state_table[];
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;
extern u8 g_game_state[];

extern u32 gte_sqrt_u32(s32);
extern void sndmgr_queue_sfx_3d(u32, void *);

extern s32 actor_point_in_xz_rect(s32 *, void *);
extern u32 actor_rand_u8(void);
extern s32 esp_spawn_basic(u32, s16, void *, Vec3s *);
extern void gte_rot_matrix_yxz(void *, GteMatrix *);
extern void gte_mul_matrix_asm(GteMatrix *, GteMatrix *);
extern void gte_mul_matrix0_asm(GteMatrix *, GteMatrix *, GteMatrix *);
extern void gte_apply_matrix_sv_asm(GteMatrix *, Vec3s *, Vec3s *);
extern void mirror_calc_rel_matrix(void *, GteMatrix *, void *);
extern Re2Actor *wpn_find_homing_enemy(s32 *, s16, s32, s32);
extern s16 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s16 aot_get_water_height_at(s32, s32);
extern s32 gte_ratan(s32);
s32 wpn_test_obb_hit_pos(PosVec *, s16, void *, HitBox *);
s16 actor_atan2_xz(s16, s16, s16, s16);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_euler_keyframe(Re2Actor *, void *, void *, u32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);
s32 wpn_step_angle_toward(s32 target_ang, s32 cur_ang, s32 step_ang, void *out_ang_ptr);
void wpn_vec_to_yaw_pitch(Vec3s *dir_vec, Vec3s *out_angles);
s32 wpn_atan2_12bit(s32 dx, s32 dz);
Re2Actor *wpn_check_box_hit_enemies(PosVec *origin, s32 yaw_in, HitBox *hitbox, u32 hit_flags);
s32 wpn_find_nearest_enemy_bone(Re2Actor *enemy, GteMatrix *bolt_mtx, u8 *bone_mask);

void wpn_bowgun_update_bolts(Re2Actor *player) {
    Vec3s v1;
    Vec3s v2;
    GteMatrix mat;
    Vec3s v3;
    Vec3s pad_v3;
    Vec3s v4;
    Vec3us v5;
    Arr4s bolt_hitbox = k_wpn_bowgun_bolt_hitbox;
    u16 stepped_ang;
    s32 i = BOWGUN_BOLT_COUNT;
    u8 flag = 1;
    s16 scale = FX_ONE;
    BowgunBoltPart *p = &RE2_PTR_GET(player->parts, BowgunBoltPart)[BOWGUN_BOLT_PART_START];
    BowgunBoltPart *tp;
    BowgunBoltPart *tp2;
    u32 part_idx;

    do {
        if (p->state != INVALID_IDX_U8) {
            switch (p->state) {
            case BOWGUN_BOLT_SPAWN:
                p->flags |= (BOLT_FLAG_ACTIVE | BOLT_FLAG_DETACHED);
                p->state = BOWGUN_BOLT_FLY;
                p[1].flags |= BOLT_FLAG_ACTIVE;
                p->flags |= BOLT_FLAG_TRAIL;
                p->scale_x = scale;
                p->scale_y = BOLT_SCALE_Y;
                p[1].scale_y = BOLT_SCALE_Y;
                p->scale_z = scale;
                p[1].scale_x = scale;
                p[1].scale_z = scale;
                p->timer = BOLT_HOMING_FRAMES;
                p->wobble_dir = 0;
                p->water_splash_done = 0;
                p[1].flags |= BOLT_FLAG_TRAIL;
                v1.x = 0;
                v1.z = BOLT_CENTER_SPREAD_HALF - ((actor_rand_u8() & 1) * BOLT_CENTER_SPREAD_RANGE);
                if (p->rel_tz == -BOLT_SIDE_OFFSET_Z) {
                    v1.x = BOLT_SIDE_YAW_OUT;
                    v1.z = BOLT_SIDE_SPREAD_HALF - ((actor_rand_u8() & 1) * BOLT_SIDE_SPREAD_RANGE);
                }
                if (p->rel_tz == BOLT_SIDE_OFFSET_Z) {
                    v1.x = -BOLT_SIDE_YAW_OUT;
                    v1.z = BOLT_SIDE_SPREAD_HALF - ((actor_rand_u8() & 1) * BOLT_SIDE_SPREAD_RANGE);
                }
                v1.y = 0;
                gte_rot_matrix_yxz(&v1, &mat);
                gte_mul_matrix_asm(&p->mat, &mat);
                sca_query_floor_ceil_y(&p->mat.tx, BOLT_SPAWN_WALL_CHECK_RADIUS, BOLT_WALL_CHECK_HEIGHT, 0);
                if (g_sca_query_hit_flags != 0) {
                    p->state = BOWGUN_BOLT_HIT_WALL_INIT;
                    return;
                }
                flag = 0;
                /* fallthrough */
            case BOWGUN_BOLT_FLY:
                {
                    Re2Actor *tgt;
                    s16 water;
                    v1.x = 0;
                    v1.y = BOLT_FLIGHT_SPEED;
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
                    wpn_vec_to_yaw_pitch(&v2, (Vec3s *)&v5);
                    p->flight_yaw = v5.y;
                    if (p->rel_tz == 0) {
                        tgt = wpn_find_homing_enemy(&p->mat.tx, (s16)v5.y, BOLT_HOMING_RANGE_CENTER, BOLT_HOMING_CONE_WIDTH);
                    } else {
                        tgt = wpn_find_homing_enemy(&p->mat.tx, (s16)v5.y, BOLT_HOMING_RANGE_SIDE, BOLT_HOMING_CONE_WIDTH);
                    }
                    part_idx = (u16)wpn_find_nearest_enemy_bone(tgt, &p->mat, (u8 *)&k_wpn_bowgun_bone_mask);
                    tp2 = &RE2_PTR_GET(tgt->parts, BowgunBoltPart)[part_idx];
                    v3.x = (tp2->mat.tx - p->mat.tx) >> 3;
                    v3.y = (tp2->mat.ty - p->mat.ty) >> 3;
                    v3.z = (tp2->mat.tz - p->mat.tz) >> 3;
                    wpn_vec_to_yaw_pitch(&v3, &v4);
                    if (tgt != player && p->timer != 0) {
                        u16 *ang_ptr = &stepped_ang;
                        wpn_step_angle_toward(v4.y, (s16)v5.y, BOLT_HOMING_YAW_STEP, ang_ptr);
                        v5.y = stepped_ang;
                        wpn_step_angle_toward(v4.z, v5.z, BOLT_HOMING_PITCH_STEP, ang_ptr);
                        v5.z = stepped_ang;
                        gte_rot_matrix_yxz(&v5, &p->mat);
                        p->timer--;
                    }
                    sca_query_floor_ceil_y(&p->mat.tx, BOLT_FLIGHT_WALL_CHECK_RADIUS, BOLT_WALL_CHECK_HEIGHT, 0);
                    if (g_sca_query_hit_flags != 0) {
                        p->state = BOWGUN_BOLT_HIT_WALL_INIT;
                    }
                    if (p->mat.ty < g_sca_query_floor_y) {
                        p->state = BOWGUN_BOLT_HIT_WALL_INIT;
                    }
                    if ((u32)(p->mat.tx + BOLT_WORLD_BOUND_HALF) > BOLT_WORLD_BOUND_SPAN_U) {
                        p->state = BOWGUN_BOLT_HIT_WALL_INIT;
                        p->wobble_dir = 1;
                    }
                    if ((u32)(p->mat.ty + BOLT_WORLD_BOUND_HALF) > BOLT_WORLD_BOUND_SPAN_U) {
                        p->state = BOWGUN_BOLT_HIT_WALL_INIT;
                        p->wobble_dir = 1;
                    }
                    if ((u32)(p->mat.tz + BOLT_WORLD_BOUND_HALF) > BOLT_WORLD_BOUND_SPAN_U) {
                        p->state = BOWGUN_BOLT_HIT_WALL_INIT;
                        p->wobble_dir = 1;
                    }
                    RE2_PTR_SET(p->hit_enemy, Re2Actor, wpn_check_box_hit_enemies((PosVec *)&p->mat.tx, p->hitbox_yaw, (HitBox *)&bolt_hitbox, WPN_BOWGUN));
                    if (RE2_PTR_GET(p->hit_enemy, Re2Actor) != NULL) {
                        part_idx = (u16)wpn_find_nearest_enemy_bone(RE2_PTR_GET(p->hit_enemy, Re2Actor), &p->mat, (u8 *)&k_wpn_bowgun_bone_mask);
                    }
                    water = aot_get_water_height_at(p->mat.tx, p->mat.tz);
                    if (water != 0) {
                        if (water < p->mat.ty) {
                            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + BOLT_WATER_ESP_SCALE_BASE) | BOLT_WATER_TRAIL_ESP_ID, (s16)(v5.y + ANGLE_180), &p->mat, NULL);
                            v1.y = BOLT_WATER_TRAIL_Y_1;
                            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + BOLT_WATER_ESP_SCALE_BASE) | BOLT_WATER_TRAIL_ESP_ID, (s16)(v5.y + ANGLE_180), &p->mat, &v1);
                            v1.y = BOLT_WATER_TRAIL_Y_2;
                            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + BOLT_WATER_ESP_SCALE_BASE) | BOLT_WATER_TRAIL_ESP_ID, (s16)(v5.y + ANGLE_180), &p->mat, &v1);
                            v1.y = BOLT_WATER_TRAIL_Y_3;
                            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + BOLT_WATER_ESP_SCALE_BASE) | BOLT_WATER_TRAIL_ESP_ID, (s16)(v5.y + ANGLE_180), &p->mat, &v1);
                        }
                        if (p->water_splash_done == 0 && water < p->mat.ty) {
                            p->water_splash_done = 1;
                            v1.x = p->mat.tx;
                            v1.y = water;
                            v1.z = p->mat.tz;
                            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + BOLT_WATER_ESP_SCALE_BASE) | BOLT_WATER_SPLASH_ESP_ID, 0, &k_gte_identity_mtx, &v1);
                        }
                    }
                    if (RE2_PTR_GET(p->hit_enemy, Re2Actor) != NULL) {
                        p->state = BOWGUN_BOLT_STUCK_ENEMY_INIT;
                        p->hit_bone_idx = part_idx;
                        RE2_PTR_STORE(RE2_PTR_GET(p->hit_enemy, Re2Actor)->pad_29c, BowgunBoltPart, p);
                        if (RE2_PTR_GET(p->hit_enemy, Re2Actor)->id == EM_ID_CROW) {
                            RE2_PTR_GET(p->hit_enemy, Re2Actor)->vel_x = v2.x;
                            RE2_PTR_GET(p->hit_enemy, Re2Actor)->vel_y = v2.y;
                            RE2_PTR_GET(p->hit_enemy, Re2Actor)->spd_z = v2.z;
                        }
                    }
                }
                break;
            case BOWGUN_BOLT_HIT_WALL_INIT:
                p->flags &= ~BOLT_FLAG_TRAIL;
                p[1].flags &= ~BOLT_FLAG_TRAIL;
                if (p->wobble_dir == 0) {
                    sndmgr_queue_sfx_3d(BOLT_SFX_WALL_HIT, &p->mat.tx);
                }
                p->timer = BOLT_WALL_WOBBLE_FRAMES;
                p->state = BOWGUN_BOLT_HIT_WALL_WOBBLE;
                p->wobble_dir = -1;
                p[1].flags = 0;
                p->impact_y = p->mat.ty;
                v1.x = 0;
                v1.y = BOLT_WALL_EMBED_DEPTH;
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
                    p->state = BOWGUN_BOLT_DESPAWN;
                }
                if (((WpnGameStateWords *)g_game_state)->words[0x215F8 / 4] == BOLT_STAGE4_ROOM09_ID && actor_point_in_xz_rect(&p->mat.tx, &k_wpn_bowgun_room409_bounds) == 0) {
                    p->mat.ty -= BOLT_ROOM409_SINK_STEP;
                }
                break;
            case BOWGUN_BOLT_DESPAWN:
                p->flags = 0;
                p[1].flags = 0;
                p->state = INVALID_IDX_U8;
                tp = &RE2_PTR_GET(player->parts, BowgunBoltPart)[BOWGUN_OWNER_PART_IDX];
                RE2_PTR_SET(p->parent_mtx, void, &tp->mat);
                RE2_PTR_SET(p->parent_part, void, tp);
                p->flags |= BOLT_FLAG_DETACHED;
                p->rel_tx = BOLT_QUIVER_REL_X;
                p->rel_ty = BOLT_QUIVER_REL_Y;
                p->rel_tz = 0;
                break;
            case BOWGUN_BOLT_STUCK_ENEMY_INIT:
                {
                    u32 dist;
                    u32 dist2;
                    p->flags &= ~BOLT_FLAG_TRAIL;
                    p->timer = BOLT_STUCK_LIFETIME_DEFAULT;
                    p[1].flags &= ~BOLT_FLAG_TRAIL;
                    if (RE2_PTR_GET(p->hit_enemy, Re2Actor)->id == EM_ID_BIRKIN_G5 || RE2_PTR_GET(p->hit_enemy, Re2Actor)->id == EM_ID_ALLIGATOR) {
                        p->timer = BOLT_STUCK_LIFETIME_SHORT;
                    }
                    p->state = BOWGUN_BOLT_STUCK_ENEMY_BLEED;
                    p->wobble_dir = -1;
                    p->impact_y = p->mat.ty;
                    {
                        tp2 = &RE2_PTR_GET(RE2_PTR_GET(p->hit_enemy, Re2Actor)->parts, BowgunBoltPart)[p->hit_bone_idx];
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
                    sndmgr_queue_sfx_3d(BOLT_SFX_ENEMY_HIT, &p->mat.tx);
                    tp = &RE2_PTR_GET(RE2_PTR_GET(p->hit_enemy, Re2Actor)->parts, BowgunBoltPart)[p->hit_bone_idx];
                    mirror_calc_rel_matrix(&tp->mat, &p->mat, &p->rel_mtx);
                    RE2_PTR_SET(p->parent_mtx, void, &tp->mat);
                    RE2_PTR_SET(p->parent_part, void, tp);
                    p->flags &= ~BOLT_FLAG_DETACHED;
                    if (!((u32)RE2_PTR_GET(p->hit_enemy, Re2Actor)->be_flg & ENEMY_FLAG_NO_BLOOD)) {
                        tp = &RE2_PTR_GET(RE2_PTR_GET(p->hit_enemy, Re2Actor)->parts, BowgunBoltPart)[p->hit_bone_idx];
                        v1.x = p->rel_tx;
                        v1.y = p->rel_ty;
                        v1.z = p->rel_tz;
                        esp_spawn_basic(((((u32)RE2_PTR_GET(p->hit_enemy, Re2Actor)->be_flg >> ENEMY_BLOOD_TYPE_SHIFT) & ENEMY_BLOOD_TYPE_MASK) << 16) | BOLT_BLOOD_SPRAY_ESP_LOW, (s16)(p->flight_yaw - ANGLE_180), &tp->mat, &v1);
                    }
                }
                /* fallthrough */
            case BOWGUN_BOLT_STUCK_ENEMY_BLEED:
                if (--p->timer == -1) {
                    p->state = BOWGUN_BOLT_DESPAWN;
                }
                if (!(p->timer & 3)) {
                    if (!((u32)RE2_PTR_GET(p->hit_enemy, Re2Actor)->be_flg & ENEMY_FLAG_NO_BLOOD)) {
                        tp = &RE2_PTR_GET(RE2_PTR_GET(p->hit_enemy, Re2Actor)->parts, BowgunBoltPart)[p->hit_bone_idx];
                        v1.x = p->rel_tx;
                        v1.y = p->rel_ty;
                        v1.z = p->rel_tz;
                        esp_spawn_basic(((((u32)RE2_PTR_GET(p->hit_enemy, Re2Actor)->be_flg >> ENEMY_BLOOD_TYPE_SHIFT) & ENEMY_BLOOD_TYPE_MASK) << 16) | (((actor_rand_u8() & BYTE_MASK) + BOLT_BLOOD_DRIP_SCALE_BASE) * 2), (s16)(p->flight_yaw - ANGLE_180), &tp->mat, &v1);
                    }
                }
                break;
            }
        }
        do { p += 2; } while (0);
    } while (--i != 0);
}

s32 wpn_step_angle_toward(s32 target_ang, s32 cur_ang, s32 step_ang, void *out_ang_ptr) {
    s16 neg_step;
    s16 next_ang;
    s32 delta;

    delta = (step_ang + (target_ang - cur_ang)) & ANGLE_MASK;
    neg_step = cur_ang - step_ang;
    if (delta < ((s32) (step_ang << 16) >> 15)) {
        (*(s16 *)(out_ang_ptr)) = (s16) target_ang;
        return 0;
    }
    next_ang = neg_step;
    if ((u32) delta < WPN_ANGLE_HALF_TURN_PLUS_ONE_U) {
        next_ang = neg_step + (step_ang * 2);
    }
    (*(s16 *)(out_ang_ptr)) = next_ang;
    return 1;
}

void wpn_vec_to_yaw_pitch(Vec3s *dir_vec, Vec3s *out_angles) {
    s16 r1;
    s16 r2;

    r1 = wpn_atan2_12bit(dir_vec->x, dir_vec->z);
    r2 = (wpn_atan2_12bit(gte_sqrt_u32(dir_vec->x * dir_vec->x + dir_vec->z * dir_vec->z), -dir_vec->y) - ANGLE_90) & ANGLE_MASK;
    out_angles->x = 0;
    out_angles->y = r1;
    out_angles->z = r2;
}

s32 wpn_atan2_12bit(s32 dx, s32 dz) {
    s32 ret;
    s32 ang;

    ret = ANGLE_90;
    if (dz > 0) {
        ret = ANGLE_270;
    }
    if (dx != 0) {
        ang = gte_ratan((dz << FX_SHIFT) / dx);
        if (dx < 0) {
            return (ANGLE_180 - ang) & ANGLE_MASK;
        }
        return (ANGLE_360 - ang) & ANGLE_MASK;
    }
    if ((((u32)dz) << 1) & 1U) {
        s32 d0 = dz ^ 3;
        ret += d0;
    }
    return ret;
}

Re2Actor *wpn_check_box_hit_enemies(PosVec *origin, s32 yaw_in, HitBox *hitbox, u32 hit_flags) {
    Re2GameState *g = (Re2GameState *)g_game_state;
    Re2Actor *ret = 0;
    Re2ActorPtrCell *pp;
    u32 sh;
    u8 one = 1;
    u8 active;
    s16 yaw;

    active = g->enemy_count;
    yaw = yaw_in;
    if (active == 0) {
        return 0;
    }

    pp = g_enemy_ptr_list;
    sh = hit_flags >> 28;
    do {
        Re2Actor *o = RE2_PTR_GET(*pp, Re2Actor);
        if ((o->be_flg & BE_FLAG_ALIVE) && o->invuln_timer == 0 && o->hp >= 0 && !(o->status_flags & ACTOR_STATUS_UNHITTABLE_MASK)) {
            s32 y0;
            o->init_param_c &= HIT_DIR_KEEP_HIGH_MASK;
            y0 = o->pos_y.w + o->col_y_min + WPN_HIT_Y_MARGIN;
            if ((u32)(y0 + (u16)o->col_y_max - origin->y) < (u32)(((u16)o->col_y_max + WPN_HIT_Y_MARGIN) * 2)) {
                hitbox->half_d += o->ai_dist_val >> 2;
                hitbox->half_w += o->ai_dist_val >> 2;
                if (wpn_test_obb_hit_pos(origin, yaw, &o->col_x, hitbox) != 0) {
                    u16 flg = (u16)o->init_param_c | 1;
                    ret = o;
                    ret->init_param_c = flg;
                    if (hit_flags & WPN_HIT_FLAG_PIERCE) {
                        DmgEntry *dmg;
                        dmg = RE2_PTR_GET(g_wpn_em_dmg_table_ptrs[ret->id - EM_ID_ZOMBIE_COP], DmgEntry);
                        dmg += (hit_flags & HALFWORD_MASK) - 1;
                        ret->hp -= (dmg->dmg_packed >> (sh * WPN_DMG_FIELD_BITS)) & WPN_DMG_VALUE_MASK;
                        if (ret->routine.word != RE2_RTN_DAMAGE_SPECIAL) {
                            ret->saved_state = ret->routine.word;
                        }
                        ret->routine.word = RE2_RTN_DAMAGE_0;
                        if (ret->hp < 0) {
                            ret->routine.word = RE2_RTN_DEAD_0;
                        }
                        ret->hit_zone = one;
                        if (hit_flags & WPN_HIT_FLAG_CHECK_HEIGHT) {
                            s32 half = ret->col_y_min >> 1;
                            if (ret->pos_y.w + half < origin->y) {
                                ret->hit_zone = 0;
                            }
                            if (ret->be_flg & ENEMY_FLAG_HAS_UPPER_ZONE) {
                                if (origin->y < ret->pos_y.w + half * 2 + half) {
                                    ret->hit_zone = 2;
                                }
                            }
                        }
                        ret->routine.bytes.routine_1 = hit_flags;
                        ret->hit_zone += sh * 3;
                        ret->invuln_timer &= S8_SIGN_BIT;
                        ret->invuln_timer |= (dmg->stun_flags >> 9) & BIT_MASK_7;
                        {
                            s32 ang = actor_atan2_xz(origin->x.s.l, origin->z.s.l, ret->pos_x.s.lo, ret->pos_z.s.lo);
                            ang -= ret->rot_y.s;
                            if (((ang + ANGLE_90) & ANGLE_MASK) < ANGLE_180) {
                                ret->init_param_c |= HIT_DIR_FLAG_FRONT;
                            }
                            if (((ang + ANGLE_135) & ANGLE_MASK) < ANGLE_90) {
                                ret->init_param_c |= HIT_DIR_FLAG_RIGHT;
                            }
                            if (((ang - ANGLE_45) & ANGLE_MASK) < ANGLE_90) {
                                ret->init_param_c |= HIT_DIR_FLAG_LEFT;
                            }
                        }
                    } else {
                        break;
                    }
                } else {
                    hitbox->half_d -= o->ai_dist_val >> 2;
                    hitbox->half_w -= o->ai_dist_val >> 2;
                }
            }
        }
        pp++;
        if ((RE2_PTR_ADDR(ret) << 1) & 1U) {
            pp++;
        }
    } while (pp != RE2_PTR_GET(g->enemy_list_end, Re2ActorPtrCell));

    if (hit_flags & WPN_HIT_FLAG_PIERCE) {
        return ret;
    }
    if (ret != 0) {
        DmgEntry *dmg;
        dmg = RE2_PTR_GET(g_wpn_em_dmg_table_ptrs[ret->id - EM_ID_ZOMBIE_COP], DmgEntry);
        dmg += (hit_flags & HALFWORD_MASK) - 1;
        ret->hp -= (dmg->dmg_packed >> (sh * WPN_DMG_FIELD_BITS)) & WPN_DMG_VALUE_MASK;
        if (ret->routine.word != RE2_RTN_DAMAGE_SPECIAL && ret->routine.word != RE2_RTN_DEAD_SPECIAL) {
            ret->saved_state = ret->routine.word;
        }
        ret->routine.word = RE2_RTN_DAMAGE_0;
        if (ret->hp < 0) {
            ret->routine.word = RE2_RTN_DEAD_0;
        }
        ret->hit_zone = 1;
        if (hit_flags & WPN_HIT_FLAG_CHECK_HEIGHT) {
            s32 half = ret->col_y_min >> 1;
            if (ret->pos_y.w + half < origin->y) {
                ret->hit_zone = 0;
            }
            if (ret->be_flg & ENEMY_FLAG_HAS_UPPER_ZONE) {
                if (origin->y < ret->pos_y.w + half * 2 + half) {
                    ret->hit_zone = 2;
                }
            }
        }
        if (hit_flags & WPN_HIT_FLAG_FLOOR_LOW_ZONE) {
            if (ret->floor_no == RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->floor_no) {
                ret->hit_zone = 0;
            }
        }
        ret->routine.bytes.routine_1 = hit_flags;
        ret->hit_zone += sh * 3;
        ret->invuln_timer &= S8_SIGN_BIT;
        ret->invuln_timer |= (dmg->stun_flags >> 9) & BIT_MASK_7;
        {
            s32 ang = actor_atan2_xz(origin->x.s.l, origin->z.s.l, ret->pos_x.s.lo, ret->pos_z.s.lo);
            ang -= ret->rot_y.s;
            if (((ang + ANGLE_90) & ANGLE_MASK) < ANGLE_180) {
                ret->init_param_c |= HIT_DIR_FLAG_FRONT;
            }
            if (((ang + ANGLE_135) & ANGLE_MASK) < ANGLE_90) {
                ret->init_param_c |= HIT_DIR_FLAG_RIGHT;
            }
            if (((ang - ANGLE_45) & ANGLE_MASK) < ANGLE_90) {
                ret->init_param_c |= HIT_DIR_FLAG_LEFT;
            }
        }
        return ret;
    }
    return 0;
}

Re2Actor *wpn_check_radius_hit_players(VECTOR *origin, u32 radius, s32 dmg) {
    Re2Actor *pl;
    RE2_PTR_CELL(Re2Actor) *pp;
    s32 i;
    Re2Actor *ret;
    s32 cnt;
    s32 dx, dz;

    ret = NULL;
    i = 0;
    cnt = 1;
    if (((Re2GameState *)g_game_state)->status_flg & GAME_STATUS_PARTNER_ACTIVE) {
        cnt = 2;
    }
    pp = (RE2_PTR_CELL(Re2Actor) *)((Re2GameState *)g_game_state)->target_actor_ptrs;
    do {
        pl = RE2_PTR_GET(*pp, Re2Actor);
        if (!(pl->be_flg & BE_FLAG_ALIVE) || pl->invuln_timer != 0 || pl->hp < 0 || (pl->status_flags & ACTOR_STATUS_UNHITTABLE_MASK)) {
            pp++;
            i++;
        } else {
            pl->init_param_c &= HIT_DIR_KEEP_HIGH_MASK;
            if ((u32)((pl->pos_y.w + pl->col_y_min + (u16)pl->col_y_max) - origin->y) < (u32)((u16)pl->col_y_max * 2)) {
                dx = origin->x - pl->pos_x.w;
                dz = origin->z - pl->pos_z.w;
                if (gte_sqrt_u32(dx * dx + dz * dz) < radius) {
                    ret = pl;
                    ret->routine.s_word = RE2_RTN_DAMAGE_0;
                    if (i != 0) {
                        ret->hp -= dmg;
                        ((Re2GameState *)g_game_state)->extra_flags -= dmg;
                        if (ret->hp < 0) {
                            ret->routine.s_word = RE2_RTN_DEAD_0;
                        }
                    } else if (pl_apply_damage(dmg, 0) == 2) {
                        ret->routine.s_word = RE2_RTN_DEAD_0;
                    }
                }
            }
            i++;
            pp++;
        }
    } while (--cnt != 0);
    if ((RE2_PTR_ADDR(origin) << 1) & 1U) {
        pp = RE2_PTR(RE2_PTR_CELL(Re2Actor), RE2_PTR_ADDR(pp) + RE2_PTR_ADDR(origin));
        pp = RE2_PTR(RE2_PTR_CELL(Re2Actor), RE2_PTR_ADDR(pp) + RE2_PTR_ADDR(origin));
        pp = RE2_PTR(RE2_PTR_CELL(Re2Actor), RE2_PTR_ADDR(pp) + RE2_PTR_ADDR(origin));
        i += (s32)RE2_PTR_ADDR(origin);
        i += (s32)RE2_PTR_ADDR(origin);
        i += (s32)RE2_PTR_ADDR(origin);
        if (pp && i) ret = NULL;
    }
    return ret;
}

s32 wpn_find_nearest_enemy_bone(Re2Actor *enemy, GteMatrix *bolt_mtx, u8 *bone_mask) {
    s32 dx;
    s32 dz;
    s32 dy;
    s32 idx;
    s32 count;
    s32 best_packed;
    u32 dist;
    u32 best_dist;
    u8 *bone_ptr;
    BowgunBoltPart *part;

    best_dist = S32_MAX_VAL;
    if (enemy->id < EM_ID_MIN_U) {
        return 0;
    }
    count = 4;
    bone_ptr = &bone_mask[(enemy->id * 8) - WPN_BONE_MASK_BASE_OFF];
    idx = 0;
    do {
        part = &RE2_PTR_GET(enemy->parts, BowgunBoltPart)[*bone_ptr];
        dy = part->mat.ty - bolt_mtx->ty;
        if (dy < 0) {
            dy = -dy;
        }
        dx = part->mat.tx - bolt_mtx->tx;
        dz = part->mat.tz - bolt_mtx->tz;
        dist = dy + gte_sqrt_u32((dx * dx) + (dz * dz));
        if (dist < best_dist) {
            best_dist = dist;
            best_packed = *bone_ptr | (idx << 16);
        }
        bone_ptr += 2;
        count -= 1;
        idx += 1;
    } while (count != 0);
    return best_packed;
}

void wpn_dispatch_auto_weapon_state(Re2Actor *player, s32 anim_tbl, s32 anim_data, s32 pad_input) {
    RE2_FPTR_GET(k_wpn_auto_state_table[player->routine.bytes.routine_2], WpnAutoStateFn)(player, anim_tbl, anim_data, pad_input);
}

void wpn_action_hold_aim_heavy(Re2Actor *player, s32 anim_tbl, s32 anim_data, u32 pad_input) {
    s16 tbl[5] = { 0, WPN_AIM_ANIM_DOWN, WPN_AIM_ANIM_MID, 0, WPN_AIM_ANIM_UP };
    u16 idx = ((WpnAimPoseFlags *)&player->target_dist)->raw >> 13;

    if (player->routine.bytes.routine_3 == 0) {
        if ((RE2_PTR_ADDR(player) << 1) & 1U) {
            idx = pad_input;
        }
        player->routine.bytes.routine_3 = 1;
        player->anim_state.s_word = RE2_BE4((tbl[idx] << 24) + WPN_AIM_SEQ_BASE_FLAGS);
        ((Re2GameState *)g_game_state)->hud_flg |= WPN_STATUS_AIMING_HEAVY;
    }

    if (!(pad_input & WPN_PAD_AIM)) {
        player->routine.s16s.lo = WPN_STATE_LOWER_AIM;
        return;
    }

    if ((player->status_flags & WPN_ID_MASK) != WPN_SPARK_SHOT && (player->status_flags & WPN_ID_MASK) != WPN_GATLING_GUN) {
        s32 sy = ((Re2GameState *)g_game_state)->stick_y;
        if ((pad_input & WPN_PAD_UP) || k_analog_stick_deadzone_pos_y < sy) {
            if (!(((WpnAimPoseFlags *)&player->target_dist)->raw & AIM_POSE_UP_BIT)) {
                player->routine.bytes.routine_3 = 0;
                idx = (((WpnAimPoseFlags *)&player->target_dist)->raw & AIM_POSE_KEEP_MASK) | AIM_POSE_UP_BIT;
                ((WpnAimPoseFlags *)&player->target_dist)->raw = idx;
                return;
            }
        }
        if ((pad_input & WPN_PAD_DOWN) || sy < k_analog_stick_deadzone_neg_y) {
            if (!(((WpnAimPoseFlags *)&player->target_dist)->raw & AIM_POSE_DOWN_BIT)) {
                player->routine.bytes.routine_3 = 0;
                ((WpnAimPoseFlags *)&player->target_dist)->raw = (((WpnAimPoseFlags *)&player->target_dist)->raw & AIM_POSE_KEEP_MASK) | AIM_POSE_DOWN_BIT;
                return;
            }
        }
        if (!(pad_input & WPN_PAD_VERT_MASK) && k_analog_stick_deadzone_pos_y >= sy && sy >= k_analog_stick_deadzone_neg_y && !(((WpnAimPoseFlags *)&player->target_dist)->raw & AIM_POSE_MID_BIT)) {
            player->routine.bytes.routine_3 = 0;
            ((WpnAimPoseFlags *)&player->target_dist)->raw = (((WpnAimPoseFlags *)&player->target_dist)->raw & AIM_POSE_KEEP_MASK) | AIM_POSE_MID_BIT;
            return;
        }
    }

    if (!(((Re2GameState *)g_game_state)->ctrl_flg & 1)) {
        if (((Re2GameState *)g_game_state)->pad_trig & WPN_PAD_QUICK_TURN) {
            player->routine.s16s.lo = WPN_STATE_QUICK_TURN;
        }
    }

    if (pad_input & WPN_PAD_FIRE) {
        if (statmenu_has_weapon_ammo(player->status_flags & WPN_ID_MASK) != 0) {
            player->routine.s16s.lo = WPN_STATE_FIRE;
            return;
        }
        if (((Re2GameState *)g_game_state)->pad_trig_18268 & WPN_PAD_FIRE) {
            if (statmenu_can_reload_equipped()) {
                player->routine.s16s.lo = WPN_STATE_RELOAD;
            } else {
                sndmgr_queue_sfx_3d(WPN_SFX_DRY_FIRE, &player->pos_x);
            }
        }
    }

    {
        s32 sx = ((Re2GameState *)g_game_state)->stick_x;
        if ((pad_input & WPN_PAD_LEFT) || sx < k_analog_stick_deadzone_neg_x) {
            player->rot_y.u -= WPN_HEAVY_AIM_TURN_STEP;
        }
        if ((pad_input & WPN_PAD_RIGHT) || k_analog_stick_deadzone_pos_x < sx) {
            player->rot_y.u += WPN_HEAVY_AIM_TURN_STEP;
        }
    }

    skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), WPN_AIM_ANIM_STEP_SPEED);
}
