/* enemies/alligator/em_alligator_fx.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define ALLIGATOR_PART_STRIDE               0x178
#define ALLIGATOR_PART_MTX_OFFSET           0x38
#define ALLIGATOR_JAW_PART_OFFSET           (7 * ALLIGATOR_PART_STRIDE)
#define ALLIGATOR_JAW_MTX_OFFSET            (ALLIGATOR_JAW_PART_OFFSET + ALLIGATOR_PART_MTX_OFFSET)
#define ALLIGATOR_CHOMP_ENTRY_SIZE          12
#define ALLIGATOR_CHOMP_GROUP_STRIDE        (3 * ALLIGATOR_CHOMP_ENTRY_SIZE)
#define ALLIGATOR_ESP_CANISTER_EXP_MED      0x030F2000
#define ALLIGATOR_ESP_CANISTER_EXP_LRG      0x030F3000
#define ALLIGATOR_ESP_CHOMP_BLOOD_A         0x00011800
#define ALLIGATOR_ESP_CHOMP_BLOOD_B         0x00021000
#define ALLIGATOR_ESP_CHOMP_BLOOD_C         0x00022000
#define ALLIGATOR_ESP_CHOMP_BLOOD_D         0x00001800
#define ALLIGATOR_ESP_CHOMP_BLOOD_E         0x00001000
#define ALLIGATOR_JAW_INIT_VEL_X            (-700)
#define ALLIGATOR_JAW_INIT_VEL_Y            (-500)
#define ALLIGATOR_JAW_GRAVITY               70
#define ALLIGATOR_JAW_INIT_SPIN_VEL         (-210)
#define ALLIGATOR_JAW_SPIN_ACCEL            10
#define ALLIGATOR_MIRROR_DISP_COUNT         30
#define ALLIGATOR_MIRROR_DISP_SCALE         6
#define ALLIGATOR_RUMBLE_RAMP_START         14
#define ALLIGATOR_RUMBLE_RAMP_END           210
#define ALLIGATOR_RUMBLE_RAMP_DUR           40
#define ALLIGATOR_BIT_TIMER_MAX_U           33U
#define ALLIGATOR_SIGN_BIT_SHIFT            31
#define ALLIGATOR_BODY_PART_COUNT           23
#define ALLIGATOR_TINT_DARK_RGB             0x60
#define ALLIGATOR_TINT_ALPHA_MASK           0xFF000000
#define ALLIGATOR_BLOOD_SPRAY_FULL_COUNT_U  24U
#define ALLIGATOR_ESP_BLOOD_SCALE_STD       0x2800
#define ALLIGATOR_ESP_BLOOD_SCALE_HEAVY     0x3000
#define ALLIGATOR_BITE_BLOOD_Y_OFS          800
#define ALLIGATOR_ESP_BITE_BLOOD            0x00012000
#define ALLIGATOR_HEAD_BLAST_OFS_X          300
#define ALLIGATOR_HEAD_BLAST_OFS_Z          200
#define ALLIGATOR_ESP_HEAD_FLASH            0x26032000
#define ALLIGATOR_ESP_HEAD_GORE_A           0x00064000
#define ALLIGATOR_ESP_HEAD_GORE_B           0x00034000
#define ALLIGATOR_ESP_HEAD_CHUNK            0x08024000
#define ALLIGATOR_HEAD_BLAST_END_STEP       64
#define ALLIGATOR_HEAD_BLAST_YAW_SCALE      16
#define ALLIGATOR_ESP_ELEM_SCALE_A          0x2000
#define ALLIGATOR_ESP_ELEM_SCALE_B          0x2800
#define ALLIGATOR_ELEM_OFS_1_Y              (-400)
#define ALLIGATOR_ELEM_OFS_2_X              300
#define ALLIGATOR_ELEM_OFS_2_Y              (-300)
#define ALLIGATOR_ELEM_OFS_2_Z              900
#define ALLIGATOR_ELEM_OFS_3_X              (-600)
#define ALLIGATOR_ELEM_OFS_3_Y              (-200)
#define ALLIGATOR_ELEM_OFS_3_Z              (-1000)
#define ALLIGATOR_ELEM_OFS_4_X              (-400)
#define ALLIGATOR_ELEM_OFS_4_Y              (-400)
#define ALLIGATOR_ELEM_OFS_4_Z              200
#define ALLIGATOR_HEAD_GORE_FLAG_MASK       0x4A
#define ALLIGATOR_HEAD_DETACH_ACTIVE        0x8000
#define ALLIGATOR_HEAD_DETACH_TINT          0x202038
#define ALLIGATOR_HEAD_DETACH_VEL_Y         (-10)
#define ALLIGATOR_ESP_SPARK_BASE_SCALE      0x1800
#define ALLIGATOR_ESP_SPARK_BANK_ID         0x06000000
#define ALLIGATOR_SPARK_FX_DURATION         24

typedef enum AlligatorJawDetachState {
    ALLIGATOR_JAW_DETACH_IDLE = 0,
    ALLIGATOR_JAW_DETACH_LAUNCH = 1,
    ALLIGATOR_JAW_DETACH_FALL = 2
} AlligatorJawDetachState;

typedef enum AlligatorBiteBloodStep {
    ALLIGATOR_BITE_BLOOD_INIT = 0,
    ALLIGATOR_BITE_BLOOD_BURST_1 = 1,
    ALLIGATOR_BITE_BLOOD_BURST_2 = 2,
    ALLIGATOR_BITE_BLOOD_BURST_3 = 3
} AlligatorBiteBloodStep;

typedef enum AlligatorHeadBlastStep {
    ALLIGATOR_HEAD_BLAST_INIT = 0,
    ALLIGATOR_HEAD_BLAST_FLASH = 1,
    ALLIGATOR_HEAD_BLAST_SPRAY_1 = 2,
    ALLIGATOR_HEAD_BLAST_SPRAY_2 = 3,
    ALLIGATOR_HEAD_BLAST_SPRAY_3 = 4,
    ALLIGATOR_HEAD_BLAST_SPRAY_4 = 5,
    ALLIGATOR_HEAD_BLAST_SPRAY_5 = 6,
    ALLIGATOR_HEAD_BLAST_SPRAY_6 = 7,
    ALLIGATOR_HEAD_BLAST_SPRAY_7 = 8
} AlligatorHeadBlastStep;

typedef struct {
    s16 x, y, z, pad;
} SVECTOR;
typedef struct {
    SVECTOR v[6];
} Vec6;
typedef struct {
    u8 pad00[0x44];
    u8 world_mtx[4];
} OmodelCanisterSlot;
typedef struct {
    u8 pad[0x19CB4];
    F5_PTR_CELL(s8) cur_actor_parts;
} GameStateChompView;
typedef struct {
    s16 a, b, c;
    s16 rot;
    s32 part;
} AlligatorChompEntry;
typedef struct {
    s32 w[27];
} AlligatorChompTable;
typedef struct {
    s16 x, y, z;
} JawVec3s;
typedef struct {
    s32 x, y, z;
} VECTOR;
typedef struct {
    u8 pad00[0x1C];
    union {
        VECTOR v;
        struct {
            s16 x_hi, x_lo;
            s16 y_hi, y_lo;
            s16 z_hi, z_lo;
        } h;
    } local_pos;
    u8 pad28[0x10];
    u8 world_mtx[0x14];
    VECTOR world_pos;
    u8 euler_rot[4];
    s16 rot_z;
    u8 pad5E[6];
    F5_PTR_CELL(void) parent_mtx;
} AlligatorJawPart;
typedef struct {
    u8 pad00[0x234];
    F5_PTR_CELL(u8) parts_ptr;
    u8 pad238[0x91];
    u8 jaw_detach_state;
} AlligatorJawWork;
typedef struct {
    u8 pad00[0x19AAA];
    s16 cam_target_x;
    u8 pad19AAC[6];
    s16 cam_target_z;
} GameStateJawTargetView;
typedef struct {
    u8 pad[0x19A86];
    s8 damage_flash_timer;
} GameStateDamageView;
typedef struct {
    u8 pad00[0x2CC];
    u8 hit_weapon_id;
    u8 fx_step;
} AlligatorHitFxWork;
typedef struct { u8 pad[6]; s16 rot_y; s32 part_idx; } AlligatorBloodSprayEntry;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} ShotgunBloodVec;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 rot_y;
    s32 part_idx;
} AlligatorShotgunBloodEntry;
typedef struct {
    s16 x, y, z;
} BiteBloodVec;
typedef struct AlligatorBiteBloodWork AlligatorBiteBloodWork;
typedef void (*AlligatorBiteBloodCbFn)(AlligatorBiteBloodWork *);
struct AlligatorBiteBloodWork {
    u8 pad00[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x299];
    u8 fx_step;
    u8 pad2CE[2];
    F5_FPTR_CELL(AlligatorBiteBloodCbFn) fx_update_cb;
};
typedef struct {
    u8 pad00[0x19AAA];
    u16 cam_target_x;
    u16 pad19AAC;
    u16 cam_target_y;
    u16 pad19AB0;
    u16 cam_target_z;
} GameStateBitePosView;
typedef struct {
    s16 vx, vy, vz, pad;
} HeadBlastVec;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x140];
} AlligatorGorePart;
typedef struct AlligatorGoreWork AlligatorGoreWork;
typedef void (*AlligatorGoreCbFn)(AlligatorGoreWork *);
struct AlligatorGoreWork {
    u8 pad0[0x234];
    F5_PTR_CELL(AlligatorGorePart) parts_ptr;
    u8 pad238[0x95];
    u8 fx_step;
    u8 pad2CE[0x2];
    F5_FPTR_CELL(AlligatorGoreCbFn) fx_update_cb;
};
typedef struct {
    s16 x, y, z;
} AlligatorElemVec;
typedef struct {
    u8 pad00[0x234];
    F5_PTR_CELL(u8) parts_ptr;
} AlligatorElemFxWork;
typedef struct {
    u8 pad[0x21962];
    u8 gore_flags;
} GameStateGoreFlagView;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
} AlligatorHeadActorView;
typedef struct {
    s32 flags;
    u8 pad4[0x5C];
    s32 tint_color;
    u8 pad64[0xCC];
    s16 detach_rot_y;
    s16 vel_y;
    s16 vel_x;
    s16 vel_z;
    u16 detach_flags;
    s16 pad13A;
    s16 bounce_count;
} AlligatorHeadPart;
typedef struct {
    u8 pad[8];
    u16 part_idx;
    u16 flags;
} AlligatorSparkFxEntry;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} PartEspVec;
typedef struct {
    u8 pad0[0x38];
    u8 mat[0x16];
    u16 world_x_lo;
    u8 pad50[2];
    u16 world_y_lo;
    u8 pad54[2];
    u16 world_z_lo;
    u8 pad58[0x120];
} AlligatorEspPart;
typedef void (*AlligatorSparkCbFn)(void *);
typedef void (*AlligatorHeavyBleedCbFn)(void *, s32);
typedef struct {
    u8 pad0[0x234];
    F5_PTR_CELL(AlligatorGorePart) parts_ptr;
    u8 pad238[0x95];
    u8 fx_step;
    u8 pad2CE;
    u8 shotgun_blood_timer;
    F5_FPTR_CELL(AlligatorSparkCbFn) fx_update_cb;
} AlligatorSparkFxWork;
typedef struct {
    u8 pad0[0x2CD];
    u8 fx_step;
    u8 pad2CE[2];
    F5_FPTR_CELL(AlligatorHeavyBleedCbFn) fx_update_cb;
} AlligatorHeavyBleedWork;
typedef struct {
    u8 pad0[0x2CF];
    u8 shotgun_blood_timer;
} AlligatorShotgunBloodWork;

typedef struct {
    u8 pad0[0x234];
    F5_PTR_CELL(AlligatorEspPart) parts_ptr;
} AlligatorEspWork;
extern OmodelCanisterSlot g_omodel_slot1;
extern Vec6 k_alligator_canister_exp_vecs;
extern AlligatorChompTable k_alligator_chomp_blood_tbl;
extern s32 k_gte_identity_mtx;
extern s16 g_alligator_jaw_vel_x;
extern s16 g_alligator_jaw_vel_y;
extern s16 g_alligator_jaw_gravity;
extern s16 g_alligator_jaw_spin_vel;
extern s16 g_alligator_jaw_spin_accel;
extern s16 g_mirror_normal_disp_table[];
extern s32 g_player_state_word;
extern s32 g_alligator_shotgun_blood_idx;
extern AlligatorBiteBloodWork g_player_actor;
extern s32 g_alligator_bleed_part_idx;
extern AlligatorSparkFxEntry k_alligator_spark_fx_tbl[];
extern F5_PTR_CELL(AlligatorSparkFxEntry) g_alligator_spark_fx_cursor;
extern u8 g_game_state[];
extern AlligatorShotgunBloodEntry k_alligator_blood_spray_tbl[];

extern void camutil_rotate_vec_y(s16, JawVec3s *, JawVec3s *);
extern void camutil_extract_euler_angles(void *, void *, void *, JawVec3s *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern void gte_apply_matrix_sv_asm(void *, void *, PartEspVec *);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern s32 actor_rand_u8(void);
void alligator_spawn_blood_spray(void *actor_ptr, s32 count, s32 esp_bank, s32 esp_id, s32 esp_param, s32 use_full_table);
void alligator_spawn_shotgun_blood(AlligatorShotgunBloodWork *actor);
void alligator_spawn_elemental_fx(AlligatorElemFxWork *actor, s32 esp_bank, s32 esp_id);
void alligator_update_heavy_bleed(AlligatorHeavyBleedWork *actor, s32 bleed_count);
void alligator_update_spark_fx(AlligatorSparkFxWork *actor);
void alligator_tint_body_parts(void *actor, u32 part_count, s32 red, s32 green, s32 blue);
void alligator_spawn_esp_part(AlligatorEspWork *actor, s32 esp_bank, s32 esp_id, s32 esp_param, s32 rot_y, s32 part_idx, void *offset_vec);

void alligator_spawn_canister_explosion(void *actor, s32 unused_param) {
    OmodelCanisterSlot *w = &g_omodel_slot1;
    Vec6 vecs = k_alligator_canister_exp_vecs;

    esp_spawn_basic(ALLIGATOR_ESP_CANISTER_EXP_MED, 0, w->world_mtx, &vecs.v[0]);
    esp_spawn_basic(ALLIGATOR_ESP_CANISTER_EXP_LRG, 0, w->world_mtx, &vecs.v[1]);
    esp_spawn_basic(ALLIGATOR_ESP_CANISTER_EXP_LRG, 0, w->world_mtx, &vecs.v[2]);
    esp_spawn_basic(ALLIGATOR_ESP_CANISTER_EXP_MED, 0, w->world_mtx, &vecs.v[3]);
    esp_spawn_basic(ALLIGATOR_ESP_CANISTER_EXP_MED, 0, w->world_mtx, &vecs.v[4]);
    esp_spawn_basic(ALLIGATOR_ESP_CANISTER_EXP_LRG, 0, w->world_mtx, &vecs.v[5]);
}

void alligator_spawn_chomp_blood(s32 chomp_idx) {
    AlligatorChompTable tbl = k_alligator_chomp_blood_tbl;
    s32 off = chomp_idx * ALLIGATOR_CHOMP_GROUP_STRIDE;
    s8 *p_tbl = (s8 *)&tbl;
    AlligatorChompEntry *e0 = (AlligatorChompEntry *)(p_tbl + off);
    AlligatorChompEntry *e1;
    AlligatorChompEntry *e2;
    s8 *base;
    s8 *p0;
    s8 *p1;
    s8 *p2;

    base = F5_PTR_GET(((GameStateChompView *)g_game_state)->cur_actor_parts, s8) + (e0->part * ALLIGATOR_PART_STRIDE);
    p0 = base + ALLIGATOR_PART_MTX_OFFSET;
    esp_spawn_basic(ALLIGATOR_ESP_CHOMP_BLOOD_A, e0->rot, p0, e0);
    p1 = base + (ALLIGATOR_PART_MTX_OFFSET + ALLIGATOR_PART_STRIDE);
    e1 = (AlligatorChompEntry *)(p_tbl + (off + ALLIGATOR_CHOMP_ENTRY_SIZE));
    esp_spawn_basic(ALLIGATOR_ESP_CHOMP_BLOOD_B, e0->rot, p1, e1);
    p2 = base + (ALLIGATOR_PART_MTX_OFFSET + 2 * ALLIGATOR_PART_STRIDE);
    e2 = (AlligatorChompEntry *)(p_tbl + (off + 2 * ALLIGATOR_CHOMP_ENTRY_SIZE));
    esp_spawn_basic(ALLIGATOR_ESP_CHOMP_BLOOD_A, e0->rot, p2, e2);
    esp_spawn_basic(ALLIGATOR_ESP_CHOMP_BLOOD_C, (s16)(e0->rot + ANGLE_90), p0, e0);
    esp_spawn_basic(ALLIGATOR_ESP_CHOMP_BLOOD_D, (s16)(e0->rot + ANGLE_90), p1, e1);
    esp_spawn_basic(ALLIGATOR_ESP_CHOMP_BLOOD_E, (s16)(e0->rot + ANGLE_90), p2, e2);
}

void alligator_update_detached_jaw(AlligatorJawWork *actor) {
    JawVec3s vec;
    AlligatorJawPart *p;

    p = (AlligatorJawPart *)(F5_PTR_GET(actor->parts_ptr, u8) + ALLIGATOR_JAW_PART_OFFSET);
    switch (actor->jaw_detach_state) {
    case ALLIGATOR_JAW_DETACH_IDLE:
        break;
    case ALLIGATOR_JAW_DETACH_LAUNCH:
        F5_PTR_SET(p->parent_mtx, void, &k_gte_identity_mtx);
        p->local_pos.v.x = p->world_pos.x;
        p->local_pos.v.y = p->world_pos.y;
        p->local_pos.v.z = p->world_pos.z;
        vec.z = 0;
        vec.y = 0;
        vec.x = 0;
        camutil_extract_euler_angles(&p->local_pos, p->euler_rot, p->world_mtx, &vec);
        g_alligator_jaw_vel_x = ALLIGATOR_JAW_INIT_VEL_X;
        g_alligator_jaw_vel_y = ALLIGATOR_JAW_INIT_VEL_Y;
        g_alligator_jaw_gravity = ALLIGATOR_JAW_GRAVITY;
        g_alligator_jaw_spin_vel = ALLIGATOR_JAW_INIT_SPIN_VEL;
        g_alligator_jaw_spin_accel = ALLIGATOR_JAW_SPIN_ACCEL;
        actor->jaw_detach_state++;
    case ALLIGATOR_JAW_DETACH_FALL:
        {
            s16 ang = actor_atan2_xz(p->local_pos.h.x_lo, p->local_pos.h.z_lo, ((GameStateJawTargetView *)g_game_state)->cam_target_x, ((GameStateJawTargetView *)g_game_state)->cam_target_z);
            vec.z = 0;
            vec.x = g_alligator_jaw_vel_x;
            camutil_rotate_vec_y(ang, &vec, &vec);
            p->local_pos.v.x += vec.x;
            p->local_pos.v.z += vec.z;
            p->local_pos.v.y += g_alligator_jaw_vel_y;
            p->rot_z += g_alligator_jaw_spin_vel;
            g_alligator_jaw_vel_y += g_alligator_jaw_gravity;
            if (p->local_pos.v.y >= 0) {
                p->local_pos.v.y = 0;
                actor->jaw_detach_state = 0;
            }
            g_alligator_jaw_spin_vel += g_alligator_jaw_spin_accel;
            if (g_alligator_jaw_spin_vel >= 0) {
                g_alligator_jaw_spin_vel = 0;
                g_alligator_jaw_spin_accel = 0;
            }
        }
        break;
    }
}

void alligator_scale_table_up(void) {
    u32 i;

    for (i = 0; i < ALLIGATOR_MIRROR_DISP_COUNT; i++) {
        g_mirror_normal_disp_table[i] *= ALLIGATOR_MIRROR_DISP_SCALE;
    }
}

void alligator_scale_table_down(void) {
    u32 i;

    for (i = 0; i < ALLIGATOR_MIRROR_DISP_COUNT; i++) {
        g_mirror_normal_disp_table[i] /= ALLIGATOR_MIRROR_DISP_SCALE;
    }
}

void alligator_damage_player(s32 damage) {
    s32 res;

    pad_rumble_add_small(3, 0);
    pad_rumble_add_ramp(ALLIGATOR_RUMBLE_RAMP_START, ALLIGATOR_RUMBLE_RAMP_END, ALLIGATOR_RUMBLE_RAMP_DUR, 2);
    res = pl_apply_damage(damage, 0);
    if (res & 1) {
        ((GameStateDamageView *)g_game_state)->damage_flash_timer = 4;
    }
    if (res & 2) {
        g_player_state_word = RE2_RTN_DEAD_0;
    }
}

u32 alligator_roll_bit_timer(s32 period, u32 *timer_ptr, u32 *bit_mask_ptr) {
    u32 period_u8;
    u32 next_timer;
    u32 mask_val;
    u32 cur_timer;

    cur_timer = *timer_ptr;
    if ((cur_timer >= ALLIGATOR_BIT_TIMER_MAX_U) || (next_timer = cur_timer - 1, *timer_ptr = next_timer, (next_timer == 0))) {
        period_u8 = period & BYTE_MASK;
        *timer_ptr = period_u8;
        *bit_mask_ptr = S32_SIGN_BIT_U >> ((u32) (actor_rand_u8() & BYTE_MASK) % period_u8);
    }
    mask_val = *bit_mask_ptr;
    *bit_mask_ptr = mask_val * 2;
    return mask_val >> ALLIGATOR_SIGN_BIT_SHIFT;
}

void alligator_spawn_weapon_hit_fx(AlligatorHitFxWork *actor) {
    actor->fx_step = 0;
    switch (actor->hit_weapon_id) {
    case WPN_KNIFE:
        break;
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
        alligator_spawn_blood_spray(actor, 1, 0, 6, ALLIGATOR_ESP_BLOOD_SCALE_STD, 0);
        break;
    case WPN_HANDGUN_CUSTOM:
        alligator_spawn_shotgun_blood((AlligatorShotgunBloodWork *)actor);
        break;
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
        alligator_spawn_blood_spray(actor, 1, 0, 6, ALLIGATOR_ESP_BLOOD_SCALE_STD, 0);
        break;
    case WPN_SHOTGUN:
        alligator_update_heavy_bleed((AlligatorHeavyBleedWork *)actor, 4);
        break;
    case WPN_SHOTGUN_CUSTOM:
        alligator_update_heavy_bleed((AlligatorHeavyBleedWork *)actor, 6);
        break;
    case WPN_GRENADE_ACID:
        alligator_tint_body_parts(actor, ALLIGATOR_BODY_PART_COUNT, ALLIGATOR_TINT_DARK_RGB, ALLIGATOR_TINT_DARK_RGB, ALLIGATOR_TINT_DARK_RGB);
        alligator_spawn_elemental_fx((AlligatorElemFxWork *)actor, 4, 9);
        break;
    case WPN_BOWGUN:
        break;
    case WPN_COLT_SAA:
        alligator_spawn_blood_spray(actor, 1, 0, 6, ALLIGATOR_ESP_BLOOD_SCALE_STD, 0);
        break;
    case WPN_SPARK_SHOT:
        alligator_tint_body_parts(actor, ALLIGATOR_BODY_PART_COUNT, ALLIGATOR_TINT_DARK_RGB, ALLIGATOR_TINT_DARK_RGB, ALLIGATOR_TINT_DARK_RGB);
        alligator_update_spark_fx((AlligatorSparkFxWork *)actor);
        break;
    case WPN_SMG:
        alligator_spawn_blood_spray(actor, 1, 0, 6, ALLIGATOR_ESP_BLOOD_SCALE_STD, 0);
        break;
    case WPN_GATLING_GUN:
        alligator_spawn_blood_spray(actor, 4, 0, 6, ALLIGATOR_ESP_BLOOD_SCALE_STD, 0);
        break;
    case WPN_GRENADE_EXPL:
    case WPN_GRENADE_FLAME:
    case WPN_FLAMETHROWER:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        alligator_spawn_elemental_fx((AlligatorElemFxWork *)actor, 5, 4);
        alligator_tint_body_parts(actor, ALLIGATOR_BODY_PART_COUNT, ALLIGATOR_TINT_DARK_RGB, ALLIGATOR_TINT_DARK_RGB, ALLIGATOR_TINT_DARK_RGB);
        break;
    }
}

void alligator_spawn_blood_spray(void *actor_ptr, s32 count, s32 esp_bank, s32 esp_id, s32 esp_param, s32 use_full_table) {
    s32 i;
    AlligatorBloodSprayEntry *tbl;
    u32 off;
    for (i = count - 1; i != -1; i--) {
        u32 idx;
        if (use_full_table != 0) idx = (u8)((u32)(actor_rand_u8() & BYTE_MASK) % ALLIGATOR_BLOOD_SPRAY_FULL_COUNT_U);
        else idx = actor_rand_u8() & 7;
        do {
            off = idx * 2; off += idx; off <<= 2;
            tbl = (AlligatorBloodSprayEntry *)((u8 *)k_alligator_blood_spray_tbl + off);
        } while (0);
        alligator_spawn_esp_part((AlligatorEspWork *)actor_ptr, esp_bank, esp_id, esp_param, tbl->rot_y + ((s8)actor_rand_u8() << 4), tbl->part_idx, tbl);
    }
    if (((u32)i << 1) & 1U) {
        s32 t;
        off = i;
        t = k_alligator_blood_spray_tbl[0].part_idx;
        tbl = (AlligatorBloodSprayEntry *)((u8 *)k_alligator_blood_spray_tbl + off);
        tbl->part_idx = t;
    }
}

void alligator_spawn_shotgun_blood(AlligatorShotgunBloodWork *actor) {
    ShotgunBloodVec sv;
    AlligatorShotgunBloodEntry *p;

    if (actor->shotgun_blood_timer == 0) {
        g_alligator_shotgun_blood_idx = actor_rand_u8() & 7;
    }
    actor->shotgun_blood_timer = 4U;
    p = &k_alligator_blood_spray_tbl[g_alligator_shotgun_blood_idx];
    sv.vx = p->x + ((actor_rand_u8() & BYTE_MASK) * 2 - BIT_MASK_7);
    sv.vy = p->y + ((actor_rand_u8() & BYTE_MASK) * 2 - BIT_MASK_7);
    sv.vz = p->z + ((actor_rand_u8() & BYTE_MASK) * 2 - BIT_MASK_7);
    alligator_spawn_esp_part((AlligatorEspWork *)actor, 0, 6, ALLIGATOR_ESP_BLOOD_SCALE_STD, p->rot_y, p->part_idx, &sv);
}

void alligator_update_player_bite_blood(AlligatorBiteBloodWork *actor) {
    AlligatorBiteBloodWork *pl;
    BiteBloodVec vec;
    s32 ang;

    pl = &g_player_actor;
    switch (actor->fx_step) {
    case ALLIGATOR_BITE_BLOOD_INIT:
        F5_FPTR_SET(actor->fx_update_cb, AlligatorBiteBloodCbFn, alligator_update_player_bite_blood);
        actor->fx_step++;
        break;
    case ALLIGATOR_BITE_BLOOD_BURST_1:
    case ALLIGATOR_BITE_BLOOD_BURST_2:
    case ALLIGATOR_BITE_BLOOD_BURST_3:
        ang = actor_atan2_xz(pl->pos_x_lo, pl->pos_z_lo, actor->pos_x_lo, actor->pos_z_lo);
        vec.x = ((GameStateBitePosView *)g_game_state)->cam_target_x + (s8)actor_rand_u8();
        {
            s32 r = (s8)actor_rand_u8() - ALLIGATOR_BITE_BLOOD_Y_OFS;
            vec.y = ((GameStateBitePosView *)g_game_state)->cam_target_y + r;
        }
        vec.z = ((GameStateBitePosView *)g_game_state)->cam_target_z + (s8)actor_rand_u8();
        esp_spawn_basic(ALLIGATOR_ESP_BITE_BLOOD, (s16)(ang + ((s8)actor_rand_u8() << 4)), &k_gte_identity_mtx, &vec);
        if (actor->fx_step == 3) {
            F5_FPTR_SET(actor->fx_update_cb, AlligatorBiteBloodCbFn, NULL);
        }
        actor->fx_step++;
        break;
    }
}

void alligator_update_head_blast_gore(AlligatorGoreWork *actor) {
    HeadBlastVec offset_vec;
    AlligatorGorePart *parts = F5_PTR_GET(actor->parts_ptr, AlligatorGorePart);

    switch (actor->fx_step) {
    case ALLIGATOR_HEAD_BLAST_INIT:
        F5_FPTR_SET(actor->fx_update_cb, AlligatorGoreCbFn, alligator_update_head_blast_gore);
        actor->fx_step++;
        return;
    case ALLIGATOR_HEAD_BLAST_FLASH:
        offset_vec.vx = ((s8)actor_rand_u8()) * 2 + ALLIGATOR_HEAD_BLAST_OFS_X;
        offset_vec.vy = ((s8)actor_rand_u8()) * 2;
        offset_vec.vz = ((s8)actor_rand_u8()) * 4 + ALLIGATOR_HEAD_BLAST_OFS_Z;
        esp_spawn_basic(ALLIGATOR_ESP_HEAD_FLASH, 0, &parts[6].world_mtx, &offset_vec);
    case ALLIGATOR_HEAD_BLAST_SPRAY_1:
    case ALLIGATOR_HEAD_BLAST_SPRAY_2:
    case ALLIGATOR_HEAD_BLAST_SPRAY_3:
    case ALLIGATOR_HEAD_BLAST_SPRAY_4:
    case ALLIGATOR_HEAD_BLAST_SPRAY_5:
    case ALLIGATOR_HEAD_BLAST_SPRAY_6:
    case ALLIGATOR_HEAD_BLAST_SPRAY_7:
        offset_vec.vx = ((s8)actor_rand_u8()) * 4 + ALLIGATOR_HEAD_BLAST_OFS_X;
        offset_vec.vy = ((s8)actor_rand_u8()) * 2;
        offset_vec.vz = ((s8)actor_rand_u8()) * 2 + ALLIGATOR_HEAD_BLAST_OFS_Z;
        esp_spawn_basic(ALLIGATOR_ESP_HEAD_GORE_A, ((s8)actor_rand_u8()) * ALLIGATOR_HEAD_BLAST_YAW_SCALE, &parts[7].world_mtx, &offset_vec);
        offset_vec.vx = ((s8)actor_rand_u8()) * 4 + ALLIGATOR_HEAD_BLAST_OFS_X;
        offset_vec.vy = ((s8)actor_rand_u8()) * 2;
        offset_vec.vz = ((s8)actor_rand_u8()) * 2 + ALLIGATOR_HEAD_BLAST_OFS_Z;
        esp_spawn_basic(ALLIGATOR_ESP_HEAD_GORE_B, ((s8)actor_rand_u8()) * ALLIGATOR_HEAD_BLAST_YAW_SCALE, &parts[7].world_mtx, &offset_vec);
        offset_vec.vx = ((s8)actor_rand_u8()) * 2 + ALLIGATOR_HEAD_BLAST_OFS_X;
        offset_vec.vy = ((s8)actor_rand_u8()) * 2;
        offset_vec.vz = ((s8)actor_rand_u8()) * 4 + ALLIGATOR_HEAD_BLAST_OFS_Z;
        esp_spawn_basic(ALLIGATOR_ESP_HEAD_CHUNK, ((s8)actor_rand_u8()) * ALLIGATOR_HEAD_BLAST_YAW_SCALE, &parts[6].world_mtx, &offset_vec);
        esp_spawn_basic(ALLIGATOR_ESP_HEAD_CHUNK, ((s8)actor_rand_u8()) * ALLIGATOR_HEAD_BLAST_YAW_SCALE, &parts[6].world_mtx, &offset_vec);
        break;
    }
    if (actor->fx_step == ALLIGATOR_HEAD_BLAST_END_STEP) {
        F5_FPTR_SET(actor->fx_update_cb, AlligatorGoreCbFn, NULL);
    }
    actor->fx_step++;
}

void alligator_spawn_elemental_fx(AlligatorElemFxWork *actor, s32 esp_bank, s32 esp_id) {
    AlligatorElemVec vec;
    u8 *p;
    s32 base;
    s32 id;

    p = F5_PTR_GET(actor->parts_ptr, u8);
    vec.x = (s8)actor_rand_u8() << 1;
    vec.y = ALLIGATOR_ELEM_OFS_1_Y;
    vec.z = 0;
    p += ALLIGATOR_JAW_MTX_OFFSET;
    {
        s32 r = (s8)actor_rand_u8() << 4;
        base = (esp_bank << 24) | (esp_id << 16);
        id = base | ALLIGATOR_ESP_ELEM_SCALE_A;
        esp_spawn_basic(id, r, p, &vec);
    }

    vec.x = ((s8)actor_rand_u8() << 1) + ALLIGATOR_ELEM_OFS_2_X;
    vec.y = ALLIGATOR_ELEM_OFS_2_Y;
    vec.z = ALLIGATOR_ELEM_OFS_2_Z;
    esp_spawn_basic(id, (s8)actor_rand_u8() << 4, p, &vec);

    vec.x = ((s8)actor_rand_u8() << 1) + ALLIGATOR_ELEM_OFS_3_X;
    vec.y = ALLIGATOR_ELEM_OFS_3_Y;
    vec.z = ALLIGATOR_ELEM_OFS_3_Z;
    esp_spawn_basic(id, (s8)actor_rand_u8() << 4, p, &vec);

    vec.x = ((s8)actor_rand_u8() << 1) + ALLIGATOR_ELEM_OFS_4_X;
    vec.y = ALLIGATOR_ELEM_OFS_4_Y;
    vec.z = ALLIGATOR_ELEM_OFS_4_Z;
    esp_spawn_basic(base | ALLIGATOR_ESP_ELEM_SCALE_B, (s8)actor_rand_u8() << 4, p, &vec);
}

void alligator_update_heavy_bleed(AlligatorHeavyBleedWork *actor, s32 bleed_count) {
    if (actor->fx_step == 0) {
        F5_FPTR_SET(actor->fx_update_cb, AlligatorHeavyBleedCbFn, (AlligatorHeavyBleedCbFn)alligator_update_heavy_bleed);
        actor->fx_step++;
        g_alligator_bleed_part_idx = bleed_count;
        return;
    }
    alligator_spawn_blood_spray(actor, 1, 0, 6, ALLIGATOR_ESP_BLOOD_SCALE_HEAVY, 1);
    alligator_spawn_blood_spray(actor, 1, 0, 6, ALLIGATOR_ESP_BLOOD_SCALE_HEAVY, 1);
    if (actor->fx_step == g_alligator_bleed_part_idx) {
        F5_FPTR_SET(actor->fx_update_cb, AlligatorHeavyBleedCbFn, NULL);
    }
    actor->fx_step++;
}

void alligator_detach_head_part(AlligatorHeadActorView *actor, AlligatorHeadPart *part) {
    s32 flags = part->flags;
    u16 rot;

    if (((GameStateGoreFlagView *)g_game_state)->gore_flags & 8) {
        flags |= ALLIGATOR_HEAD_GORE_FLAG_MASK;
    }
    part->flags = flags;
    rot = actor->rot_y;
    part->detach_flags = ALLIGATOR_HEAD_DETACH_ACTIVE;
    part->vel_x = 0;
    part->vel_y = ALLIGATOR_HEAD_DETACH_VEL_Y;
    part->vel_z = 0;
    part->bounce_count = 0;
    part->tint_color = ALLIGATOR_HEAD_DETACH_TINT;
    part->detach_rot_y = rot + ANGLE_180;
}

void alligator_update_spark_fx(AlligatorSparkFxWork *actor) {
    void *mtx;
    AlligatorGorePart *parts;

    parts = F5_PTR_GET(actor->parts_ptr, AlligatorGorePart);
    if (actor->fx_step == 0) {
        F5_PTR_SET(g_alligator_spark_fx_cursor, AlligatorSparkFxEntry, k_alligator_spark_fx_tbl);
        F5_FPTR_SET(actor->fx_update_cb, AlligatorSparkCbFn, (AlligatorSparkCbFn)alligator_update_spark_fx);
        actor->fx_step++;
        return;
    }
    do {
        if (!(F5_PTR_GET(g_alligator_spark_fx_cursor, AlligatorSparkFxEntry)->flags & 2)) {
            mtx = parts[F5_PTR_GET(g_alligator_spark_fx_cursor, AlligatorSparkFxEntry)->part_idx].world_mtx;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + ALLIGATOR_ESP_SPARK_BASE_SCALE) | ALLIGATOR_ESP_SPARK_BANK_ID, 0, mtx, F5_PTR_GET(g_alligator_spark_fx_cursor, AlligatorSparkFxEntry));
        }
    } while (F5_PTR_POSTINC(g_alligator_spark_fx_cursor, AlligatorSparkFxEntry)->flags & 1);
    if (actor->fx_step == ALLIGATOR_SPARK_FX_DURATION) {
        F5_FPTR_SET(actor->fx_update_cb, AlligatorSparkCbFn, NULL);
    }
    actor->fx_step++;
}

typedef struct {
    u8 pad_00[0x60];
    u32 tint_color;
    u8 pad_64[0x114];
} AlligatorTintPart;

typedef struct {
    u8 pad_00[0x234];
    F5_PTR_CELL(AlligatorTintPart) parts;
} AlligatorTintActor;

void alligator_tint_body_parts(void *actor, u32 part_count, s32 red, s32 green, s32 blue) {
    AlligatorTintPart *base = F5_PTR_GET(((AlligatorTintActor *)actor)->parts, AlligatorTintPart);
    u32 i;

    for (i = 0; i < part_count; i++) {
        AlligatorTintPart *p = &base[i];
        p->tint_color = (p->tint_color & ALLIGATOR_TINT_ALPHA_MASK) | ((blue << 16) | (green << 8) | red);
    }
}

void alligator_spawn_esp_part(AlligatorEspWork *actor, s32 esp_bank, s32 esp_id, s32 esp_param, s32 rot_y, s32 part_idx, void *offset_vec) {
    PartEspVec world_pos;
    AlligatorEspPart *p;

    p = &F5_PTR_GET(actor->parts_ptr, AlligatorEspPart)[part_idx];
    gte_apply_matrix_sv_asm(&p->mat, offset_vec, &world_pos);
    world_pos.vx += p->world_x_lo;
    world_pos.vy += p->world_y_lo;
    world_pos.vz += p->world_z_lo;
    esp_spawn_basic((esp_bank << 24) | (esp_id << 16) | esp_param, (s16)rot_y, &k_gte_identity_mtx, &world_pos);
}
