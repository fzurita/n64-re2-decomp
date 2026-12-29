/* Merged Pure-C TU: ovl14/ovl14_mod_03 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad00[0x66];
    s16 f66;
} Player;
typedef struct {
    u8 pad00[0x18288];
    Player *f18288;
} GState;
typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x136];
    u16 f1AA;
    u8 pad1AC[0x36];
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    u8 pad272[0x4A];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
} Work;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u1;
typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x16C];
    s32 f1C4;
    s32 f1C8;
    s32 f1CC;
} Part;
typedef struct Work_u1 Work_u1;
struct Work_u1 {
    u32 f00;
    u8 f04;
    u8 pad05[0x8];
    u8 f0D;
    u8 pad0E[0x1A];
    VECTOR f28;
    u8 pad38[0x2E];
    s16 f66;
    u8 pad68[0x8];
    s32 f70;
    u8 pad74[0xAE];
    u16 f122;
    u8 pad124[0x6];
    u16 f12A;
    u8 pad12C[0x78];
    s32 f1A4;
    u8 pad1A8[0xC];
    u16 f1B4;
    u16 f1B6;
    u8 f1B8[0x20];
    SVECTOR_u1 f1D8;
    u8 pad1E0[0x38];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x58];
    u16 f2C8;
    u8 f2CA;
    u8 pad2CB[0x3];
    u8 f2CE;
    u8 pad2CF[0x7];
    u16 f2D6;
    void (*f2D8)(Work_u1 *);
};
typedef struct {
    u8 pad0[0x1828C];
    Work_u1 **f1828C;
    u8 pad1[0x19A60 - 0x18290];
    u32 f19A60;
} S_c76b0;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u2;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x2E0];
        void *f2E0;
        u8 pad2E4[0x19A3C - 0x182E4];
        u32 f1A3C;
    } s18000;
} GameState;
typedef struct {
    s16 x, y, z, pad;
} SVec;
typedef struct {
    s32 x, y, z;
} Vec32;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Zone;
typedef struct {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x178];
    u32 f1AC;
    u8 pad1B0[0x38];
    s8 f1E8;
    s8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0xC8];
    Zone *f2C0;
    u8 pad2C4[4];
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
    u8 pad2CF[1];
    s16 f2D0;
    u8 pad2D2[2];
    s16 f2D4;
} EnemyWork;
typedef struct {
    u8 pad0[0x199B8];
    Zone *f199B8[1];
} GState_u4;

extern s32 g_player_pos;
extern Work_u1 *g_actor_ptr_list[];
extern void (*k_licker_main_state_tbl[])(Work_u1 *, s32, s32);
extern s32 g_player_actor;
extern s32 g_common_flags;
extern Chunk32 k_gte_identity_mtx;
extern u16 k_licker_hp_normal_tbl[];
extern u16 k_licker_hp_easy_tbl[];
extern u8 k_licker_init_floor_state_tbl[];
extern u8 k_licker_init_ceil_state_tbl[];
extern s32 g_licker_active_tongue_id;
extern s32 k_licker_ai_state_tbl;
extern s32 k_licker_wall_edge_probe;

extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern void em_util_reset_local_rot_mtx(Work *);
extern void camutil_rotate_vec_y_mtx(s32, s32, SVECTOR *, SVECTOR *);
extern void actor_trigger_anim_sfx(Work_u1 *);
extern void col_actor_vs_actor(Work_u1 *, Work_u1 *);
extern void col_update_actor_cylinders(Work_u1 *, VECTOR *);
extern void col_check_actor_bg(Work_u1 *, s32);
extern void blk_path_update_enemy_route(Work_u1 *, void *, s32, s32);
extern void re2_memset(void *, s32, s32);
extern void camutil_extract_euler_angles(VECTOR *, SVECTOR_u1 *, void *, SVECTOR_u1 *);
extern void licker_update_tongue_parts(Work_u1 *);
extern void licker_set_height_aim_flags(Work_u1 *, s32);
extern u32 actor_rand_u8(void);
extern void shadow_alloc_slot(void *, s32, u32, s32, void *);
extern s32 bitflag_test(void *, s32);
extern void licker_update_shadow_and_blood(void);
extern void licker_set_floor_hitboxes(void *);
extern void licker_set_wall_hitboxes(void *);
extern void licker_pl_attack_dispatch(void);
extern s32 em_util_step_anim_secondary(void *, s32, s32, s32);
extern void em_util_step_anim_move_surface(void *, s32, s32, s32);
extern void em_util_turn_surface_to_pos(void *, Vec32 *, s32);
extern u32 sca_get_box_edge_dir(void *, Zone *);
extern void sca_collect_entries(s32, s32, s32);
extern s32 licker_probe_surface_ahead(void *, SVec *);
extern void licker_calc_climb_target(void *);
extern void licker_step_toward_climb_anchor(void *);
extern void licker_snap_to_climb_surface(void *);
extern void actor_apply_surface_vel(void *, s32, s32);
extern s32 actor_extract_anim_root_delta();
extern s32 sca_get_box_side_coord(s32, void *);
extern s32 licker_check_wall_edge();
extern s32 *licker_sense_target_floor(void *);

void licker_state_ceiling_ambush(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_mtx_keyframe(Work *, s32, s32, s32);
    extern GState g_game_state;
    extern SVECTOR k_licker_ceiling_drop_vec;

    switch (arg0->f06) {
    case 0:
        arg0->f2BC = 0;
        arg0->f270 = 0;
        arg0->f1E8 = 0x03000000;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        arg0->f2CE = 0;
        arg0->f1E2 = 0;
        arg0->f2C8 |= 2;
        arg0->f1AA |= 0x4000;
        arg0->f06++;
    case 1:
        if (arg0->f270 != 0) {
            arg0->f2CE = 5;
            arg0->f1E8 = 0x12000000;
            arg0->f1F4 = -1;
            arg0->f1AA &= 0xBFFF;
            arg0->f06++;
        }
        break;
    case 2:
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->f1E8 = 0x13000000;
            arg0->f06++;
        }
        break;
    case 3:
        {
            SVECTOR sv = k_licker_ceiling_drop_vec;
            arg0->f2C += 0xA8C;
            camutil_rotate_vec_y_mtx(arg0->f66, arg0->f70, &sv, &sv);
            g_game_state.f18288->f66 = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
            em_util_reset_local_rot_mtx(arg0);
            arg0->f06++;
        }
    case 4:
        arg0->f1E8 = 0x13000000;
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (arg0->f2C + arg0->f1E2 + 0x48 >= 0) {
            arg0->f1E8 = 0x13000000;
            arg0->f06++;
        }
        break;
    case 5:
        arg0->f2CE = 4;
        arg0->f2C = 0;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            *(s32 *)&arg0->f04 = 0x01000000;
        }
        break;
    }
    arg0->f1F4++;
}

void licker_update(Work_u1 *arg0) {
    extern void gte_rot_matrix_yxz(SVECTOR_u1 *, s32);
    extern void camutil_rotate_vec_y(s32, SVECTOR_u1 *, SVECTOR_u1 *);
    extern S_c76b0 g_game_state;
    extern SVECTOR_u1 g_licker_surface_rot_delta;

    VECTOR v1;
    VECTOR v2;
    SVECTOR_u1 sv1;
    SVECTOR_u1 sv2;
    Part *p;
    Work_u1 **wp;

    p = arg0->f234;
    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (g_game_state.f19A60 & 0x20000000) {
        return;
    }

    *(u32 *)&g_licker_surface_rot_delta = 0;
    g_licker_surface_rot_delta.vz = 0;

    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (arg0->f2CA != 0) {
        arg0->f2CA--;
    }

    k_licker_main_state_tbl[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    licker_set_height_aim_flags(arg0, arg0->f2CE);

    if (g_licker_surface_rot_delta.vx != 0 || g_licker_surface_rot_delta.vy != 0 || g_licker_surface_rot_delta.vz != 0) {
        camutil_extract_euler_angles(&arg0->f28, &arg0->f1D8, arg0->f1B8, &g_licker_surface_rot_delta);
        arg0->f1D8.vx = (arg0->f1D8.vx + 0x40) & ~0x7F;
        arg0->f1D8.vy = (arg0->f1D8.vy + 0x40) & ~0x7F;
        arg0->f1D8.vz = (arg0->f1D8.vz + 0x40) & ~0x7F;
        gte_rot_matrix_yxz(&arg0->f1D8, arg0->f70);
    }

    licker_update_tongue_parts(arg0);
    if (!(arg0->f2C8 & 4)) {
        actor_trigger_anim_sfx(arg0);
    }
    if (arg0->f2D8 != NULL) {
        arg0->f2D8(arg0);
    }

    v1.vx = p->f4C;
    v1.vy = p->f50;
    v1.vz = p->f54;
    col_update_actor_cylinders(arg0, &v1);

    arg0->f0D = 0xFF;
    for (wp = g_actor_ptr_list; wp != g_game_state.f1828C; wp++) {
        if (arg0 != *wp && ((*wp)->f00 & 1)) {
            col_actor_vs_actor(*wp, arg0);
        }
    }

    re2_memset(&sv2, 0, 8);
    sv2.vx = arg0->f2D6;
    sv1 = sv2;
    camutil_rotate_vec_y(arg0->f66, &sv1, &sv1);

    v2.vx = p->f1C4 + sv1.vx;
    v2.vy = p->f1C8 + sv1.vy;
    v2.vz = p->f1CC + sv1.vz;
    col_update_actor_cylinders(arg0, &v2);

    if (arg0->f2C8 & 0x100) {
        arg0->f2C8 &= 0xFEFF;
        arg0->f1B4 = arg0->f122;
        arg0->f1B6 = arg0->f12A;
    } else {
        col_check_actor_bg(arg0, 0x400);
    }

    col_update_actor_cylinders(arg0, &v1);
}

void licker_init(u8 *arg0, s32 arg1, u8 *arg2) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern void skelanim_step_mtx_keyframe(void *, s32, void *, s32);
    extern GameState g_game_state;
    extern SVECTOR_u2 g_licker_surface_rot_delta;

    *(s16 *)(arg0 + 0x26C) = 0;
    *(s8 *)(arg0 + 0x26F) = 0;
    *(s16 *)(arg0 + 0x268) = 0;
    *(s16 *)(arg0 + 0x264) = 0;
    g_game_state.s18000.f2E0 = (void *)&licker_pl_attack_dispatch;
    *(s32 *)(arg0 + 0x1E8) = 0x01000000;
    skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
    *(s8 *)(arg0 + 0x25D) = 8;
    *(s8 *)(arg0 + 0x25C) = 0;
    *(u32 *)(arg0) |= 0x02000000;

    arg2 = *(u8 **)(arg0 + 0x234) + 0xBC0;
    *(s16 *)(arg2 + 0x134) = 0x60;
    *(s16 *)(arg2 + 0x136) = 0x60;
    *(s16 *)(arg2 + 0x138) = 0x200;
    *(s16 *)(arg2 + 0x130) = 0;
    *(s16 *)(arg2 + 0x132) = 0;
    *(s16 *)(arg2 + 0x13A) = 0x138;

    arg2 = *(u8 **)(arg0 + 0x234) + 0x2050;
    *(s32 *)(arg2) = 0;
    *(void **)(arg2 + 0x64) = *(u8 **)(arg0 + 0x234) + 0xBF8;
    *(void **)(arg2 + 0x12C) = *(u8 **)(arg0 + 0x234) + 0xBC0;
    *(s32 *)(arg2 + 0x1C) = 0;
    *(s32 *)(arg2 + 0x20) = 0;
    *(s32 *)(arg2 + 0x24) = 0;
    *(s16 *)(arg2 + 0x58) = 0x400;
    *(s16 *)(arg2 + 0x5A) = 0;
    *(s16 *)(arg2 + 0x5C) = 0x400;
    gte_rot_matrix_yxz(arg2 + 0x58, arg2 + 8);

    g_licker_active_tongue_id = 0;
    if (g_game_state.s18000.f1A3C & 0x20) {
        *(u16 *)(arg0 + 0x1F2) = k_licker_hp_easy_tbl[actor_rand_u8() & 0xF];
        if (bitflag_test(&g_common_flags, 0xA4) != 0) {
            *(u16 *)(arg0 + 0x1F2) -= 0x14;
        }
    } else {
        *(u16 *)(arg0 + 0x1F2) = k_licker_hp_normal_tbl[actor_rand_u8() & 0xF];
        if (bitflag_test(&g_common_flags, 0xA4) != 0) {
            *(u16 *)(arg0 + 0x1F2) -= 0xA;
        }
    }

    *(s16 *)(arg0 + 0x1DC) = 0;
    *(s16 *)(arg0 + 0x1DA) = 0;
    *(s16 *)(arg0 + 0x1D8) = 0;
    *(Chunk32 *)(arg0 + 0x1B8) = k_gte_identity_mtx;
    *(void **)(arg0 + 0x2C4) = &g_player_actor;
    *(u16 *)(arg0 + 0x2B8) = 0x44C;
    *(u16 *)(arg0 + 0x2BA) = 0x352;
    *(s16 *)(arg0 + 0x2D6) = -0x1F4;
    *(s32 *)(arg0 + 4) = 0x01000000;
    *(s16 *)(arg0 + 0x1F6) = 0;
    *(s16 *)(arg0 + 0x1F4) = 0;
    *(s32 *)(arg0 + 0x2BC) = 0;
    *(s8 *)(arg0 + 0x2B5) = 0;
    *(s16 *)(arg0 + 0x2C8) = 0;
    *(s8 *)(arg0 + 0x2CA) = 0;
    *(s8 *)(arg0 + 0x2B6) = 0;
    *(s8 *)(arg0 + 0x2B7) = 0;
    *(s8 *)(arg0 + 0x2CF) = 0;
    *(s32 *)(arg0 + 0x2D8) = 0;
    *(u32 *)(arg0) &= ~0xA;

    if (*(u16 *)(arg0 + 0x1AA) & 0x4000) {
        *(u8 *)(arg0 + 5) = k_licker_init_ceil_state_tbl[*(u16 *)(arg0 + 0x1AA) & 0xF];
    } else {
        *(u8 *)(arg0 + 5) = k_licker_init_floor_state_tbl[*(u16 *)(arg0 + 0x1AA) & 0xF];
    }

    g_licker_surface_rot_delta.vz = 0;
    g_licker_surface_rot_delta.vy = 0;
    g_licker_surface_rot_delta.vx = 0;

    switch ((*(u16 *)(arg0 + 0x1AA) >> 8) & 0xF) {
    case 0:
        licker_set_floor_hitboxes(arg0);
        break;
    case 1:
        g_licker_surface_rot_delta.vz = 0x400;
        *(s8 *)(arg0 + 0x207) = 0;
        *(u32 *)(arg0) |= 8;
        licker_set_wall_hitboxes(arg0);
        break;
    case 2:
        g_licker_surface_rot_delta.vz = -0x400;
        *(s8 *)(arg0 + 0x207) = 2;
        licker_set_wall_hitboxes(arg0);
        *(u32 *)(arg0) |= 8;
        break;
    case 3:
        g_licker_surface_rot_delta.vx = -0x400;
        *(s8 *)(arg0 + 0x207) = 3;
        licker_set_wall_hitboxes(arg0);
        *(u32 *)(arg0) |= 8;
        break;
    case 4:
        g_licker_surface_rot_delta.vx = 0x400;
        *(s8 *)(arg0 + 0x207) = 1;
        licker_set_wall_hitboxes(arg0);
        *(u32 *)(arg0) |= 8;
        break;
    case 5:
        g_licker_surface_rot_delta.vx = 0x800;
        g_licker_surface_rot_delta.vy = 0x800;
        licker_set_floor_hitboxes(arg0);
        break;
    }

    {
        u32 tmp = *(u16 *)(arg0 + 0x2B8) | (*(u16 *)(arg0 + 0x2BA) << 16);
        *(u32 *)(arg0) = (*(u32 *)(arg0) & 0xE3FFFFFF) | 0x0C000000;
        shadow_alloc_slot(arg0 + 0x208, 0, tmp, 0, *(u8 **)(arg0 + 0x234) + 0x33C);
    }
    **(s16 **)(arg0 + 0x208) = 0xFA;

    arg2 = *(u8 **)(arg0 + 0x234);
    *(s32 *)(arg2 + 0x4C) = *(s32 *)(arg0 + 0x28);
    *(s32 *)(arg2 + 0x50) = *(s32 *)(arg0 + 0x2C);
    *(s32 *)(arg2 + 0x54) = *(s32 *)(arg0 + 0x30);

    arg2 = *(u8 **)(arg0 + 0x234) + 0x178;
    *(s32 *)(arg2 + 0x4C) = *(s32 *)(arg0 + 0x28);
    *(s32 *)(arg2 + 0x50) = *(s32 *)(arg0 + 0x2C);
    *(s32 *)(arg2 + 0x54) = *(s32 *)(arg0 + 0x30);

    *(void **)(arg0 + 0x2A0) = (void *)&licker_update_shadow_and_blood;
}

void licker_ai_dispatch(void *arg0) {
    ((s32 (*)()) (&k_licker_ai_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void licker_state_climb_wall(EnemyWork *arg0) {
    extern GState_u4 g_game_state;
    extern SVec k_licker_ceiling_drop_vec;

    SVec sp10 = k_licker_ceiling_drop_vec;
    Vec32 sp18;
    Zone **zp;
    s32 dist;
    s32 best;

    best = 0x7FFFFFFF;
    zp = (Zone **)&g_game_state;
    switch (arg0->f04.b.f06) {
    case 0:
        arg0->f1E8 = 1;
        arg0->f04.b.f06++;
    case 1:
        if (!(arg0->f2C8 & 2)) {
            arg0->f04.b.f06 += em_util_step_anim_secondary(arg0, 6, 0xF, 0);
            break;
        }
        arg0->f04.b.f06++;
    case 2:
        arg0->f2CE = 4;
        arg0->f2C8 |= 2;
        sca_collect_entries(0xF, 0x200, -1);
        zp = (Zone **)((u8 *)zp + 0x199B8);
        do {
            s32 d;
            switch ((u16)sca_get_box_edge_dir(&arg0->f28, *zp)) {
            case 0:
                d = arg0->f28 - ((*zp)->x + (*zp)->w);
                if (d < 0) d = -d;
                dist = d;
                break;
            case 1:
                d = (*zp)->z - arg0->f30;
                if (d < 0) d = -d;
                dist = d;
                break;
            case 2:
                d = (*zp)->x - arg0->f28;
                if (d < 0) d = -d;
                dist = d;
                break;
            case 3:
                d = arg0->f30 - ((*zp)->z + (*zp)->h);
                if (d < 0) d = -d;
                dist = d;
                break;
            }
            if (dist < best) {
                best = dist;
                arg0->f2C0 = *zp;
            }
            do { do { do { zp++; } while (0); } while (0); } while (0);
        } while (*zp != NULL);
        arg0->f2D0 = arg0->f2C0->x + (arg0->f2C0->w >> 1);
        arg0->f2D4 = arg0->f2C0->z + (arg0->f2C0->h >> 1);
        arg0->f1E9 = 1;
        arg0->f1F4 = 0;
        arg0->f04.b.f06++;
    case 3:
        sp18.x = arg0->f2D0;
        sp18.y = arg0->f2C;
        sp18.z = arg0->f2D4;
        em_util_turn_surface_to_pos(arg0, &sp18, 0x40);
        if (arg0->f1AC & 1) {
            arg0->f1F6++;
        }
        if (arg0->f1F4 >= 0xB4) {
            arg0->f04.word = 0x01000000;
        }
        if (licker_probe_surface_ahead(arg0, &sp10) != 0) {
            licker_calc_climb_target(arg0);
            arg0->f2C8 |= 0xC0;
            arg0->f00 |= 4;
            arg0->f04.b.f06++;
        }
        em_util_step_anim_move_surface(arg0, 0, 0xF, 0);
        break;
    case 4:
        if (em_util_step_anim_secondary(arg0, 0x11, 0xF, 0) != 0) {
            licker_snap_to_climb_surface(arg0);
            arg0->f2C8 &= 0xFFBF;
            arg0->f04.b.f06++;
        } else {
            licker_step_toward_climb_anchor(arg0);
        }
        break;
    case 5:
        if (licker_probe_surface_ahead(arg0, &sp10) != 0) {
            arg0->f2CE = 1;
            arg0->f00 &= ~4;
            arg0->f2C8 &= 0xFFFD;
            licker_calc_climb_target(arg0);
            arg0->f04.b.f06++;
        }
        em_util_step_anim_move_surface(arg0, 0, 0xF, 0);
        break;
    case 6:
        if (em_util_step_anim_secondary(arg0, 0x11, 0xF, 0) != 0) {
            licker_snap_to_climb_surface(arg0);
            arg0->f04.word = 0x01150000;
            arg0->f2C8 &= 0xFF7F;
        } else {
            licker_step_toward_climb_anchor(arg0);
        }
        break;
    }
}

void licker_state_wall_crawl(u8 *arg0, s32 arg1, s32 arg2) {
    extern void camutil_rotate_vec_y(s16, void *, void *);
    extern s32 skelanim_step_mtx_keyframe();
    extern SVECTOR g_licker_surface_rot_delta;

    SVECTOR sp10;
    s32 res;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x01000F00;
        *(s8 *)(arg0 + 0x2CE) = 4;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x2C8) |= 2;
    case 1:
        res = licker_check_wall_edge(arg0, &k_licker_wall_edge_probe);
        if (licker_sense_target_floor(arg0) != NULL || (res & 0x20000000)) {
            *(s32 *)(arg0 + 4) = 0x010D0000;
            return;
        }
        if (res >= 0) {
            *(u32 *)arg0 |= 4;
            if (res & 0x40000000) {
                *(u8 *)(arg0 + 6) = 5;
                goto case5;
            }
            *(u8 *)(arg0 + 6) = 3;
            *(u8 *)(arg0 + 0x2B4) = res;
            goto case3;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_surface_vel(arg0, 0, 0);
        break;
    case 3:
    case3:
        *(s32 *)(arg0 + 0x1E8) = 0x11000F00;
        *(u8 *)(arg0 + 6) = 4;
    case 4:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            g_licker_surface_rot_delta.vy = (*(u8 *)(arg0 + 0x206) - *(u8 *)(arg0 + 0x207)) * 0x400;
            g_licker_surface_rot_delta.vy += (*(u8 *)(arg0 + 0x206) - *(u8 *)(arg0 + 0x2B4)) * 0x400;
            sp10.vx = 0x69D;
            sp10.vz = 0;
            camutil_rotate_vec_y(g_licker_surface_rot_delta.vy + (*(u8 *)(arg0 + 0x206) * 0x400), &sp10, &sp10);
            if (*(u8 *)(arg0 + 0x2B4) & 1) {
                *(s32 *)(arg0 + 0x28) += sp10.vx;
                *(s32 *)(arg0 + 0x30) = sca_get_box_side_coord(*(u8 *)(arg0 + 0x2B4), *(void **)(arg0 + 0x2BC));
            } else {
                *(s32 *)(arg0 + 0x30) += sp10.vz;
                *(s32 *)(arg0 + 0x28) = sca_get_box_side_coord(*(u8 *)(arg0 + 0x2B4), *(void **)(arg0 + 0x2BC));
            }
            *(u16 *)(arg0 + 0x2C8) |= 0x100;
            *(u8 *)(arg0 + 6) = 0;
            *(u8 *)(arg0 + 0x207) = *(u8 *)(arg0 + 0x2B4);
            *(u32 *)arg0 &= ~4;
        }
        break;
    case 5:
    case5:
        *(s32 *)(arg0 + 0x1E8) = 0x10000F00;
        *(u8 *)(arg0 + 6) = 6;
    case 6:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            g_licker_surface_rot_delta.vy = (*(u8 *)(arg0 + 0x206) - *(u8 *)(arg0 + 0x207)) * 0x400;
            sp10.vx = 0x670;
            sp10.vz = 0;
            camutil_rotate_vec_y(g_licker_surface_rot_delta.vy + (*(u8 *)(arg0 + 0x206) * 0x400), &sp10, &sp10);
            *(u8 *)(arg0 + 0x207) = (*(u8 *)(arg0 + 0x207) + (g_licker_surface_rot_delta.vy >> 10)) & 3;
            if (*(u8 *)(arg0 + 0x207) & 1) {
                *(s32 *)(arg0 + 0x28) += sp10.vx;
                *(s32 *)(arg0 + 0x30) = sca_get_box_side_coord(*(u8 *)(arg0 + 0x207), *(void **)(arg0 + 0x2BC));
            } else {
                *(s32 *)(arg0 + 0x30) += sp10.vz;
                *(s32 *)(arg0 + 0x28) = sca_get_box_side_coord(*(u8 *)(arg0 + 0x207), *(void **)(arg0 + 0x2BC));
            }
            *(u8 *)(arg0 + 6) = 0;
            *(u32 *)arg0 &= ~4;
        }
        break;
    }
}
