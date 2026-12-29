/* Merged Pure-C TU: ovl15/ovl15_mod_02 (2 TUs, profile=gcc281_o2_asn64) */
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

extern void camutil_rotate_vec_y(s16, JawVec3s *, JawVec3s *);
extern void camutil_extract_euler_angles(void *, void *, void *, JawVec3s *);
extern s32 pad_rumble_add_small();
extern s32 pad_rumble_add_ramp();
extern s32 pl_apply_damage();
extern void gte_apply_matrix_sv_asm(void *, void *, PartEspVec *);
void alligator_spawn_blood_spray(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void alligator_spawn_shotgun_blood(void *arg0);
void alligator_spawn_elemental_fx(AlligatorElemFxWork *arg0, s32 arg1, s32 arg2);
void alligator_update_heavy_bleed(void *arg0, s32 arg1);
void alligator_update_spark_fx(void *arg0);
void alligator_tint_body_parts(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4);
void alligator_spawn_esp_part(AlligatorEspWork *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6);

void alligator_spawn_canister_explosion(void *arg0, s32 arg1) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);

    OmodelCanisterSlot *w = &g_omodel_slot1;
    Vec6 vecs = k_alligator_canister_exp_vecs;

    esp_spawn_basic(0x030F2000, 0, w->world_mtx, &vecs.v[0]);
    esp_spawn_basic(0x030F3000, 0, w->world_mtx, &vecs.v[1]);
    esp_spawn_basic(0x030F3000, 0, w->world_mtx, &vecs.v[2]);
    esp_spawn_basic(0x030F2000, 0, w->world_mtx, &vecs.v[3]);
    esp_spawn_basic(0x030F2000, 0, w->world_mtx, &vecs.v[4]);
    esp_spawn_basic(0x030F3000, 0, w->world_mtx, &vecs.v[5]);
}

void alligator_spawn_chomp_blood(s32 arg0) {
    extern s32 esp_spawn_basic();
    extern GameStateChompView g_game_state;

    AlligatorChompTable tbl = k_alligator_chomp_blood_tbl;
    s32 off = arg0 * 0x24;
    s8 *p_tbl = (s8 *)&tbl;
    AlligatorChompEntry *e0 = (AlligatorChompEntry *)(p_tbl + off);
    AlligatorChompEntry *e1;
    AlligatorChompEntry *e2;
    s8 *base;
    s8 *p0;
    s8 *p1;
    s8 *p2;

    base = g_game_state.cur_actor_parts + (e0->part * 0x178);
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

void alligator_update_detached_jaw(AlligatorJawWork *arg0) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern GameStateJawTargetView g_game_state;

    JawVec3s vec;
    AlligatorJawPart *p;

    p = (AlligatorJawPart *)(arg0->parts_ptr + 0xA48);
    switch (arg0->jaw_detach_state) {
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
        arg0->jaw_detach_state++;
    case ALLIGATOR_JAW_DETACH_FALL:
        {
            s16 ang = actor_atan2_xz(p->local_pos.h.x_lo, p->local_pos.h.z_lo, g_game_state.cam_target_x, g_game_state.cam_target_z);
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
                arg0->jaw_detach_state = 0;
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

void alligator_damage_player(s32 arg0) {
    extern GameStateDamageView g_game_state;

    s32 res;

    pad_rumble_add_small(3, 0);
    pad_rumble_add_ramp(0xE, 0xD2, 0x28, 2);
    res = pl_apply_damage(arg0, 0);
    if (res & 1) {
        g_game_state.damage_flash_timer = 4;
    }
    if (res & 2) {
        g_player_state_word = 0x03000000;
    }
}

u32 alligator_roll_bit_timer(s32 arg0, u32 *arg1, u32 *arg2) {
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

void alligator_spawn_weapon_hit_fx(AlligatorHitFxWork *arg0) {
    arg0->fx_step = 0;
    switch (arg0->hit_weapon_id) {
    case WPN_KNIFE:
        break;
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
        alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case WPN_HANDGUN_CUSTOM:
        alligator_spawn_shotgun_blood(arg0);
        break;
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
        alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case WPN_SHOTGUN:
        alligator_update_heavy_bleed(arg0, 4);
        break;
    case WPN_SHOTGUN_CUSTOM:
        alligator_update_heavy_bleed(arg0, 6);
        break;
    case WPN_GRENADE_ACID:
        alligator_tint_body_parts(arg0, 0x17, 0x60, 0x60, 0x60);
        alligator_spawn_elemental_fx(arg0, 4, 9);
        break;
    case WPN_BOWGUN:
        break;
    case WPN_COLT_SAA:
        alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case WPN_SPARK_SHOT:
        alligator_tint_body_parts(arg0, 0x17, 0x60, 0x60, 0x60);
        alligator_update_spark_fx(arg0);
        break;
    case WPN_SMG:
        alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case WPN_GATLING_GUN:
        alligator_spawn_blood_spray(arg0, 4, 0, 6, 0x2800, 0);
        break;
    case WPN_GRENADE_EXPL:
    case WPN_GRENADE_FLAME:
    case WPN_FLAMETHROWER:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        alligator_spawn_elemental_fx(arg0, 5, 4);
        alligator_tint_body_parts(arg0, 0x17, 0x60, 0x60, 0x60);
        break;
    }
}

void alligator_spawn_blood_spray(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern s32 actor_rand_u8();
    extern AlligatorBloodSprayEntry k_alligator_blood_spray_tbl[];

    s32 i;
    AlligatorBloodSprayEntry *tbl;
    u32 off;
    for (i = arg1 - 1; i != -1; i--) {
        u32 idx;
        if (arg5 != 0) idx = (u8)((u32)(actor_rand_u8() & 0xFF) % 24U);
        else idx = actor_rand_u8() & 7;
        do {
            off = idx * 2; off += idx; off <<= 2;
            tbl = (AlligatorBloodSprayEntry *)((u8 *)k_alligator_blood_spray_tbl + off);
        } while (0);
        alligator_spawn_esp_part(arg0, arg2, arg3, arg4, tbl->rot_y + ((s8)actor_rand_u8() << 4), tbl->part_idx, tbl);
    }
    if (((u32)i << 1) & 1U) {
        s32 t;
        off = i;
        t = k_alligator_blood_spray_tbl[0].part_idx;
        tbl = (AlligatorBloodSprayEntry *)((u8 *)k_alligator_blood_spray_tbl + off);
        tbl->part_idx = t;
    }
}

void alligator_spawn_shotgun_blood(void *arg0) {
    extern s32 actor_rand_u8();
    extern AlligatorShotgunBloodEntry k_alligator_blood_spray_tbl[];

    ShotgunBloodVec sv;
    AlligatorShotgunBloodEntry *p;

    if ((*(u8 *)((s8 *)(arg0) + (0x2CF))) == 0) {
        g_alligator_shotgun_blood_idx = actor_rand_u8() & 7;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CF))) = 4U;
    p = &k_alligator_blood_spray_tbl[g_alligator_shotgun_blood_idx];
    sv.vx = p->x + ((actor_rand_u8() & 0xFF) * 2 - 0x7F);
    sv.vy = p->y + ((actor_rand_u8() & 0xFF) * 2 - 0x7F);
    sv.vz = p->z + ((actor_rand_u8() & 0xFF) * 2 - 0x7F);
    alligator_spawn_esp_part(arg0, 0, 6, 0x2800, p->rot_y, p->part_idx, &sv);
}

void alligator_update_player_bite_blood(AlligatorBiteBloodWork *arg0) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern s8 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, BiteBloodVec *);
    extern GameStateBitePosView g_game_state;

    AlligatorBiteBloodWork *pl;
    BiteBloodVec vec;
    s32 ang;

    pl = &g_player_actor;
    switch (arg0->fx_step) {
    case ALLIGATOR_BITE_BLOOD_INIT:
        arg0->fx_update_cb = alligator_update_player_bite_blood;
        arg0->fx_step++;
        break;
    case ALLIGATOR_BITE_BLOOD_BURST_1:
    case ALLIGATOR_BITE_BLOOD_BURST_2:
    case ALLIGATOR_BITE_BLOOD_BURST_3:
        ang = actor_atan2_xz(pl->pos_x_lo, pl->pos_z_lo, arg0->pos_x_lo, arg0->pos_z_lo);
        vec.x = g_game_state.cam_target_x + actor_rand_u8();
        {
            s32 r = actor_rand_u8() - 0x320;
            vec.y = g_game_state.cam_target_y + r;
        }
        vec.z = g_game_state.cam_target_z + actor_rand_u8();
        esp_spawn_basic(0x12000, (s16)(ang + (actor_rand_u8() << 4)), &k_gte_identity_mtx, &vec);
        if (arg0->fx_step == 3) {
            arg0->fx_update_cb = NULL;
        }
        arg0->fx_step++;
        break;
    }
}

void alligator_update_head_blast_gore(AlligatorGoreWork *arg0) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, HeadBlastVec *);

    HeadBlastVec sp10;
    AlligatorGorePart *parts = arg0->parts_ptr;

    switch (arg0->fx_step) {
    case ALLIGATOR_HEAD_BLAST_INIT:
        arg0->fx_update_cb = alligator_update_head_blast_gore;
        arg0->fx_step++;
        return;
    case ALLIGATOR_HEAD_BLAST_FLASH:
        sp10.vx = ((s8)actor_rand_u8()) * 2 + 0x12C;
        sp10.vy = ((s8)actor_rand_u8()) * 2;
        sp10.vz = ((s8)actor_rand_u8()) * 4 + 0xC8;
        esp_spawn_basic(0x26032000, 0, &parts[6].world_mtx, &sp10);
    case ALLIGATOR_HEAD_BLAST_SPRAY_1:
    case ALLIGATOR_HEAD_BLAST_SPRAY_2:
    case ALLIGATOR_HEAD_BLAST_SPRAY_3:
    case ALLIGATOR_HEAD_BLAST_SPRAY_4:
    case ALLIGATOR_HEAD_BLAST_SPRAY_5:
    case ALLIGATOR_HEAD_BLAST_SPRAY_6:
    case ALLIGATOR_HEAD_BLAST_SPRAY_7:
        sp10.vx = ((s8)actor_rand_u8()) * 4 + 0x12C;
        sp10.vy = ((s8)actor_rand_u8()) * 2;
        sp10.vz = ((s8)actor_rand_u8()) * 2 + 0xC8;
        esp_spawn_basic(0x64000, ((s8)actor_rand_u8()) * 16, &parts[7].world_mtx, &sp10);
        sp10.vx = ((s8)actor_rand_u8()) * 4 + 0x12C;
        sp10.vy = ((s8)actor_rand_u8()) * 2;
        sp10.vz = ((s8)actor_rand_u8()) * 2 + 0xC8;
        esp_spawn_basic(0x34000, ((s8)actor_rand_u8()) * 16, &parts[7].world_mtx, &sp10);
        sp10.vx = ((s8)actor_rand_u8()) * 2 + 0x12C;
        sp10.vy = ((s8)actor_rand_u8()) * 2;
        sp10.vz = ((s8)actor_rand_u8()) * 4 + 0xC8;
        esp_spawn_basic(0x08024000, ((s8)actor_rand_u8()) * 16, &parts[6].world_mtx, &sp10);
        esp_spawn_basic(0x08024000, ((s8)actor_rand_u8()) * 16, &parts[6].world_mtx, &sp10);
        break;
    }
    if (arg0->fx_step == 0x40) {
        arg0->fx_update_cb = NULL;
    }
    arg0->fx_step++;
}

void alligator_spawn_elemental_fx(AlligatorElemFxWork *arg0, s32 arg1, s32 arg2) {
    extern s8 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, AlligatorElemVec *);

    AlligatorElemVec vec;
    u8 *p;
    s32 base;
    s32 id;

    p = arg0->parts_ptr;
    vec.x = actor_rand_u8() << 1;
    vec.y = -0x190;
    vec.z = 0;
    p += 0xA80;
    {
        s32 r = actor_rand_u8() << 4;
        base = (arg1 << 24) | (arg2 << 16);
        id = base | 0x2000;
        esp_spawn_basic(id, r, p, &vec);
    }

    vec.x = (actor_rand_u8() << 1) + 0x12C;
    vec.y = -0x12C;
    vec.z = 0x384;
    esp_spawn_basic(id, actor_rand_u8() << 4, p, &vec);

    vec.x = (actor_rand_u8() << 1) - 0x258;
    vec.y = -0xC8;
    vec.z = -0x3E8;
    esp_spawn_basic(id, actor_rand_u8() << 4, p, &vec);

    vec.x = (actor_rand_u8() << 1) - 0x190;
    vec.y = -0x190;
    vec.z = 0xC8;
    esp_spawn_basic(base | 0x2800, actor_rand_u8() << 4, p, &vec);
}

void alligator_update_heavy_bleed(void *arg0, s32 arg1) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        (*(void (**)(void *, s32))((s8 *)(arg0) + (0x2D0))) = alligator_update_heavy_bleed;
        (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
        g_alligator_bleed_part_idx = arg1;
        return;
    }
    alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x3000, 1);
    alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x3000, 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == g_alligator_bleed_part_idx) {
        (*(void (**)(void *, s32))((s8 *)(arg0) + (0x2D0))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
}

void alligator_detach_head_part(AlligatorHeadActorView *arg0, AlligatorHeadPart *arg1) {
    extern GameStateGoreFlagView g_game_state;

    s32 flags = arg1->flags;
    u16 rot;

    if (g_game_state.gore_flags & 8) {
        flags |= 0x4A;
    }
    arg1->flags = flags;
    rot = arg0->rot_y;
    arg1->detach_flags = 0x8000;
    arg1->vel_x = 0;
    arg1->vel_y = -10;
    arg1->vel_z = 0;
    arg1->bounce_count = 0;
    arg1->tint_color = 0x202038;
    arg1->detach_rot_y = rot + 0x800;
}

void alligator_update_spark_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        g_alligator_spark_fx_cursor = k_alligator_spark_fx_tbl;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D0))) = alligator_update_spark_fx;
        (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
        return;
    }
    do {
        if (!(g_alligator_spark_fx_cursor->flags & 2)) {
            temp_s0 = temp_s3 + (g_alligator_spark_fx_cursor->part_idx * 0x178) + 0x38;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1800) | 0x06000000, 0, temp_s0, g_alligator_spark_fx_cursor);
        }
    } while ((g_alligator_spark_fx_cursor++)->flags & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0x18) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D0))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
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

void alligator_tint_body_parts(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    AlligatorTintPart *base = ((AlligatorTintActor *)arg0)->parts;
    u32 i;

    for (i = 0; i < arg1; i++) {
        AlligatorTintPart *p = &base[i];
        p->tint_color = (p->tint_color & 0xFF000000) | ((arg4 << 0x10) | (arg3 << 8) | arg2);
    }
}

void alligator_spawn_esp_part(AlligatorEspWork *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6) {
    extern void esp_spawn_basic(s32, s16, void *, PartEspVec *);

    PartEspVec sp10;
    AlligatorEspPart *p;

    p = &arg0->parts_ptr[arg5];
    gte_apply_matrix_sv_asm(&p->mat, arg6, &sp10);
    sp10.vx += p->world_x_lo;
    sp10.vy += p->world_y_lo;
    sp10.vz += p->world_z_lo;
    esp_spawn_basic((arg1 << 24) | (arg2 << 16) | arg3, (s16)arg4, &k_gte_identity_mtx, &sp10);
}
