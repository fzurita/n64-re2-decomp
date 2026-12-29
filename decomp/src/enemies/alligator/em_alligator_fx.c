/* enemies/alligator/em_alligator_fx.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_enums.h"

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
    s8 *cur_actor_parts;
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
    void *parent_mtx;
} AlligatorJawPart;
typedef struct {
    u8 pad00[0x234];
    u8 *parts_ptr;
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
struct AlligatorBiteBloodWork {
    u8 pad00[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x299];
    u8 fx_step;
    u8 pad2CE[2];
    void (*fx_update_cb)(AlligatorBiteBloodWork *);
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
typedef struct AlligatorGoreWork {
    u8 pad0[0x234];
    AlligatorGorePart *parts_ptr;
    u8 pad238[0x95];
    u8 fx_step;
    u8 pad2CE[0x2];
    void (*fx_update_cb)(struct AlligatorGoreWork *);
} AlligatorGoreWork;
typedef struct {
    s16 x, y, z;
} AlligatorElemVec;
typedef struct {
    u8 pad00[0x234];
    u8 *parts_ptr;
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
typedef struct {
    u8 pad0[0x234];
    AlligatorGorePart *parts_ptr;
    u8 pad238[0x95];
    u8 fx_step;
    u8 pad2CE;
    u8 shotgun_blood_timer;
    void (*fx_update_cb)(void *);
} AlligatorSparkFxWork;
typedef struct {
    u8 pad0[0x2CD];
    u8 fx_step;
    u8 pad2CE[2];
    void (*fx_update_cb)(void *, s32);
} AlligatorHeavyBleedWork;
typedef struct {
    u8 pad0[0x2CF];
    u8 shotgun_blood_timer;
} AlligatorShotgunBloodWork;

typedef struct {
    u8 pad0[0x234];
    AlligatorEspPart *parts_ptr;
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
extern AlligatorSparkFxEntry *g_alligator_spark_fx_cursor;
extern u8 g_game_state[];
extern AlligatorShotgunBloodEntry k_alligator_blood_spray_tbl[];

extern void camutil_rotate_vec_y(s16, JawVec3s *, JawVec3s *);
extern void camutil_extract_euler_angles(void *, void *, void *, JawVec3s *);
extern s32 pad_rumble_add_small();
extern s32 pad_rumble_add_ramp();
extern s32 pl_apply_damage();
extern void gte_apply_matrix_sv_asm(void *, void *, PartEspVec *);
extern void esp_spawn_basic(s32, s32, void *, void *);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern s32 actor_rand_u8(void);
void alligator_spawn_blood_spray(s32 actor_ptr, s32 count, s32 esp_bank, s32 esp_id, s32 esp_param, s32 use_full_table);
void alligator_spawn_shotgun_blood(AlligatorShotgunBloodWork *actor);
void alligator_spawn_elemental_fx(AlligatorElemFxWork *actor, s32 esp_bank, s32 esp_id);
void alligator_update_heavy_bleed(AlligatorHeavyBleedWork *actor, s32 bleed_count);
void alligator_update_spark_fx(AlligatorSparkFxWork *actor);
void alligator_tint_body_parts(void *actor, u32 part_count, s32 red, s32 green, s32 blue);
void alligator_spawn_esp_part(AlligatorEspWork *actor, s32 esp_bank, s32 esp_id, s32 esp_param, s32 rot_y, s32 part_idx, void *offset_vec);

void alligator_spawn_canister_explosion(void *actor, s32 unused_param) {
    OmodelCanisterSlot *w = &g_omodel_slot1;
    Vec6 vecs = k_alligator_canister_exp_vecs;

    esp_spawn_basic(0x030F2000, 0, w->world_mtx, &vecs.v[0]);
    esp_spawn_basic(0x030F3000, 0, w->world_mtx, &vecs.v[1]);
    esp_spawn_basic(0x030F3000, 0, w->world_mtx, &vecs.v[2]);
    esp_spawn_basic(0x030F2000, 0, w->world_mtx, &vecs.v[3]);
    esp_spawn_basic(0x030F2000, 0, w->world_mtx, &vecs.v[4]);
    esp_spawn_basic(0x030F3000, 0, w->world_mtx, &vecs.v[5]);
}

void alligator_spawn_chomp_blood(s32 chomp_idx) {
    AlligatorChompTable tbl = k_alligator_chomp_blood_tbl;
    s32 off = chomp_idx * 0x24;
    s8 *p_tbl = (s8 *)&tbl;
    AlligatorChompEntry *e0 = (AlligatorChompEntry *)(p_tbl + off);
    AlligatorChompEntry *e1;
    AlligatorChompEntry *e2;
    s8 *base;
    s8 *p0;
    s8 *p1;
    s8 *p2;

    base = ((GameStateChompView *)g_game_state)->cur_actor_parts + (e0->part * 0x178);
    p0 = base + 0x38;
    esp_spawn_basic(0x11800, e0->rot, p0, e0);
    p1 = base + 0x1B0;
    e1 = (AlligatorChompEntry *)(p_tbl + (off + 0xC));
    esp_spawn_basic(0x21000, e0->rot, p1, e1);
    p2 = base + 0x328;
    e2 = (AlligatorChompEntry *)(p_tbl + (off + 0x18));
    esp_spawn_basic(0x11800, e0->rot, p2, e2);
    esp_spawn_basic(0x22000, (s16)(e0->rot + 0x400), p0, e0);
    esp_spawn_basic(0x1800, (s16)(e0->rot + 0x400), p1, e1);
    esp_spawn_basic(0x1000, (s16)(e0->rot + 0x400), p2, e2);
}

void alligator_update_detached_jaw(AlligatorJawWork *actor) {
    JawVec3s vec;
    AlligatorJawPart *p;

    p = (AlligatorJawPart *)(actor->parts_ptr + 0xA48);
    switch (actor->jaw_detach_state) {
    case ALLIGATOR_JAW_DETACH_IDLE:
        break;
    case ALLIGATOR_JAW_DETACH_LAUNCH:
        p->parent_mtx = &k_gte_identity_mtx;
        p->local_pos.v.x = p->world_pos.x;
        p->local_pos.v.y = p->world_pos.y;
        p->local_pos.v.z = p->world_pos.z;
        vec.z = 0;
        vec.y = 0;
        vec.x = 0;
        camutil_extract_euler_angles(&p->local_pos, p->euler_rot, p->world_mtx, &vec);
        g_alligator_jaw_vel_x = -0x2BC;
        g_alligator_jaw_vel_y = -0x1F4;
        g_alligator_jaw_gravity = 0x46;
        g_alligator_jaw_spin_vel = -0xD2;
        g_alligator_jaw_spin_accel = 0xA;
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

    for (i = 0; i < 30; i++) {
        g_mirror_normal_disp_table[i] *= 6;
    }
}

void alligator_scale_table_down(void) {
    u32 i;

    for (i = 0; i < 30; i++) {
        g_mirror_normal_disp_table[i] /= 6;
    }
}

void alligator_damage_player(s32 damage) {
    s32 res;

    pad_rumble_add_small(3, 0);
    pad_rumble_add_ramp(0xE, 0xD2, 0x28, 2);
    res = pl_apply_damage(damage, 0);
    if (res & 1) {
        ((GameStateDamageView *)g_game_state)->damage_flash_timer = 4;
    }
    if (res & 2) {
        g_player_state_word = 0x03000000;
    }
}

u32 alligator_roll_bit_timer(s32 period, u32 *timer_ptr, u32 *bit_mask_ptr) {
    u32 period_u8;
    u32 next_timer;
    u32 mask_val;
    u32 cur_timer;

    cur_timer = *timer_ptr;
    if ((cur_timer >= 0x21U) || (next_timer = cur_timer - 1, *timer_ptr = next_timer, (next_timer == 0))) {
        period_u8 = period & 0xFF;
        *timer_ptr = period_u8;
        *bit_mask_ptr = 0x80000000U >> ((u32) (actor_rand_u8() & 0xFF) % period_u8);
    }
    mask_val = *bit_mask_ptr;
    *bit_mask_ptr = mask_val * 2;
    return mask_val >> 0x1F;
}

void alligator_spawn_weapon_hit_fx(AlligatorHitFxWork *actor) {
    actor->fx_step = 0;
    switch (actor->hit_weapon_id) {
    case WPN_KNIFE:
        break;
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
        alligator_spawn_blood_spray(actor, 1, 0, 6, 0x2800, 0);
        break;
    case WPN_HANDGUN_CUSTOM:
        alligator_spawn_shotgun_blood(actor);
        break;
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
        alligator_spawn_blood_spray(actor, 1, 0, 6, 0x2800, 0);
        break;
    case WPN_SHOTGUN:
        alligator_update_heavy_bleed(actor, 4);
        break;
    case WPN_SHOTGUN_CUSTOM:
        alligator_update_heavy_bleed(actor, 6);
        break;
    case WPN_GRENADE_ACID:
        alligator_tint_body_parts(actor, 0x17, 0x60, 0x60, 0x60);
        alligator_spawn_elemental_fx(actor, 4, 9);
        break;
    case WPN_BOWGUN:
        break;
    case WPN_COLT_SAA:
        alligator_spawn_blood_spray(actor, 1, 0, 6, 0x2800, 0);
        break;
    case WPN_SPARK_SHOT:
        alligator_tint_body_parts(actor, 0x17, 0x60, 0x60, 0x60);
        alligator_update_spark_fx(actor);
        break;
    case WPN_SMG:
        alligator_spawn_blood_spray(actor, 1, 0, 6, 0x2800, 0);
        break;
    case WPN_GATLING_GUN:
        alligator_spawn_blood_spray(actor, 4, 0, 6, 0x2800, 0);
        break;
    case WPN_GRENADE_EXPL:
    case WPN_GRENADE_FLAME:
    case WPN_FLAMETHROWER:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        alligator_spawn_elemental_fx(actor, 5, 4);
        alligator_tint_body_parts(actor, 0x17, 0x60, 0x60, 0x60);
        break;
    }
}

void alligator_spawn_blood_spray(s32 actor_ptr, s32 count, s32 esp_bank, s32 esp_id, s32 esp_param, s32 use_full_table) {
    s32 i;
    AlligatorBloodSprayEntry *tbl;
    u32 off;
    for (i = count - 1; i != -1; i--) {
        u32 idx;
        if (use_full_table != 0) idx = (u8)((u32)(actor_rand_u8() & 0xFF) % 24U);
        else idx = actor_rand_u8() & 7;
        do {
            off = idx * 2; off += idx; off <<= 2;
            tbl = (AlligatorBloodSprayEntry *)((u8 *)k_alligator_blood_spray_tbl + off);
        } while (0);
        alligator_spawn_esp_part(actor_ptr, esp_bank, esp_id, esp_param, tbl->rot_y + ((s8)actor_rand_u8() << 4), tbl->part_idx, tbl);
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
    sv.vx = p->x + ((actor_rand_u8() & 0xFF) * 2 - 0x7F);
    sv.vy = p->y + ((actor_rand_u8() & 0xFF) * 2 - 0x7F);
    sv.vz = p->z + ((actor_rand_u8() & 0xFF) * 2 - 0x7F);
    alligator_spawn_esp_part((AlligatorEspWork *)actor, 0, 6, 0x2800, p->rot_y, p->part_idx, &sv);
}

void alligator_update_player_bite_blood(AlligatorBiteBloodWork *actor) {
    AlligatorBiteBloodWork *pl;
    BiteBloodVec vec;
    s32 ang;

    pl = &g_player_actor;
    switch (actor->fx_step) {
    case ALLIGATOR_BITE_BLOOD_INIT:
        actor->fx_update_cb = alligator_update_player_bite_blood;
        actor->fx_step++;
        break;
    case ALLIGATOR_BITE_BLOOD_BURST_1:
    case ALLIGATOR_BITE_BLOOD_BURST_2:
    case ALLIGATOR_BITE_BLOOD_BURST_3:
        ang = actor_atan2_xz(pl->pos_x_lo, pl->pos_z_lo, actor->pos_x_lo, actor->pos_z_lo);
        vec.x = ((GameStateBitePosView *)g_game_state)->cam_target_x + (s8)actor_rand_u8();
        {
            s32 r = (s8)actor_rand_u8() - 0x320;
            vec.y = ((GameStateBitePosView *)g_game_state)->cam_target_y + r;
        }
        vec.z = ((GameStateBitePosView *)g_game_state)->cam_target_z + (s8)actor_rand_u8();
        esp_spawn_basic(0x12000, (s16)(ang + ((s8)actor_rand_u8() << 4)), &k_gte_identity_mtx, &vec);
        if (actor->fx_step == 3) {
            actor->fx_update_cb = NULL;
        }
        actor->fx_step++;
        break;
    }
}

void alligator_update_head_blast_gore(AlligatorGoreWork *actor) {
    HeadBlastVec offset_vec;
    AlligatorGorePart *parts = actor->parts_ptr;

    switch (actor->fx_step) {
    case ALLIGATOR_HEAD_BLAST_INIT:
        actor->fx_update_cb = alligator_update_head_blast_gore;
        actor->fx_step++;
        return;
    case ALLIGATOR_HEAD_BLAST_FLASH:
        offset_vec.vx = ((s8)actor_rand_u8()) * 2 + 0x12C;
        offset_vec.vy = ((s8)actor_rand_u8()) * 2;
        offset_vec.vz = ((s8)actor_rand_u8()) * 4 + 0xC8;
        esp_spawn_basic(0x26032000, 0, &parts[6].world_mtx, &offset_vec);
    case ALLIGATOR_HEAD_BLAST_SPRAY_1:
    case ALLIGATOR_HEAD_BLAST_SPRAY_2:
    case ALLIGATOR_HEAD_BLAST_SPRAY_3:
    case ALLIGATOR_HEAD_BLAST_SPRAY_4:
    case ALLIGATOR_HEAD_BLAST_SPRAY_5:
    case ALLIGATOR_HEAD_BLAST_SPRAY_6:
    case ALLIGATOR_HEAD_BLAST_SPRAY_7:
        offset_vec.vx = ((s8)actor_rand_u8()) * 4 + 0x12C;
        offset_vec.vy = ((s8)actor_rand_u8()) * 2;
        offset_vec.vz = ((s8)actor_rand_u8()) * 2 + 0xC8;
        esp_spawn_basic(0x64000, ((s8)actor_rand_u8()) * 16, &parts[7].world_mtx, &offset_vec);
        offset_vec.vx = ((s8)actor_rand_u8()) * 4 + 0x12C;
        offset_vec.vy = ((s8)actor_rand_u8()) * 2;
        offset_vec.vz = ((s8)actor_rand_u8()) * 2 + 0xC8;
        esp_spawn_basic(0x34000, ((s8)actor_rand_u8()) * 16, &parts[7].world_mtx, &offset_vec);
        offset_vec.vx = ((s8)actor_rand_u8()) * 2 + 0x12C;
        offset_vec.vy = ((s8)actor_rand_u8()) * 2;
        offset_vec.vz = ((s8)actor_rand_u8()) * 4 + 0xC8;
        esp_spawn_basic(0x08024000, ((s8)actor_rand_u8()) * 16, &parts[6].world_mtx, &offset_vec);
        esp_spawn_basic(0x08024000, ((s8)actor_rand_u8()) * 16, &parts[6].world_mtx, &offset_vec);
        break;
    }
    if (actor->fx_step == 0x40) {
        actor->fx_update_cb = NULL;
    }
    actor->fx_step++;
}

void alligator_spawn_elemental_fx(AlligatorElemFxWork *actor, s32 esp_bank, s32 esp_id) {
    AlligatorElemVec vec;
    u8 *p;
    s32 base;
    s32 id;

    p = actor->parts_ptr;
    vec.x = (s8)actor_rand_u8() << 1;
    vec.y = -0x190;
    vec.z = 0;
    p += 0xA80;
    {
        s32 r = (s8)actor_rand_u8() << 4;
        base = (esp_bank << 24) | (esp_id << 16);
        id = base | 0x2000;
        esp_spawn_basic(id, r, p, &vec);
    }

    vec.x = ((s8)actor_rand_u8() << 1) + 0x12C;
    vec.y = -0x12C;
    vec.z = 0x384;
    esp_spawn_basic(id, (s8)actor_rand_u8() << 4, p, &vec);

    vec.x = ((s8)actor_rand_u8() << 1) - 0x258;
    vec.y = -0xC8;
    vec.z = -0x3E8;
    esp_spawn_basic(id, (s8)actor_rand_u8() << 4, p, &vec);

    vec.x = ((s8)actor_rand_u8() << 1) - 0x190;
    vec.y = -0x190;
    vec.z = 0xC8;
    esp_spawn_basic(base | 0x2800, (s8)actor_rand_u8() << 4, p, &vec);
}

void alligator_update_heavy_bleed(AlligatorHeavyBleedWork *actor, s32 bleed_count) {
    if (actor->fx_step == 0) {
        actor->fx_update_cb = (void (*)(void *, s32))alligator_update_heavy_bleed;
        actor->fx_step++;
        g_alligator_bleed_part_idx = bleed_count;
        return;
    }
    alligator_spawn_blood_spray((s32)actor, 1, 0, 6, 0x3000, 1);
    alligator_spawn_blood_spray((s32)actor, 1, 0, 6, 0x3000, 1);
    if (actor->fx_step == g_alligator_bleed_part_idx) {
        actor->fx_update_cb = NULL;
    }
    actor->fx_step++;
}

void alligator_detach_head_part(AlligatorHeadActorView *actor, AlligatorHeadPart *part) {
    s32 flags = part->flags;
    u16 rot;

    if (((GameStateGoreFlagView *)g_game_state)->gore_flags & 8) {
        flags |= 0x4A;
    }
    part->flags = flags;
    rot = actor->rot_y;
    part->detach_flags = 0x8000;
    part->vel_x = 0;
    part->vel_y = -10;
    part->vel_z = 0;
    part->bounce_count = 0;
    part->tint_color = 0x202038;
    part->detach_rot_y = rot + 0x800;
}

void alligator_update_spark_fx(AlligatorSparkFxWork *actor) {
    void *mtx;
    AlligatorGorePart *parts;

    parts = actor->parts_ptr;
    if (actor->fx_step == 0) {
        g_alligator_spark_fx_cursor = k_alligator_spark_fx_tbl;
        actor->fx_update_cb = (void (*)(void *))alligator_update_spark_fx;
        actor->fx_step++;
        return;
    }
    do {
        if (!(g_alligator_spark_fx_cursor->flags & 2)) {
            mtx = parts[g_alligator_spark_fx_cursor->part_idx].world_mtx;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1800) | 0x06000000, 0, mtx, g_alligator_spark_fx_cursor);
        }
    } while ((g_alligator_spark_fx_cursor++)->flags & 1);
    if (actor->fx_step == 0x18) {
        actor->fx_update_cb = NULL;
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
    AlligatorTintPart *parts;
} AlligatorTintActor;

void alligator_tint_body_parts(void *actor, u32 part_count, s32 red, s32 green, s32 blue) {
    AlligatorTintPart *base = ((AlligatorTintActor *)actor)->parts;
    u32 i;

    for (i = 0; i < part_count; i++) {
        AlligatorTintPart *p = &base[i];
        p->tint_color = (p->tint_color & 0xFF000000) | ((blue << 0x10) | (green << 8) | red);
    }
}

void alligator_spawn_esp_part(AlligatorEspWork *actor, s32 esp_bank, s32 esp_id, s32 esp_param, s32 rot_y, s32 part_idx, void *offset_vec) {
    PartEspVec world_pos;
    AlligatorEspPart *p;

    p = &actor->parts_ptr[part_idx];
    gte_apply_matrix_sv_asm(&p->mat, offset_vec, &world_pos);
    world_pos.vx += p->world_x_lo;
    world_pos.vy += p->world_y_lo;
    world_pos.vz += p->world_z_lo;
    esp_spawn_basic((esp_bank << 24) | (esp_id << 16) | esp_param, (s16)rot_y, &k_gte_identity_mtx, &world_pos);
}
