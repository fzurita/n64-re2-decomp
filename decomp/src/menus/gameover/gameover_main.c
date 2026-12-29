/* menus/gameover/gameover_main.c (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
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
#define GAMEOVER_BANNER_COLOR_INIT        0x20202002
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
    u8 pad0[0x4];
    u8 routine_0;
    u8 pad5[0x3];
    u8 actor_id;
} GameOverActorRef;
typedef struct {
    u8 pad0[0x19A3C];
    s32 game_flags;
    u8 pad19A40[0x1C];
    s32 event_flags;
    u8 pad19A60[0x28];
    u8 player_char_id;
    u8 pad19A89[0x247];
    F5_PTR_CELL(GameOverActorRef) killer_actor;
    u8 pad19CD4[0x68];
    F5_PTR_CELL(GameOverActorRef) partner_actor;
    u8 pad19D40[0x7C22];
    u8 fx_env_flags;
} GameOverMainGameState;
typedef struct {
    s16 cam_y_speed;
    s16 state_idx;
    s16 timer;
} GameOverMainWork;
typedef struct {
    u8 pad0[0x8];
    u8 actor_id;
    u8 pad9[0x1A1];
    u16 status_flags;
} GameOverInitKillerRef;
typedef struct {
    u8 pad0[0x19A3C];
    s32 game_flags;
    u8 pad19A40[0x1C];
    s32 event_flags;
    s32 scenario_flags;
    u8 pad19A64[0x26C];
    F5_PTR_CELL(GameOverInitKillerRef) killer_actor;
} GameOverInitGameState;
typedef struct {
    /* 0x00 */ s16 fade_accel;
    /* 0x02 */ u16 state_idx;
    /* 0x04 */ s16 timer;
    /* 0x06 */ s16 fade_alpha;
    /* 0x08 */ u8 pad08[0x2C];
    /* 0x34 */ s8 blink_cnt;
    /* 0x35 */ s8 sfx_loaded;
    /* 0x36 */ s16 cam_y_accel;
    /* 0x38 */ u16 kill_delay;
} GameOverInitWork;
typedef struct {
    u16 fade_accel;
    u16 state_idx;
    u8 pad4[0x34];
    s16 kill_delay;
} GameOverDelayWork;
typedef struct {
    u16 fade_accel;
    u16 state_idx;
    u16 fade_vel;
    u16 fade_alpha;
    u8 pad08[0x2C];
    u8 blink_cnt;
} GameOverFadeWork;
typedef struct {
    u32 be_flg;
    u8 pad04[0x6C];
    F5_PTR_CELL(void) rot_mtx_ptr;
    u8 pad74[0x2F4];
} GameOverRoomModel;
typedef struct {
    u8 pad0[2];
    u8 model_count;
} GameOverRoomHeader;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(GameOverRoomHeader) room_hdr;
    u8 pad18280[0x17BC];
    u32 game_flags;
    u8 pad19A40[0x1C];
    u32 event_flags;
    u32 scenario_flags;
    u8 pad19A64[0x1C];
    u32 player_be_flg;
    u8 pad19A84[0x24C];
    F5_PTR_CELL(u8) killer_raw;
    u8 pad19CD4[0x574];
    GameOverRoomModel room_models[2];
    u8 pad1A918[0x704A];
    u8 fx_env_flags;
} GameOverFadeGameState;
typedef struct {
    u8 pad0[0x14];
    s32 tx;
    s32 ty;
    s32 tz;
} GameOverMatrixTrans;
typedef struct {
    u8 pad0[0x38];
    GameOverMatrixTrans mat;
    u8 pad58[0x120];
} GameOverActorPart;
typedef struct {
    u8 pad0[8];
    u8 actor_id;
    u8 pad9[0x1A1];
    u16 status_flags;
    u8 pad1AC[0x88];
    F5_PTR_CELL(GameOverActorPart) parts;
} GameOverCamActor;
typedef struct {
    u8 pad0[0x19AE6];
    u16 pl_rot_y;
    u8 pad19AE8[0x1CC];
    F5_PTR_CELL(GameOverActorPart) pl_parts;
    u8 pad19CB8[0x18];
    F5_PTR_CELL(GameOverCamActor) killer_actor;
    u8 pad19CD4[0x68];
    F5_PTR_CELL(GameOverCamActor) partner_actor;
} GameOverKillCamGameState;
typedef struct {
    s32 init_radius;
    s32 rad_step;
    u16 y_speed;
    u16 front_ang_step;
    u16 front_ang_ofs;
    u16 back_ang_step;
    u16 back_ang_ofs;
    s16 eye_y_ofs;
    u16 pad14;
    s16 target_type;
    s16 target_part_idx;
} GameOverCamCut;
typedef struct {
    s32 hdr;
    s32 eye_x;
    s32 eye_y;
    s32 eye_z;
    s32 at_x;
    s32 at_y;
    s32 at_z;
} GameOverCamWork;
typedef struct {
    s16 cam_y_speed;
    s16 state_idx;
    s16 timer;
    s16 fade_alpha;
    GameOverCamWork cam;
    u8 pad24[4];
    s32 orbit_radius;
    u16 orbit_angle;
    u16 orbit_ang_step;
    s32 orbit_rad_step;
    u8 partner_flag;
    s16 cam_y_accel;
    u8 pad38[4];
    F5_PTR_CELL(GameOverCamCut) cam_cut;
} GameOverKillCamWork;
typedef struct {
    u8 pad0[0x19AE6];
    u16 pl_rot_y;
    u8 pad1[0x1CC];
    F5_PTR_CELL(u8) pl_parts_raw;
} GameOverDefaultCamGameState;
typedef struct {
    s16 cam_y_speed;
    s16 state_idx;
    s16 timer;
    s16 fade_alpha;
    s32 cam_hdr;
    s32 eye_x;
    s32 eye_y;
    s32 eye_z;
    s32 at_x;
    s32 at_y;
    s32 at_z;
    s32 pad24;
    s32 orbit_radius;
    u16 orbit_angle;
    s16 orbit_ang_step;
    s32 orbit_rad_step;
    s16 partner_flag;
    s16 cam_y_accel;
    s32 kill_delay;
    F5_PTR_CELL(void) cam_cut;
} GameOverDefaultCamWork;
typedef struct {
    u32 be_flg;
    u8 pad04[4];
    u8 actor_id;
    u8 pad09[0x1F];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x176];
    u16 status_flags;
    u8 pad1AC[0xA4];
    F5_PTR_CELL(u32) attacker_be_flg_ptr;
} GameOverCullActor;
typedef struct {
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad0C[0x288];
    F5_PTR_CELL(GameOverCullActor) enemies[1];
} GameOverPlayerArea;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x28C];
        F5_PTR_CELL(F5_PTR_CELL(GameOverCullActor)) enemy_list_end;
        u8 pad290[0x17AC];
        u32 game_flags;
        u8 pad1A40[0x40];
        u32 player_be_flg;
        u8 pad1A84[0x24C];
        F5_PTR_CELL(u32) killer_be_flg_ptr;
        u8 pad1CD4[0x68];
        F5_PTR_CELL(GameOverCullActor) partner_actor;
        u8 pad1D40[0x62C0];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 fx_env_flags;
    } s20000;
} GameOverCullGameState;
typedef struct {
    u8 pad0[0x34];
    u8 partner_flag;
} GameOverCullWork;
typedef struct {
    u8 pad00;
    u8 light_type;
    u8 pad02[2];
    u8 light0_r;
    u8 light0_g;
    u8 light0_b;
    u8 light1_r;
    u8 light1_g;
    u8 light1_b;
    u8 light2_r;
    u8 light2_g;
    u8 light2_b;
    u8 pad0D[3];
    s16 light0_x;
    s16 light0_y;
    s16 light0_z;
    u8 pad16[6];
    s16 light2_x;
    s16 light2_y;
    s16 light2_z;
    s16 light0_range;
    u8 pad24[2];
    s16 light2_range;
} GameOverDeathLight;
typedef struct {
    u8 pad00[0x2C];
    F5_PTR_CELL(GameOverDeathLight) lights;
} GameOverDeathLightTbl;
typedef struct {
    u8 pad00[0x12];
    u16 origin_x;
    u16 pad14;
    u16 origin_y;
    u16 pad18;
    u16 origin_z;
} GameOverCamOrigin;
typedef struct {
    u8 pad00[0x16];
    u16 tx_lo;
    u16 pad18;
    u16 ty_lo;
    u16 pad1C;
    u16 tz_lo;
} GameOverPartTransLo;
typedef struct {
    u8 pad00[0x38];
    GameOverPartTransLo mat;
} GameOverLightPartObj;
typedef struct {
    u8 pad00[0x1827C];
    F5_PTR_CELL(GameOverDeathLightTbl) light_tbl;
    u8 pad18280[0x1A34];
    F5_PTR_CELL(GameOverLightPartObj) pl_part;
    u8 pad19CB8[0x7944];
    s16 light_slot_idx;
} GameOverLightGameState;
typedef struct { s16 a, b; } GameOverCutEntry;
typedef struct { s32 hdr; GameOverCutEntry arr[4]; } GameOverCutTable;
typedef struct { u8 pad[0x18290]; F5_PTR_CELL(GameOverCutTable) ptr; } GameOverCutGameState;
typedef struct {
    u8 pad[0x14];
    u16 pan_duration;
} GameOverPanCamCut;
typedef struct {
    s16 cam_y_speed;
    u16 state_idx;
    s16 timer;
    u8 pad6[0x28];
    s16 orbit_ang_step;
    s32 orbit_rad_step;
    u8 pad34;
    u8 sfx_loaded;
    u8 pad36[6];
    F5_PTR_CELL(GameOverPanCamCut) cam_cut;
} GameOverPanWork;
typedef struct {
    u8 pad0[4];
    u8 light0_r;
    u8 light0_g;
    u8 light0_b;
    u8 pad7[3];
    u8 light2_r;
    u8 light2_g;
    u8 light2_b;
    u8 padD[0x19];
    u16 light2_range;
} GameOverBannerLight;
typedef struct {
    u8 pad0[0x2C];
    F5_PTR_CELL(GameOverBannerLight) lights;
} GameOverBannerLightBank;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(GameOverBannerLightBank) light_bank;
    u8 pad18280[0x17BC];
    u32 game_flags;
    u8 pad19A40[0x7BBC];
    s16 light_slot_idx;
} GameOverBannerGameState;
typedef struct {
    s16 cam_y_speed;
    u16 state_idx;
    s16 timer;
    u8 pad6[0x28];
    s16 orbit_ang_step;
    u8 pad30[5];
    u8 sfx_loaded;
    s16 cam_y_accel;
} GameOverBannerWork;
typedef struct {
    u8 pad0[0x10F56];
    s16 mesh_ready_flag;
} GameOverBloodMeshFlagView;
typedef struct { u8 pad0[0x1827C]; F5_PTR_CELL(void) room_hdr; u8 pad1[0x215FC - 0x18280]; s16 light_slot_idx; } GameOverFadeOutGameState;
typedef struct { u8 pad[0x27C]; F5_PTR_CELL(void) room_hdr; } GameOverRoomHdrOfs;
typedef struct {
    u8 header[4];
    u8 r;
    u8 g;
    u8 b;
    u8 pad_07[0x1B];
    u16 intensity;
    u8 pad_24[4];
} GameOverFadeLight;
typedef struct {
    u8 pad_00[0x2C];
    F5_PTR_CELL(GameOverFadeLight) lights;
} GameOverLightBank;
typedef struct { u16 cam_y_speed; u16 state_idx; s16 timer; } GameOverFadeOutWork;
typedef struct {
    u8 pad[0x19A3C];
    u32 game_flags;
} GameOverExitGameState;
typedef struct {
    u8 pad0[0x234];
    F5_PTR_CELL(GameOverActorPart) parts;
} GameOverOrbitActor;
typedef struct {
    u8 pad0[0x19CB4];
    F5_PTR_CELL(GameOverActorPart) pl_parts;
    u8 pad19CB8[0x18];
    F5_PTR_CELL(GameOverOrbitActor) killer_actor;
    u8 pad19CD4[0x68];
    F5_PTR_CELL(GameOverOrbitActor) partner_actor;
} GameOverOrbitGameState;
typedef struct {
    u8 pad0[0x16];
    s16 target_type;
    s16 target_part_idx;
} GameOverOrbitCamCut;
typedef struct {
    s16 cam_y_speed;
    u8 pad02[6];
    GameOverCamWork cam;
    u8 pad24[4];
    s32 orbit_radius;
    s16 orbit_angle;
    u16 orbit_ang_step;
    s32 orbit_rad_step;
    u8 partner_flag;
    u16 cam_y_accel;
    u8 pad38[4];
    F5_PTR_CELL(GameOverOrbitCamCut) cam_cut;
} GameOverOrbitWork;
typedef struct {
    s16 phase;
    s16 frame_cnt;
    s16 drop_params;
    s16 splatter_frame;
} GameOverBloodMeshHdr;
typedef struct {
    u32 hi;
    u32 lo;
} Gfx;
typedef struct {
    u8 pad0[0x18208];
    F5_PTR_CELL(Gfx) dl_cursor;
    u8 pad1[0x19A3C - 0x1820C];
    u32 game_flags;
} GameOverOverlayGameState;
typedef struct {
    s32 color_code;
    u8 pad04[6];
    s16 clut;
    u8 pad0C[0xA];
    s16 blend_mode;
    u8 pad18[0x18];
    F5_PTR_CELL(s32) tex_info;
} GameOverBloodQuad;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec;
typedef struct {
    u8 pad00[2];
    s16 frame_cnt;
    s8 drop_speed;
    s8 drop_tick;
    u8 pad06[2];
    GameOverBloodQuad elems[2][256];
    SVec sv[17][17];
    s16 dist[17][17];
    u8 pad7352[0x10F54 - 0x7352];
    s16 appear_delay;
    s16 mesh_ready_flag;
} GameOverBannerGridBuf;
typedef struct {
    u8 pad0[0x19A3C];
    u32 game_flags;
} GameOverBannerGridGameState;
typedef struct {
    u8 pad00[0x7354];
    GameOverBloodQuad elems[3][2][128];
} GameOverSplatterGridBuf;
typedef struct {
    u8 alpha;
    u8 pad01[3];
    u8 xy0[12];
    u8 xy1[12];
    u8 xy2[12];
    u8 xy3[8];
    s32 tex_info;
} GameOverAppearQuad;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} GameOverAppearVec;
typedef struct {
    u16 phase;
    s16 frame_cnt;
    u8 drop_speed;
    u8 drop_tick;
    u8 pad06[2];
    GameOverAppearQuad elems[2][256];
    GameOverAppearVec sv[17][17];
    s16 dist[17][17];
    u8 pad7352[0x10F54 - 0x7352];
    s16 appear_delay;
    s16 mesh_ready_flag;
} GameOverAppearBuf;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[0x4];
    u8 xy0[0xC];
    u8 xy1[0xC];
    u8 xy2[0xC];
    u8 xy3[0xC];
} GameOverDripQuad;
typedef struct {
    s16 phase;
    s16 frame_cnt;
    u8 pad04[0x4];
    GameOverDripQuad polys[512];
    SVECTOR grid[17][17];
} GameOverDripBuf;
typedef struct {
    s16 vx, vy, vz, pad;
} GameOverRippleVec;
typedef struct {
    u8 alpha;
    u8 pad01[3];
    u8 xy0[0xC];
    u8 xy1[0xC];
    u8 xy2[0xC];
    u8 xy3[0xC];
} GameOverRippleQuad;
typedef struct {
    u16 phase;
    s16 frame_cnt;
    u8 pad04[4];
    GameOverRippleQuad polys[0x200];
    GameOverRippleVec verts[17][17];
    s16 heights[17][17];
} GameOverRippleBuf;
typedef struct {
    u8 alpha;
    u8 pad01[3];
    u8 xy0[12];
    u8 xy1[6];
    s16 blend_mode;
    u8 xy1_tail[4];
    u8 xy2[12];
    u8 xy3[8];
    s32 tex_info;
} GameOverSplatterQuad;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} GameOverSplatterVec;
typedef struct {
    u16 phase;
    s16 frame_cnt;
    u8 drop_speed;
    u8 drop_tick;
    s16 splatter_frame;
    GameOverSplatterQuad elems[2][256];
    GameOverSplatterVec sv[17][17];
    s16 dist[17][17];
    GameOverSplatterQuad elems2[3][256];
    s16 appear_delay;
    s16 mesh_ready_flag;
} GameOverSplatterBuf;
typedef struct {
    u8 pad0[0x19A3C];
    s32 game_flags;
    u8 pad1[0x1C];
    s32 event_flags;
    u8 pad2[0x2DC];
    F5_PTR_CELL(u8) partner_raw;
} GameOverTexGameState;
typedef struct {
    u8 pad0[0x18000];
    u8 pad1[0x1A88];
    u8 player_char_id;
} GameOverSfxGameState;

extern u8 g_game_state[];
extern u8 g_gameover_work[];
extern F5_PTR_CELL(u8) g_arena_asset_work_buf;
extern s32 g_gameover_banner_tex_info[];
extern F5_PTR_CELL(void) g_gameover_blood_mesh_ptr;
extern F5_PTR_CELL(Gfx) g_gameover_gfx_cursor;
extern u16 g_gameover_state_idx;
extern GameOverCamCut k_gameover_kill_cam_cuts[];
extern u8 g_gameover_killer_id;
typedef void (*k_gameover_state_tbl_PcFn)(void);
extern F5_FPTR_CELL(k_gameover_state_tbl_PcFn) k_gameover_state_tbl[];
extern s32 k_gameover_voice_id_table;
extern F5_PTR_CELL(void) g_bgm_stage_voice_table_ptr;
extern u16 k_gameover_kill_delay_tbl[];
extern u8 k_gameover_killer_em_ids[];
extern s32 k_gte_identity_mtx;
extern s32 g_player_actor;
extern GameOverPlayerArea g_player_pos;
extern GameOverCamOrigin g_gameover_cam_origin;
extern GameOverCutTable k_gameover_default_cam_cut;
extern s32 g_gameover_saved_video_mode;
extern s16 g_cam_view_mtx;
extern u16 g_vram_tex_page_id;
extern F5_PTR_CELL(Gfx) g_gfx_bg_zbuf_scratch_addr;
extern s32 k_gameover_blood_lookat_vecs[];
typedef void (*k_gameover_blood_phase_tbl_PcFn)();
extern F5_FPTR_CELL(k_gameover_blood_phase_tbl_PcFn) k_gameover_blood_phase_tbl[];
extern u8 g_gameover_banner_tex_loaded;
extern F5_PTR_CELL(void) g_snd_sfx_id_table_wpn_ptr;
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
extern u8 actor_same_facing_hemi(void *, GameOverCamActor *);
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
    ((GameOverMainWork *)g_gameover_work)->state_idx = 0;
    ((GameOverMainWork *)g_gameover_work)->timer = 0;
    g_gameover_killer_id = F5_PTR_GET(((GameOverMainGameState *)g_game_state)->killer_actor, GameOverActorRef)->actor_id;
    if (((GameOverMainGameState *)g_game_state)->event_flags & GAMEOVER_EVT_HAS_PARTNER) {
        if (F5_PTR_GET(((GameOverMainGameState *)g_game_state)->partner_actor, GameOverActorRef)->routine_0 == RE2_ROUTINE_DEAD) {
            if (F5_PTR_GET(((GameOverMainGameState *)g_game_state)->partner_actor, GameOverActorRef)->actor_id & 4) {
                g_gameover_killer_id = GAMEOVER_CHAR_SHERRY;
            } else {
                g_gameover_killer_id = GAMEOVER_CHAR_ADA;
            }
        }
    } else {
        g_gameover_killer_id = ((GameOverMainGameState *)g_game_state)->player_char_id;
    }
    if ((((((GameOverMainGameState *)g_game_state)->fx_env_flags & GAMEOVER_FX_ENV_MASK) >> 3) == 0) || (g_gameover_killer_id == GAMEOVER_CHAR_SHERRY)) {
        ((GameOverMainGameState *)g_game_state)->game_flags &= ~GAMEOVER_FLAG_KILL_CAM;
    }
    while (1) {
        gameover_dispatch_state();
        task_sleep(1);
    }
}

void gameover_dispatch_state(void) {
    F5_FPTR_GET(k_gameover_state_tbl[g_gameover_state_idx], k_gameover_state_tbl_PcFn)();
}

void gameover_state_init(void) {
    s8 idx = GAMEOVER_KILLER_TBL_LAST_IDX;

    ((GameOverInitWork *)g_gameover_work)->fade_alpha = GAMEOVER_FADE_INIT_ALPHA;
    ((GameOverInitWork *)g_gameover_work)->fade_accel = 0;
    ((GameOverInitWork *)g_gameover_work)->timer = 0;
    ((GameOverInitWork *)g_gameover_work)->blink_cnt = 0;
    ((GameOverInitWork *)g_gameover_work)->cam_y_accel = 0;
    ((GameOverInitWork *)g_gameover_work)->sfx_loaded = 0;
    if (((GameOverInitGameState *)g_game_state)->game_flags & GAMEOVER_FLAG_KILL_CAM) {
        u8 c = F5_PTR_GET(((GameOverInitGameState *)g_game_state)->killer_actor, GameOverInitKillerRef)->actor_id;
        if (c == EM_ID_BIRKIN_G4 && !(F5_PTR_GET(((GameOverInitGameState *)g_game_state)->killer_actor, GameOverInitKillerRef)->status_flags & 1)) {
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
        ((GameOverInitWork *)g_gameover_work)->kill_delay = k_gameover_kill_delay_tbl[idx];
    }
    ((GameOverInitGameState *)g_game_state)->scenario_flags |= GAMEOVER_SCENARIO_FLAG_DYING;
    ((GameOverInitGameState *)g_game_state)->event_flags |= GAMEOVER_EVT_DEATH_LOCK;
    if (((GameOverInitGameState *)g_game_state)->game_flags & 4) {
        F5_PTR_SET(g_bgm_stage_voice_table_ptr, void, &k_gameover_voice_id_table);
        rom_voice_play(1, 0);
        ((GameOverInitGameState *)g_game_state)->event_flags |= GAMEOVER_EVT_VOICE_PLAYING;
        pad_rumble_add_small(5, 5);
        pad_rumble_add_small(5, GAMEOVER_RUMBLE_VOICE_DELAY_2);
        pad_rumble_add_small(GAMEOVER_RUMBLE_VOICE_DUR_3, GAMEOVER_RUMBLE_VOICE_DELAY_3);
        pad_rumble_add_ramp(GAMEOVER_RUMBLE_RAMP_DUR, GAMEOVER_RUMBLE_RAMP_START, GAMEOVER_RUMBLE_RAMP_PEAK, 5);
    } else {
        ((GameOverInitGameState *)g_game_state)->event_flags &= ~GAMEOVER_EVT_CLEAR_MASK;
    }
    ((GameOverInitWork *)g_gameover_work)->state_idx += 2;
}

void gameover_state_delay(void) {
    if (--((GameOverDelayWork *)g_gameover_work)->kill_delay < 0) {
        ((GameOverDelayWork *)g_gameover_work)->state_idx++;
    }
}

void gameover_state_fade_and_setup(void) {
    u32 i;

    if (((GameOverFadeWork *)g_gameover_work)->fade_alpha < GAMEOVER_FADE_ALPHA_MAX_U) {
        ((GameOverFadeWork *)g_gameover_work)->fade_vel += ((GameOverFadeWork *)g_gameover_work)->fade_accel;
        if (((GameOverFadeGameState *)g_game_state)->game_flags & GAMEOVER_FLAG_KILL_CAM) {
            ((GameOverFadeWork *)g_gameover_work)->fade_accel += GAMEOVER_FADE_ACCEL_KILL;
        } else {
            ((GameOverFadeWork *)g_gameover_work)->fade_accel += 2;
        }
        if (++((GameOverFadeWork *)g_gameover_work)->blink_cnt < 3U) {
            ((GameOverFadeGameState *)g_game_state)->scenario_flags |= GAMEOVER_SCENARIO_BLINK_SET_U;
        } else {
            ((GameOverFadeWork *)g_gameover_work)->blink_cnt = 0;
            ((GameOverFadeGameState *)g_game_state)->scenario_flags ^= GAMEOVER_SCENARIO_BLINK_TOGGLE_U;
            sndmgr_exec_bgm_cmd(GAMEOVER_BGM_CMD_STOP_MAIN_U);
            sndmgr_exec_bgm_cmd(GAMEOVER_BGM_CMD_STOP_SUB1_U);
            sndmgr_exec_bgm_cmd(GAMEOVER_BGM_CMD_STOP_SUB2_U);
        }
        ((GameOverFadeWork *)g_gameover_work)->fade_alpha += ((GameOverFadeWork *)g_gameover_work)->fade_vel;
        if (((GameOverFadeWork *)g_gameover_work)->fade_alpha >= GAMEOVER_FADE_ALPHA_MAX_U) {
            ((GameOverFadeWork *)g_gameover_work)->fade_alpha = S16_MAX_VAL;
            if (((GameOverFadeGameState *)g_game_state)->game_flags & 4) {
                if (((GameOverFadeGameState *)g_game_state)->event_flags & GAMEOVER_EVT_VOICE_PLAYING) {
                    pad_rumble_add_large(1, GAMEOVER_RUMBLE_RAMP_PEAK, 0);
                    ((GameOverFadeWork *)g_gameover_work)->fade_vel = 1;
                    ((GameOverFadeWork *)g_gameover_work)->fade_accel = 0;
                    ((GameOverFadeWork *)g_gameover_work)->fade_alpha = GAMEOVER_FADE_ALPHA_HOLD;
                } else {
                    pad_rumble_add_ramp(GAMEOVER_RUMBLE_FADE_DUR, GAMEOVER_RUMBLE_RAMP_PEAK, GAMEOVER_RUMBLE_FADE_END, 0);
                }
            }
        }
        fade_start_channel(GAMEOVER_FADE_CH_ADD, 0, 7, 3);
        fade_set_channel_rect(0, ((GameOverFadeWork *)g_gameover_work)->fade_alpha, HALFWORD_MASK, NULL);
        return;
    }

    ((GameOverFadeWork *)g_gameover_work)->blink_cnt = 0;
    gameover_load_banner_texture();
    ((GameOverFadeGameState *)g_game_state)->game_flags |= GAMEOVER_FLAG_OVERLAY_ACTIVE;
    fade_set_bg_clear_mode(4, 0);
    main_request_bg_layout_reset();
    task_sleep(1);
    if ((((GameOverFadeGameState *)g_game_state)->game_flags & 4) || (((((GameOverFadeGameState *)g_game_state)->fx_env_flags & GAMEOVER_FX_ENV_MASK) >> 3) == 0)) {
        esp_kill_all();
    } else {
        esp_kill_non_persistent();
    }
    ((GameOverFadeGameState *)g_game_state)->player_be_flg |= BE_FLAG_DAMAGEABLE;
    {
        u8 cnt = F5_PTR_GET(((GameOverFadeGameState *)g_game_state)->room_hdr, GameOverRoomHeader)->model_count;
        for (i = 0; i < cnt; i++) {
            ((GameOverFadeGameState *)g_game_state)->room_models[i].be_flg |= GAMEOVER_BE_FLAG_HIDDEN;
        }
    }
    if (F5_PTR_GET(((GameOverFadeGameState *)g_game_state)->killer_raw, u8)[8] == EM_ID_ALLIGATOR) {
        if (F5_PTR_GET(((GameOverFadeGameState *)g_game_state)->room_models[1].rot_mtx_ptr, void) != &k_gte_identity_mtx) {
            ((GameOverFadeGameState *)g_game_state)->room_models[1].be_flg &= ~GAMEOVER_BE_FLAG_HIDDEN;
        }
    }
    if (((GameOverFadeGameState *)g_game_state)->game_flags & GAMEOVER_FLAG_KILL_CAM) {
        gameover_setup_kill_camera();
    } else {
        gameover_setup_default_camera();
    }
    task_sleep(1);
    ((GameOverFadeWork *)g_gameover_work)->fade_vel = 0;
    ((GameOverFadeWork *)g_gameover_work)->state_idx += (((GameOverFadeGameState *)g_game_state)->game_flags & GAMEOVER_FLAG_KILL_CAM) ? 1 : 2;
    ((GameOverFadeGameState *)g_game_state)->scenario_flags &= GAMEOVER_SCENARIO_BLINK_CLEAR;
    if (!(((GameOverFadeWork *)g_gameover_work)->blink_cnt & 1)) {
        ((GameOverFadeGameState *)g_game_state)->scenario_flags |= GAMEOVER_SCENARIO_FLAG_EVEN_U;
    } else {
        ((GameOverFadeGameState *)g_game_state)->scenario_flags |= S32_SIGN_BIT_U;
    }
    fade_start_channel(GAMEOVER_FADE_CH_ADD, -GAMEOVER_FADE_REVEAL_SPEED, 7, 3);
}

void gameover_setup_kill_camera(void) {
    s8 idx = GAMEOVER_KILLER_TBL_LAST_IDX;
    u8 c;
    GameOverCamCut *cd;
    GameOverMatrixTrans *m;

    ((GameOverKillCamWork *)g_gameover_work)->timer = 0;
    ((GameOverKillCamWork *)g_gameover_work)->orbit_ang_step = 0;
    c = F5_PTR_GET(((GameOverKillCamGameState *)g_game_state)->killer_actor, GameOverCamActor)->actor_id;
    if (c == EM_ID_BIRKIN_G4 && !(F5_PTR_GET(((GameOverKillCamGameState *)g_game_state)->killer_actor, GameOverCamActor)->status_flags & 1)) {
        c = EM_ID_BIRKIN_G3;
    }
    if (c == EM_ID_IVY_PURPLE) {
        c = EM_ID_IVY;
    }
    while (k_gameover_killer_em_ids[idx] != c && idx > 0) {
        idx--;
    }
    cd = &k_gameover_kill_cam_cuts[idx];
    F5_PTR_SET(((GameOverKillCamWork *)g_gameover_work)->cam_cut, GameOverCamCut, cd);
    ((GameOverKillCamWork *)g_gameover_work)->orbit_radius = cd->init_radius;
    ((GameOverKillCamWork *)g_gameover_work)->orbit_rad_step = cd->rad_step;
    ((GameOverKillCamWork *)g_gameover_work)->orbit_angle = ((GameOverKillCamGameState *)g_game_state)->pl_rot_y & ANGLE_MASK;
    if (actor_same_facing_hemi(&g_player_actor, F5_PTR_GET(((GameOverKillCamGameState *)g_game_state)->killer_actor, GameOverCamActor))) {
        ((GameOverKillCamWork *)g_gameover_work)->orbit_angle += cd->front_ang_ofs;
        ((GameOverKillCamWork *)g_gameover_work)->orbit_ang_step = cd->front_ang_step;
    } else {
        ((GameOverKillCamWork *)g_gameover_work)->orbit_angle += cd->back_ang_ofs;
        ((GameOverKillCamWork *)g_gameover_work)->orbit_ang_step = cd->back_ang_step;
    }
    switch (cd->target_type) {
    case GAMEOVER_CAM_TARGET_PLAYER:
        if (!(((GameOverKillCamWork *)g_gameover_work)->partner_flag & 1)) {
            m = &F5_PTR_GET(((GameOverKillCamGameState *)g_game_state)->pl_parts, GameOverActorPart)[cd->target_part_idx].mat;
        } else {
            m = &F5_PTR_GET(F5_PTR_GET(((GameOverKillCamGameState *)g_game_state)->partner_actor, GameOverCamActor)->parts, GameOverActorPart)[cd->target_part_idx].mat;
        }
        break;
    case GAMEOVER_CAM_TARGET_KILLER:
        m = &F5_PTR_GET(F5_PTR_GET(((GameOverKillCamGameState *)g_game_state)->killer_actor, GameOverCamActor)->parts, GameOverActorPart)[cd->target_part_idx].mat;
        break;
    }
    {
        GameOverCamWork *cam = &((GameOverKillCamWork *)g_gameover_work)->cam;
        cam->eye_y = m->ty + cd->eye_y_ofs;
        ((GameOverKillCamWork *)g_gameover_work)->cam_y_speed = cd->y_speed;
        ((GameOverKillCamWork *)g_gameover_work)->cam_y_accel = 0;
        cam->at_x = m->tx;
        cam->at_z = m->tz;
        cam->at_y = m->ty - GAMEOVER_CAM_AT_Y_OFS;
    }
    gameover_reset_camera_cuts();
    gameover_cull_distant_enemies();
    gameover_setup_death_lights();
    gameover_update_orbit_camera();
}

void gameover_setup_default_camera(void) {
    GameOverMatrixTrans *mat;
    s32 *cam_words;
    s32 rot;

    ((GameOverDefaultCamWork *)g_gameover_work)->orbit_radius = GAMEOVER_DEFAULT_ORBIT_RADIUS;
    ((GameOverDefaultCamWork *)g_gameover_work)->timer = 0;
    ((GameOverDefaultCamWork *)g_gameover_work)->orbit_rad_step = 0;
    ((GameOverDefaultCamWork *)g_gameover_work)->cam_y_speed = 8;
    ((GameOverDefaultCamWork *)g_gameover_work)->cam_y_accel = 1;
    ((GameOverDefaultCamWork *)g_gameover_work)->orbit_ang_step = GAMEOVER_DEFAULT_ORBIT_ANG_STEP;
    rot = ((GameOverDefaultCamGameState *)g_game_state)->pl_rot_y;
    mat = (GameOverMatrixTrans *)(F5_PTR_GET(((GameOverDefaultCamGameState *)g_game_state)->pl_parts_raw, u8) + GAMEOVER_PART_MTX_OFS);
    F5_PTR_SET(((GameOverDefaultCamWork *)g_gameover_work)->cam_cut, void, k_gameover_kill_cam_cuts);
    ((GameOverDefaultCamWork *)g_gameover_work)->orbit_angle = (u16)rot;
    cam_words = &((GameOverDefaultCamWork *)g_gameover_work)->cam_hdr;
    cam_words[2] = mat->ty - GAMEOVER_DEFAULT_EYE_Y_OFS;
    cam_words[4] = mat->tx;
    cam_words[6] = mat->tz;
    cam_words[5] = mat->ty - GAMEOVER_CAM_AT_Y_OFS;
    gameover_reset_camera_cuts();
    gameover_cull_distant_enemies();
    gameover_setup_death_lights();
    gameover_update_orbit_camera();
}

void gameover_cull_distant_enemies(void) {
    F5_PTR_CELL(GameOverCullActor) *p;
    GameOverCullActor *w;

    if ((((GameOverCullGameState *)g_game_state)->s18000.game_flags & 4) || (((u32)(((GameOverCullGameState *)g_game_state)->s20000.fx_env_flags & GAMEOVER_FX_ENV_MASK) >> 3) == 0) || g_gameover_killer_id == GAMEOVER_CHAR_SHERRY) {
        for (p = g_player_pos.enemies; p != F5_PTR_GET(((GameOverCullGameState *)g_game_state)->s18000.enemy_list_end, F5_PTR_CELL(GameOverCullActor)); p++) {
            w = F5_PTR_GET(*p, GameOverCullActor);
            if (w->be_flg & BE_FLAG_ALIVE) {
                w->be_flg |= GAMEOVER_BE_FLAG_HIDDEN;
            }
        }
        ((GameOverCullGameState *)g_game_state)->s18000.player_be_flg |= GAMEOVER_BE_FLAG_HIDDEN;
    } else {
        for (p = g_player_pos.enemies; p != F5_PTR_GET(((GameOverCullGameState *)g_game_state)->s18000.enemy_list_end, F5_PTR_CELL(GameOverCullActor)); p++) {
            w = F5_PTR_GET(*p, GameOverCullActor);
            if (w->be_flg & BE_FLAG_ALIVE) {
                if (w->status_flags & GAMEOVER_ENEMY_STATUS_CULL_MASK) {
                    w->be_flg |= GAMEOVER_BE_FLAG_HIDDEN;
                } else if (!(((GameOverCullWork *)g_gameover_work)->partner_flag & 1)) {
                    s32 dx = g_player_pos.pos_x - w->pos_x;
                    s32 dz = g_player_pos.pos_z - w->pos_z;
                    if (gte_sqrt_u32(dx * dx + dz * dz) >= GAMEOVER_ENEMY_CULL_DIST) {
                        if (w->actor_id != EM_ID_ROACH) {
                            w->be_flg |= GAMEOVER_BE_FLAG_HIDDEN;
                        }
                    } else {
                        w->be_flg |= BE_FLAG_DAMAGEABLE;
                    }
                } else {
                    s32 dx = F5_PTR_GET(((GameOverCullGameState *)g_game_state)->s18000.partner_actor, GameOverCullActor)->pos_x - w->pos_x;
                    s32 dz = F5_PTR_GET(((GameOverCullGameState *)g_game_state)->s18000.partner_actor, GameOverCullActor)->pos_z - w->pos_z;
                    if (gte_sqrt_u32(dx * dx + dz * dz) >= GAMEOVER_ENEMY_CULL_DIST) {
                        if (w->actor_id != EM_ID_ROACH) {
                            w->be_flg |= GAMEOVER_BE_FLAG_HIDDEN;
                        }
                    } else {
                        w->be_flg |= BE_FLAG_DAMAGEABLE;
                    }
                }
            }
        }
        if (!(((GameOverCullWork *)g_gameover_work)->partner_flag & 1)) {
            *F5_PTR_GET(((GameOverCullGameState *)g_game_state)->s18000.killer_be_flg_ptr, u32) &= ~GAMEOVER_BE_FLAG_HIDDEN;
            *F5_PTR_GET(((GameOverCullGameState *)g_game_state)->s18000.killer_be_flg_ptr, u32) |= BE_FLAG_DAMAGEABLE;
        } else {
            *F5_PTR_GET(F5_PTR_GET(((GameOverCullGameState *)g_game_state)->s18000.partner_actor, GameOverCullActor)->attacker_be_flg_ptr, u32) &= ~GAMEOVER_BE_FLAG_HIDDEN;
            *F5_PTR_GET(F5_PTR_GET(((GameOverCullGameState *)g_game_state)->s18000.partner_actor, GameOverCullActor)->attacker_be_flg_ptr, u32) |= BE_FLAG_DAMAGEABLE;
            ((GameOverCullGameState *)g_game_state)->s18000.player_be_flg |= GAMEOVER_BE_FLAG_HIDDEN;
            F5_PTR_GET(((GameOverCullGameState *)g_game_state)->s18000.partner_actor, GameOverCullActor)->be_flg &= ~GAMEOVER_BE_FLAG_HIDDEN;
        }
    }
}

void gameover_setup_death_lights(void) {
    GameOverCamOrigin *d = &g_gameover_cam_origin;
    GameOverDeathLight *p;
    GameOverPartTransLo *m;

    p = &F5_PTR_GET(F5_PTR_GET(((GameOverLightGameState *)g_game_state)->light_tbl, GameOverDeathLightTbl)->lights, GameOverDeathLight)[((GameOverLightGameState *)g_game_state)->light_slot_idx];
    m = &F5_PTR_GET(((GameOverLightGameState *)g_game_state)->pl_part, GameOverLightPartObj)->mat;
    p->light2_x = d->origin_x + GAMEOVER_LIGHT2_OFS_XZ;
    p->light2_y = d->origin_y + GAMEOVER_LIGHT2_OFS_Y;
    p->light2_z = d->origin_z + GAMEOVER_LIGHT2_OFS_XZ;
    p->light2_r = GAMEOVER_LIGHT2_RGB_INIT;
    p->light2_g = GAMEOVER_LIGHT2_RGB_INIT;
    p->light2_b = GAMEOVER_LIGHT2_RGB_INIT;
    p->light2_range = GAMEOVER_LIGHT2_RANGE_INIT;
    p->light0_x = m->tx_lo;
    p->light0_y = m->ty_lo - GAMEOVER_LIGHT0_OFS_Y;
    p->light0_z = m->tz_lo;
    p->light0_r = GAMEOVER_LIGHT0_RGB_INIT;
    p->light0_g = GAMEOVER_LIGHT0_RGB_INIT;
    p->light0_b = GAMEOVER_LIGHT0_RGB_INIT;
    p->light0_range = GAMEOVER_LIGHT0_RANGE_INIT;
    p->light_type = 0;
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
    F5_PTR_SET(((GameOverCutGameState *)g_game_state)->ptr, GameOverCutTable, p);
}

void gameover_state_camera_pan(void) {
    if (((GameOverPanWork *)g_gameover_work)->sfx_loaded == 0) {
        gameover_load_death_sfx(GAMEOVER_DEATH_SFX_BANK_OFS);
        ((GameOverPanWork *)g_gameover_work)->sfx_loaded = 1;
    }
    gameover_update_orbit_camera();
    ((GameOverPanWork *)g_gameover_work)->timer++;
    if (((GameOverPanWork *)g_gameover_work)->timer > F5_PTR_GET(((GameOverPanWork *)g_gameover_work)->cam_cut, GameOverPanCamCut)->pan_duration) {
        ((GameOverPanWork *)g_gameover_work)->orbit_rad_step = 0;
        ((GameOverPanWork *)g_gameover_work)->orbit_ang_step = 0;
        ((GameOverPanWork *)g_gameover_work)->cam_y_speed = 0;
        ((GameOverPanWork *)g_gameover_work)->timer = 0;
        ((GameOverPanWork *)g_gameover_work)->state_idx++;
    }
}

void gameover_state_blood_banner(void) {
    GameOverBannerLight *s0 = &F5_PTR_GET(F5_PTR_GET(((GameOverBannerGameState *)g_game_state)->light_bank, GameOverBannerLightBank)->lights, GameOverBannerLight)[((GameOverBannerGameState *)g_game_state)->light_slot_idx];

    if (((GameOverBannerGameState *)g_game_state)->game_flags & GAMEOVER_FLAG_KILL_CAM) {
        u16 t = ((GameOverBannerWork *)g_gameover_work)->timer;
        if ((u32)(t - 6) < 4U) {
            s0->light2_r = BYTE_MASK;
            s0->light2_g = 0;
            s0->light2_b = 0;
            s0->light2_range = GAMEOVER_LIGHT2_FLASH_RANGE;
        } else if ((u16)(t - GAMEOVER_LIGHT2_FLASH_END_FRM) < GAMEOVER_LIGHT2_FADE_FRAMES_U) {
            s0->light2_r -= GAMEOVER_LIGHT2_FADE_R_STEP;
            s0->light2_g += GAMEOVER_LIGHT2_FADE_GB_STEP;
            s0->light2_b += GAMEOVER_LIGHT2_FADE_GB_STEP;
            s0->light2_range -= GAMEOVER_LIGHT2_FLASH_STEP;
        }
    }
    if (((GameOverBannerWork *)g_gameover_work)->timer == 0) {
        if ((((GameOverBannerGameState *)g_game_state)->game_flags & GAMEOVER_FLAG_KILL_CAM) && ((GameOverBannerWork *)g_gameover_work)->sfx_loaded == 0) {
            gameover_load_death_sfx(GAMEOVER_DEATH_SFX_BANK_OFS);
            ((GameOverBannerWork *)g_gameover_work)->sfx_loaded = 1;
        }
        gameover_init_blood_mesh();
    }
    g_gameover_saved_video_mode = gfx_get_video_mode_idx();
    main_queue_video_mode(0);
    gameover_render_blood_overlay();
    gameover_update_orbit_camera();
    if (++((GameOverBannerWork *)g_gameover_work)->timer == GAMEOVER_BANNER_DURATION_FRAMES) {
        ((GameOverBannerWork *)g_gameover_work)->cam_y_speed = GAMEOVER_BANNER_END_CAM_Y_SPD;
        ((GameOverBannerWork *)g_gameover_work)->cam_y_accel = 2;
        ((GameOverBannerWork *)g_gameover_work)->orbit_ang_step = GAMEOVER_DEFAULT_ORBIT_ANG_STEP;
        ((GameOverBannerWork *)g_gameover_work)->timer = 0;
        ((GameOverBannerWork *)g_gameover_work)->state_idx++;
    }
    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshFlagView)->mesh_ready_flag = 1;
    s0->light0_r = GAMEOVER_LIGHT0_RGB_DIM;
    s0->light0_g = GAMEOVER_LIGHT0_RGB_DIM;
    s0->light0_b = GAMEOVER_LIGHT0_RGB_DIM;
}

void gameover_state_fade_out(void) {
    GameOverFadeLight *p;
    GameOverLightBank *q;
    s32 idx;
    u32 intensity;
    u32 off = GAMEOVER_GSTATE_HI_OFS;
    idx = ((GameOverFadeOutGameState *)g_game_state)->light_slot_idx;
    q = (GameOverLightBank *)F5_PTR_GET(((GameOverRoomHdrOfs *)((u8 *)g_game_state + off))->room_hdr, void);
    p = &F5_PTR_GET(q->lights, GameOverFadeLight)[idx];
    gameover_render_blood_overlay();
    gameover_update_orbit_camera();
    if (++((GameOverFadeOutWork *)g_gameover_work)->timer == GAMEOVER_FADEOUT_START_FRAME) {
        fade_start_channel(GAMEOVER_FADE_CH_SUB, GAMEOVER_FADEOUT_SPEED, 7, 3);
    }
    if (((GameOverFadeOutWork *)g_gameover_work)->timer >= GAMEOVER_FADEOUT_END_FRAME) {
        ((GameOverFadeOutWork *)g_gameover_work)->state_idx += 1;
    }
    intensity = p->intensity;
    p->r -= (p->r != 0);
    p->g -= (p->g != 0);
    p->b -= (p->b != 0);
    if (intensity >= GAMEOVER_LIGHT_FADE_MIN_U) {
        intensity -= GAMEOVER_LIGHT_FADE_STEP;
    }
    p->intensity = intensity;
    if ((F5_PTR_ADDR(p) << 1) & 1U) {
        u32 d0 = p->header[0], d1 = p->header[1], d2 = p->header[2];
        off = p->header[3];
        p->header[0] = d0 + d1 + d2 + off;
    }
}

void gameover_state_exit(void) {
    g_gameover_state_idx = 0;
    ((GameOverExitGameState *)g_game_state)->game_flags &= ~GAMEOVER_FLAG_KILL_CAM;
    ((GameOverExitGameState *)g_game_state)->game_flags &= ~GAMEOVER_FLAG_OVERLAY_ACTIVE;
    ((GameOverExitGameState *)g_game_state)->game_flags &= ~GAMEOVER_FLAG_IN_GAME;
    main_queue_video_mode(g_gameover_saved_video_mode);
    bgm_ctrl_stop_all_and_unload();
    task_exit();
}

void gameover_update_orbit_camera(void) {
    GameOverOrbitWork *w = (GameOverOrbitWork *)g_gameover_work;
    GameOverOrbitCamCut *cd = F5_PTR_GET(w->cam_cut, GameOverOrbitCamCut);
    GameOverCamWork *cam = &w->cam;
    GameOverMatrixTrans *m;
    s32 y;

    w->orbit_radius -= w->orbit_rad_step;
    switch (cd->target_type) {
    case GAMEOVER_CAM_TARGET_PLAYER:
        if (!(w->partner_flag & 1)) {
            m = &F5_PTR_GET(((GameOverOrbitGameState *)g_game_state)->pl_parts, GameOverActorPart)[cd->target_part_idx].mat;
        } else {
            m = &F5_PTR_GET(F5_PTR_GET(((GameOverOrbitGameState *)g_game_state)->partner_actor, GameOverOrbitActor)->parts, GameOverActorPart)[cd->target_part_idx].mat;
        }
        break;
    case GAMEOVER_CAM_TARGET_KILLER:
        m = &F5_PTR_GET(F5_PTR_GET(((GameOverOrbitGameState *)g_game_state)->killer_actor, GameOverOrbitActor)->parts, GameOverActorPart)[cd->target_part_idx].mat;
        break;
    }
    cam->eye_y -= w->cam_y_speed;
    w->cam_y_speed += w->cam_y_accel;
    cam->eye_x = m->tx + ((w->orbit_radius * gte_rcos(w->orbit_angle)) >> FX_SHIFT);
    cam->eye_z = m->tz - ((w->orbit_radius * gte_rsin(w->orbit_angle)) >> FX_SHIFT);
    w->orbit_angle = (w->orbit_angle - w->orbit_ang_step) & ANGLE_MASK;
    cam->at_x += (m->tx - cam->at_x) / GAMEOVER_CAM_SMOOTH_DIV;
    cam->at_z += (m->tz - cam->at_z) / GAMEOVER_CAM_SMOOTH_DIV;
    y = cam->at_y + GAMEOVER_CAM_AT_Y_OFS;
    cam->at_y += (m->ty - y) / 5;
    camutil_set_lookat_matrix(&cam->eye_x, &cam->at_x);
    gfx_cam_set_projection(GAMEOVER_CAM_PROJ_DIST);
    gte_set_rot_matrix(&g_cam_view_mtx);
    gte_set_trans_matrix(&g_cam_view_mtx);
}

void gameover_init_blood_mesh(void) {
    g_vram_tex_page_id = GAMEOVER_BLOOD_VRAM_TPAGE;
    F5_PTR_SET(g_gameover_blood_mesh_ptr, void, F5_PTR_GET(g_arena_asset_work_buf, u8) + GAMEOVER_BLOOD_MESH_WORK_OFS);
    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshHdr)->phase = 0;
    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshHdr)->splatter_frame = 0;
    gameover_build_banner_grid();
    gameover_build_splatter_grids();
}

void gameover_render_blood_overlay(void) {
    Gfx *g;

    F5_PTR_SET(g_gameover_gfx_cursor, Gfx, F5_PTR_GET(g_gfx_bg_zbuf_scratch_addr, Gfx));
    camutil_set_lookat_matrix(&k_gameover_blood_lookat_vecs[0], &k_gameover_blood_lookat_vecs[3]);
    gfx_cam_set_projection(GAMEOVER_CAM_PROJ_DIST);
    gte_set_rot_matrix(&g_cam_view_mtx);
    gte_set_trans_matrix(&g_cam_view_mtx);
    if (((GameOverOverlayGameState *)g_game_state)->game_flags & GAMEOVER_FLAG_KILL_CAM) {
        gameover_draw_blood_splatters();
    }
    F5_FPTR_GET(k_gameover_blood_phase_tbl[*F5_PTR_GET(g_gameover_blood_mesh_ptr, u16)], k_gameover_blood_phase_tbl_PcFn)();
    g = F5_PTR_POSTINC(g_gameover_gfx_cursor, Gfx);
    g->hi = GAMEOVER_DL_END_HI;
    g->lo = 0;
    g = F5_PTR_POSTINC(((GameOverOverlayGameState *)g_game_state)->dl_cursor, Gfx);
    g->hi = GAMEOVER_DL_CALL_HI;
    g->lo = F5_PTR_ADDR(F5_PTR_GET(g_gfx_bg_zbuf_scratch_addr, Gfx));
}

void gameover_build_banner_grid(void) {
    s16 j, i, k;
    u16 u, v;
    u16 w, h;
    GameOverBloodQuad *p;
    s16 dx, dy;

    for (i = 0; i < 2; i++) {
        v = 0;
        p = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->elems[i];
        for (j = 0; j < GAMEOVER_GRID_VERTS; j++) {
            u = 0;
            k = 0;
            while (k < GAMEOVER_GRID_VERTS) {
                if (i != 0) {
                    s16 z;
                    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->sv[k][j].x = k * GAMEOVER_BANNER_CELL_W;
                    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->sv[k][j].z = j * GAMEOVER_BANNER_CELL_Z;
                    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->sv[k][j].z += gte_rcos(k << 12) >> 9;
                    z = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->sv[k][j].z;
                    dx = GAMEOVER_BANNER_CENTER_X - k * GAMEOVER_BANNER_CELL_W;
                    dy = GAMEOVER_BANNER_CENTER_Z - z;
                    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->sv[k][j].y = GAMEOVER_BANNER_INIT_Y;
                    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->dist[k][j] = gte_sqrt_u32(dx * dx + dy * dy);
                }
                if (j != GAMEOVER_GRID_QUADS && k != GAMEOVER_GRID_QUADS) {
                    p->blend_mode = GAMEOVER_BLOOD_BLEND_BANNER;
                    p->clut = 0;
                    F5_PTR_SET(p->tex_info, s32, g_gameover_banner_tex_info);
                    p->color_code = GAMEOVER_BANNER_COLOR_INIT;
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
    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->frame_cnt = 0;
    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->mesh_ready_flag = 0;
    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->drop_speed = GAMEOVER_DROP_SPEED_INIT;
    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->drop_tick = 1;
    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBannerGridBuf)->appear_delay = (((GameOverBannerGridGameState *)g_game_state)->game_flags & GAMEOVER_FLAG_KILL_CAM) ? GAMEOVER_APPEAR_DELAY_KILL : GAMEOVER_APPEAR_DELAY_DEFAULT;
}

void gameover_build_splatter_grids(void) {
    s16 i, j, k, l;
    u16 u, v;
    u16 w, h;
    GameOverBloodQuad *p;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            v = GAMEOVER_SPLATTER_TEX_V_START;
            p = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterGridBuf)->elems[i][j];
            for (k = 0; k < GAMEOVER_GRID_QUADS; k++) {
                u = 0;
                for (l = 0; l < 8; l++) {
                    p->blend_mode = GAMEOVER_BLOOD_BLEND_SPLATTER;
                    F5_PTR_SET(p->tex_info, s32, g_gameover_banner_tex_info);
                    p->clut = 0;
                    p->color_code = 2;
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
    GameOverAppearVec v0, v1, v2, v3;
    s16 i, j;
    GameOverAppearQuad *p;
    s16 t, c;

    prim_reset_rdp_cache();
    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->frame_cnt++;
    if (F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->frame_cnt >= F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->appear_delay) {
        for (i = 0; i < GAMEOVER_GRID_VERTS; i++) {
            j = 0;
            while (j < GAMEOVER_GRID_VERTS) {
                if (F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->drop_speed != 0) {
                    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->sv[j][i].vy += F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->drop_speed;
                }
                j++;
            }
        }
        if (--F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->drop_tick == 0) {
            switch (F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->drop_speed) {
            case GAMEOVER_DROP_SPEED_FAST:
                F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->drop_tick = 3;
                break;
            case GAMEOVER_DROP_SPEED_MED:
                F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->drop_tick = 5;
                break;
            case GAMEOVER_DROP_SPEED_SLOW:
                F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->drop_tick = 8;
                break;
            default:
                F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->drop_tick = 1;
                break;
            }
            F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->drop_speed -= (F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->drop_speed != 0);
        }
        p = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->elems[0];
        for (i = 0; i < GAMEOVER_GRID_QUADS; i++) {
            for (j = 0; j < GAMEOVER_GRID_QUADS; j++) {
                v0 = (*(F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->sv + j))[i];
                v1 = (&(*(F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->sv + j))[i])[17];
                v2 = (*(F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->sv + j))[i + 1];
                v3 = (*(F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->sv + j + 1))[i + 1];
                gte_rot_trans_pers3(&v0, &v1, &v2);
                t = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->frame_cnt - F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->appear_delay;
                gte_read_sxy3_packed(p->xy0, p->xy1, p->xy2);
                gte_rot_trans_pers(&v3);
                gte_read_sxy_packed(p->xy3);
                v0.vz += (t * i) >> 1;
                v1.vz += (t * i) >> 1;
                v2.vz += (t * (i + 1)) >> 1;
                v3.vz += (t * (i + 1)) >> 1;
                c = (BYTE_MASK - F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->dist[j][i]) / GAMEOVER_APPEAR_DIST_DIV;
                c += p->alpha;
                if (c >= GAMEOVER_APPEAR_ALPHA_CAP) {
                    c = GAMEOVER_APPEAR_ALPHA_MAX;
                }
                p->alpha = c;
                F5_PTR_SET(g_gameover_gfx_cursor, Gfx, prim_draw_poly_gt4_quad(F5_PTR_GET(g_gameover_gfx_cursor, Gfx), p));
                p++;
            }
        }
        if (F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->frame_cnt > F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->appear_delay + GAMEOVER_APPEAR_PHASE_FRAMES) {
            F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->frame_cnt = 0;
            F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverAppearBuf)->phase++;
        }
    }
}

void gameover_blood_phase_drip(void) {
    SVECTOR v0, v1, v2, v3;
    GameOverDripQuad *poly;
    s16 i, j, k;

    prim_reset_rdp_cache();
    poly = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverDripBuf)->polys;

    for (i = 0; i < GAMEOVER_GRID_VERTS; i++) {
        j = 0;
        while (j < GAMEOVER_GRID_VERTS) {
            if (i == GAMEOVER_GRID_LAST_QUAD && (j & 1)) {
                F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverDripBuf)->grid[j][i].vz += actor_rand_u8() & 1;
            }
            if (i == GAMEOVER_DRIP_MID_ROW && !(j & 1)) {
                if (F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverDripBuf)->frame_cnt & 1) {
                    for (k = i; k < GAMEOVER_GRID_VERTS; k++) {
                        F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverDripBuf)->grid[j][k].vz += actor_rand_u8() & 1;
                    }
                }
            }
            j++;
        }
    }

    for (i = 0; i < GAMEOVER_GRID_QUADS; i++) {
        for (j = 0; j < GAMEOVER_GRID_QUADS; j++) {
            v0 = (&F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverDripBuf)->grid[j][i])[0];
            v1 = (&F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverDripBuf)->grid[j][i])[17];
            v2 = (&F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverDripBuf)->grid[j][1])[i];
            v3 = (&F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverDripBuf)->grid[j][18])[i];
            gte_rot_trans_pers3(&v0, &v1, &v2);
            gte_read_sxy3_packed(poly->xy0, poly->xy1, poly->xy2);
            gte_rot_trans_pers(&v3);
            gte_read_sxy_packed(poly->xy3);
            F5_PTR_SET(g_gameover_gfx_cursor, Gfx, prim_draw_poly_gt4_quad(F5_PTR_GET(g_gameover_gfx_cursor, Gfx), poly++));
        }
    }

    if (++F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverDripBuf)->frame_cnt > GAMEOVER_DRIP_PHASE_FRAMES) {
        F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverDripBuf)->frame_cnt = 0;
        F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverDripBuf)->phase++;
    }
}

void gameover_blood_phase_ripple(void) {
    GameOverRippleVec v0;
    GameOverRippleVec v1;
    GameOverRippleVec v2;
    GameOverRippleVec v3;
    s16 x, y;
    GameOverRippleQuad *p;
    s32 c;
    u8 out_c;

    prim_reset_rdp_cache();
    for (x = 0; x < GAMEOVER_GRID_VERTS; x++) {
        for (y = 0; y < GAMEOVER_GRID_VERTS; y++) {
            s16 h;
            s32 s;
            s32 den;
            F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->verts[y][x].vy = 0;
            h = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->heights[y][x];
            s = gte_rsin((h << 6) - (F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->frame_cnt << 7)) >> 6;
            den = (h * GAMEOVER_RIPPLE_HEIGHT_SCALE) / BYTE_MASK + GAMEOVER_RIPPLE_DEN_OFFSET;
            s = s * F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->frame_cnt;
            s = (s / den) + GAMEOVER_RIPPLE_BASE_Y;
            F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->verts[y][x].vy += s;
        }
    }
    p = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->polys;
    for (x = 0; x < GAMEOVER_GRID_QUADS; x++) {
        for (y = 0; y < GAMEOVER_GRID_QUADS; y++) {
            s32 v;
            v0 = (&F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->verts[y][x])[0];
            v1 = (&F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->verts[y][x])[17];
            v2 = (&F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->verts[y][1])[x];
            v3 = (&F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->verts[y][18])[x];
            gte_rot_trans_pers3(&v0, &v1, &v2);
            gte_read_sxy3_packed(p->xy0, p->xy1, p->xy2);
            gte_rot_trans_pers(&v3);
            gte_read_sxy_packed(p->xy3);
            c = p->alpha;
            v = c - ((BYTE_MASK - F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->heights[y][x]) >> 5);
            if (v < GAMEOVER_RIPPLE_ALPHA_MIN) { out_c = GAMEOVER_RIPPLE_ALPHA_MIN; } else { out_c = v; }
            p->alpha = out_c;
            F5_PTR_SET(g_gameover_gfx_cursor, Gfx, prim_draw_poly_gt4_quad(F5_PTR_GET(g_gameover_gfx_cursor, Gfx), p));
            p++;
        }
    }
    if ((F5_PTR_ADDR(p) << 1) & 1U) {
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
    F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->frame_cnt++;
    if (F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->frame_cnt > GAMEOVER_RIPPLE_PHASE_FRAMES) {
        F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->frame_cnt = 0;
        F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverRippleBuf)->phase++;
    }
}

void gameover_blood_phase_hold(void) {
    u16 next_frame;
    GameOverBloodMeshHdr *hdr;

    hdr = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverBloodMeshHdr);
    next_frame = hdr->frame_cnt + 1;
    hdr->frame_cnt = next_frame;
    if ((s16) next_frame >= GAMEOVER_HOLD_PHASE_FRAMES) {
        hdr->frame_cnt = 0U;
        hdr->phase = 0;
    }
}

void gameover_draw_blood_splatters(void) {
    GameOverSplatterVec v0, v1, v2, v3;
    s16 rem;
    s16 j, i, k;
    s16 y;
    GameOverSplatterQuad *p;

    prim_reset_rdp_cache();
    rem = GAMEOVER_SPLATTER_TOTAL_FRAMES - F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->splatter_frame;
    if (rem == GAMEOVER_SPLATTER_TOTAL_FRAMES) {
        sndmgr_queue_sfx_3d(GAMEOVER_SFX_SPLATTER, NULL);
    }
    if (rem >= 0) {
        for (k = 0; k < 3; k++) {
            p = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->elems2[k];
            for (i = 0; i < GAMEOVER_GRID_QUADS; i++) {
                for (j = 0; j < GAMEOVER_GRID_QUADS; j += 2) {
                    v0 = (*(F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->sv + j))[i];
                    v1 = (&(*(F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->sv + j))[i])[34];
                    v2 = (*(F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->sv + j))[i + 1];
                    v3 = (*(F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->sv + j + 2))[i + 1];

                    switch (k) {
                    case GAMEOVER_SPLATTER_WAVE_0:
                        if (F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->splatter_frame < 5) {
                            p->alpha = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->splatter_frame * GAMEOVER_SPLATTER_ALPHA_STEP;
                            y = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->splatter_frame * F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->splatter_frame * GAMEOVER_SPLATTER_W0_Y_ACCEL + GAMEOVER_SPLATTER_W0_Y_BASE;
                        } else {
                            p->alpha = GAMEOVER_SPLATTER_ALPHA_FULL;
                            y = GAMEOVER_SPLATTER_W0_Y_FINAL;
                        }
                        v0.vx += GAMEOVER_SPLATTER_W0_OFS_X;
                        v1.vx += GAMEOVER_SPLATTER_W0_OFS_X;
                        v2.vx += GAMEOVER_SPLATTER_W0_OFS_X;
                        v3.vx += GAMEOVER_SPLATTER_W0_OFS_X;
                        break;
                    case GAMEOVER_SPLATTER_WAVE_1:
                        {
                            s16 t = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->splatter_frame - 4;
                            if (t >= 0) {
                                if (t < 5) {
                                    p->alpha = t * GAMEOVER_SPLATTER_ALPHA_STEP;
                                    y = t * t * GAMEOVER_SPLATTER_W1_Y_ACCEL + GAMEOVER_SPLATTER_W1_Y_BASE;
                                } else {
                                    p->alpha = GAMEOVER_SPLATTER_ALPHA_FULL;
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
                            s16 t = F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->splatter_frame - 9;
                            if (t >= 0) {
                                if (t < 3) {
                                    p->alpha = t * GAMEOVER_SPLATTER_ALPHA_STEP;
                                    y = t * t * GAMEOVER_SPLATTER_W2_Y_ACCEL + GAMEOVER_SPLATTER_W2_Y_BASE;
                                } else {
                                    p->alpha = GAMEOVER_SPLATTER_ALPHA_FULL;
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

                    if (p->alpha != 0) {
                        v0.vy = y;
                        v1.vy = y;
                        v2.vy = y;
                        v3.vy = y;
                        v0.vz *= 2;
                        v1.vz *= 2;
                        v2.vz *= 2;
                        v3.vz *= 2;
                        if (F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->splatter_frame >= GAMEOVER_SPLATTER_DRIP_START_FRM) {
                            s32 s = FX_ONE + gte_rcos((k << 16) + (j << 6)) + gte_rcos((k * 7 + j) << 8);
                            s /= RE2_SCREEN_WIDTH;
                            s *= (F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->splatter_frame - GAMEOVER_SPLATTER_DRIP_BASE_FRM);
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
                        gte_rot_trans_pers(&v3);
                        if (rem < GAMEOVER_SPLATTER_FADE_START_REM) {
                            p->alpha = rem * 6;
                            if (rem < GAMEOVER_SPLATTER_FADE_LATE_REM) {
                                F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->mesh_ready_flag = 1;
                                p->blend_mode = GAMEOVER_BLOOD_BLEND_BANNER;
                                p->alpha = rem * 3;
                            }
                        }
                        gte_read_sxy_packed(p->xy3);
                        F5_PTR_SET(g_gameover_gfx_cursor, Gfx, prim_draw_poly_gt4_quad(F5_PTR_GET(g_gameover_gfx_cursor, Gfx), p));
                    }
                    p++;
                }
            }
        }
        F5_PTR_GET(g_gameover_blood_mesh_ptr, GameOverSplatterBuf)->splatter_frame++;
    }
}

void gameover_load_banner_texture(void) {
    s32 clut_addr;

    if (!(((GameOverTexGameState *)g_game_state)->game_flags & GAMEOVER_FLAG_KILL_CAM) && (((GameOverTexGameState *)g_game_state)->event_flags & GAMEOVER_EVT_HAS_PARTNER) && (F5_PTR_GET(((GameOverTexGameState *)g_game_state)->partner_raw, u8)[4] == RE2_ROUTINE_DEAD)) {
        g_gameover_banner_tex_loaded = 1;
    }
    prim_load_rom_tex(F5_PTR_GET(g_arena_asset_work_buf, u8) + GAMEOVER_BANNER_TEX_WORK_OFS, g_gameover_banner_tex_info, GAMEOVER_ROM_ID_BANNER_TEX, 0);
    clut_addr = g_gameover_banner_tex_info[6] + GAMEOVER_CLUT_OFS;
    esp_swizzle_blood_clut(F5_PTR(u16, clut_addr), F5_PTR(u16, clut_addr), GAMEOVER_CLUT_ENTRIES);
    gameover_load_death_sfx(GAMEOVER_DEATH_SFX_BANK_OFS);
}

void gameover_load_death_sfx(s32 sfx_bank_ofs) {
    s32 id;

    switch (((GameOverSfxGameState *)g_game_state)->player_char_id) {
    case GAMEOVER_CHAR_CLAIRE:
    case GAMEOVER_CHAR_CLAIRE_ALT1:
    case GAMEOVER_CHAR_CLAIRE_ALT2:
    case GAMEOVER_CHAR_CLAIRE_ALT3:
    case GAMEOVER_CHAR_CLAIRE_ALT4:
        se_bank_push_group(GAMEOVER_SE_GRP_CLAIRE, 8, 1);
        F5_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_claire);
        id = GAMEOVER_ROM_ID_SFX_CLAIRE;
        break;
    case GAMEOVER_CHAR_ADA:
        se_bank_push_group(GAMEOVER_SE_GRP_ADA, 8, 1);
        F5_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_ada);
        id = GAMEOVER_ROM_ID_SFX_ADA;
        break;
    case GAMEOVER_CHAR_SHERRY:
        se_bank_push_group(GAMEOVER_SE_GRP_SHERRY, 8, 1);
        F5_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_sherry);
        id = GAMEOVER_ROM_ID_SFX_SHERRY;
        break;
    case GAMEOVER_CHAR_HUNK:
        se_bank_push_group(GAMEOVER_SE_GRP_HUNK, 8, 1);
        F5_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_hunk);
        id = GAMEOVER_ROM_ID_SFX_HUNK;
        break;
    case GAMEOVER_CHAR_TOFU:
        se_bank_push_group(GAMEOVER_SE_GRP_TOFU, 8, 1);
        F5_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_tofu);
        id = GAMEOVER_ROM_ID_SFX_TOFU;
        break;
    case GAMEOVER_CHAR_LEON:
    default:
        se_bank_push_group(GAMEOVER_SE_GRP_LEON, 8, 1);
        F5_PTR_SET(g_snd_sfx_id_table_wpn_ptr, void, &k_gameover_death_sfx_leon);
        id = GAMEOVER_ROM_ID_SFX_LEON;
        break;
    }
    rom_archive_load_entry(id, F5_PTR_GET(g_arena_asset_work_buf, u8) + GAMEOVER_DEATH_SFX_WORK_OFS, 1, &g_gameover_sfx_load_ctx);
}
