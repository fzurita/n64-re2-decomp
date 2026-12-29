/* Merged Pure-C TU: ovl16/ovl16_mod_03 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
} Player;
typedef struct {
    u8 pad0[0x18288];
    Player *f18288;
} GState;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x24];
    s32 f2C;
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[0x8];
    s32 f70;
    u8 pad74[0x136];
    u16 f1AA;
    u8 pad1AC[0x36];
    s16 f1E2;
    u8 pad1E4[0x4];
    s32 f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    u8 pad272[0x4A];
    s32 f2BC;
    u8 pad2C0[0x8];
    u16 f2C8;
    u8 pad2CA[0x4];
    s8 f2CE;
} Work;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u8 pad0[0x1828C];
    u8 ***f1828C;
    u8 pad18290[0x17D0];
    u32 f19A60;
} GlobalC76B0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u2;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x2E8];
        void (*f2E8)(void *);
        u8 pad2EC[0x1750];
        u32 f1A3C;
    } s18000;
} GameState;
typedef struct {
    u8 pad00[4];
    s32 f04;
} PlayerWork;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x234];
        s16 f1C74;
    } s18000;
} GameState_u4;
typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1BE];
    s16 f1F2;
    u8 pad1F4[0x5C];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
} TargetWork;
typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x1B0];
    u16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x34];
    TargetWork *f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
    s8 f2CF;
    u8 pad2D0[8];
    void *f2D8;
    u8 pad2DC[1];
    s8 f2DD;
    u16 f2DE;
    s16 f2E0;
} Work_u4;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u5;
typedef struct {
    SVECTOR_u5 v[4];
} Sv4;
typedef struct {
    u8 pad0[0x2CF];
    u8 f2CF;
    u8 pad2D0[8];
    s32 f2D8;
} Work_u5;
typedef struct {
    u8 pad0[0x19C74];
    s16 f19C74;
} GlobalC76B0_u5;

extern SVECTOR k_licker_lab_ceiling_drop_vec;
extern s32 g_player_pos;
extern u8 **g_actor_ptr_list[];
extern void (*k_licker_lab_main_state_tbl[])(void *, s32, s32);
extern s32 g_common_flags;
extern Chunk32 k_gte_identity_mtx;
extern u16 k_licker_lab_hp_easy_tbl[];
extern u16 k_licker_lab_hp_normal_tbl[];
extern u8 k_licker_lab_init_state_tbl[];
extern s32 g_licker_lab_active_tongue_id;
extern s32 k_licker_lab_ai_state_tbl;
extern s32 g_player_state_word;
extern Sv4 k_licker_lab_leap_blood_vec;

extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern void em_util_reset_local_rot_mtx(Work *);
extern void camutil_rotate_vec_y_mtx(s16, s32, SVECTOR *, SVECTOR *);
extern s32 actor_trigger_anim_sfx();
extern s32 col_actor_vs_actor();
extern s32 col_update_actor_cylinders();
extern s32 col_check_actor_bg();
extern s32 blk_path_update_enemy_route();
extern s32 re2_memset();
extern s32 camutil_extract_euler_angles();
extern s32 licker_lab_update_tongue_parts();
extern s32 licker_lab_set_height_aim_flags();
extern u32 actor_rand_u8(void);
extern void shadow_alloc_slot(void *, u32, u32, s32, void *);
extern s32 bitflag_test(void *, u32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void licker_lab_update_shadow_and_blood(void *);
extern s32 licker_lab_set_floor_hitboxes(void *);
extern void licker_lab_set_wall_hitboxes(void *);
extern void licker_lab_pl_attack_dispatch(void *);
extern void actor_apply_local_vel_xz(Work_u4 *, s32);
extern void actor_turn_toward_xz(Work_u4 *, s32, s32, s32);
extern u32 actor_same_facing_hemi(Work_u4 *, void *);
extern s32 em_util_step_anim_secondary(Work_u4 *, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void pl_apply_damage(s32, s32);
extern void sndmgr_queue_actor_sfx(s32, Work_u4 *);
extern s32 licker_lab_calc_signed_angle_to_player(Work_u4 *);
extern void licker_lab_spawn_esp_part(void *, s32, s32, s32, s32, s32, void *);
void licker_lab_update_leap_slash_blood(Work_u5 *arg0);

void licker_lab_state_ceiling_ambush(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_mtx_keyframe(Work *, s32, s32, s32);
    extern GState g_game_state;

    SVECTOR sv;

    switch (arg0->state.b.b2) {
    case 0:
        arg0->f2BC = 0;
        arg0->f270 = 0;
        arg0->f1E8 = 0x03000000;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        arg0->f2CE = 0;
        arg0->f1E2 = 0;
        arg0->f2C8 |= 2;
        arg0->f1AA |= 0x4000;
        arg0->state.b.b2++;
    case 1:
        if (arg0->f270 != 0) {
            arg0->f2CE = 5;
            arg0->f1E8 = 0x0C000000;
            arg0->f1F4 = -1;
            arg0->f1AA &= ~0x4000;
            arg0->state.b.b2++;
        }
        break;
    case 2:
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->f1E8 = 0x0D000000;
            arg0->state.b.b2++;
        }
        break;
    case 3:
        sv = k_licker_lab_ceiling_drop_vec;
        arg0->f2C += 0xA8C;
        camutil_rotate_vec_y_mtx(arg0->f66, arg0->f70, &sv, &sv);
        g_game_state.f18288->f66 = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
        em_util_reset_local_rot_mtx(arg0);
        arg0->state.b.b2++;
    case 4:
        arg0->f1E8 = 0x0D000000;
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (arg0->f2C + arg0->f1E2 + 0x48 >= 0) {
            arg0->f1E8 = 0x0D000000;
            arg0->state.b.b2++;
        }
        break;
    case 5:
        arg0->f2CE = 4;
        arg0->f2C = 0;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->state.w = 0x01000000;
        }
        break;
    }
    arg0->f1F4++;
}

void licker_lab_update(u8 *arg0) {
    extern s32 gte_rot_matrix_yxz();
    extern void camutil_rotate_vec_y();
    extern GlobalC76B0 g_game_state;
    extern SVECTOR g_licker_lab_surface_rot_delta;

    VECTOR sp10;
    VECTOR sp20;
    SVECTOR sp30;
    SVECTOR sp38;
    u8 *parts;
    u8 ***pp;

    parts = *(u8 **)(arg0 + 0x234);
    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (g_game_state.f19A60 & 0x20000000) {
        return;
    }
    *(s32 *)&g_licker_lab_surface_rot_delta.vx = 0;
    g_licker_lab_surface_rot_delta.vz = 0;
    if (*(u8 *)(arg0 + 0x26F) & 0x7F) {
        *(u8 *)(arg0 + 0x26F) -= 1;
    }
    if (*(u8 *)(arg0 + 0x2CA) != 0) {
        *(u8 *)(arg0 + 0x2CA) -= 1;
    }
    k_licker_lab_main_state_tbl[*(u8 *)(arg0 + 4)](arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218));
    licker_lab_set_height_aim_flags(arg0, *(u8 *)(arg0 + 0x2CE));
    if (g_licker_lab_surface_rot_delta.vx != 0 || g_licker_lab_surface_rot_delta.vy != 0 || g_licker_lab_surface_rot_delta.vz != 0) {
        camutil_extract_euler_angles(arg0 + 0x28, arg0 + 0x1D8, arg0 + 0x1B8, &g_licker_lab_surface_rot_delta);
        *(u16 *)(arg0 + 0x1D8) = (*(u16 *)(arg0 + 0x1D8) + 0x40) & ~0x7F;
        *(u16 *)(arg0 + 0x1DA) = (*(u16 *)(arg0 + 0x1DA) + 0x40) & ~0x7F;
        *(u16 *)(arg0 + 0x1DC) = (*(u16 *)(arg0 + 0x1DC) + 0x40) & ~0x7F;
        gte_rot_matrix_yxz(arg0 + 0x1D8, *(void **)(arg0 + 0x70));
    }
    licker_lab_update_tongue_parts(arg0);
    if (!(*(u16 *)(arg0 + 0x2C8) & 4)) {
        actor_trigger_anim_sfx(arg0);
    }
    if (*(void (**)(u8 *))(arg0 + 0x2D8) != NULL) {
        (*(void (**)(u8 *))(arg0 + 0x2D8))(arg0);
    }
    sp10.vx = *(s32 *)(parts + 0x4C);
    sp10.vy = *(s32 *)(parts + 0x50);
    sp10.vz = *(s32 *)(parts + 0x54);
    col_update_actor_cylinders(arg0, &sp10);
    *(u8 *)(arg0 + 0xD) = 0xFF;
    for (pp = (u8 ***)g_actor_ptr_list; pp != g_game_state.f1828C; pp++) {
        u8 *other = (u8 *)*pp;
        if (arg0 != other && (*(u32 *)other & 1)) {
            col_actor_vs_actor(other, arg0);
        }
    }
    re2_memset(&sp38, 0, 8);
    sp38.vx = *(s16 *)(arg0 + 0x2D6);
    sp30 = sp38;
    camutil_rotate_vec_y(*(s16 *)(arg0 + 0x66), &sp30, &sp30);
    sp20.vx = *(s32 *)(parts + 0x1C4) + sp30.vx;
    sp20.vy = *(s32 *)(parts + 0x1C8) + sp30.vy;
    sp20.vz = *(s32 *)(parts + 0x1CC) + sp30.vz;
    col_update_actor_cylinders(arg0, &sp20);
    if (*(u16 *)(arg0 + 0x2C8) & 0x100) {
        *(u16 *)(arg0 + 0x2C8) &= 0xFEFF;
        *(u16 *)(arg0 + 0x1B4) = *(u16 *)(arg0 + 0x122);
        *(u16 *)(arg0 + 0x1B6) = *(u16 *)(arg0 + 0x12A);
    } else {
        col_check_actor_bg(arg0, 0x400);
    }
    col_update_actor_cylinders(arg0, &sp10);
}

void licker_lab_init(u8 *arg0, s32 arg1, s32 arg2) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern GameState g_game_state;
    extern s32 g_player_actor;
    extern SVECTOR_u2 g_licker_lab_surface_rot_delta;

    u8 *p;
    u8 *q;

    *(s32 *)(arg0 + 0x1E8) = 0x01000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
    g_game_state.s18000.f2E8 = licker_lab_pl_attack_dispatch;
    *(s16 *)(arg0 + 0x26C) = 0;
    *(s8 *)(arg0 + 0x26F) = 0;
    *(s16 *)(arg0 + 0x268) = 0;
    *(s16 *)(arg0 + 0x264) = 0;
    *(u32 *)arg0 |= 0x1C000000;
    if (g_game_state.s18000.f1A3C & 0x20) {
        *(u16 *)(arg0 + 0x1F2) = k_licker_lab_hp_easy_tbl[actor_rand_u8() & 0xF];
        if (bitflag_test(&g_common_flags, 0xA4U) != 0) {
            *(u16 *)(arg0 + 0x1F2) -= 0x28;
        }
    } else {
        *(u16 *)(arg0 + 0x1F2) = k_licker_lab_hp_normal_tbl[actor_rand_u8() & 0xF];
        if (bitflag_test(&g_common_flags, 0xA4U) != 0) {
            *(u16 *)(arg0 + 0x1F2) -= 0x1E;
        }
    }
    *(s8 *)(arg0 + 0x25D) = 8;
    *(s8 *)(arg0 + 0x25C) = 0;
    p = *(u8 **)(arg0 + 0x234) + 0xBC0;
    *(u32 *)arg0 |= 0x02000000;
    *(s16 *)(p + 0x134) = 0x60;
    *(s16 *)(p + 0x136) = 0x60;
    *(s16 *)(p + 0x138) = 0x200;
    *(s16 *)(p + 0x130) = 0;
    *(s16 *)(p + 0x132) = 0;
    *(s16 *)(p + 0x13A) = 0x138;
    q = *(u8 **)(arg0 + 0x234);
    p = q + 0x2050;
    *(s32 *)(q + 0x2050) = 0;
    *(s32 *)(p + 0x64) = (s32)(*(u8 **)(arg0 + 0x234) + 0xBF8);
    {
        u8 *tmp = *(u8 **)(arg0 + 0x234);
        *(s32 *)(p + 0x1C) = 0;
        *(s32 *)(p + 0x20) = 0;
        *(s32 *)(p + 0x24) = 0;
        *(s16 *)(p + 0x58) = 0x400;
        *(s16 *)(p + 0x5A) = 0;
        *(s16 *)(p + 0x5C) = 0x400;
        *(s32 *)(p + 0x12C) = (s32)(tmp + 0xBC0);
    }
    gte_rot_matrix_yxz(q + 0x20A8, q + 0x2058);
    g_licker_lab_active_tongue_id = 0;
    *(s16 *)(arg0 + 0x1DC) = 0;
    *(s16 *)(arg0 + 0x1DA) = 0;
    *(s16 *)(arg0 + 0x1D8) = 0;
    *(Chunk32 *)(arg0 + 0x1B8) = k_gte_identity_mtx;
    *(void **)(arg0 + 0x2C4) = &g_player_actor;
    *(u16 *)(arg0 + 0x2B8) = 0x44C;
    *(u16 *)(arg0 + 0x2BA) = 0x352;
    *(s16 *)(arg0 + 0x2D6) = -0x1F4;
    *(s32 *)(arg0 + 4) = 0x01000000;
    *(s16 *)(arg0 + 0x270) = 0;
    *(s16 *)(arg0 + 0x272) = 0;
    *(s16 *)(arg0 + 0x274) = 0;
    *(s16 *)(arg0 + 0x276) = 0;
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
    *(u32 *)arg0 &= ~0xA;
    *(u8 *)(arg0 + 5) = k_licker_lab_init_state_tbl[*(u16 *)(arg0 + 0x1AA) & 0xF];
    g_licker_lab_surface_rot_delta.vz = 0;
    g_licker_lab_surface_rot_delta.vy = 0;
    g_licker_lab_surface_rot_delta.vx = 0;
    switch ((*(u16 *)(arg0 + 0x1AA) >> 8) & 0xF) {
    case 0:
        licker_lab_set_floor_hitboxes(arg0);
        break;
    case 1:
        g_licker_lab_surface_rot_delta.vz = 0x400;
        *(s8 *)(arg0 + 0x207) = 0;
        *(u32 *)arg0 |= 8;
        licker_lab_set_wall_hitboxes(arg0);
        break;
    case 2:
        g_licker_lab_surface_rot_delta.vz = -0x400;
        *(s8 *)(arg0 + 0x207) = 2;
        licker_lab_set_wall_hitboxes(arg0);
        *(u32 *)arg0 |= 8;
        break;
    case 3:
        g_licker_lab_surface_rot_delta.vx = -0x400;
        *(s8 *)(arg0 + 0x207) = 3;
        licker_lab_set_wall_hitboxes(arg0);
        *(u32 *)arg0 |= 8;
        break;
    case 4:
        g_licker_lab_surface_rot_delta.vx = 0x400;
        *(s8 *)(arg0 + 0x207) = 1;
        licker_lab_set_wall_hitboxes(arg0);
        *(u32 *)arg0 |= 8;
        break;
    case 5:
        g_licker_lab_surface_rot_delta.vx = 0x800;
        g_licker_lab_surface_rot_delta.vy = 0x800;
        licker_lab_set_floor_hitboxes(arg0);
        break;
    }
    *(u32 *)arg0 = (*(u32 *)arg0 & 0xE3FFFFFF) | 0x0C000000;
    shadow_alloc_slot(arg0 + 0x208, 0U, *(u16 *)(arg0 + 0x2B8) | (*(u16 *)(arg0 + 0x2BA) << 16), 0, *(u8 **)(arg0 + 0x234) + 0x33C);
    **(s16 **)(arg0 + 0x208) = 0xFA;
    p = *(u8 **)(arg0 + 0x234);
    *(s32 *)(p + 0x4C) = *(s32 *)(arg0 + 0x28);
    *(s32 *)(p + 0x50) = *(s32 *)(arg0 + 0x2C);
    *(s32 *)(p + 0x54) = *(s32 *)(arg0 + 0x30);
    p = *(u8 **)(arg0 + 0x234) + 0x178;
    *(s32 *)(p + 0x4C) = *(s32 *)(arg0 + 0x28);
    *(s32 *)(p + 0x50) = *(s32 *)(arg0 + 0x2C);
    *(s32 *)(p + 0x54) = *(s32 *)(arg0 + 0x30);
    *(void (**)(void *))(arg0 + 0x2A0) = licker_lab_update_shadow_and_blood;
}

void licker_lab_ai_dispatch(void *arg0) {
    ((s32 (*)()) (&k_licker_lab_ai_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void licker_lab_state_leap_slash(Work_u4 *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_mtx_keyframe(Work_u4 *, s32, s32, s32);
    extern GameState_u4 g_game_state;
    extern u8 g_player_actor[];

    static const SVECTOR init = { 0, 400, 0, 0 };
    SVECTOR sv = init;
    TargetWork *t;

    switch (arg0->f06) {
    case 0:
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        arg0->f2DD = 0;
        arg0->f2DE = 0;
        arg0->f1F4 = 0;
        arg0->f2E0 = *(u16 *)((u8 *)arg0 + 0x2E);
        if (arg0->f2C8 & 2) {
            arg0->f1E8.w = 0x06000300;
            arg0->f06++;
        } else {
            arg0->f06 = 2;
            goto case_2;
        }
    case 1:
        arg0->f06 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x10400);
        break;
    case 2:
    case_2:
        arg0->f2CE = 3;
        arg0->f2DD = -10;
        arg0->f2DE = 0;
        arg0->f2C8 &= ~2;
        sndmgr_queue_actor_sfx(8, arg0);
        arg0->f06++;
    case 3:
        arg0->f06 += em_util_step_anim_secondary(arg0, 0x17, 0, 0);
        actor_turn_toward_xz(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 6);
        break;
    case 4:
        arg0->f1E0 = 0x226;
        arg0->f1E2 = -0xF5;
        arg0->f2DD = -8;
        arg0->f2DE = 0x23;
        arg0->f2C -= 0x72F;
        arg0->f2C8 |= 0x200;
        arg0->f06++;
    case 5:
        arg0->f06 += em_util_step_anim_secondary(arg0, 0x18, 0, 0);
        actor_turn_toward_xz(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 0x20);
        if (arg0->f2C4->f26F == 0 && (u32)(arg0->f1E8.b.b1 - 0xB) < 4U) {
            if ((u32)(licker_lab_calc_signed_angle_to_player(arg0) + 0xC7) < 0x38FU && arg0->f28C < 0x898U && arg0->f1F4 == 0) {
                arg0->f2D8 = licker_lab_update_leap_slash_blood;
                arg0->f2CF = 0;
                arg0->f1F4 = 1;
                arg0->f2C4->f250 = arg0;
                pad_rumble_add_small(0xA, 0);
                pad_rumble_add_ramp(0x16, 0xFF, 0x32, 3);
                pad_rumble_add_ramp(0xC, 0x37, 0x28, 0x16);
                pl_apply_damage(arg0->f2C4->f1F2 >= 0x6F ? 0x64 : 0x50, 0);
                sndmgr_queue_actor_sfx(0xA, arg0);
                t = arg0->f2C4;
                if (t->f1F2 < 0) {
                    s32 off1 = 0x18000;
                    s32 mask1 = 0x04000100;
                    u8 *base_g;
                    u8 *gs;
                    u32 v;
                    s32 *p1134;
                    if (((u32)arg0 << 1) & 1U) { s32 u0 = *((s32 *)g_player_actor + 2); s32 u1 = *((s32 *)g_player_actor + 3); s32 u2 = *((s32 *)g_player_actor + 4); s32 u3 = *((s32 *)g_player_actor + 5); t = (TargetWork *)(off1 + mask1 + (u0 + u1 + u2 + u3) + (u0 ^ u3)); }
                    t->f1F2 = -1;
                    p1134 = &g_player_state_word;
                    base_g = (u8 *)((u32)&g_game_state | (((u32)arg0 << 2) & 1U));
                    gs = base_g + off1;
                    v = *(u32 *)(gs + 0x1A3C);
                    *p1134 = 0x03000000;
                    *(u32 *)(gs + 0x1A3C) = v | mask1;
                    *(s16 *)(gs + 0x1C74) = actor_same_facing_hemi(arg0, g_player_actor) & 0xFF;
                } else {
                    if (t->f1F2 < 0x28) {
                        t->f1F2 = 0x28;
                    }
                    *(s32 *)&arg0->f2C4->f04 = 0x02020000;
                    arg0->f2C4->f05 += actor_same_facing_hemi(arg0, g_player_actor);
                }
            }
        }
        break;
    case 6:
        arg0->f1E8.w = 0x181C0000;
        if (arg0->f2E0 - 0x60F < arg0->f2C) {
            arg0->f2DD = -0x3C;
            arg0->f1E2 = 0;
            arg0->f2DE = 0;
            arg0->f2C = arg0->f2E0;
            arg0->f2C8 &= ~0x200;
            arg0->f06++;
        } else {
            break;
        }
    case 7:
        if (em_util_step_anim_secondary(arg0, 0x19, 0, 0) != 0) {
            *(s32 *)&arg0->f04 = 0x010F0000;
        }
        break;
    }

    arg0->f2C += arg0->f1E2;
    actor_apply_local_vel_xz(arg0, 0);
    arg0->f1E0 += (s8)arg0->f2DD;
    arg0->f1E2 += arg0->f2DE;
    if ((s16)arg0->f1E0 < 0) {
        arg0->f2DD = 0;
        arg0->f1E0 = 0;
    }
}

void licker_lab_update_leap_slash_blood(Work_u5 *arg0) {
    extern void camutil_rotate_vec_y(s32, void *, void *);
    extern GlobalC76B0_u5 g_game_state;
    extern s32 g_player_actor;

    Sv4 buf = k_licker_lab_leap_blood_vec;

    if (!(arg0->f2CF & 1)) {
        if (((u32)arg0 << 1) & 1U) {
            arg0->f2CF = 0;
        }
        camutil_rotate_vec_y((g_game_state.f19C74 << 27) >> 16, &buf.v[arg0->f2CF >> 1], &buf.v[arg0->f2CF >> 1]);
        licker_lab_spawn_esp_part(&g_player_actor, 0, 2, 0x2400, 0, 0, &buf.v[arg0->f2CF >> 1]);
    }
    if (++arg0->f2CF == 7) {
        arg0->f2D8 = 0;
    }
}
