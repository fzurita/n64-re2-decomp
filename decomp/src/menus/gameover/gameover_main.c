/* menus/gameover/gameover_main.c (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define GAMEOVER_FLAG_KILL_CAM            0x100
#define GAMEOVER_FLAG_OVERLAY_ACTIVE      0x100000
#define GAMEOVER_FLAG_IN_GAME             0x40000000
#define GAMEOVER_FX_ENV_MASK              0x0C
#define GAMEOVER_EVT_VOICE_PLAYING        0x20
#define GAMEOVER_EVT_DEATH_LOCK           0x140
#define GAMEOVER_EVT_CLEAR_MASK           0x08000000
#define GAMEOVER_EVT_HAS_PARTNER          0x10000000
#define GAMEOVER_SCENARIO_FLAG_DYING      0x02000000
#define GAMEOVER_SCENARIO_BLINK_CLEAR     0x03FFFFFF
#define GAMEOVER_SCENARIO_FLAG_EVEN_U     0x40000000U
#define GAMEOVER_SCENARIO_BLINK_SET_U     0xFF000000U
#define GAMEOVER_SCENARIO_BLINK_TOGGLE_U  0xFC000000U
#define GAMEOVER_BE_FLAG_HIDDEN           0x80000
#define GAMEOVER_ENEMY_STATUS_CULL_MASK   0xC400

#define GAMEOVER_KILLER_TBL_LAST_IDX      14
#define GAMEOVER_KILLER_G4_ALT_IDX        15
#define GAMEOVER_FADE_INIT_ALPHA          0x400
#define GAMEOVER_FADE_ALPHA_HOLD          0x7FFE
#define GAMEOVER_FADE_ALPHA_MAX_U         0x7FFFU
#define GAMEOVER_FADE_ACCEL_KILL          0x18
#define GAMEOVER_FADE_CH_ADD              0x100
#define GAMEOVER_FADE_CH_SUB              0x200
#define GAMEOVER_FADE_REVEAL_SPEED        0xBBC
#define GAMEOVER_FADEOUT_SPEED            0x200

#define GAMEOVER_BGM_CMD_STOP_MAIN_U      0x02000000U
#define GAMEOVER_BGM_CMD_STOP_SUB1_U      0x12000000U
#define GAMEOVER_BGM_CMD_STOP_SUB2_U      0x22000000U

#define GAMEOVER_RUMBLE_VOICE_DELAY_2     15
#define GAMEOVER_RUMBLE_VOICE_DUR_3       10
#define GAMEOVER_RUMBLE_VOICE_DELAY_3     25
#define GAMEOVER_RUMBLE_RAMP_DUR          40
#define GAMEOVER_RUMBLE_RAMP_START        200
#define GAMEOVER_RUMBLE_RAMP_PEAK         250
#define GAMEOVER_RUMBLE_FADE_DUR          60
#define GAMEOVER_RUMBLE_FADE_END          120

#define GAMEOVER_DEFAULT_ORBIT_RADIUS     0xBB8
#define GAMEOVER_DEFAULT_ORBIT_ANG_STEP   0x10
#define GAMEOVER_PART_MTX_OFS             0x38
#define GAMEOVER_DEFAULT_EYE_Y_OFS        0x3E8
#define GAMEOVER_CAM_AT_Y_OFS             0x12C
#define GAMEOVER_CAM_SMOOTH_DIV           30
#define GAMEOVER_CAM_PROJ_DIST            0xD0
#define GAMEOVER_ENEMY_CULL_DIST          0x1C21

#define GAMEOVER_LIGHT2_OFS_XZ            500
#define GAMEOVER_LIGHT2_OFS_Y             3000
#define GAMEOVER_LIGHT2_RGB_INIT          132
#define GAMEOVER_LIGHT2_RANGE_INIT        8000
#define GAMEOVER_LIGHT2_FLASH_RANGE       20000
#define GAMEOVER_LIGHT2_FLASH_STEP        1200
#define GAMEOVER_LIGHT2_FLASH_END_FRM     10
#define GAMEOVER_LIGHT2_FADE_FRAMES_U     11U
#define GAMEOVER_LIGHT2_FADE_R_STEP       12
#define GAMEOVER_LIGHT2_FADE_GB_STEP      13
#define GAMEOVER_BANNER_END_CAM_Y_SPD     10
#define GAMEOVER_LIGHT0_OFS_Y             300
#define GAMEOVER_LIGHT0_RGB_INIT          120
#define GAMEOVER_LIGHT0_RGB_DIM           60
#define GAMEOVER_LIGHT0_RANGE_INIT        4000

#define GAMEOVER_DEATH_SFX_BANK_OFS       0xC68
#define GAMEOVER_BANNER_DURATION_FRAMES   170
#define GAMEOVER_GSTATE_HI_OFS            0x18000
#define GAMEOVER_FADEOUT_START_FRAME      0x6E
#define GAMEOVER_FADEOUT_END_FRAME        0xA3
#define GAMEOVER_LIGHT_FADE_MIN_U         0x65U
#define GAMEOVER_LIGHT_FADE_STEP          0x64

#define GAMEOVER_BLOOD_VRAM_TPAGE         0x1F15
#define GAMEOVER_BLOOD_MESH_WORK_OFS      0x47A60
#define GAMEOVER_DL_END_HI                0xDF000000
#define GAMEOVER_DL_CALL_HI               0xDE000000
#define GAMEOVER_BLOOD_BLEND_BANNER       0xB5
#define GAMEOVER_BLOOD_BLEND_SPLATTER     0x95
#define GAMEOVER_BANNER_COLOR_INIT        RE2_BE4(0x20202002)
#define GAMEOVER_BANNER_CENTER_X          240
#define GAMEOVER_BANNER_CENTER_Z          88
#define GAMEOVER_BANNER_INIT_Y            530
#define GAMEOVER_DROP_SPEED_INIT          15
#define GAMEOVER_APPEAR_DELAY_KILL        0x34
#define GAMEOVER_APPEAR_DELAY_DEFAULT     0x16
#define GAMEOVER_APPEAR_PHASE_FRAMES      0x30
#define GAMEOVER_APPEAR_ALPHA_MAX         250
#define GAMEOVER_APPEAR_ALPHA_CAP         251
#define GAMEOVER_APPEAR_DIST_DIV          28
#define GAMEOVER_SPLATTER_TEX_V_START     0x40
#define GAMEOVER_SPLATTER_TILE_W_LAST     0x1F
#define GAMEOVER_SPLATTER_TILE_W          0x20
#define GAMEOVER_DRIP_PHASE_FRAMES        60
#define GAMEOVER_RIPPLE_BASE_Y            0x29F
#define GAMEOVER_RIPPLE_DEN_OFFSET        80
#define GAMEOVER_RIPPLE_ALPHA_MIN         40
#define GAMEOVER_RIPPLE_PHASE_FRAMES      200
#define GAMEOVER_HOLD_PHASE_FRAMES        0xB5
#define GAMEOVER_SPLATTER_TOTAL_FRAMES    100
#define GAMEOVER_SFX_SPLATTER             0x01000000
#define GAMEOVER_GRID_VERTS               17
#define GAMEOVER_GRID_QUADS               16
#define GAMEOVER_GRID_LAST_QUAD           15
#define GAMEOVER_BANNER_CELL_W            30
#define GAMEOVER_BANNER_CELL_Z            11
#define GAMEOVER_BANNER_TILE_W            16
#define GAMEOVER_BANNER_TILE_W_LAST       15
#define GAMEOVER_DRIP_MID_ROW             12
#define GAMEOVER_RIPPLE_HEIGHT_SCALE      20
#define GAMEOVER_SPLATTER_ALPHA_STEP      40
#define GAMEOVER_SPLATTER_ALPHA_FULL      200
#define GAMEOVER_SPLATTER_W0_Y_ACCEL      14
#define GAMEOVER_SPLATTER_W0_Y_BASE       360
#define GAMEOVER_SPLATTER_W0_Y_FINAL      600
#define GAMEOVER_SPLATTER_W0_OFS_X        90
#define GAMEOVER_SPLATTER_W1_Y_ACCEL      14
#define GAMEOVER_SPLATTER_W1_Y_BASE       200
#define GAMEOVER_SPLATTER_W1_Y_FINAL      440
#define GAMEOVER_SPLATTER_W1_OFS_X        260
#define GAMEOVER_SPLATTER_W1_OFS_Z        112
#define GAMEOVER_SPLATTER_W2_Y_ACCEL      10
#define GAMEOVER_SPLATTER_W2_Y_BASE       160
#define GAMEOVER_SPLATTER_W2_Y_FINAL      320
#define GAMEOVER_SPLATTER_W2_OFS_X        270
#define GAMEOVER_SPLATTER_W2_OFS_Z        84
#define GAMEOVER_SPLATTER_DRIP_START_FRM  21
#define GAMEOVER_SPLATTER_DRIP_BASE_FRM   20
#define GAMEOVER_SPLATTER_DRIP_DIV        40
#define GAMEOVER_SPLATTER_FADE_START_REM  41
#define GAMEOVER_SPLATTER_FADE_LATE_REM   20

#define GAMEOVER_BANNER_TEX_WORK_OFS      0x3B800
#define GAMEOVER_ROM_ID_BANNER_TEX        0x14CF
#define GAMEOVER_CLUT_OFS                 0x200
#define GAMEOVER_CLUT_ENTRIES             0x100
#define GAMEOVER_DEATH_SFX_WORK_OFS       0x3100

#define GAMEOVER_SE_GRP_LEON              0x19C
#define GAMEOVER_SE_GRP_CLAIRE            0x19D
#define GAMEOVER_SE_GRP_ADA               0x19E
#define GAMEOVER_SE_GRP_SHERRY            0x19F
#define GAMEOVER_SE_GRP_HUNK              0x1A0
#define GAMEOVER_SE_GRP_TOFU              0x1A1
#define GAMEOVER_ROM_ID_SFX_LEON          0x657
#define GAMEOVER_ROM_ID_SFX_CLAIRE        0x658
#define GAMEOVER_ROM_ID_SFX_HUNK          0x659
#define GAMEOVER_ROM_ID_SFX_TOFU          0x65A
#define GAMEOVER_ROM_ID_SFX_ADA           0x65B
#define GAMEOVER_ROM_ID_SFX_SHERRY        0x65C

enum GameOverCamTarget {
    GAMEOVER_CAM_TARGET_PLAYER = 0,
    GAMEOVER_CAM_TARGET_KILLER = 1
};

enum GameOverDropSpeed {
    GAMEOVER_DROP_SPEED_SLOW = 2,
    GAMEOVER_DROP_SPEED_MED  = 3,
    GAMEOVER_DROP_SPEED_FAST = 4
};

enum GameOverSplatterWave {
    GAMEOVER_SPLATTER_WAVE_0 = 0,
    GAMEOVER_SPLATTER_WAVE_1 = 1,
    GAMEOVER_SPLATTER_WAVE_2 = 2
};

enum GameOverDripColBand {
    GAMEOVER_DRIP_COL_EDGE_L  = 0,
    GAMEOVER_DRIP_COL_INNER_L = 1,
    GAMEOVER_DRIP_COL_INNER_R = 2,
    GAMEOVER_DRIP_COL_EDGE_R  = 3
};

enum GameOverPlayerCharId {
    GAMEOVER_CHAR_LEON        = 0,
    GAMEOVER_CHAR_CLAIRE      = 1,
    GAMEOVER_CHAR_CLAIRE_ALT1 = 3,
    GAMEOVER_CHAR_CLAIRE_ALT2 = 5,
    GAMEOVER_CHAR_CLAIRE_ALT3 = 7,
    GAMEOVER_CHAR_CLAIRE_ALT4 = 9,
    GAMEOVER_CHAR_HUNK        = 12,
    GAMEOVER_CHAR_TOFU        = 13,
    GAMEOVER_CHAR_ADA         = 14,
    GAMEOVER_CHAR_SHERRY      = 15
};

typedef struct {
    s32 init_radius;
    s32 rad_step;
    u16 y_speed;
    u16 front_ang_step;
    u16 front_ang_ofs;
    u16 back_ang_step;
    u16 back_ang_ofs;
    s16 eye_y_ofs;
    u16 pan_duration;
    s16 target_type;
    s16 target_part_idx;
} GameOverCamCut;

typedef struct {
    s32 hdr;
    s32 eye_x;
    s32 eye_y;
    s32 eye_z;
    Re2Split32 at_x;
    Re2Split32 at_y;
    Re2Split32 at_z;
} GameOverCamWork;

typedef struct {
    s16 cam_y_speed;
    u16 state_idx;
    s16 timer;
    s16 fade_alpha;
    GameOverCamWork cam;
    s32 reserved_24;
    s32 orbit_radius;
    Re2I16 orbit_angle;
    Re2I16 orbit_ang_step;
    s32 orbit_rad_step;
    u8 blink_cnt;
    u8 sfx_loaded;
    Re2I16 cam_y_accel;
    s16 kill_delay;
    s16 reserved_3a;
    RE2_PTR_CELL(GameOverCamCut) cam_cut;
} GameOverWork;

typedef struct {
    u32 hi;
    u32 lo;
} Gfx;

typedef struct {
    u8 pad0[0x18208];
    RE2_PTR_CELL(Gfx) dl_cursor;
    u8 pad1820C[0x1A248 - 0x1820C];
    Re2OmodelWork room_models[2];
} GameOverGameStateView;

typedef struct {
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad0C[0x288];
    RE2_PTR_CELL(Re2Actor) enemies[1];
} GameOverPlayerArea;

typedef struct {
    u8 header[4];
    u8 light0_r;
    u8 light0_g;
    u8 light0_b;
    u8 light1_r;
    u8 light1_g;
    u8 light1_b;
    u8 light2_r;
    u8 light2_g;
    u8 light2_b;
    u8 ambient_r;
    u8 ambient_g;
    u8 ambient_b;
    s16 light0_x;
    s16 light0_y;
    s16 light0_z;
    s16 light1_x;
    s16 light1_y;
    s16 light1_z;
    s16 light2_x;
    s16 light2_y;
    s16 light2_z;
    Re2I16 light0_range;
    u16 light1_range;
    Re2I16 light2_range;
} GameOverLightCut;

typedef struct {
    s16 a;
    s16 b;
} GameOverCutEntry;

typedef struct {
    s32 hdr;
    GameOverCutEntry arr[4];
} GameOverCutTable;

typedef struct {
    union {
        s32 color_code;
        struct {
            u8 alpha;
            u8 c1;
            u8 c2;
            u8 code;
        } b;
    } hdr;
    s16 xy0[2];
    u8 u0;
    u8 v0;
    s16 clut;
    u32 rgba0;
    s16 xy1[2];
    u8 u1;
    u8 v1;
    s16 blend_mode;
    u32 rgba1;
    s16 xy2[2];
    u8 u2;
    u8 v2;
    u16 uv2_reserved;
    u32 rgba2;
    s16 xy3[2];
    u8 u3;
    u8 v3;
    u16 uv3_reserved;
    RE2_PTR_CELL(s32) tex_info;
} GameOverBloodQuad;

typedef struct {
    Re2I16 phase;
    s16 frame_cnt;
    u8 drop_speed;
    u8 drop_tick;
    s16 splatter_frame;
    GameOverBloodQuad banner_elems[2][256];
    Re2SVec sv[17][17];
    s16 dist[17][17];
    s16 dist_align;
    GameOverBloodQuad splatter_elems[3][2][128];
    s16 appear_delay;
    s16 mesh_ready_flag;
} GameOverBloodMeshBuf;

extern u8 g_game_state[];
extern u8 g_gameover_work[];
extern RE2_PTR_CELL(u8) g_arena_asset_work_buf;
extern s32 g_gameover_banner_tex_info[];
extern RE2_PTR_CELL(void) g_gameover_blood_mesh_ptr;
extern RE2_PTR_CELL(Gfx) g_gameover_gfx_cursor;
extern u16 g_gameover_state_idx;
extern GameOverCamCut k_gameover_kill_cam_cuts[];
extern u8 g_gameover_killer_id;
typedef void (*k_gameover_state_tbl_PcFn)(void);
extern RE2_FPTR_CELL(k_gameover_state_tbl_PcFn) k_gameover_state_tbl[];
extern s32 k_gameover_voice_id_table;
extern RE2_PTR_CELL(void) g_bgm_stage_voice_table_ptr;
extern u16 k_gameover_kill_delay_tbl[];
extern u8 k_gameover_killer_em_ids[];
extern s32 k_gte_identity_mtx;
extern s32 g_player_actor;
extern GameOverPlayerArea g_player_pos;
extern GameOverCamWork g_gameover_cam_origin;
extern GameOverCutTable k_gameover_default_cam_cut;
extern s32 g_gameover_saved_video_mode;
extern s16 g_cam_view_mtx;
extern u16 g_vram_tex_page_id;
extern RE2_PTR_CELL(Gfx) g_gfx_bg_zbuf_scratch_addr;
extern s32 k_gameover_blood_lookat_vecs[];
typedef void (*k_gameover_blood_phase_tbl_PcFn)();
extern RE2_FPTR_CELL(k_gameover_blood_phase_tbl_PcFn) k_gameover_blood_phase_tbl[];
extern u8 g_gameover_banner_tex_loaded;
extern RE2_PTR_CELL(void) g_snd_sfx_id_table_wpn_ptr;
extern u8 k_gameover_death_sfx_leon;
extern u8 k_gameover_death_sfx_claire;
extern u8 k_gameover_death_sfx_hunk;
extern u8 k_gameover_death_sfx_tofu;
extern u8 k_gameover_death_sfx_ada;
extern u8 k_gameover_death_sfx_sherry;
extern u8 g_gameover_sfx_load_ctx;

extern void task_sleep(s32);
extern void rom_voice_play(s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void main_request_bg_layout_reset(void);
extern void fade_set_bg_clear_mode(s32, s32);
extern void fade_set_channel_rect(s32, s16, s32, u16 *);
extern void esp_kill_non_persistent(void);
extern void esp_kill_all(void);
extern void pad_rumble_add_large(s32, s32, s32);
extern void sndmgr_exec_bgm_cmd(u32);
extern u8 actor_same_facing_hemi(void *, Re2Actor *);
extern s32 gte_sqrt_u32(s32);
extern s32 gfx_get_video_mode_idx(void);
extern void task_exit(void);
extern void bgm_ctrl_stop_all_and_unload(void);
extern s32 gte_rcos(s32);
extern s32 gte_rsin(s32);
extern void prim_set_uv4_gt4(GameOverBloodQuad *, u16, u16, u16, u16, u16, u16, u16, u16);
extern void gte_read_sxy_packed(void *);
extern void gte_read_sxy3_packed(void *, void *, void *);
extern void prim_reset_rdp_cache(void);
extern u8 actor_rand_u8(void);
extern void sndmgr_queue_sfx_3d(u32, s32 *);
extern void esp_swizzle_blood_clut(u16 *, u16 *, s32);
extern void *prim_load_rom_tex(void *, void *, u16, s32);
extern u16 se_bank_push_group(u16, u16, u16);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern void camutil_set_lookat_matrix(s32 *, s32 *);
extern void fade_start_channel(s32, s32, s32, s32);
extern void gfx_cam_set_projection(s32);
extern void gte_rot_trans_pers(void *);
extern void gte_rot_trans_pers3(void *, void *, void *);
extern void gte_set_rot_matrix(void *);
extern void gte_set_trans_matrix(void *);
extern void main_queue_video_mode(s32);
extern void *prim_draw_poly_gt4_quad(void *, void *);
void gameover_dispatch_state(void);
void gameover_setup_kill_camera(void);
void gameover_setup_default_camera(void);
void gameover_cull_distant_enemies(void);
void gameover_setup_death_lights(void);
void gameover_reset_camera_cuts(void);
void gameover_update_orbit_camera(void);
void gameover_init_blood_mesh(void);
void gameover_render_blood_overlay(void);
void gameover_build_banner_grid(void);
void gameover_build_splatter_grids(void);
void gameover_draw_blood_splatters(void);
void gameover_load_banner_texture(void);
void gameover_load_death_sfx(s32 sfx_bank_ofs);

void gameover_main(void) {
    ((GameOverWork *)g_gameover_work)->state_idx = 0;
    ((GameOverWork *)g_gameover_work)->timer = 0;
    g_gameover_killer_id = RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, Re2Actor)->id;
    if (((Re2GameState *)g_game_state)->status_flg & GAMEOVER_EVT_HAS_PARTNER) {
        if (RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->routine.bytes.routine_0 == RE2_ROUTINE_DEAD) {
            if (RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->id & 4) {
                g_gameover_killer_id = GAMEOVER_CHAR_SHERRY;
            } else {
                g_gameover_killer_id = GAMEOVER_CHAR_ADA;
            }
        }
    } else {
        g_gameover_killer_id = ((Re2GameState *)g_game_state)->player_char_id;
    }
    if ((((((Re2GameState *)g_game_state)->opt_flags & GAMEOVER_FX_ENV_MASK) >> 3) == 0) || (g_gameover_killer_id == GAMEOVER_CHAR_SHERRY)) {
        ((Re2GameState *)g_game_state)->sys_flags &= ~GAMEOVER_FLAG_KILL_CAM;
    }
    while (1) {
        gameover_dispatch_state();
        task_sleep(1);
    }
}

void gameover_dispatch_state(void) {
    RE2_FPTR_GET(k_gameover_state_tbl[g_gameover_state_idx], k_gameover_state_tbl_PcFn)();
}

void gameover_state_init(void) {
    s8 idx = GAMEOVER_KILLER_TBL_LAST_IDX;

    ((Re2GameOverWork *)g_gameover_work)->fade_alpha = GAMEOVER_FADE_INIT_ALPHA;
    ((Re2GameOverWork *)g_gameover_work)->cam_y_speed = 0;
    ((Re2GameOverWork *)g_gameover_work)->timer = 0;
    ((Re2GameOverWork *)g_gameover_work)->blink_cnt = 0;
    ((Re2GameOverWork *)g_gameover_work)->cam_y_accel = 0;
    ((Re2GameOverWork *)g_gameover_work)->sfx_loaded = 0;
    if (((Re2GameState *)g_game_state)->sys_flags & GAMEOVER_FLAG_KILL_CAM) {
        u8 c = RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, Re2Actor)->id;
        if (c == EM_ID_BIRKIN_G4 && !(RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, Re2Actor)->status_flags & 1)) {
            idx = GAMEOVER_KILLER_G4_ALT_IDX;
        } else if (c < EM_ID_CERBERUS) {
            idx = 1;
        } else {
            if (c == EM_ID_IVY_PURPLE) {
                c = EM_ID_IVY;
            }
            while (k_gameover_killer_em_ids[idx] != c && idx > 0) {
                idx--;
            }
        }
        ((Re2GameOverWork *)g_gameover_work)->kill_delay = k_gameover_kill_delay_tbl[idx];
    }
    ((Re2GameState *)g_game_state)->scenario_flags |= GAMEOVER_SCENARIO_FLAG_DYING;
    ((Re2GameState *)g_game_state)->status_flg |= GAMEOVER_EVT_DEATH_LOCK;
    if (((Re2GameState *)g_game_state)->sys_flags & 4) {
        RE2_PTR_SET(g_bgm_stage_voice_table_ptr, void, &k_gameover_voice_id_table);
        rom_voice_play(1, 0);
        ((Re2GameState *)g_game_state)->status_flg |= GAMEOVER_EVT_VOICE_PLAYING;
        pad_rumble_add_small(5, 5);
        pad_rumble_add_small(5, GAMEOVER_RUMBLE_VOICE_DELAY_2);
        pad_rumble_add_small(GAMEOVER_RUMBLE_VOICE_DUR_3, GAMEOVER_RUMBLE_VOICE_DELAY_3);
        pad_rumble_add_ramp(GAMEOVER_RUMBLE_RAMP_DUR, GAMEOVER_RUMBLE_RAMP_START, GAMEOVER_RUMBLE_RAMP_PEAK, 5);
    } else {
        ((Re2GameState *)g_game_state)->status_flg &= ~GAMEOVER_EVT_CLEAR_MASK;
    }
    ((Re2GameOverWork *)g_gameover_work)->state_idx += 2;
}

void gameover_state_delay(void) {
    if (--((GameOverWork *)g_gameover_work)->kill_delay < 0) {
        ((GameOverWork *)g_gameover_work)->state_idx++;
    }
}

void gameover_state_fade_and_setup(void) {
    u32 i;

    if (((GameOverWork *)g_gameover_work)->fade_alpha < GAMEOVER_FADE_ALPHA_MAX_U) {
        ((GameOverWork *)g_gameover_work)->timer += ((GameOverWork *)g_gameover_work)->cam_y_speed;
        if (((Re2GameState *)g_game_state)->sys_flags & GAMEOVER_FLAG_KILL_CAM) {
            ((GameOverWork *)g_gameover_work)->cam_y_speed += GAMEOVER_FADE_ACCEL_KILL;
        } else {
            ((GameOverWork *)g_gameover_work)->cam_y_speed += 2;
        }
        if (++((GameOverWork *)g_gameover_work)->blink_cnt < 3U) {
            ((Re2GameState *)g_game_state)->scenario_flags |= GAMEOVER_SCENARIO_BLINK_SET_U;
        } else {
            ((GameOverWork *)g_gameover_work)->blink_cnt = 0;
            ((Re2GameState *)g_game_state)->scenario_flags ^= GAMEOVER_SCENARIO_BLINK_TOGGLE_U;
            sndmgr_exec_bgm_cmd(GAMEOVER_BGM_CMD_STOP_MAIN_U);
            sndmgr_exec_bgm_cmd(GAMEOVER_BGM_CMD_STOP_SUB1_U);
            sndmgr_exec_bgm_cmd(GAMEOVER_BGM_CMD_STOP_SUB2_U);
        }
        ((GameOverWork *)g_gameover_work)->fade_alpha += ((GameOverWork *)g_gameover_work)->timer;
        if (((GameOverWork *)g_gameover_work)->fade_alpha >= GAMEOVER_FADE_ALPHA_MAX_U) {
            ((GameOverWork *)g_gameover_work)->fade_alpha = S16_MAX_VAL;
            if (((Re2GameState *)g_game_state)->sys_flags & 4) {
                if (((Re2GameState *)g_game_state)->status_flg & GAMEOVER_EVT_VOICE_PLAYING) {
                    pad_rumble_add_large(1, GAMEOVER_RUMBLE_RAMP_PEAK, 0);
                    ((GameOverWork *)g_gameover_work)->timer = 1;
                    ((GameOverWork *)g_gameover_work)->cam_y_speed = 0;
                    ((GameOverWork *)g_gameover_work)->fade_alpha = GAMEOVER_FADE_ALPHA_HOLD;
                } else {
                    pad_rumble_add_ramp(GAMEOVER_RUMBLE_FADE_DUR, GAMEOVER_RUMBLE_RAMP_PEAK, GAMEOVER_RUMBLE_FADE_END, 0);
                }
            }
        }
        fade_start_channel(GAMEOVER_FADE_CH_ADD, 0, 7, 3);
        fade_set_channel_rect(0, ((GameOverWork *)g_gameover_work)->fade_alpha, HALFWORD_MASK, NULL);
        return;
    }

    ((GameOverWork *)g_gameover_work)->blink_cnt = 0;
    gameover_load_banner_texture();
    ((Re2GameState *)g_game_state)->sys_flags |= GAMEOVER_FLAG_OVERLAY_ACTIVE;
    fade_set_bg_clear_mode(4, 0);
    main_request_bg_layout_reset();
    task_sleep(1);
    if ((((Re2GameState *)g_game_state)->sys_flags & 4) || (((((Re2GameState *)g_game_state)->opt_flags & GAMEOVER_FX_ENV_MASK) >> 3) == 0)) {
        esp_kill_all();
    } else {
        esp_kill_non_persistent();
    }
    ((Re2GameState *)g_game_state)->pl_be_flag |= BE_FLAG_DAMAGEABLE;
    {
        u8 cnt = RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->count;
        for (i = 0; i < cnt; i++) {
            ((GameOverGameStateView *)g_game_state)->room_models[i].flags |= GAMEOVER_BE_FLAG_HIDDEN;
        }
    }
    if (RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, Re2Actor)->id == EM_ID_ALLIGATOR) {
        if (RE2_PTR_GET(((GameOverGameStateView *)g_game_state)->room_models[1].model_data, void) != &k_gte_identity_mtx) {
            ((GameOverGameStateView *)g_game_state)->room_models[1].flags &= ~GAMEOVER_BE_FLAG_HIDDEN;
        }
    }
    if (((Re2GameState *)g_game_state)->sys_flags & GAMEOVER_FLAG_KILL_CAM) {
        gameover_setup_kill_camera();
    } else {
        gameover_setup_default_camera();
    }
    task_sleep(1);
    ((GameOverWork *)g_gameover_work)->timer = 0;
    ((GameOverWork *)g_gameover_work)->state_idx += (((Re2GameState *)g_game_state)->sys_flags & GAMEOVER_FLAG_KILL_CAM) ? 1 : 2;
    ((Re2GameState *)g_game_state)->scenario_flags &= GAMEOVER_SCENARIO_BLINK_CLEAR;
    if (!(((GameOverWork *)g_gameover_work)->blink_cnt & 1)) {
        ((Re2GameState *)g_game_state)->scenario_flags |= GAMEOVER_SCENARIO_FLAG_EVEN_U;
    } else {
        ((Re2GameState *)g_game_state)->scenario_flags |= S32_SIGN_BIT_U;
    }
    fade_start_channel(GAMEOVER_FADE_CH_ADD, -GAMEOVER_FADE_REVEAL_SPEED, 7, 3);
}

void gameover_setup_kill_camera(void) {
    s8 idx = GAMEOVER_KILLER_TBL_LAST_IDX;
    u8 c;
    GameOverCamCut *cd;
    Re2Matrix *m;

    ((GameOverWork *)g_gameover_work)->timer = 0;
    ((GameOverWork *)g_gameover_work)->orbit_ang_step.u = 0;
    c = RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, Re2Actor)->id;
    if (c == EM_ID_BIRKIN_G4 && !(RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, Re2Actor)->status_flags & 1)) {
        c = EM_ID_BIRKIN_G3;
    }
    if (c == EM_ID_IVY_PURPLE) {
        c = EM_ID_IVY;
    }
    while (k_gameover_killer_em_ids[idx] != c && idx > 0) {
        idx--;
    }
    cd = &k_gameover_kill_cam_cuts[idx];
    RE2_PTR_SET(((GameOverWork *)g_gameover_work)->cam_cut, GameOverCamCut, cd);
    ((GameOverWork *)g_gameover_work)->orbit_radius = cd->init_radius;
    ((GameOverWork *)g_gameover_work)->orbit_rad_step = cd->rad_step;
    ((GameOverWork *)g_gameover_work)->orbit_angle.u = ((Re2GameState *)g_game_state)->pl_rot_y & ANGLE_MASK;
    if (actor_same_facing_hemi(&g_player_actor, RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, Re2Actor))) {
        ((GameOverWork *)g_gameover_work)->orbit_angle.u += cd->front_ang_ofs;
        ((GameOverWork *)g_gameover_work)->orbit_ang_step.u = cd->front_ang_step;
    } else {
        ((GameOverWork *)g_gameover_work)->orbit_angle.u += cd->back_ang_ofs;
        ((GameOverWork *)g_gameover_work)->orbit_ang_step.u = cd->back_ang_step;
    }
    switch (cd->target_type) {
    case GAMEOVER_CAM_TARGET_PLAYER:
        if (!(((GameOverWork *)g_gameover_work)->blink_cnt & 1)) {
            m = (Re2Matrix *)RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork)[cd->target_part_idx].world_mtx;
        } else {
            m = (Re2Matrix *)RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->parts, Re2PartsWork)[cd->target_part_idx].world_mtx;
        }
        break;
    case GAMEOVER_CAM_TARGET_KILLER:
        m = (Re2Matrix *)RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, Re2Actor)->parts, Re2PartsWork)[cd->target_part_idx].world_mtx;
        break;
    }
    {
        GameOverCamWork *cam = &((GameOverWork *)g_gameover_work)->cam;
        cam->eye_y = m->t[1] + cd->eye_y_ofs;
        ((GameOverWork *)g_gameover_work)->cam_y_speed = cd->y_speed;
        ((GameOverWork *)g_gameover_work)->cam_y_accel.s = 0;
        cam->at_x.w = m->t[0];
        cam->at_z.w = m->t[2];
        cam->at_y.w = m->t[1] - GAMEOVER_CAM_AT_Y_OFS;
    }
    gameover_reset_camera_cuts();
    gameover_cull_distant_enemies();
    gameover_setup_death_lights();
    gameover_update_orbit_camera();
}

void gameover_setup_default_camera(void) {
    Re2Matrix *mat;
    s32 *cam_words;
    s32 rot;

    ((GameOverWork *)g_gameover_work)->orbit_radius = GAMEOVER_DEFAULT_ORBIT_RADIUS;
    ((GameOverWork *)g_gameover_work)->timer = 0;
    ((GameOverWork *)g_gameover_work)->orbit_rad_step = 0;
    ((GameOverWork *)g_gameover_work)->cam_y_speed = 8;
    ((GameOverWork *)g_gameover_work)->cam_y_accel.s = 1;
    ((GameOverWork *)g_gameover_work)->orbit_ang_step.s = GAMEOVER_DEFAULT_ORBIT_ANG_STEP;
    rot = ((Re2GameState *)g_game_state)->pl_rot_y;
    mat = (Re2Matrix *)(RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, u8) + GAMEOVER_PART_MTX_OFS);
    RE2_PTR_SET(((GameOverWork *)g_gameover_work)->cam_cut, GameOverCamCut, k_gameover_kill_cam_cuts);
    ((GameOverWork *)g_gameover_work)->orbit_angle.u = (u16)rot;
    cam_words = &((GameOverWork *)g_gameover_work)->cam.hdr;
    cam_words[2] = mat->t[1] - GAMEOVER_DEFAULT_EYE_Y_OFS;
    cam_words[4] = mat->t[0];
    cam_words[6] = mat->t[2];
    cam_words[5] = mat->t[1] - GAMEOVER_CAM_AT_Y_OFS;
    gameover_reset_camera_cuts();
    gameover_cull_distant_enemies();
    gameover_setup_death_lights();
    gameover_update_orbit_camera();
}

void gameover_cull_distant_enemies(void) {
    RE2_PTR_CELL(Re2Actor) *p;
    Re2Actor *w;

    if ((((Re2GameState *)g_game_state)->sys_flags & 4) || (((u32)(((Re2GameState *)g_game_state)->opt_flags & GAMEOVER_FX_ENV_MASK) >> 3) == 0) || g_gameover_killer_id == GAMEOVER_CHAR_SHERRY) {
        for (p = g_player_pos.enemies; p != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(Re2Actor)); p++) {
            w = RE2_PTR_GET(*p, Re2Actor);
            if (w->be_flg & BE_FLAG_ALIVE) {
                w->be_flg |= GAMEOVER_BE_FLAG_HIDDEN;
            }
        }
        ((Re2GameState *)g_game_state)->pl_be_flag |= GAMEOVER_BE_FLAG_HIDDEN;
    } else {
        for (p = g_player_pos.enemies; p != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(Re2Actor)); p++) {
            w = RE2_PTR_GET(*p, Re2Actor);
            if (w->be_flg & BE_FLAG_ALIVE) {
                if (w->status_flags & GAMEOVER_ENEMY_STATUS_CULL_MASK) {
                    w->be_flg |= GAMEOVER_BE_FLAG_HIDDEN;
                } else if (!(((Re2GameOverWork *)g_gameover_work)->blink_cnt & 1)) {
                    s32 dx = g_player_pos.pos_x - w->pos_x.w;
                    s32 dz = g_player_pos.pos_z - w->pos_z.w;
                    if (gte_sqrt_u32(dx * dx + dz * dz) >= GAMEOVER_ENEMY_CULL_DIST) {
                        if (w->id != EM_ID_ROACH) {
                            w->be_flg |= GAMEOVER_BE_FLAG_HIDDEN;
                        }
                    } else {
                        w->be_flg |= BE_FLAG_DAMAGEABLE;
                    }
                } else {
                    s32 dx = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->pos_x.w - w->pos_x.w;
                    s32 dz = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->pos_z.w - w->pos_z.w;
                    if (gte_sqrt_u32(dx * dx + dz * dz) >= GAMEOVER_ENEMY_CULL_DIST) {
                        if (w->id != EM_ID_ROACH) {
                            w->be_flg |= GAMEOVER_BE_FLAG_HIDDEN;
                        }
                    } else {
                        w->be_flg |= BE_FLAG_DAMAGEABLE;
                    }
                }
            }
        }
        if (!(((Re2GameOverWork *)g_gameover_work)->blink_cnt & 1)) {
            *RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, u32) &= ~GAMEOVER_BE_FLAG_HIDDEN;
            *RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, u32) |= BE_FLAG_DAMAGEABLE;
        } else {
            *RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->target_actor, u32) &= ~GAMEOVER_BE_FLAG_HIDDEN;
            *RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->target_actor, u32) |= BE_FLAG_DAMAGEABLE;
            ((Re2GameState *)g_game_state)->pl_be_flag |= GAMEOVER_BE_FLAG_HIDDEN;
            RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->be_flg &= ~GAMEOVER_BE_FLAG_HIDDEN;
        }
    }
}

void gameover_setup_death_lights(void) {
    GameOverCamWork *d = &g_gameover_cam_origin;
    GameOverLightCut *p;
    Re2Matrix *m;

    p = &RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, GameOverLightCut)[((Re2GameState *)g_game_state)->cam_id];
    m = (Re2Matrix *)RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork)->world_mtx;
    p->light2_x = d->at_x.u.lo + GAMEOVER_LIGHT2_OFS_XZ;
    p->light2_y = d->at_y.u.lo + GAMEOVER_LIGHT2_OFS_Y;
    p->light2_z = d->at_z.u.lo + GAMEOVER_LIGHT2_OFS_XZ;
    p->light2_r = GAMEOVER_LIGHT2_RGB_INIT;
    p->light2_g = GAMEOVER_LIGHT2_RGB_INIT;
    p->light2_b = GAMEOVER_LIGHT2_RGB_INIT;
    p->light2_range.s = GAMEOVER_LIGHT2_RANGE_INIT;
    p->light0_x = RE2_U32_LO16(&m->t[0]);
    p->light0_y = RE2_U32_LO16(&m->t[1]) - GAMEOVER_LIGHT0_OFS_Y;
    p->light0_z = RE2_U32_LO16(&m->t[2]);
    p->light0_r = GAMEOVER_LIGHT0_RGB_INIT;
    p->light0_g = GAMEOVER_LIGHT0_RGB_INIT;
    p->light0_b = GAMEOVER_LIGHT0_RGB_INIT;
    p->light0_range.s = GAMEOVER_LIGHT0_RANGE_INIT;
    p->header[1] = 0;
    p->light1_r = 0;
    p->light1_g = 0;
    p->light1_b = 0;
}

void gameover_reset_camera_cuts(void) {
    GameOverCutTable *p;
    s16 i;

    p = &k_gameover_default_cam_cut;
    for (i = 0; i < 4; i++) {
        p->arr[i].a = 0;
        p->arr[i].b = 0;
    }
    ((Re2GameState *)g_game_state)->room_light_ptr = (s32)RE2_PTR_ADDR(p);
}

void gameover_state_camera_pan(void) {
    if (((GameOverWork *)g_gameover_work)->sfx_loaded == 0) {
        gameover_load_death_sfx(GAMEOVER_DEATH_SFX_BANK_OFS);
        ((GameOverWork *)g_gameover_work)->sfx_loaded = 1;
    }
    gameover_update_orbit_camera();
    ((GameOverWork *)g_gameover_work)->timer++;
    if (((GameOverWork *)g_gameover_work)->timer > RE2_PTR_GET(((GameOverWork *)g_gameover_work)->cam_cut, GameOverCamCut)->pan_duration) {
        ((GameOverWork *)g_gameover_work)->orbit_rad_step = 0;
        ((GameOverWork *)g_gameover_work)->orbit_ang_step.s = 0;
        ((GameOverWork *)g_gameover_work)->cam_y_speed = 0;
        ((GameOverWork *)g_gameover_work)->timer = 0;
        ((GameOverWork *)g_gameover_work)->state_idx++;
    }
}

void gameover_state_blood_banner(void) {
    GameOverLightCut *s0 = &RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, GameOverLightCut)[((Re2GameState *)g_game_state)->cam_id];

    if (((Re2GameState *)g_game_state)->sys_flags & GAMEOVER_FLAG_KILL_CAM) {
        u16 t = ((GameOverWork *)g_gameover_work)->timer;
        if ((u32)(t - 6) < 4U) {
            s0->light2_r = BYTE_MASK;
            s0->light2_g = 0;
            s0->light2_b = 0;
            s0->light2_range.u = GAMEOVER_LIGHT2_FLASH_RANGE;
        } else if ((u16)(t - GAMEOVER_LIGHT2_FLASH_END_FRM) < GAMEOVER_LIGHT2_FADE_FRAMES_U) {
            s0->light2_r -= GAMEOVER_LIGHT2_FADE_R_STEP;
            s0->light2_g += GAMEOVER_LIGHT2_FADE_GB_STEP;
            s0->light2_b += GAMEOVER_LIGHT2_FADE_GB_STEP;
            s0->light2_range.u -= GAMEOVER_LIGHT2_FLASH_STEP;
        }
    }
    if (((GameOverWork *)g_gameover_work)->timer == 0) {
        if ((((Re2GameState *)g_game_state)->sys_flags & GAMEOVER_FLAG_KILL_CAM) && ((GameOverWork *)g_gameover_work)->sfx_loaded == 0) {
            gameover_load_death_sfx(GAMEOVER_DEATH_SFX_BANK_OFS);
            ((GameOverWork *)g_gameover_work)->sfx_loaded = 1;
        }
        gameover_init_blood_mesh();
    }
    g_gameover_saved_video_mode = gfx_get_video_mode_idx();
    main_queue_video_mode(0);
    gameover_render_blood_overlay();
    gameover_update_orbit_camera();
    if (++((GameOverWork *)g_gameover_work)->timer == GAMEOVER_BANNER_DURATION_FRAMES) {
        ((GameOverWork *)g_gameover_work)->cam_y_speed = GAMEOVER_BANNER_END_CAM_Y_SPD;
        ((GameOverWork *)g_gameover_work)->cam_y_accel.s = 2;
        ((GameOverWork *)g_gameover_work)->orbit_ang_step.s = GAMEOVER_DEFAULT_ORBIT_ANG_STEP;
        ((GameOverWork *)g_gameover_work)->timer = 0;
        ((GameOverWork *)g_gameover_work)->state_idx++;
    }
    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->mesh_ready_flag = 1;
    s0->light0_r = GAMEOVER_LIGHT0_RGB_DIM;
    s0->light0_g = GAMEOVER_LIGHT0_RGB_DIM;
    s0->light0_b = GAMEOVER_LIGHT0_RGB_DIM;
}

void gameover_state_fade_out(void) {
    GameOverLightCut *p;
    Re2RdtHeader *q;
    s32 idx;
    u32 intensity;
    u32 off = GAMEOVER_GSTATE_HI_OFS;
    idx = ((Re2GameState *)g_game_state)->cam_id;
    q = RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader);
    p = &RE2_PTR_GET(q->light_cuts, GameOverLightCut)[idx];
    gameover_render_blood_overlay();
    gameover_update_orbit_camera();
    if (++((GameOverWork *)g_gameover_work)->timer == GAMEOVER_FADEOUT_START_FRAME) {
        fade_start_channel(GAMEOVER_FADE_CH_SUB, GAMEOVER_FADEOUT_SPEED, 7, 3);
    }
    if (((GameOverWork *)g_gameover_work)->timer >= GAMEOVER_FADEOUT_END_FRAME) {
        ((GameOverWork *)g_gameover_work)->state_idx += 1;
    }
    intensity = p->light0_range.u;
    p->light0_r -= (p->light0_r != 0);
    p->light0_g -= (p->light0_g != 0);
    p->light0_b -= (p->light0_b != 0);
    if (intensity >= GAMEOVER_LIGHT_FADE_MIN_U) {
        intensity -= GAMEOVER_LIGHT_FADE_STEP;
    }
    p->light0_range.u = intensity;
    if ((RE2_PTR_ADDR(p) << 1) & 1U) {
        u32 d0 = p->header[0], d1 = p->header[1], d2 = p->header[2];
        off = p->header[3];
        p->header[0] = d0 + d1 + d2 + off;
    }
}

void gameover_state_exit(void) {
    g_gameover_state_idx = 0;
    ((Re2GameState *)g_game_state)->sys_flags &= ~GAMEOVER_FLAG_KILL_CAM;
    ((Re2GameState *)g_game_state)->sys_flags &= ~GAMEOVER_FLAG_OVERLAY_ACTIVE;
    ((Re2GameState *)g_game_state)->sys_flags &= ~GAMEOVER_FLAG_IN_GAME;
    main_queue_video_mode(g_gameover_saved_video_mode);
    bgm_ctrl_stop_all_and_unload();
    task_exit();
}

void gameover_update_orbit_camera(void) {
    GameOverWork *w = (GameOverWork *)g_gameover_work;
    GameOverCamCut *cd = RE2_PTR_GET(w->cam_cut, GameOverCamCut);
    GameOverCamWork *cam = &w->cam;
    Re2Matrix *m;
    s32 y;

    w->orbit_radius -= w->orbit_rad_step;
    switch (cd->target_type) {
    case GAMEOVER_CAM_TARGET_PLAYER:
        if (!(w->blink_cnt & 1)) {
            m = (Re2Matrix *)RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork)[cd->target_part_idx].world_mtx;
        } else {
            m = (Re2Matrix *)RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->parts, Re2PartsWork)[cd->target_part_idx].world_mtx;
        }
        break;
    case GAMEOVER_CAM_TARGET_KILLER:
        m = (Re2Matrix *)RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, Re2Actor)->parts, Re2PartsWork)[cd->target_part_idx].world_mtx;
        break;
    }
    cam->eye_y -= w->cam_y_speed;
    w->cam_y_speed += w->cam_y_accel.u;
    cam->eye_x = m->t[0] + ((w->orbit_radius * gte_rcos(w->orbit_angle.s)) >> FX_SHIFT);
    cam->eye_z = m->t[2] - ((w->orbit_radius * gte_rsin(w->orbit_angle.s)) >> FX_SHIFT);
    w->orbit_angle.s = (w->orbit_angle.s - w->orbit_ang_step.u) & ANGLE_MASK;
    cam->at_x.w += (m->t[0] - cam->at_x.w) / GAMEOVER_CAM_SMOOTH_DIV;
    cam->at_z.w += (m->t[2] - cam->at_z.w) / GAMEOVER_CAM_SMOOTH_DIV;
    y = cam->at_y.w + GAMEOVER_CAM_AT_Y_OFS;
    cam->at_y.w += (m->t[1] - y) / 5;
    camutil_set_lookat_matrix(&cam->eye_x, &cam->at_x.w);
    gfx_cam_set_projection(GAMEOVER_CAM_PROJ_DIST);
    gte_set_rot_matrix(&g_cam_view_mtx);
    gte_set_trans_matrix(&g_cam_view_mtx);
}

void gameover_init_blood_mesh(void) {
    g_vram_tex_page_id = GAMEOVER_BLOOD_VRAM_TPAGE;
    RE2_PTR_SET(g_gameover_blood_mesh_ptr, void, RE2_PTR_GET(g_arena_asset_work_buf, u8) + GAMEOVER_BLOOD_MESH_WORK_OFS);
    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->phase.s = 0;
    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_frame = 0;
    gameover_build_banner_grid();
    gameover_build_splatter_grids();
}

void gameover_render_blood_overlay(void) {
    Gfx *g;

    RE2_PTR_SET(g_gameover_gfx_cursor, Gfx, RE2_PTR_GET(g_gfx_bg_zbuf_scratch_addr, Gfx));
    camutil_set_lookat_matrix(&k_gameover_blood_lookat_vecs[0], &k_gameover_blood_lookat_vecs[3]);
    gfx_cam_set_projection(GAMEOVER_CAM_PROJ_DIST);
    gte_set_rot_matrix(&g_cam_view_mtx);
    gte_set_trans_matrix(&g_cam_view_mtx);
    if (((Re2GameState *)g_game_state)->sys_flags & GAMEOVER_FLAG_KILL_CAM) {
        gameover_draw_blood_splatters();
    }
    RE2_FPTR_GET(k_gameover_blood_phase_tbl[*RE2_PTR_GET(g_gameover_blood_mesh_ptr, u16)], k_gameover_blood_phase_tbl_PcFn)();
    g = RE2_PTR_POSTINC(g_gameover_gfx_cursor, Gfx);
    g->hi = GAMEOVER_DL_END_HI;
    g->lo = 0;
    g = RE2_PTR_POSTINC(((GameOverGameStateView *)g_game_state)->dl_cursor, Gfx);
    g->hi = GAMEOVER_DL_CALL_HI;
    g->lo = RE2_PTR_ADDR(RE2_PTR_GET(g_gfx_bg_zbuf_scratch_addr, Gfx));
}

void gameover_build_banner_grid(void) {
    s16 j, i, k;
    u16 u, v;
    u16 w, h;
    GameOverBloodQuad *p;
    s16 dx, dy;

    for (i = 0; i < 2; i++) {
        v = 0;
        p = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->banner_elems[i];
        for (j = 0; j < GAMEOVER_GRID_VERTS; j++) {
            u = 0;
            k = 0;
            while (k < GAMEOVER_GRID_VERTS) {
                if (i != 0) {
                    s16 z;
                    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[k][j].vx = k * GAMEOVER_BANNER_CELL_W;
                    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[k][j].vz = j * GAMEOVER_BANNER_CELL_Z;
                    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[k][j].vz += gte_rcos(k << 12) >> 9;
                    z = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[k][j].vz;
                    dx = GAMEOVER_BANNER_CENTER_X - k * GAMEOVER_BANNER_CELL_W;
                    dy = GAMEOVER_BANNER_CENTER_Z - z;
                    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[k][j].vy = GAMEOVER_BANNER_INIT_Y;
                    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->dist[k][j] = gte_sqrt_u32(dx * dx + dy * dy);
                }
                if (j != GAMEOVER_GRID_QUADS && k != GAMEOVER_GRID_QUADS) {
                    p->blend_mode = GAMEOVER_BLOOD_BLEND_BANNER;
                    p->clut = 0;
                    RE2_PTR_SET(p->tex_info, s32, g_gameover_banner_tex_info);
                    p->hdr.color_code = GAMEOVER_BANNER_COLOR_INIT;
                    if (k == GAMEOVER_GRID_LAST_QUAD) {
                        w = GAMEOVER_BANNER_TILE_W_LAST;
                    } else {
                        w = GAMEOVER_BANNER_TILE_W;
                    }
                    if (j == GAMEOVER_GRID_LAST_QUAD) {
                        h = 3;
                    } else {
                        h = 4;
                    }
                    prim_set_uv4_gt4(p, u, v, (u16)(w + u), v, u, (u16)(h + v), (u16)(w + u), (u16)(h + v));
                    p++;
                    u += GAMEOVER_BANNER_TILE_W;
                }
                k++;
            }
            v += 4;
        }
    }
    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt = 0;
    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->mesh_ready_flag = 0;
    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_speed = GAMEOVER_DROP_SPEED_INIT;
    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_tick = 1;
    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->appear_delay = (((Re2GameState *)g_game_state)->sys_flags & GAMEOVER_FLAG_KILL_CAM) ? GAMEOVER_APPEAR_DELAY_KILL : GAMEOVER_APPEAR_DELAY_DEFAULT;
}

void gameover_build_splatter_grids(void) {
    s16 i, j, k, l;
    u16 u, v;
    u16 w, h;
    GameOverBloodQuad *p;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            v = GAMEOVER_SPLATTER_TEX_V_START;
            p = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_elems[i][j];
            for (k = 0; k < GAMEOVER_GRID_QUADS; k++) {
                u = 0;
                for (l = 0; l < 8; l++) {
                    p->blend_mode = GAMEOVER_BLOOD_BLEND_SPLATTER;
                    RE2_PTR_SET(p->tex_info, s32, g_gameover_banner_tex_info);
                    p->clut = 0;
                    p->hdr.color_code = RE2_BE4(2);
                    if (l == 7) {
                        w = GAMEOVER_SPLATTER_TILE_W_LAST;
                    } else {
                        w = GAMEOVER_SPLATTER_TILE_W;
                    }
                    if (k == GAMEOVER_GRID_LAST_QUAD) {
                        h = 7;
                    } else {
                        h = 8;
                    }
                    prim_set_uv4_gt4(p, u, v, (u16)(w + u), v, u, (u16)(h + v), (u16)(w + u), (u16)(h + v));
                    p++;
                    u += GAMEOVER_SPLATTER_TILE_W;
                }
                v += 8;
            }
        }
    }
}

void gameover_blood_phase_appear(void) {
    Re2SVec v0, v1, v2, v3;
    s16 i, j;
    GameOverBloodQuad *p;
    s16 t, c;

    prim_reset_rdp_cache();
    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt++;
    if (RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt >= RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->appear_delay) {
        for (i = 0; i < GAMEOVER_GRID_VERTS; i++) {
            j = 0;
            while (j < GAMEOVER_GRID_VERTS) {
                if (RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_speed != 0) {
                    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[j][i].vy += RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_speed;
                }
                j++;
            }
        }
        if (--RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_tick == 0) {
            switch (RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_speed) {
            case GAMEOVER_DROP_SPEED_FAST:
                RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_tick = 3;
                break;
            case GAMEOVER_DROP_SPEED_MED:
                RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_tick = 5;
                break;
            case GAMEOVER_DROP_SPEED_SLOW:
                RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_tick = 8;
                break;
            default:
                RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_tick = 1;
                break;
            }
            RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_speed -= (RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->drop_speed != 0);
        }
        p = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->banner_elems[0];
        for (i = 0; i < GAMEOVER_GRID_QUADS; i++) {
            for (j = 0; j < GAMEOVER_GRID_QUADS; j++) {
                v0 = (*(RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv + j))[i];
                v1 = (&(*(RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv + j))[i])[17];
                v2 = (*(RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv + j))[i + 1];
                v3 = (*(RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv + j + 1))[i + 1];
                gte_rot_trans_pers3(&v0, &v1, &v2);
                t = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt - RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->appear_delay;
                gte_read_sxy3_packed(p->xy0, p->xy1, p->xy2);
                RE2_LE_SWAP_XY_PAIR(p->xy0); RE2_LE_SWAP_XY_PAIR(p->xy1); RE2_LE_SWAP_XY_PAIR(p->xy2);
                gte_rot_trans_pers(&v3);
                gte_read_sxy_packed(p->xy3);
                RE2_LE_SWAP_XY_PAIR(p->xy3);
                v0.vz += (t * i) >> 1;
                v1.vz += (t * i) >> 1;
                v2.vz += (t * (i + 1)) >> 1;
                v3.vz += (t * (i + 1)) >> 1;
                c = (BYTE_MASK - RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->dist[j][i]) / GAMEOVER_APPEAR_DIST_DIV;
                c += p->hdr.b.alpha;
                if (c >= GAMEOVER_APPEAR_ALPHA_CAP) {
                    c = GAMEOVER_APPEAR_ALPHA_MAX;
                }
                p->hdr.b.alpha = c;
                RE2_PTR_SET(g_gameover_gfx_cursor, Gfx, prim_draw_poly_gt4_quad(RE2_PTR_GET(g_gameover_gfx_cursor, Gfx), p));
                p++;
            }
        }
        if (RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt > RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->appear_delay + GAMEOVER_APPEAR_PHASE_FRAMES) {
            RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt = 0;
            RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->phase.u++;
        }
    }
}

void gameover_blood_phase_drip(void) {
    Re2SVec v0, v1, v2, v3;
    GameOverBloodQuad *poly;
    s16 i, j, k;

    prim_reset_rdp_cache();
    poly = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->banner_elems[0];

    for (i = 0; i < GAMEOVER_GRID_VERTS; i++) {
        j = 0;
        while (j < GAMEOVER_GRID_VERTS) {
            if (i == GAMEOVER_GRID_LAST_QUAD && (j & 1)) {
                RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[j][i].vz += actor_rand_u8() & 1;
            }
            if (i == GAMEOVER_DRIP_MID_ROW && !(j & 1)) {
                if (RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt & 1) {
                    for (k = i; k < GAMEOVER_GRID_VERTS; k++) {
                        RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[j][k].vz += actor_rand_u8() & 1;
                    }
                }
            }
            j++;
        }
    }

    for (i = 0; i < GAMEOVER_GRID_QUADS; i++) {
        for (j = 0; j < GAMEOVER_GRID_QUADS; j++) {
            v0 = (&RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[j][i])[0];
            v1 = (&RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[j][i])[17];
            v2 = (&RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[j][1])[i];
            v3 = (&RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[j][18])[i];
            gte_rot_trans_pers3(&v0, &v1, &v2);
            gte_read_sxy3_packed(poly->xy0, poly->xy1, poly->xy2);
            RE2_LE_SWAP_XY_PAIR(poly->xy0); RE2_LE_SWAP_XY_PAIR(poly->xy1); RE2_LE_SWAP_XY_PAIR(poly->xy2);
            gte_rot_trans_pers(&v3);
            gte_read_sxy_packed(poly->xy3);
            RE2_LE_SWAP_XY_PAIR(poly->xy3);
            RE2_PTR_SET(g_gameover_gfx_cursor, Gfx, prim_draw_poly_gt4_quad(RE2_PTR_GET(g_gameover_gfx_cursor, Gfx), poly++));
        }
    }

    if (++RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt > GAMEOVER_DRIP_PHASE_FRAMES) {
        RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt = 0;
        RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->phase.s++;
    }
}

void gameover_blood_phase_ripple(void) {
    Re2SVec v0;
    Re2SVec v1;
    Re2SVec v2;
    Re2SVec v3;
    s16 x, y;
    GameOverBloodQuad *p;
    s32 c;
    u8 out_c;

    prim_reset_rdp_cache();
    for (x = 0; x < GAMEOVER_GRID_VERTS; x++) {
        for (y = 0; y < GAMEOVER_GRID_VERTS; y++) {
            s16 h;
            s32 s;
            s32 den;
            RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[y][x].vy = 0;
            h = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->dist[y][x];
            s = gte_rsin((h << 6) - (RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt << 7)) >> 6;
            den = (h * GAMEOVER_RIPPLE_HEIGHT_SCALE) / BYTE_MASK + GAMEOVER_RIPPLE_DEN_OFFSET;
            s = s * RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt;
            s = (s / den) + GAMEOVER_RIPPLE_BASE_Y;
            RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[y][x].vy += s;
        }
    }
    p = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->banner_elems[0];
    for (x = 0; x < GAMEOVER_GRID_QUADS; x++) {
        for (y = 0; y < GAMEOVER_GRID_QUADS; y++) {
            s32 v;
            v0 = (&RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[y][x])[0];
            v1 = (&RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[y][x])[17];
            v2 = (&RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[y][1])[x];
            v3 = (&RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv[y][18])[x];
            gte_rot_trans_pers3(&v0, &v1, &v2);
            gte_read_sxy3_packed(p->xy0, p->xy1, p->xy2);
            RE2_LE_SWAP_XY_PAIR(p->xy0); RE2_LE_SWAP_XY_PAIR(p->xy1); RE2_LE_SWAP_XY_PAIR(p->xy2);
            gte_rot_trans_pers(&v3);
            gte_read_sxy_packed(p->xy3);
            RE2_LE_SWAP_XY_PAIR(p->xy3);
            c = p->hdr.b.alpha;
            v = c - ((BYTE_MASK - RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->dist[y][x]) >> 5);
            if (v < GAMEOVER_RIPPLE_ALPHA_MIN) { out_c = GAMEOVER_RIPPLE_ALPHA_MIN; } else { out_c = v; }
            p->hdr.b.alpha = out_c;
            RE2_PTR_SET(g_gameover_gfx_cursor, Gfx, prim_draw_poly_gt4_quad(RE2_PTR_GET(g_gameover_gfx_cursor, Gfx), p));
            p++;
        }
    }
    if ((RE2_PTR_ADDR(p) << 1) & 1U) {
        u8 *raw = (u8 *)p;
        if (raw[0] & 1) {
            s32 t1 = raw[0];
            s32 t2 = raw[1];
            out_c = raw[2];
            raw[4] = (u8)((t1 ^ t2) + out_c);
        } else {
            c = raw[1];
            raw[5] = (u8)c;
        }
    }
    RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt++;
    if (RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt > GAMEOVER_RIPPLE_PHASE_FRAMES) {
        RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->frame_cnt = 0;
        RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->phase.u++;
    }
}

void gameover_blood_phase_hold(void) {
    u16 next_frame;
    GameOverBloodMeshBuf *hdr;

    hdr = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf);
    next_frame = hdr->frame_cnt + 1;
    hdr->frame_cnt = next_frame;
    if ((s16) next_frame >= GAMEOVER_HOLD_PHASE_FRAMES) {
        hdr->frame_cnt = 0U;
        hdr->phase.s = 0;
    }
}

void gameover_draw_blood_splatters(void) {
    Re2SVec v0, v1, v2, v3;
    s16 rem;
    s16 j, i, k;
    s16 y;
    GameOverBloodQuad *p;

    prim_reset_rdp_cache();
    rem = GAMEOVER_SPLATTER_TOTAL_FRAMES - RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_frame;
    if (rem == GAMEOVER_SPLATTER_TOTAL_FRAMES) {
        sndmgr_queue_sfx_3d(GAMEOVER_SFX_SPLATTER, NULL);
    }
    if (rem >= 0) {
        for (k = 0; k < 3; k++) {
            p = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_elems[k][0];
            for (i = 0; i < GAMEOVER_GRID_QUADS; i++) {
                for (j = 0; j < GAMEOVER_GRID_QUADS; j += 2) {
                    v0 = (*(RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv + j))[i];
                    v1 = (&(*(RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv + j))[i])[34];
                    v2 = (*(RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv + j))[i + 1];
                    v3 = (*(RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->sv + j + 2))[i + 1];

                    switch (k) {
                    case GAMEOVER_SPLATTER_WAVE_0:
                        if (RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_frame < 5) {
                            p->hdr.b.alpha = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_frame * GAMEOVER_SPLATTER_ALPHA_STEP;
                            y = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_frame * RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_frame * GAMEOVER_SPLATTER_W0_Y_ACCEL + GAMEOVER_SPLATTER_W0_Y_BASE;
                        } else {
                            p->hdr.b.alpha = GAMEOVER_SPLATTER_ALPHA_FULL;
                            y = GAMEOVER_SPLATTER_W0_Y_FINAL;
                        }
                        v0.vx += GAMEOVER_SPLATTER_W0_OFS_X;
                        v1.vx += GAMEOVER_SPLATTER_W0_OFS_X;
                        v2.vx += GAMEOVER_SPLATTER_W0_OFS_X;
                        v3.vx += GAMEOVER_SPLATTER_W0_OFS_X;
                        break;
                    case GAMEOVER_SPLATTER_WAVE_1:
                        {
                            s16 t = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_frame - 4;
                            if (t >= 0) {
                                if (t < 5) {
                                    p->hdr.b.alpha = t * GAMEOVER_SPLATTER_ALPHA_STEP;
                                    y = t * t * GAMEOVER_SPLATTER_W1_Y_ACCEL + GAMEOVER_SPLATTER_W1_Y_BASE;
                                } else {
                                    p->hdr.b.alpha = GAMEOVER_SPLATTER_ALPHA_FULL;
                                    y = GAMEOVER_SPLATTER_W1_Y_FINAL;
                                }
                                v0.vx += GAMEOVER_SPLATTER_W1_OFS_X;
                                v1.vx += GAMEOVER_SPLATTER_W1_OFS_X;
                                v2.vx += GAMEOVER_SPLATTER_W1_OFS_X;
                                v3.vx += GAMEOVER_SPLATTER_W1_OFS_X;
                                v0.vz -= GAMEOVER_SPLATTER_W1_OFS_Z;
                                v1.vz -= GAMEOVER_SPLATTER_W1_OFS_Z;
                                v2.vz -= GAMEOVER_SPLATTER_W1_OFS_Z;
                                v3.vz -= GAMEOVER_SPLATTER_W1_OFS_Z;
                            }
                        }
                        break;
                    case GAMEOVER_SPLATTER_WAVE_2:
                        {
                            s16 t = RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_frame - 9;
                            if (t >= 0) {
                                if (t < 3) {
                                    p->hdr.b.alpha = t * GAMEOVER_SPLATTER_ALPHA_STEP;
                                    y = t * t * GAMEOVER_SPLATTER_W2_Y_ACCEL + GAMEOVER_SPLATTER_W2_Y_BASE;
                                } else {
                                    p->hdr.b.alpha = GAMEOVER_SPLATTER_ALPHA_FULL;
                                    y = GAMEOVER_SPLATTER_W2_Y_FINAL;
                                }
                                v0.vx -= GAMEOVER_SPLATTER_W2_OFS_X;
                                v1.vx -= GAMEOVER_SPLATTER_W2_OFS_X;
                                v2.vx -= GAMEOVER_SPLATTER_W2_OFS_X;
                                v3.vx -= GAMEOVER_SPLATTER_W2_OFS_X;
                                v0.vz -= GAMEOVER_SPLATTER_W2_OFS_Z;
                                v1.vz -= GAMEOVER_SPLATTER_W2_OFS_Z;
                                v2.vz -= GAMEOVER_SPLATTER_W2_OFS_Z;
                                v3.vz -= GAMEOVER_SPLATTER_W2_OFS_Z;
                            }
                        }
                        break;
                    }

                    if (p->hdr.b.alpha != 0) {
                        v0.vy = y;
                        v1.vy = y;
                        v2.vy = y;
                        v3.vy = y;
                        v0.vz *= 2;
                        v1.vz *= 2;
                        v2.vz *= 2;
                        v3.vz *= 2;
                        if (RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_frame >= GAMEOVER_SPLATTER_DRIP_START_FRM) {
                            s32 s = FX_ONE + gte_rcos((k << 16) + (j << 6)) + gte_rcos((k * 7 + j) << 8);
                            s /= RE2_SCREEN_WIDTH;
                            s *= (RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_frame - GAMEOVER_SPLATTER_DRIP_BASE_FRM);
                            switch ((j >> 1) & 3) {
                            case GAMEOVER_DRIP_COL_EDGE_L:
                            case GAMEOVER_DRIP_COL_EDGE_R:
                                {
                                    s32 a = ((s * (i + 1)) / GAMEOVER_SPLATTER_DRIP_DIV) >> 4;
                                    s32 b = ((s * (i + 2)) / GAMEOVER_SPLATTER_DRIP_DIV) >> 4;
                                    v0.vz += a;
                                    v1.vz += a;
                                    v2.vz += b;
                                    v3.vz += b;
                                }
                                break;
                            case GAMEOVER_DRIP_COL_INNER_L:
                                {
                                    s32 a = (s * (i + 1)) / GAMEOVER_SPLATTER_DRIP_DIV;
                                    s32 b = (s * (i + 2)) / GAMEOVER_SPLATTER_DRIP_DIV;
                                    v0.vz += a >> 4;
                                    v1.vz += a >> 3;
                                    v2.vz += b >> 4;
                                    v3.vz += b >> 3;
                                }
                                break;
                            case GAMEOVER_DRIP_COL_INNER_R:
                                {
                                    s32 a = (s * (i + 1)) / GAMEOVER_SPLATTER_DRIP_DIV;
                                    s32 b = (s * (i + 2)) / GAMEOVER_SPLATTER_DRIP_DIV;
                                    v0.vz += a >> 3;
                                    v1.vz += a >> 4;
                                    v2.vz += b >> 3;
                                    v3.vz += b >> 4;
                                }
                                break;
                            }
                            if (i == GAMEOVER_GRID_LAST_QUAD) {
                                v2.vz += s >> 4;
                                v3.vz += s >> 4;
                            }
                        }
                        gte_rot_trans_pers3(&v0, &v1, &v2);
                        gte_read_sxy3_packed(p->xy0, p->xy1, p->xy2);
                        RE2_LE_SWAP_XY_PAIR(p->xy0); RE2_LE_SWAP_XY_PAIR(p->xy1); RE2_LE_SWAP_XY_PAIR(p->xy2);
                        gte_rot_trans_pers(&v3);
                        if (rem < GAMEOVER_SPLATTER_FADE_START_REM) {
                            p->hdr.b.alpha = rem * 6;
                            if (rem < GAMEOVER_SPLATTER_FADE_LATE_REM) {
                                RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->mesh_ready_flag = 1;
                                p->blend_mode = GAMEOVER_BLOOD_BLEND_BANNER;
                                p->hdr.b.alpha = rem * 3;
                            }
                        }
                        gte_read_sxy_packed(p->xy3);
                        RE2_LE_SWAP_XY_PAIR(p->xy3);
                        RE2_PTR_SET(g_gameover_gfx_cursor, Gfx, prim_draw_poly_gt4_quad(RE2_PTR_GET(g_gameover_gfx_cursor, Gfx), p));
                    }
                    p++;
                }
            }
        }
        RE2_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshBuf)->splatter_frame++;
    }
}

void gameover_load_banner_texture(void) {
    s32 clut_addr;

    if (!(((Re2GameState *)g_game_state)->sys_flags & GAMEOVER_FLAG_KILL_CAM) && (((Re2GameState *)g_game_state)->status_flg & GAMEOVER_EVT_HAS_PARTNER) && (RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], u8)[4] == RE2_ROUTINE_DEAD)) {
        g_gameover_banner_tex_loaded = 1;
    }
    prim_load_rom_tex(RE2_PTR_GET(g_arena_asset_work_buf, u8) + GAMEOVER_BANNER_TEX_WORK_OFS, g_gameover_banner_tex_info, GAMEOVER_ROM_ID_BANNER_TEX, 0);
    clut_addr = g_gameover_banner_tex_info[6] + GAMEOVER_CLUT_OFS;
    esp_swizzle_blood_clut(RE2_PTR(u16, clut_addr), RE2_PTR(u16, clut_addr), GAMEOVER_CLUT_ENTRIES);
    gameover_load_death_sfx(GAMEOVER_DEATH_SFX_BANK_OFS);
}

void gameover_load_death_sfx(s32 sfx_bank_ofs) {
    s32 id;

    switch (((Re2GameState *)g_game_state)->player_char_id) {
    case GAMEOVER_CHAR_CLAIRE:
    case GAMEOVER_CHAR_CLAIRE_ALT1:
    case GAMEOVER_CHAR_CLAIRE_ALT2:
    case GAMEOVER_CHAR_CLAIRE_ALT3:
    case GAMEOVER_CHAR_CLAIRE_ALT4:
        se_bank_push_group(GAMEOVER_SE_GRP_CLAIRE, 8, 1);
        RE2_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_claire);
        id = GAMEOVER_ROM_ID_SFX_CLAIRE;
        break;
    case GAMEOVER_CHAR_ADA:
        se_bank_push_group(GAMEOVER_SE_GRP_ADA, 8, 1);
        RE2_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_ada);
        id = GAMEOVER_ROM_ID_SFX_ADA;
        break;
    case GAMEOVER_CHAR_SHERRY:
        se_bank_push_group(GAMEOVER_SE_GRP_SHERRY, 8, 1);
        RE2_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_sherry);
        id = GAMEOVER_ROM_ID_SFX_SHERRY;
        break;
    case GAMEOVER_CHAR_HUNK:
        se_bank_push_group(GAMEOVER_SE_GRP_HUNK, 8, 1);
        RE2_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_hunk);
        id = GAMEOVER_ROM_ID_SFX_HUNK;
        break;
    case GAMEOVER_CHAR_TOFU:
        se_bank_push_group(GAMEOVER_SE_GRP_TOFU, 8, 1);
        RE2_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_tofu);
        id = GAMEOVER_ROM_ID_SFX_TOFU;
        break;
    case GAMEOVER_CHAR_LEON:
    default:
        se_bank_push_group(GAMEOVER_SE_GRP_LEON, 8, 1);
        RE2_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_leon);
        id = GAMEOVER_ROM_ID_SFX_LEON;
        break;
    }
    rom_archive_load_entry(id, RE2_PTR_GET(g_arena_asset_work_buf, u8) + GAMEOVER_DEATH_SFX_WORK_OFS, 1, &g_gameover_sfx_load_ctx);
}
