/* Merged Pure-C TU: ovl19/ovl19_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[4];
    u8 routine_0;
    u8 pad05[0x23];
    u8 col_origin_buf[0x3E];
    u16 cdir_y;
    u8 pad68[0x13C];
    s32 anim_kan_ptr;
    u8 pad1A8[0x70];
    s32 anim_seq_ptr;
    u8 pad21C[0x53];
    u8 invuln_timer;
    u8 pad270[0x44];
    u16 yaw_hist_0;
    u16 yaw_hist_1;
    u16 yaw_hist_2;
    u16 yaw_hist_3;
    u16 yaw_hist_4;
    u16 yaw_hist_5;
    u16 yaw_hist_6;
    u16 yaw_hist_7;
} GEmbryoActor;
typedef struct { u8 pad[0x19A60]; u32 game_status_flg; } GEmbryoUpdateGameState;
typedef struct {
    s16 x, y, z;
} Vec3s;
typedef struct {
    u32 be_flg;
    u8 pad04[0x34];
    u8 rot_mtx_raw[0x14];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} GEmbryoBodyPart;
typedef struct {
    u8 pad0[0xE];
    u8 flags;
} GEmbryoShadowSlot;
typedef struct {
    u32 be_flg;
    union {
        u32 word;
        struct {
            u8 r0;
            s8 r1;
            s8 r2;
            u8 r3;
        } b;
    } routine;
    u8 enemy_id;
    u8 pad09[0x1F];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0xF8];
    s16 col_w;
    s16 col_h;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 sca_ofs_y;
    s16 sca_w;
    s16 sca_d;
    s16 sca_h;
    u8 pad13C[0x6E];
    u16 spawn_flg;
    u8 pad1AC[0x34];
    s16 spd_x;
    u8 pad1E2[6];
    u32 anim_cmd;
    u8 pad1EC[6];
    s16 ai_variant;
    u8 pad1F4[0x14];
    GEmbryoShadowSlot *shadow;
    u8 pad20C[6];
    s16 body_radius;
    u8 pad214[0x10];
    u32 model_ptr;
    u32 tex_ptr;
    u8 pad22C[8];
    GEmbryoBodyPart *parts;
    u8 pad238[0x24];
    s8 floor_no;
    s8 room_flg;
    u8 pad25E[6];
    s16 ofs_x;
    u8 pad266[2];
    s16 ofs_y;
    u8 pad26A[2];
    s16 ofs_z;
    u8 pad26E[1];
    u8 invuln_timer;
    u8 pad270[0x14];
    s32 active_flg;
    u8 pad288[2];
    s16 attack_power;
    u8 pad28C[0x3C];
    s16 burst_state;
} GEmbryoInitActor;
typedef struct {
    u8 pad0[0x18298];
    void *em_pl_latch_tbl[0x40];
    void *em_pl_death_tbl[0x40];
    u8 pad18498[0x18A8];
    GEmbryoInitActor *host_actor;
} GEmbryoInitGameState;
typedef struct { u8 pad[5]; u8 routine_1; } GEmbryoDispatchActor;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad2;
    s32 player_pos_z;
} GEmbryoSlitherCheckState;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A7A];
        u16 player_status_flg;
        u8 pad1A7C[0x2C];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
    } player_block;
} GEmbryoSlitherGameState;
typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 flag;
        } state;
    } routine;
    u8 pad08[0xC];
    u8 rot_mtx_raw[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 cdir_y;
    u8 pad68[0x178];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    s16 turn_vel;
    u8 pad1F8[0xE];
    s8 pulse_cnt;
    s8 pulse_half;
    u8 pad208[0x58];
    s16 dest_x;
    s16 dest_z;
    u8 pad264[0xA];
    s8 attack_flg;
    u8 pad26F[0x1D];
    u32 dist_to_player;
    u8 pad290[0x24];
    s16 yaw_hist_0;
} GEmbryoSlitherActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad1[0x19CEF - 0x19AB4];
    u8 player_invuln_timer;
} GEmbryoLeapGameState;
typedef struct {
    u8 raw[8];
} GEmbryoBurstAnimTable;
typedef struct {
    u32 be_flg;
    u8 pad04[0x34];
    MATRIX world_mtx;
    u8 pad58[0x120];
} GEmbryoBurstPart;
typedef struct {
    u8 pad00[4];
    s8 routine_0;
    s8 routine_1;
    u8 routine_2;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 cdir_y;
    u8 pad68[0x178];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    s16 root_ofs_y;
    u8 pad1F8[0xE];
    s8 pulse_cnt;
    s8 pulse_half;
    u8 pad208[0x2C];
    GEmbryoBurstPart *parts;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0x10];
    u16 burst_flag_or_x;
    s16 target_z;
    u8 pad274[0x40];
    s16 yaw_hist_0;
} GEmbryoBurstActor;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        s32 player_pos_x;
        u8 pad1AAC[4];
        s32 player_pos_z;
        u8 pad1AB4[0x28C];
        GEmbryoBurstActor *host_actor;
    } player_block;
} GEmbryoBurstGameState;

extern s32 g_player_pos;
extern void (*k_g_embryo_main_state_tbl[])(GEmbryoActor *, s32, s32);
extern s32 k_g_embryo_ai_think_tbl;
extern s32 k_g_embryo_ai_action_tbl;
extern GEmbryoBurstAnimTable k_g_embryo_burst_out_tbl;

extern void actor_trigger_anim_sfx(GEmbryoActor *);
extern void col_update_actor_cylinders(GEmbryoActor *, void *);
extern void col_check_actor_bg(GEmbryoActor *, s32);
extern void blk_path_update_enemy_route(GEmbryoActor *, void *, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void g_embryo_pl_latched_dispatch(void);
extern void g_embryo_pl_death_dispatch(void);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void actor_extract_anim_root_delta(GEmbryoBurstActor *, s32, s32, s32);
void g_embryo_ai_dispatch(GEmbryoDispatchActor *arg0, s32 arg1, s32 arg2);

void g_embryo_update(GEmbryoActor *arg0) {
    extern GEmbryoUpdateGameState g_game_state;

    s32 pad[2];
    u16 t3, t0, t1, t2, t4, t5, t6;
    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (!(g_game_state.game_status_flg & 0x20000000)) {
        if (arg0->invuln_timer & 0x7F) {
            arg0->invuln_timer--;
        }
        { u32 i = arg0->routine_0; (*(void (**)(GEmbryoActor *, s32, s32))((u32)(i << 2) + (u32)k_g_embryo_main_state_tbl))(arg0, arg0->anim_kan_ptr, arg0->anim_seq_ptr); }
        t0 = arg0->yaw_hist_1;
        arg0->yaw_hist_0 = t0;
        t1 = arg0->yaw_hist_2;
        arg0->yaw_hist_1 = t1;
        t2 = arg0->yaw_hist_3;
        arg0->yaw_hist_2 = t2;
        t3 = arg0->yaw_hist_4;
        arg0->yaw_hist_3 = t3;
        t4 = arg0->yaw_hist_6;
        arg0->yaw_hist_3 = t4;
        t5 = arg0->yaw_hist_7;
        arg0->yaw_hist_6 = t5;
        t6 = arg0->cdir_y;
        arg0->yaw_hist_7 = t6;
        actor_trigger_anim_sfx(arg0);
        col_update_actor_cylinders(arg0, arg0->col_origin_buf);
        col_check_actor_bg(arg0, 0x400);
        if (((u32)arg0 << 1) & 1U) {
            t3 = arg0->yaw_hist_4;
            t0 = arg0->yaw_hist_1;
            t1 = arg0->yaw_hist_2;
            t2 = arg0->yaw_hist_3;
            t4 = arg0->yaw_hist_6;
            t5 = arg0->yaw_hist_7;
            t6 = arg0->cdir_y;
            arg0->yaw_hist_5 = t3;
            arg0->yaw_hist_0 = t3 + t0;
            arg0->yaw_hist_1 = t3 + t0 + t1;
            arg0->yaw_hist_2 = t3 + t0 + t1 + t2;
            arg0->yaw_hist_3 = t3 + t0 + t1 + t2 + t4;
            arg0->yaw_hist_6 = t3 + t0 + t1 + t2 + t4 + t5;
            arg0->yaw_hist_7 = t3 + t0 + t1 + t2 + t4 + t5 + t6;
        }
    }
}

void g_embryo_init(GEmbryoInitActor *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void gte_apply_matrix_sv_asm(void *, Vec3s *, Vec3s *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    extern GEmbryoInitGameState g_game_state;

    Vec3s sp18;
    s32 pad[10];
    GEmbryoBodyPart *part;
    s32 i;
    s32 r;
    s16 c200;

    arg0->routine.word = 0x01000000;
    arg0->ofs_z = 0;
    arg0->ofs_y = 0;
    arg0->ofs_x = 0;
    arg0->invuln_timer = 0;
    arg0->spd_x = 0x96;
    r = actor_rand_u8() & 1;
    arg0->ai_variant = r + 1;
    arg0->spd_x = 0x50;
    arg0->sca_ofs_y = -0xC8;
    c200 = 0xC8 | (((u32)arg0 << 1) & 1U);
    arg0->sca_w = c200;
    arg0->active_flg = 1;
    arg0->sca_h = c200 | (((u32)c200 << 1) & 1U);
    arg0->sca_d = c200;
    arg0->col_w = c200;
    arg0->col_h = c200;
    arg0->attack_power = 0x12C;
    arg0->be_flg |= 0x400000;
    arg0->floor_no = 0;
    arg0->room_flg = 0;
    arg0->burst_state = 0;
    arg0->col_ofs_x = 0;
    arg0->col_ofs_z = 0;
    arg0->spawn_flg |= 0x2000;
    arg0->be_flg |= 2;
    arg0->anim_cmd = 0;
    arg0->be_flg |= 0x04000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    shadow_alloc_slot(&arg0->shadow, 0, 0x012C0190, 0, (u8 *)arg0->parts + 0x4C);
    if ((arg0->spawn_flg & 0xFFF) == 0) {
        arg0->active_flg = 0;
        arg0->be_flg &= 0xFBFFFFFF;
        arg0->spawn_flg |= 0x4000;
        arg0->shadow->flags |= 8;
        part = arg0->parts;
        for (i = 10; i != 0; i--, part++) {
            part->be_flg |= 0x4000;
        }
    }
    if ((arg0->spawn_flg & 0xFFF) == 1) {
        arg0->routine.b.r1 = 3;
        arg0->routine.b.r2 = 0;
        g_game_state.host_actor->model_ptr = arg0->model_ptr;
        g_game_state.host_actor->tex_ptr = arg0->tex_ptr;
        arg0->be_flg &= 0xFBFFFFFF;
        arg0->active_flg = 0;
        arg0->spawn_flg |= 0x4000;
        arg0->shadow->flags |= 8;
        part = arg0->parts;
        for (i = 10; i != 0; i--, part++) {
            part->be_flg |= 0x4000;
        }
    }
    if ((arg0->spawn_flg & 0xFFF) == 2) {
        arg0->routine.b.r1 = 6;
        arg0->be_flg &= 0xFBFFFFFF;
        arg0->parts[4].be_flg |= 0x4000;
        arg0->parts[5].be_flg |= 0x4000;
        arg0->parts[6].be_flg |= 0x4000;
        arg0->parts[7].be_flg |= 0x4000;
        arg0->parts[8].be_flg |= 0x4000;
        arg0->parts[9].be_flg |= 0x4000;
        arg0->parts[1].be_flg |= 0x4000;
        part = &g_game_state.host_actor->parts[4];
        sp18.x = 0;
        sp18.y = 0x32;
        sp18.z = 0;
        gte_apply_matrix_sv_asm(part->rot_mtx_raw, &sp18, &sp18);
        arg0->pos_x = sp18.x + part->world_x;
        arg0->pos_y = sp18.y + part->world_y;
        arg0->pos_z = sp18.z + part->world_z;
        arg0->be_flg |= 0x800;
        arg0->body_radius = 0x800;
        arg0->invuln_timer = 0x80;
    }
    if ((arg0->spawn_flg & 0xFFF) == 3) {
        arg0->routine.b.r1 = 1;
        r = actor_rand_u8() & 1;
        arg0->ai_variant = r + 2;
    }
    g_game_state.em_pl_latch_tbl[arg0->enemy_id - 0x10] = &g_embryo_pl_latched_dispatch;
    g_game_state.em_pl_death_tbl[arg0->enemy_id - 0x10] = &g_embryo_pl_death_dispatch;
}

void g_embryo_ai_entry(void *arg0, s32 arg1, s32 arg2) {
    g_embryo_ai_dispatch(arg0, arg1, arg2);
}

void g_embryo_ai_dispatch(GEmbryoDispatchActor *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(GEmbryoDispatchActor *)) (&k_g_embryo_ai_think_tbl)[arg0->routine_1])(arg0);
    ((s32 (*)(GEmbryoDispatchActor *, s32, s32)) (&k_g_embryo_ai_action_tbl)[arg0->routine_1])(arg0, arg1, arg2);
}

void g_embryo_idle_check(void) {

}

void g_embryo_idle_update(void) {

}

void g_embryo_slither_check(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern GEmbryoSlitherCheckState g_game_state;

    u32 temp_s0 = (*(u32 *)((u8 *)arg0 + 0x28C));
    s16 r = actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x80);
    if ((temp_s0 < 0xBB8U) && (r == 0)) {
        (*(s32 *)((u8 *)arg0 + 4)) = 0x01020000;
    }
}

enum GEmbryoSlitherStep {
    GEMBRYO_SLITHER_INIT = 0,
    GEMBRYO_SLITHER_MOVE = 1
};

enum GEmbryoLeapStep {
    GEMBRYO_LEAP_LAUNCH   = 0,
    GEMBRYO_LEAP_AIRBORNE = 1
};

enum GEmbryoBurstStep {
    GEMBRYO_BURST_INIT         = 0,
    GEMBRYO_BURST_WAIT_TRIGGER = 1,
    GEMBRYO_BURST_WRITHE_HOST  = 2,
    GEMBRYO_BURST_HIDE_BODY    = 3,
    GEMBRYO_BURST_EMERGE_INIT  = 5,
    GEMBRYO_BURST_EMERGE_ANIM  = 6,
    GEMBRYO_BURST_HOLD_HOST    = 7,
    GEMBRYO_BURST_DROP_INIT    = 8,
    GEMBRYO_BURST_DROP_FALL    = 9,
    GEMBRYO_BURST_FLEE_INIT    = 10,
    GEMBRYO_BURST_FLEE_SLITHER = 11
};

void g_embryo_slither_update(GEmbryoSlitherActor *arg0, s32 arg1, s32 arg2) {
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    extern void actor_turn_toward_xz(GEmbryoSlitherActor *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(GEmbryoSlitherActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, s32);
    extern void skelanim_step_euler_keyframe(GEmbryoSlitherActor *, s32, s32, s32);
    extern GEmbryoSlitherGameState g_game_state;

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    s16 dir;

    if (arg0->dist_to_player < 0x190U && (g_game_state.player_block.player_status_flg & 6)) {
        arg0->routine.word = 0x03010100;
        arg0->attack_flg = 0;
        arg0->spd_x = 0;
        esp_spawn_basic(0x81FA0, (actor_rand_u8() & 0xFF) * 0x10, arg0->rot_mtx_raw, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) * 0x10, arg0->rot_mtx_raw, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) * 0x10, arg0->rot_mtx_raw, 0);
        arg0->anim_cmd = ((actor_rand_u8() & 7) << 0x10) + 0x09000000;
        arg0->phase_timer = 0;
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, 0x50, 0);
        return;
    }

    switch (arg0->routine.state.step) {
    case GEMBRYO_SLITHER_INIT:
        arg0->anim_cmd = 0xF00;
        arg0->routine.state.step = 1;
        arg0->spd_y = 0;
        arg0->spd_z = 0;
        arg0->turn_vel = 0;
        arg0->pulse_cnt = 0;
        arg0->phase_timer = (actor_rand_u8() & 0x1F) + 0x14;
    case GEMBRYO_SLITHER_MOVE:
        arg0->spd_x -= 0xA;
        if (arg0->spd_x < 0x1E) {
            arg0->spd_x = 0x1E;
        }
        if (arg0->spd_x >= 0x79) {
            arg0->spd_x -= 0x1E;
        }
        if (--arg0->pulse_cnt == -1) {
            arg0->pulse_cnt = (actor_rand_u8() & 0xF) + 0xA;
            arg0->pulse_half = (u8)arg0->pulse_cnt >> 1;
        }
        if (arg0->pulse_cnt > arg0->pulse_half) {
            arg0->spd_x += arg0->pulse_cnt * 3;
        } else {
            arg0->spd_x -= 0x14;
        }
        dir = actor_calc_turn_step_xz(arg0, arg0->dest_x, arg0->dest_z, 0x10);
        if (!(actor_rand_u8() & 3)) {
            actor_turn_toward_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, (s16)((actor_rand_u8() & 1) * -0x20));
        }
        if (dir > 0) {
            arg0->turn_vel += 4;
            if (arg0->turn_vel < -0x40) {
                arg0->turn_vel += 8;
            }
            if (arg0->turn_vel < -0x80) {
                arg0->turn_vel += 0x10;
            }
            if (arg0->turn_vel < -0x100) {
                arg0->turn_vel += 0x10;
            }
        }
        if (dir < 0) {
            arg0->turn_vel -= 4;
            if (arg0->turn_vel >= -0x3F) {
                arg0->turn_vel -= 8;
            }
            if (arg0->turn_vel >= 0x81) {
                arg0->turn_vel -= 0x10;
            }
            if (arg0->turn_vel >= 0x101) {
                arg0->turn_vel -= 0x10;
            }
        }
        arg0->cdir_y += arg0->turn_vel;
        sv1.vx = 0;
        sv1.vy = arg0->yaw_hist_0;
        sv1.vz = 0;
        gte_rot_matrix_yxz(&sv1, &mat);
        sv1.vx = arg0->spd_x;
        sv1.vy = 0;
        sv1.vz = 0;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->pos_x += sv2.vx;
        arg0->pos_z += sv2.vz;
        if (arg0->phase_timer == 0 || --arg0->phase_timer == 0) {
            if (actor_rand_u8() & 1) {
                arg0->routine.word = 0x01050000;
                if (actor_rand_u8() & 1) {
                    arg0->routine.word = 0x01070000;
                }
            }
            arg0->phase_timer = (actor_rand_u8() & 0x1F) + 0x14;
        }
        break;
    }
}

void g_embryo_leap_check(void) {

}

void g_embryo_leap_update(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_yz();
    extern void actor_turn_toward_xz();
    extern s32 actor_rand_u8();
    extern void skelanim_step_euler_keyframe();
    extern GEmbryoLeapGameState g_game_state;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case GEMBRYO_LEAP_LAUNCH:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x02000300;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E2) = -0xB4;
        *(s16 *)((u8 *)arg0 + 0x1E0) += 0xC8;
        if (*(s16 *)((u8 *)arg0 + 0x1E0) > 0x12C) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0x12C;
        }
        *(s16 *)((u8 *)arg0 + 0x1F4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1F6) = 0;
    case GEMBRYO_LEAP_AIRBORNE:
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x28);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        actor_apply_local_vel_yz(arg0, 0, 0);
        *(s16 *)((u8 *)arg0 + 0x1E2) += *(s16 *)((u8 *)arg0 + 0x1F4) * 0xF;
        if (*(s16 *)((u8 *)arg0 + 0x1E2) > 0 && *(s16 *)((u8 *)arg0 + 0x1F6) == 0) {
            *(s16 *)((u8 *)arg0 + 0x1F6) = 1;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000700;
        }
        *(s16 *)((u8 *)arg0 + 0x1F4) += 1;
        if (*(s16 *)((u8 *)arg0 + 0x25E) < *(s32 *)((u8 *)arg0 + 0x2C)) {
            *(s32 *)((u8 *)arg0 + 0x2C) = *(s16 *)((u8 *)arg0 + 0x25E);
            *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            *(s16 *)((u8 *)arg0 + 0x1E0) -= 0x96;
            if (actor_rand_u8() & 1) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01070000;
            }
        }
        if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x2BCU && g_game_state.player_invuln_timer == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01040000;
        }
        break;
    }
}

void g_embryo_burst_out_check(void) {

}

void g_embryo_burst_out_update(GEmbryoBurstActor *arg0, s32 arg1, s32 arg2) {
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    extern void actor_apply_local_vel_yz(GEmbryoBurstActor *, s32, s32);
    extern void actor_turn_toward_xz(GEmbryoBurstActor *, s32, s32, s32);
    extern void actor_calc_turn_step_xz(GEmbryoBurstActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, s32);
    extern s32 skelanim_step_euler_keyframe(GEmbryoBurstActor *, s32, s32, s32);
    extern GEmbryoBurstGameState g_game_state;

    SVECTOR sv0;
    SVECTOR sv1;
    SVECTOR sv2;
    GEmbryoBurstAnimTable tbl;
    MATRIX mat;
    s32 i;
    GEmbryoBurstPart *p;

    tbl = k_g_embryo_burst_out_tbl;
    switch (arg0->routine_2) {
    case GEMBRYO_BURST_INIT:
        arg0->anim_cmd.w = 0x04000700;
        arg0->routine_2 = 1;
        arg0->phase_timer = 5;
    case GEMBRYO_BURST_WAIT_TRIGGER:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->burst_flag_or_x & 1) {
            g_game_state.player_block.host_actor->routine_0 = 8;
            g_game_state.player_block.host_actor->routine_1 = 0;
            g_game_state.player_block.host_actor->routine_2 = 0;
            arg0->routine_2 = 2;
            arg0->parts[5].be_flg &= ~0x4000;
            arg0->parts[6].be_flg &= ~0x4000;
            arg0->parts[7].be_flg &= ~0x4000;
            arg0->parts[8].be_flg &= ~0x4000;
            arg0->parts[9].be_flg &= ~0x4000;
        }
        break;
    case GEMBRYO_BURST_WRITHE_HOST:
        if (--arg0->phase_timer == -1) {
            u8 b = tbl.raw[actor_rand_u8() & 7];
            arg0->anim_cmd.b.b2 = 7;
            arg0->anim_cmd.b.b0 = b;
            arg0->phase_timer = (actor_rand_u8() & 7) | 8;
            esp_spawn_basic(0x107D0, arg0->cdir_y, &arg0->parts[4].world_mtx, 0);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        sv0.vx = 0;
        sv0.vy = -0x190;
        sv0.vz = -0xC8;
        gte_apply_matrix_sv_asm(&g_game_state.player_block.host_actor->parts[0].world_mtx, &sv0, &sv0);
        arg0->pos_x = sv0.vx + g_game_state.player_block.host_actor->parts[0].world_mtx.t[0];
        arg0->pos_y = sv0.vy + g_game_state.player_block.host_actor->parts[0].world_mtx.t[1];
        arg0->pos_z = sv0.vz + g_game_state.player_block.host_actor->parts[0].world_mtx.t[2];
        arg0->cdir_y = g_game_state.player_block.host_actor->cdir_y;
        break;
    case GEMBRYO_BURST_HIDE_BODY:
        arg0->parts[5].be_flg |= 0x4000;
        arg0->parts[6].be_flg |= 0x4000;
        arg0->parts[7].be_flg |= 0x4000;
        arg0->parts[8].be_flg |= 0x4000;
        arg0->parts[9].be_flg |= 0x4000;
        arg0->routine_2 = 4;
        arg0->anim_cmd.w = 0;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case GEMBRYO_BURST_EMERGE_INIT:
        p = arg0->parts;
        arg0->routine_2 = 6;
        arg0->anim_cmd.w = 0x06000700;
        arg0->phase_timer = 0;
        arg0->root_ofs_y = 0;
        for (i = 10; i != 0; i--) {
            p->be_flg &= ~0x4000;
            p++;
        }
        p = arg0->parts; esp_spawn_basic(0x20FA0, arg0->cdir_y, &p->world_mtx, 0);
    case GEMBRYO_BURST_EMERGE_ANIM:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->anim_cmd.w = 0x0E000700;
            arg0->routine_2 = 8;
        }
        arg0->phase_timer += arg0->spd_x;
        arg0->root_ofs_y += arg0->spd_y;
        sv0.vx = arg0->phase_timer + 0x64;
        sv0.vy = arg0->root_ofs_y;
        sv0.vz = -0x64;
        gte_apply_matrix_sv_asm(&g_game_state.player_block.host_actor->parts[0].world_mtx, &sv0, &sv0);
        arg0->pos_x = sv0.vx + g_game_state.player_block.host_actor->parts[0].world_mtx.t[0];
        arg0->pos_y = sv0.vy + g_game_state.player_block.host_actor->parts[0].world_mtx.t[1];
        arg0->pos_z = sv0.vz + g_game_state.player_block.host_actor->parts[0].world_mtx.t[2];
        arg0->cdir_y = g_game_state.player_block.host_actor->cdir_y;
        break;
    case GEMBRYO_BURST_HOLD_HOST:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        sv0.vx = arg0->phase_timer + 0x64;
        sv0.vy = arg0->root_ofs_y;
        sv0.vz = -0x64;
        gte_apply_matrix_sv_asm(&g_game_state.player_block.host_actor->parts[0].world_mtx, &sv0, &sv0);
        arg0->pos_x = sv0.vx + g_game_state.player_block.host_actor->parts[0].world_mtx.t[0];
        arg0->pos_y = sv0.vy + g_game_state.player_block.host_actor->parts[0].world_mtx.t[1];
        arg0->pos_z = sv0.vz + g_game_state.player_block.host_actor->parts[0].world_mtx.t[2];
        arg0->cdir_y = g_game_state.player_block.host_actor->cdir_y;
        break;
    case GEMBRYO_BURST_DROP_INIT:
        arg0->spd_y = 0x64;
        arg0->spd_x = 0x12C;
        arg0->spd_z = 0;
        arg0->phase_timer = 0;
        arg0->routine_2 = 9;
        arg0->anim_cmd.w = 0x03000700;
        p = arg0->parts;
        esp_spawn_basic(0x10FA0, arg0->cdir_y, &p->world_mtx, 0);
        esp_spawn_basic(0x1388, arg0->cdir_y, &p->world_mtx, 0);
    case GEMBRYO_BURST_DROP_FALL:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        actor_apply_local_vel_yz(arg0, 0, 0);
        arg0->spd_y += arg0->phase_timer * 0xF;
        arg0->phase_timer++;
        if (arg0->ground_y < arg0->pos_y) {
            arg0->pos_y = arg0->ground_y;
            arg0->routine_2 = 0xA;
        }
        break;
    case GEMBRYO_BURST_FLEE_INIT:
        arg0->anim_cmd.w = 0xF00;
        arg0->routine_2 = 0xB;
        arg0->spd_x = 0x50;
        arg0->spd_y = 0;
        arg0->spd_z = 0;
        arg0->root_ofs_y = 0;
        arg0->pulse_cnt = 0;
        arg0->phase_timer = (actor_rand_u8() & 0x1F) + 0x14;
    case GEMBRYO_BURST_FLEE_SLITHER:
        actor_turn_toward_xz(arg0, (s16)arg0->burst_flag_or_x, arg0->target_z, 0x10);
        if (arg0->spd_x < 0x3C) {
            arg0->spd_x = 0x3C;
        }
        if (arg0->spd_x >= 0x97) {
            arg0->spd_x -= 0x1E;
        }
        if (--arg0->pulse_cnt == -1) {
            arg0->pulse_cnt = 0xA;
            arg0->pulse_half = 5;
        }
        if (arg0->pulse_cnt > arg0->pulse_half) {
            arg0->spd_x += arg0->pulse_cnt * 4;
        } else {
            arg0->spd_x -= 0x28;
        }
        actor_calc_turn_step_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, 0x10);
        sv1.vx = 0;
        sv1.vy = arg0->yaw_hist_0;
        sv1.vz = 0;
        gte_rot_matrix_yxz(&sv1, &mat);
        sv1.vx = arg0->spd_x;
        sv1.vy = 0;
        sv1.vz = 0;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->pos_x += sv2.vx;
        arg0->pos_z += sv2.vz;
        break;
    }
}

void g_embryo_latch_check(void) {

}
