/* Merged Pure-C TU: ovl16/ovl16_mod_01 (19 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_enums.h"
#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    u8 pad0[0x28];
    VECTOR pos;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x8];
    s32 surface_mtx;
    u8 pad74[0x12E];
    u8 floor_idx;
    u8 pad1A3[0x12F];
    s16 climb_anchor_y;
} LickerProbeActor;
typedef struct {
    u8 pad0[0x199B8];
    s32 last_hit_col;
} LickerColGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} LickerClimbVec3s;
typedef struct {
    u32 flags;
    u8 pad04[0x24];
    VECTOR pos;
    u8 pad34[0x3C];
    s32 surface_mtx;
    u8 pad74[0x240];
    s8 climb_dir;
    u8 pad2B5[7];
    s32 climb_col_ptr;
    u8 pad2C0[8];
    u16 licker_flags;
    u8 pad2CA[6];
    u16 climb_anchor_x;
    s16 climb_anchor_y;
    u16 climb_anchor_z;
} LickerClimbActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} LickerSnapVec3s;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVEC;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VEC;
typedef struct {
    u8 pad0[8];
    u16 attr;
} ScaData;
typedef struct {
    u8 pad_0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad_1[0x32];
    s16 cdir_y;
    u8 pad_2[0x8];
    s32 surface_mtx;
    u8 pad_3[0x192];
    s8 probe_dir;
    u8 wall_face_dir;
    u8 pad_4[0xB4];
    ScaData *wall_col_ptr;
} LickerWallEdgeActor;
typedef struct {
    u8 pad0[0x4];
    struct {
        s16 weight;
        s16 param;
    } arr[11];
} LickerTongueMorph;
typedef struct {
    s32 flags;
    u8 pad04[0x11C];
    LickerTongueMorph *morph;
    u8 pad124[0x54];
} LickerTonguePart;
typedef struct {
    u8 pad0[0x234];
    LickerTonguePart *parts;
    u8 pad238[0x7E];
    u8 tongue_stage;
    u8 pad2B7[0x25];
    u8 tongue_step;
} LickerTongueActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} LickerBloodVec3s;
typedef struct {
    u8 pad0[4];
    u16 scale_x;
    u16 scale_z;
    u8 pad8[0xC];
    void *anchor_mtx;
    u8 tint_r;
    u8 tint_g;
    u8 tint_b;
} LickerShadowSlot;
typedef struct {
    u8 pad0[0x50];
    s32 world_y;
} LickerRootPart;
typedef struct {
    u32 flags;
    u8 pad4[0x1EE];
    s16 hp;
    u8 pad1F4[2];
    s16 blood_grow_timer;
    u8 pad1F8[0x10];
    LickerShadowSlot *shadow_slot;
    u8 pad20C[0x28];
    LickerRootPart *root_part;
    u8 pad238[0x26];
    s16 floor_y;
    u8 pad260[0x57];
    u8 blood_pool_state;
    u16 shadow_base_x;
    u16 shadow_base_z;
} LickerShadowActor;
typedef struct {
    u32 r : 8;
    u32 g : 8;
    u32 b : 8;
    u32 a : 8;
} LickerBloodColorState;
typedef struct {
    u8 pad0[0x19A78];
    s32 player_sound_flags;
    u8 pad1[0x19C72 - 0x19A7C];
    s16 player_hp;
    u8 pad2[0x19D38 - 0x19C74];
    s32 *target_actor_ptrs[2];
} LickerFloorSenseState;
typedef struct {
    u8 pad0[0x19A7A];
    u16 player_noise_flags;
} LickerNoiseFlagsState;
typedef struct {
    u8 pad0[0x19A78];
    s32 player_sound_flags;
    u8 pad1[0x19A85 - 0x19A7C];
    u8 player_state_b1;
    u8 pad2[0x19C72 - 0x19A86];
    s16 player_hp;
    u8 pad3[0x19D38 - 0x19C74];
    s32 *target_actor_ptrs[2];
} LickerAlertSenseState;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x8];
    MATRIX local_mtx;
    u8 pad28[0x24];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} LickerFootPart;
typedef struct {
    u8 pad0[0x14];
    MATRIX local_mtx;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    LickerFootPart *parts;
} LickerFootActorA;
typedef struct {
    u8 pad0[0x14];
    MATRIX local_mtx;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    LickerFootPart *parts;
} LickerFootActorB;
typedef struct {
    u8 pad0[0x14];
    MATRIX mtx;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    LickerFootPart *parts;
} EnemyWork;
typedef struct {
    u8 pad0[0x14];
    s16 m[3][3];
    s16 pad26;
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    LickerFootPart *parts;
} EWork;
typedef struct { u8 count, base_a, base_b, rand_cnt, fx_id, fx_sub; u16 fx_param; } LickerDamageFxDesc;
typedef struct { s16 x, y, z, part; } LickerDamageFxEntry;
typedef struct {
    u8 pad0[0x19C2A];
    u16 player_weapon_id;
} LickerWeaponGameState;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec8;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;
typedef struct {
    u8 pad[0x199B8];
    void *last_hit_col;
} LickerWallAvoidGameState;
typedef struct {
    u8 pad0[0x28];
    Vec3 pos;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[8];
    s32 surface_mtx;
    u8 pad74[0x12E];
    u8 floor_idx;
    u8 pad1A3[0x129];
    u8 wall_turn_dir;
} LickerWallAvoidActor;

extern s32 g_sca_query_floor_y;
extern s32 g_sca_query_hit_flags;
extern s16 g_sca_query_ceil_y_s16;
extern s32 g_sca_query_slope_floor_y;
extern LickerClimbVec3s k_licker_lab_climb_probe_vec;
extern LickerSnapVec3s k_licker_lab_snap_surface_vec;
extern Vec3s k_licker_lab_climb_rot_tbl[][4];
extern Vec3s g_licker_lab_surface_rot_delta;
extern ScaData *g_sca_hit_list[];
extern s32 g_licker_lab_active_tongue_id;
extern s32 g_player_actor;
extern LickerDamageFxEntry k_licker_lab_damage_fx_tbl[];
extern s32 k_licker_lab_spark_fx_tbl;
extern s32 g_licker_lab_spark_fx_cursor;
extern SVec8 k_licker_lab_wall_avoid_vec;

extern s32 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
extern s32 sca_get_dominant_axis(s32);
extern s32 sca_get_box_hit_face(VECTOR *, s32, s32, s32);
extern void sca_clamp_pos_to_box_surface(VECTOR *, s32, s32, VECTOR *);
extern void camutil_rotate_vec_y(s32, LickerClimbVec3s *, LickerClimbVec3s *);
extern s32 em_util_move_toward_xz();
extern s32 em_util_approach_s32();
extern s32 em_util_turn_surface_to_yaw();
extern s32 sca_get_dominant_face();
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern s32 sca_get_box_side_coord(u32, ScaData *);
extern void morph_anim_eval_part_and_bones(LickerTongueActor *, LickerTonguePart *);
extern void re2_memset(void *, s32, s32);
extern u32 em_util_classify_range_4();
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
void licker_lab_update_spark_fx(void *arg0);
void licker_lab_tint_body_parts(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 licker_lab_probe_surface_ahead(LickerProbeActor *arg0, s32 arg1) {
    extern void sca_check_actor_collision(VECTOR *, s32, s32, s32);
    extern void camutil_rotate_vec_y_mtx(s16, s32, s32, SVECTOR *);
    extern LickerColGameState g_game_state;

    VECTOR sp10;
    SVECTOR sp20;
    s16 y;

    camutil_rotate_vec_y_mtx(arg0->rot_y, arg0->surface_mtx, arg1, &sp20);
    sp10.vx = arg0->pos.vx + sp20.vx;
    sp10.vy = arg0->pos.vy + sp20.vy;
    sp10.vz = arg0->pos.vz + sp20.vz;
    if (sca_get_dominant_axis(arg0->surface_mtx) == 0) {
        sca_check_actor_collision(&sp10, 0xA, 1 << arg0->floor_idx, 0x200);
        return g_game_state.last_hit_col != 0;
    }
    g_game_state.last_hit_col = 0;
    y = sca_query_floor_ceil_y(&sp10, 0, 0x600, 0);
    if (g_sca_query_hit_flags != 0) {
        y = g_sca_query_ceil_y_s16;
    }
    if (y < sp10.vy) {
        arg0->climb_anchor_y = y;
        return 1;
    }
    if (g_sca_query_slope_floor_y > g_sca_query_floor_y) {
        g_sca_query_floor_y = g_sca_query_slope_floor_y;
    }
    if (sp10.vy < g_sca_query_floor_y) {
        arg0->climb_anchor_y = g_sca_query_floor_y;
        return 1;
    }
    return 0;
}

void licker_lab_calc_climb_target(LickerClimbActor *arg0) {
    extern LickerColGameState g_game_state;

    LickerClimbVec3s sp10 = k_licker_lab_climb_probe_vec;
    VECTOR sp18;
    s8 dir;

    if (g_game_state.last_hit_col != 0) {
        arg0->climb_col_ptr = g_game_state.last_hit_col;
        sp18.vx = arg0->pos.vx;
        sp18.vy = arg0->pos.vy;
        sp18.vz = arg0->pos.vz;
        sca_clamp_pos_to_box_surface(&arg0->pos, arg0->climb_col_ptr, arg0->surface_mtx, &sp18);
        dir = sca_get_box_hit_face(&arg0->pos, arg0->climb_col_ptr, arg0->surface_mtx, 0);
        camutil_rotate_vec_y((s16)(dir << 10), &sp10, &sp10);
        arg0->climb_anchor_x = (u16)sp18.vx + sp10.vx;
        arg0->climb_anchor_z = (u16)sp18.vz + sp10.vz;
        arg0->licker_flags = (arg0->licker_flags & ~0x10) | 0x20;
    } else {
        arg0->climb_anchor_x = arg0->pos.vx;
        arg0->climb_anchor_z = arg0->pos.vz;
        {
        enum LickerDominantAxis {
            LICKER_DOM_AXIS_Y = 1,
            LICKER_DOM_AXIS_Z = 2
        };
        switch (sca_get_dominant_axis(arg0->surface_mtx)) {
        case LICKER_DOM_AXIS_Y:
            if (arg0->pos.vy < arg0->climb_anchor_y) {
                dir = 1;
                arg0->climb_anchor_y -= 0x898;
            } else {
                dir = 3;
                arg0->climb_anchor_y += 0x898;
            }
            break;
        case LICKER_DOM_AXIS_Z:
            if (arg0->pos.vy < arg0->climb_anchor_y) {
                dir = 2;
                arg0->climb_anchor_y -= 0x898;
            } else {
                dir = 0;
                arg0->climb_anchor_y += 0x898;
            }
            break;
        }
        }
        arg0->licker_flags = (arg0->licker_flags & ~0x20) | 0x10;
    }
    arg0->climb_dir = dir ^ 2;
    arg0->flags |= 8;
}

void licker_lab_step_toward_climb_anchor(void *arg0) {
    VECTOR v;

    v.vx = (s32) (*(s16 *)((s8 *)(arg0) + (0x2D0)));
    v.vz = (s32) (*(s16 *)((s8 *)(arg0) + (0x2D4)));
    if (!((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0x10) && (em_util_move_toward_xz((unsigned char *)(arg0) + 0x28, &v, 0x30) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 0x10);
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0x20) && (em_util_approach_s32((unsigned char *)(arg0) + 0x2C, (*(s16 *)((s8 *)(arg0) + (0x2D2))), 0x30) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 0x10);
    }
    em_util_turn_surface_to_yaw(arg0, (*(u8 *)((s8 *)(arg0) + (0x2B4))) << 0xA, 0x20);
}

void licker_lab_snap_to_climb_surface(void *arg0) {
    extern void camutil_rotate_vec_y_mtx();

    LickerSnapVec3s sv;
    s32 row;

    sv = k_licker_lab_snap_surface_vec;
    camutil_rotate_vec_y_mtx(*(s16 *)((s8 *)arg0 + 0x66), *(s32 *)((s8 *)arg0 + 0x70), &sv, &sv);
    *(s32 *)((s8 *)arg0 + 0x28) = *(s16 *)((s8 *)arg0 + 0x2D0) + sv.vx;
    *(s32 *)((s8 *)arg0 + 0x2C) += sv.vy;
    *(s32 *)((s8 *)arg0 + 0x30) = *(s16 *)((s8 *)arg0 + 0x2D4) + sv.vz;
    row = sca_get_dominant_face(*(s32 *)((s8 *)arg0 + 0x70));
    g_licker_lab_surface_rot_delta.x = k_licker_lab_climb_rot_tbl[row][*(u8 *)((s8 *)arg0 + 0x2B4)].x;
    g_licker_lab_surface_rot_delta.y = k_licker_lab_climb_rot_tbl[row][*(u8 *)((s8 *)arg0 + 0x2B4)].y;
    g_licker_lab_surface_rot_delta.z = k_licker_lab_climb_rot_tbl[row][*(u8 *)((s8 *)arg0 + 0x2B4)].z;
    *(s32 *)arg0 &= ~8;
}

u32 licker_lab_check_wall_edge(LickerWallEdgeActor *arg0, s32 arg1) {
    extern void sca_check_actor_collision(VEC *, s32, s32, s32);
    extern s32 sca_get_box_edge_dir(VEC *, ScaData *);
    extern void camutil_rotate_vec_y_mtx(s32, s32, s32, SVEC *);

    SVEC sv;
    VEC v;
    ScaData **p;
    u32 ret;
    s32 floor;
    s32 dir;

    camutil_rotate_vec_y_mtx(arg0->cdir_y, arg0->surface_mtx, arg1, &sv);
    arg0->probe_dir = ((actor_atan2_xz(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00) >> 10;
    v.vx = sv.vx + arg0->x;
    v.vy = sv.vy;
    v.vz = sv.vz + arg0->z;
    ret = 0x80000000;
    floor = 1 << (arg0->y / -1800);
    sca_check_actor_collision(&v, 10, floor, 0x200);
    p = g_sca_hit_list;
    if (*p == 0) {
        return 0x40000000;
    }
    sca_check_actor_collision(&v, 10, floor, 0x600);
    do {
        if ((*p)->attr & 0x200) {
            dir = sca_get_box_edge_dir(&v, *p);
            if (*p != arg0->wall_col_ptr) {
                arg0->wall_col_ptr = *p;
                if ((dir ^ arg0->wall_face_dir) & 1) {
                    arg0->wall_col_ptr = *p;
                    return dir & 0xFF;
                }
            } else {
                if (arg0->wall_face_dir & 1) {
                    arg0->z = sca_get_box_side_coord(arg0->wall_face_dir, *p++);
                } else {
                    arg0->x = sca_get_box_side_coord(arg0->wall_face_dir, *p++);
                }
                continue;
            }
        } else {
            ret |= 0x20000000;
        }
        p++;
    } while (*p != 0);
    return ret;
}

enum LickerTongueStage {
    LICKER_TONGUE_IDLE          = 0,
    LICKER_TONGUE_DELAY_INIT    = 1,
    LICKER_TONGUE_DELAY_WAIT    = 2,
    LICKER_TONGUE_MORPH_BASE    = 3,
    LICKER_TONGUE_MORPH_MID     = 4,
    LICKER_TONGUE_MORPH_EXTEND  = 5,
    LICKER_TONGUE_MORPH_RETRACT = 6
};

s32 licker_lab_update_tongue_parts(LickerTongueActor *arg0) {
    LickerTonguePart *p = &arg0->parts[22];

    switch (arg0->tongue_stage) {
    case LICKER_TONGUE_IDLE:
        break;
    case LICKER_TONGUE_DELAY_INIT:
        arg0->tongue_step = 0;
        arg0->tongue_stage++;
    case LICKER_TONGUE_DELAY_WAIT:
        if (++arg0->tongue_step == 0x11) {
            arg0->tongue_stage++;
        }
        break;
    case LICKER_TONGUE_MORPH_BASE:
        p->flags = 1;
        p->morph->arr[2].weight += 0x800;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->morph->arr[2].weight >= 0x1000) {
            arg0->tongue_stage++;
        }
        break;
    case LICKER_TONGUE_MORPH_MID:
        p->morph->arr[3].weight += 0x400;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->morph->arr[3].weight >= 0x1000) {
            arg0->tongue_step = 4;
            arg0->tongue_stage++;
        }
        break;
    case LICKER_TONGUE_MORPH_EXTEND:
        ((LickerTongueMorph *)((u32)(arg0->tongue_step * 4) + (u32)(p->morph)))->arr[0].weight += 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        if (((LickerTongueMorph *)((u32)(arg0->tongue_step * 4) + (u32)(p->morph)))->arr[0].weight >= 0x1000) {
            if (++arg0->tongue_step == 0xB) {
                arg0->tongue_stage++;
                p->morph->arr[2].weight = 0;
                p->morph->arr[3].weight = 0;
                p->morph->arr[4].weight = 0;
                p->morph->arr[5].weight = 0;
                p->morph->arr[6].weight = 0;
                p->morph->arr[7].weight = 0;
                p->morph->arr[8].weight = 0;
                p->morph->arr[9].weight = 0;
            }
        }
        break;
    case LICKER_TONGUE_MORPH_RETRACT:
        p->morph->arr[10].weight -= 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->morph->arr[10].weight <= 0) {
            arg0->tongue_stage = 0;
            g_licker_lab_active_tongue_id = 0;
            p->flags = 0;
        }
        break;
    }
    return 0;
}

enum LickerBloodPoolState {
    LICKER_BLOOD_SHADOW_SCALE = 0,
    LICKER_BLOOD_POOL_INIT    = 1,
    LICKER_BLOOD_POOL_GROW    = 2
};

enum LickerSenseRangeBand {
    LICKER_RANGE_NEAR     = 0,
    LICKER_RANGE_MID      = 1,
    LICKER_RANGE_FAR      = 2,
    LICKER_RANGE_VERY_FAR = 3
};

void licker_lab_update_shadow_and_blood(LickerShadowActor *arg0) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, LickerBloodVec3s *);
    extern LickerBloodColorState g_game_state;

    LickerBloodVec3s sv;
    LickerShadowSlot *s0 = arg0->shadow_slot;
    LickerRootPart *s2 = arg0->root_part;
    s32 d;

    re2_memset(&sv, 0, sizeof(LickerBloodVec3s));
    switch (arg0->blood_pool_state) {
    case LICKER_BLOOD_SHADOW_SCALE:
        d = 9000 - (arg0->floor_y - s2->world_y);
        if (d < 0) {
            d = 0;
        }
        s0->scale_x = (arg0->shadow_base_x * d) / 9000;
        s0->scale_z = (arg0->shadow_base_z * d) / 9000;
        break;
    case LICKER_BLOOD_POOL_INIT:
        s0->anchor_mtx = (u8 *)s2 + 0x33C;
        arg0->blood_grow_timer = 0;
        arg0->flags |= 0xA;
        arg0->blood_pool_state++;
    case LICKER_BLOOD_POOL_GROW:
        if (arg0->blood_grow_timer < 0x70) {
            arg0->blood_grow_timer++;
            if (arg0->blood_grow_timer < 0x10) {
                s0->tint_r = (u32)(g_game_state.r * (arg0->blood_grow_timer + 1)) >> 4;
                s0->tint_g = (u32)(g_game_state.g * (arg0->blood_grow_timer + 1)) >> 4;
                s0->tint_b = (u32)(g_game_state.b * (arg0->blood_grow_timer + 1)) >> 4;
            }
            s0->scale_x += 4;
            s0->scale_z += 4;
        }
        break;
    }
    if (arg0->hp > 0 && !(actor_rand_u8() & 0x1F)) {
        esp_spawn_basic(0x150800, 0, (u8 *)s2 + 0xD70, &sv);
    }
}

s32 *licker_lab_sense_target_floor(void *arg0) {
    extern LickerFloorSenseState g_game_state;

    if (g_game_state.player_hp < 0) {
        return NULL;
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 7) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0;
        return NULL;
    }
    if (*(u16 *)((u8 *)arg0 + 0x2C8) & 1) {
        return &g_player_actor;
    }
    if (*(u8 *)((u8 *)arg0 + 0xD) < 2) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
        return g_game_state.target_actor_ptrs[*(u8 *)((u8 *)arg0 + 0xD)];
    }
    switch (em_util_classify_range_4(*(s32 *)((u8 *)arg0 + 0x28C), 0xBB8, 0x2328, 0x238C)) {
    case LICKER_RANGE_NEAR:
        if (g_game_state.player_sound_flags & 0x17) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_MID:
        if (((LickerNoiseFlagsState *)&g_game_state)->player_noise_flags & 5) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_FAR:
    case LICKER_RANGE_VERY_FAR:
        if (((LickerNoiseFlagsState *)&g_game_state)->player_noise_flags & 5) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
            return &g_player_actor;
        }
        break;
    }
    return NULL;
}

s32 *licker_lab_sense_target_alert(void *arg0) {
    extern LickerAlertSenseState g_game_state;

    if (g_game_state.player_hp < 0) {
        return NULL;
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 7) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0;
        return NULL;
    }
    if (*(u16 *)((u8 *)arg0 + 0x2C8) & 1) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
        return &g_player_actor;
    }
    if (*(u8 *)((u8 *)arg0 + 0xD) < 2) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
        return g_game_state.target_actor_ptrs[*(u8 *)((u8 *)arg0 + 0xD)];
    }
    switch (em_util_classify_range_4(*(s32 *)((u8 *)arg0 + 0x28C), 0xBB8, 0x1388, 0x1B58)) {
    case LICKER_RANGE_NEAR:
        if (g_game_state.player_state_b1 != 0) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_MID:
        if (g_game_state.player_sound_flags & 0x17) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_FAR:
    case LICKER_RANGE_VERY_FAR:
        if (((LickerNoiseFlagsState *)&g_game_state)->player_noise_flags & 5) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
            return &g_player_actor;
        }
        break;
    }
    return NULL;
}

void licker_lab_set_floor_hitboxes(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 2;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0x2A0;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x2BC;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0x250;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x258;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0x250;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x3E8;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x3E8;
    (*(s16 *)((s8 *)(arg0) + (0x150))) = -0x60;
    (*(s16 *)((s8 *)(arg0) + (0x154))) = -0x180;
    (*(s16 *)((s8 *)(arg0) + (0x152))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x14C))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x156))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x15A))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x14E))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x158))) = 0x180;
}

void licker_lab_set_wall_hitboxes(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 3;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0x2A0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = -0xC8;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x1E4;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x258;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x150))) = -0x60;
    (*(s16 *)((s8 *)(arg0) + (0x152))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x154))) = -0x180;
    (*(s16 *)((s8 *)(arg0) + (0x14C))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x156))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x15A))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x14E))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x158))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x170))) = 0x400;
    (*(s16 *)((s8 *)(arg0) + (0x172))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x174))) = 0x70;
    (*(s16 *)((s8 *)(arg0) + (0x16C))) = 0x380;
    (*(s16 *)((s8 *)(arg0) + (0x176))) = 0x380;
    (*(s16 *)((s8 *)(arg0) + (0x17A))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x16E))) = 0x380;
    (*(s16 *)((s8 *)(arg0) + (0x178))) = 0x380;
}

void licker_lab_sync_foot_anchor(EWork *arg0, s32 arg1) {
    MATRIX sp10;
    LickerFootPart *p;
    void *m;

    m = &arg0->m;
    p = arg0->parts;
    gte_rot_matrix_yxz(arg0->rot, m);
    gte_comp_matrix_asm(m, &p->local_mtx, &sp10);
    p = &p[arg1 * 4 + 16];
    gte_comp_matrix_asm(&sp10, &p[-2].local_mtx, &sp10);
    gte_comp_matrix_asm(&sp10, &p[-1].local_mtx, &sp10);
    gte_comp_matrix_asm(&sp10, &p[0].local_mtx, &sp10);
    arg0->x -= sp10.t[0] - p->world_x;
    arg0->z -= sp10.t[2] - p->world_z;
}

typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x28];
    union {
        s32 rgb_word;
        struct {
            u8 flags;
            u8 b;
            u8 g;
            u8 r;
        } ch;
    } tint;
    u8 pad64[0x114];
} LickerBodyPart;

s32 licker_lab_spawn_damage_fx(void *arg0, LickerDamageFxDesc *arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();

    s32 var_s0;
    s32 var_s2;
    LickerBodyPart *parts;
    s32 temp_s5;
    LickerDamageFxEntry *temp_a3;
    u32 n3;

    var_s0 = arg1->count;
    parts = *(LickerBodyPart **)((s8 *)arg0 + 0x234);
    n3 = arg1->rand_cnt;
    if (arg2 != 0) {
        var_s2 = arg1->base_b;
    } else {
        var_s2 = arg1->base_a;
    }
    if (var_s0 != 0) {
        temp_s5 = n3 - 1;
        do {
            u8 idx;
            var_s0 -= 1;
            idx = actor_rand_u8() & temp_s5;
            temp_a3 = &k_licker_lab_damage_fx_tbl[var_s2 + idx];
            esp_spawn_basic((arg1->fx_id << 0x18) | (arg1->fx_sub << 0x10) | arg1->fx_param, 0, parts[temp_a3->part].world_mtx, temp_a3);
        } while (var_s0 != 0);
    }
    *(s8 *)((s8 *)arg0 + 0x2CF) = 0;
    switch (*(u8 *)((s8 *)arg0 + 0x2CB)) {
    case WPN_KNIFE:
        break;
    case WPN_GRENADE_ACID:
        if (parts->tint.ch.r != 0x48) {
            licker_lab_tint_body_parts(arg0, 0x16, 0x58, 0x58, 0x58);
        }
        break;
    case WPN_SPARK_SHOT:
        licker_lab_update_spark_fx(arg0);
    case WPN_GRENADE_FLAME:
    case WPN_FLAMETHROWER:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        licker_lab_tint_body_parts(arg0, 0x16, 0x48, 0x48, 0x48);
        break;
    }
    if (((u32)arg0 << 1) & 1U) {
        *(s8 *)((s8 *)arg0 + 0x2CF) = *(s8 *)((s8 *)arg0 + 1) + *(s8 *)((s8 *)arg0 + 2) + *(s8 *)((s8 *)arg0 + 3);
    }
}

void licker_lab_update_spark_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s0;
    s32 temp_s3;
    u16 flags;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2CF))) == 0) {
        g_licker_lab_spark_fx_cursor = (s32) &k_licker_lab_spark_fx_tbl;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D8))) = licker_lab_update_spark_fx;
        (*(u8 *)((s8 *)(arg0) + (0x2CF))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CF))) + 1);
        return;
    }
    do {
        if (!((*(u16 *)((s8 *)(g_licker_lab_spark_fx_cursor) + (0xA))) & 2)) {
            temp_s0 = temp_s3 + ((*(u16 *)((s8 *)(g_licker_lab_spark_fx_cursor) + (8))) * 0x178) + 0x38;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1000) | 0x06000000, 0, temp_s0, g_licker_lab_spark_fx_cursor);
        }
        flags = (*(u16 *)((s8 *)(g_licker_lab_spark_fx_cursor) + (0xA)));
        g_licker_lab_spark_fx_cursor += 0xC;
    } while (flags & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CF))) == 0x10) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D8))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CF))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CF))) + 1);
}

enum LickerAimHeightZone {
    LICKER_AIM_ZONE_HIGH_ONLY      = 0,
    LICKER_AIM_ZONE_HIGH_MID       = 1,
    LICKER_AIM_ZONE_MID_ONLY       = 2,
    LICKER_AIM_ZONE_MID_LOW        = 3,
    LICKER_AIM_ZONE_LOW_OR_SHOTGUN = 4,
    LICKER_AIM_ZONE_NONE           = 5
};

void licker_lab_set_height_aim_flags(s32 *arg0, u32 arg1) {
    extern LickerWeaponGameState g_game_state;

    switch (arg1) {
    case LICKER_AIM_ZONE_HIGH_ONLY:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x10000000;
        break;
    case LICKER_AIM_ZONE_HIGH_MID:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x18000000;
        break;
    case LICKER_AIM_ZONE_MID_ONLY:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x08000000;
        break;
    case LICKER_AIM_ZONE_MID_LOW:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x0C000000;
        break;
    case LICKER_AIM_ZONE_LOW_OR_SHOTGUN:
        if ((u16)(g_game_state.player_weapon_id - 7) < 2U) {
            *arg0 = (*arg0 & 0xE3FFFFFF) | 0x0C000000;
        } else {
            *arg0 = (*arg0 & 0xE3FFFFFF) | 0x04000000;
        }
        break;
    case LICKER_AIM_ZONE_NONE:
        *arg0 &= 0xE3FFFFFF;
        break;
    }
}

void licker_lab_tint_body_parts(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 i;
    LickerBodyPart *base = *(LickerBodyPart **)((s8 *)(arg0) + (0x234));

    for (i = 0; i < arg1; i++) {
        LickerBodyPart *part = &base[i];
        part->tint.rgb_word = (part->tint.rgb_word & 0xFF000000) | ((arg4 << 0x10) | (arg3 << 8) | arg2);
    }
}

s32 licker_lab_avoid_wall_obstacle(LickerWallAvoidActor *arg0, s16 arg1, s32 arg2) {
    extern void sca_check_actor_collision(void *, s32, s32, s32);
    extern u16 sca_get_box_edge_dir(void *, void *);
    extern void camutil_rotate_vec_y_mtx(s32, s32, SVec8 *, SVec8 *);
    extern LickerWallAvoidGameState g_game_state;

    SVec8 vec = k_licker_lab_wall_avoid_vec;
    Vec3 pos;
    void *hit;

    camutil_rotate_vec_y_mtx(arg0->rot_y, arg0->surface_mtx, &vec, &vec);
    pos.x = arg0->pos.x + vec.x;
    pos.z = arg0->pos.z + vec.z;
    sca_check_actor_collision(&pos, 400, 1 << arg0->floor_idx, 0x400);
    hit = g_game_state.last_hit_col;
    if (hit != NULL) {
        if (arg0->wall_turn_dir == 0) {
            s32 ang = ((sca_get_box_edge_dir(&arg0->pos, hit) << 10) + 0x800) & 0xFFF;
            s32 diff = (arg0->rot_y & 0xFFF) - ang;
            s32 adiff = diff;
            if (diff < 0) {
                adiff = -diff;
            }
            if (adiff > 0x800) {
                diff -= 0x1000;
            }
            if (diff != 0) {
                arg0->wall_turn_dir = arg1;
            } else {
                arg0->wall_turn_dir = -arg1;
            }
            if (arg2 != 0) {
                arg0->wall_turn_dir = -arg0->wall_turn_dir;
            }
        }
        arg0->rot_y += (s8)arg0->wall_turn_dir;
        return 1;
    }
    arg0->wall_turn_dir = 0;
    return 0;
}

void licker_lab_disable_part_hitboxes(void *arg0) {
    s32 *var_v1;
    u32 var_a1;

    var_a1 = 0;
    var_v1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    do {
        var_a1 += 1;
        *var_v1 |= 0x8000;
        var_v1 += 0x5E;
    } while (var_a1 < 0x16U);
}

void licker_lab_unused_stub(void) {

}
