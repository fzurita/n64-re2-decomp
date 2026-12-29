/* game/sys/prologue_seq.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

/* Prologue skip, timing, audio, and system flags */
#define PROLOGUE_SKIP_MIN_FRAMES_U      401U
#define PROLOGUE_SKIP_MIN_FRAMES        401
#define PROLOGUE_FRAME_MAX_U            0xFFFFFFFFU
#define PROLOGUE_PAD_SKIP_MASK          0x20
#define PROLOGUE_VOICE_ACTIVE_BIT       0x20
#define PROLOGUE_STATUS_ACTIVE_BIT      0x10
#define PROLOGUE_STATUS_SCENARIO_B_BIT  0x40000000
#define PROLOGUE_SYS_FLAG_FMV_ACTIVE    0x200
#define PROLOGUE_SYS_FLAG_OVERRIDE      0x20000
#define PROLOGUE_STAGE_BASE_ID          0xF

/* Prologue BGM, voice, and FMV constants */
#define PROLOGUE_BGM_FADE_FRAMES        0x5A
#define PROLOGUE_BGM_FADE_STEP          0x18
#define PROLOGUE_SKIP_DELAY_FRAMES      0x5A
#define PROLOGUE_FMV_START_DELAY        0x64
#define PROLOGUE_BGM_INIT_VOL           0x64
#define PROLOGUE_BGM_PAIR_SCEN_A        0x2BFF
#define PROLOGUE_BGM_PAIR_SCEN_B        0x2CFF
#define PROLOGUE_BGM_PAIR_NONE          0xFFFF
#define PROLOGUE_BGM_CMD_VOL_NORMAL     0x01007800
#define PROLOGUE_BGM_CMD_VOL_LOWER      0x01006B00
#define PROLOGUE_VOICE_VOL_NORMAL       120
#define PROLOGUE_VOICE_VOL_LOWER        0x6B
#define PROLOGUE_FMV_ID_OPENING         3
#define PROLOGUE_FMV_ID_INTRO_A         0xF
#define PROLOGUE_FMV_ID_INTRO_B         0x10
#define PROLOGUE_VOICE_LINE_10          10
#define PROLOGUE_VOICE_LINE_11          11
#define PROLOGUE_VOICE_LINE_12          12
#define PROLOGUE_VOICE_LINE_13          13
#define PROLOGUE_VOICE_LINE_14          14
#define PROLOGUE_SCROLL_SLOW_INTERVAL   10

/* Arena scratch offsets, ROM textures, and graphics layout */
#define PROLOGUE_BG_SCRATCH_OFS         0x3B800
#define PROLOGUE_BG_SCRATCH_END_OFS     0x4E400
#define PROLOGUE_PAL_SCRATCH_END_OFS    0x4E600
#define PROLOGUE_BGM_SCRATCH_OFS        0x52C38
#define PROLOGUE_SLIDE1_BUF_OFS         0xF230
#define PROLOGUE_SLIDE2_BUF_OFS         0x255A8
#define PROLOGUE_SLIDE3_BUF_OFS         0x347D8
#define PROLOGUE_SLIDE4_BUF_OFS         0x43A08
#define PROLOGUE_SLIDE_PIXEL_Y_BIAS     0x1E00
#define PROLOGUE_TEX_ID_TEXT_A          0x15BC
#define PROLOGUE_TEX_ID_TEXT_B          0x15BD
#define PROLOGUE_CAM_PROJ_DIST          0xD0
#define PROLOGUE_VIDEO_MODE_EXIT        12
#define PROLOGUE_SCREEN_WH_PACKED       0x014000F0
#define PROLOGUE_TEXT_TPAGE_BASE        0xA0

/* Fade channel flags and step constants */
#define PROLOGUE_FADE_CHAN_FLAG         0x200
#define PROLOGUE_FADE_ALPHA_STEP        0x100
#define PROLOGUE_FADE_MASK_CLR_OUT      0xFD
#define PROLOGUE_FADE_MASK_CLR_HOLD     0xF7
#define PROLOGUE_FADE_COLOR_MASK        0xFFFF

/* Text sprite counts, layer/state flags, and RGB fade constants */
#define PROLOGUE_SPR_CNT_SCEN_A         0x1C
#define PROLOGUE_SPR_CNT_LEON_B         0xC
#define PROLOGUE_SPR_CNT_CLAIRE_B       0x12
#define PROLOGUE_SPR_LAYER_CLEAR_BIT    0x10
#define PROLOGUE_SPR_STATE_FADE_IN      7
#define PROLOGUE_SPR_STATE_FADE_OUT     0xB
#define PROLOGUE_SPR_STATE_SCROLL_IN    0x17
#define PROLOGUE_SPR_STATE_SCROLL_OUT   0x1B
#define PROLOGUE_SPR_STATE_ZOOM_IN_SHOW 0x27
#define PROLOGUE_SPR_STATE_ZOOM_IN_HIDE 0x2B
#define PROLOGUE_SPR_STATE_ZOOM_OUT_SHOW 0x47
#define PROLOGUE_SPR_STATE_ZOOM_OUT_HIDE 0x4B
#define PROLOGUE_SPR_FLAG_ZOOM_IN       0x20
#define PROLOGUE_SPR_FLAG_ZOOM_OUT      0x40
#define PROLOGUE_RGB_FADE_IN_STEP       0x20202
#define PROLOGUE_RGB_FADE_OUT_STEP      0x10101
#define PROLOGUE_RGB_MAX_THRESH         0x60605F
#define PROLOGUE_RGB_MAX_COLOR          0x606060
#define PROLOGUE_POLY_FT4_CODE_WORD     0x2E000000

/* Sprite visibility bitmasks */
#define PROLOGUE_SPR_MASK_0_1           0x00000003
#define PROLOGUE_SPR_MASK_2_3           0x0000000C
#define PROLOGUE_SPR_MASK_4_5           0x00000030
#define PROLOGUE_SPR_MASK_2_5           0x0000003C
#define PROLOGUE_SPR_MASK_6_7           0x000000C0
#define PROLOGUE_SPR_MASK_8_9           0x00000300
#define PROLOGUE_SPR_MASK_10            0x00000400
#define PROLOGUE_SPR_MASK_10_11         0x00000C00
#define PROLOGUE_SPR_MASK_12_13         0x00003000
#define PROLOGUE_SPR_MASK_11_14         0x00007800
#define PROLOGUE_SPR_MASK_14_15         0x0000C000
#define PROLOGUE_SPR_MASK_15_16         0x00018000
#define PROLOGUE_SPR_MASK_16_17         0x00030000
#define PROLOGUE_SPR_MASK_17_18         0x00060000
#define PROLOGUE_SPR_MASK_19            0x00080000
#define PROLOGUE_SPR_MASK_20_23         0x00F00000
#define PROLOGUE_SPR_MASK_24_25         0x03000000
#define PROLOGUE_SPR_MASK_26_27         0x0C000000

/* Scenario A step frame cues */
#define PROLOGUE_CUE_INITIAL_DELAY      0xF0
#define PROLOGUE_CUE_FINISH_DELAY       0xA
#define PROLOGUE_A_CUE_V1_PLAY          0x1A4
#define PROLOGUE_A_CUE_V1_SHOW          0x1AE
#define PROLOGUE_A_CUE_V1_HIDE          0x319
#define PROLOGUE_A_CUE_SLIDE0_END       0x337
#define PROLOGUE_A_CUE_V2_PLAY          0x40
#define PROLOGUE_A_CUE_V2_SHOW_A        0x4A
#define PROLOGUE_A_CUE_V2_HIDE_A        0x15D
#define PROLOGUE_A_CUE_V2_SHOW_B        0x167
#define PROLOGUE_A_CUE_V2_HIDE_B        0x36B
#define PROLOGUE_A_CUE_SLIDE1_END       0x389
#define PROLOGUE_A_CUE_V3_PLAY          0x5E
#define PROLOGUE_A_CUE_V3_SHOW          0x68
#define PROLOGUE_A_CUE_V3_HIDE_TITLE    0xCC
#define PROLOGUE_A_CUE_V3_HIDE          0x17D
#define PROLOGUE_A_CUE_SLIDE2_END       0x19B
#define PROLOGUE_A_CUE_V4_PLAY          0x5E
#define PROLOGUE_A_CUE_V4_SHOW          0x68
#define PROLOGUE_A_CUE_V4_HIDE          0x226
#define PROLOGUE_A_CUE_SLIDE3_END       0x244
#define PROLOGUE_A_CUE_V5_PLAY          0x60
#define PROLOGUE_A_CUE_V5_SHOW_A        0x6A
#define PROLOGUE_A_CUE_V5_HIDE_A        0xC9
#define PROLOGUE_A_CUE_V5_SHOW_B        0xD3
#define PROLOGUE_A_CUE_V5_HIDE_TITLE    0x105
#define PROLOGUE_A_CUE_V5_HIDE_B        0x145
#define PROLOGUE_A_CUE_SLIDE4_FADEOUT   0x1BD
#define PROLOGUE_A_CUE_SLIDE4_WAIT_END  0x1BE

/* Leon B & Claire B step frame cues */
#define PROLOGUE_B_CUE_V6_SHOW          0xFA
#define PROLOGUE_B_CUE_V6_END           0x20B
#define PROLOGUE_B_CUE_SUB_SHOW         0xB
#define PROLOGUE_B_CUE_SLIDE0_VOICE     0x80
#define PROLOGUE_LB_CUE_V8_PLAY         0xBE
#define PROLOGUE_LB_CUE_V7_8_END        0x184
#define PROLOGUE_LB_CUE_V9_SHOW         0x8A
#define PROLOGUE_LB_CUE_V9_HIDE         0x150
#define PROLOGUE_LB_CUE_SLIDE0_END      0x18C
#define PROLOGUE_LB_CUE_V10_PLAY        0x3C
#define PROLOGUE_LB_CUE_V10_SHOW        0x46
#define PROLOGUE_LB_CUE_V10_END         0x112
#define PROLOGUE_LB_CUE_V11_END         0xFD
#define PROLOGUE_LB_CUE_V12_SHOW        0x8A
#define PROLOGUE_LB_CUE_V12_HIDE        0x133
#define PROLOGUE_LB_CUE_SLIDE1_FADEOUT  0x205
#define PROLOGUE_LB_CUE_SLIDE1_WAIT_END 0x206U
#define PROLOGUE_CB_CUE_V7_END          0x1B6
#define PROLOGUE_CB_CUE_V8_PLAY         0xA
#define PROLOGUE_CB_CUE_V8_SHOW         0x14
#define PROLOGUE_CB_CUE_V8_END          0x8C
#define PROLOGUE_CB_CUE_V9_END          0x142
#define PROLOGUE_CB_CUE_SLIDE0_END      0x151
#define PROLOGUE_CB_CUE_V10_PLAY        0x5A
#define PROLOGUE_CB_CUE_V10_SHOW        0x64
#define PROLOGUE_CB_CUE_V10_END         0x150
#define PROLOGUE_CB_CUE_V11_END         0x10A
#define PROLOGUE_CB_CUE_SLIDE1_SHOW     0x1B9
#define PROLOGUE_CB_CUE_V12_SHOW_B      0x1C3
#define PROLOGUE_CB_CUE_V12_HIDE_B      0x2E2
#define PROLOGUE_CB_CUE_V12_END         0x300
#define PROLOGUE_CB_CUE_V13_HIDE        0x181
#define PROLOGUE_CB_CUE_SLIDE1_FADEOUT  0x253
#define PROLOGUE_CB_CUE_SLIDE1_WAIT_END 0x254U

enum PrologueScenarioMode {
    PROLOGUE_SCEN_LEON_A   = 0,
    PROLOGUE_SCEN_CLAIRE_A = 1,
    PROLOGUE_SCEN_LEON_B   = 2,
    PROLOGUE_SCEN_CLAIRE_B = 3,
    PROLOGUE_SCEN_SKIP     = 4
};

enum PrologueStageOffset {
    PROLOGUE_STAGE_SCENARIO_A = 0,
    PROLOGUE_STAGE_SCENARIO_B = 1
};

enum PrologueScenarioAStep {
    PROLOGUE_A_STEP_INIT              = 0,
    PROLOGUE_A_STEP_SLIDE0_VOICE1     = 1,
    PROLOGUE_A_STEP_SLIDE1_SCROLL     = 2,
    PROLOGUE_A_STEP_SLIDE2_VOICE3     = 3,
    PROLOGUE_A_STEP_SLIDE3_VOICE4     = 4,
    PROLOGUE_A_STEP_SLIDE4_FADE_OUT   = 5,
    PROLOGUE_A_STEP_START_FMV_OPENING = 6,
    PROLOGUE_A_STEP_WAIT_FMV_OPENING  = 7,
    PROLOGUE_A_STEP_START_FMV_INTRO   = 8,
    PROLOGUE_A_STEP_WAIT_FMV_INTRO    = 9,
    PROLOGUE_A_STEP_FINISH            = 10
};

enum PrologueLeonBStep {
    PROLOGUE_LB_STEP_INIT              = 0,
    PROLOGUE_LB_STEP_VOICE6            = 1,
    PROLOGUE_LB_STEP_VOICE7_8          = 2,
    PROLOGUE_LB_STEP_SLIDE0_VOICE9     = 3,
    PROLOGUE_LB_STEP_VOICE10           = 4,
    PROLOGUE_LB_STEP_VOICE11           = 5,
    PROLOGUE_LB_STEP_SLIDE1_FADE_OUT   = 6,
    PROLOGUE_LB_STEP_START_FMV_OPENING = 7,
    PROLOGUE_LB_STEP_WAIT_FMV_OPENING  = 8,
    PROLOGUE_LB_STEP_START_FMV_INTRO   = 9,
    PROLOGUE_LB_STEP_WAIT_FMV_INTRO    = 10,
    PROLOGUE_LB_STEP_FINISH            = 11
};

enum PrologueClaireBStep {
    PROLOGUE_CB_STEP_INIT              = 0,
    PROLOGUE_CB_STEP_VOICE6            = 1,
    PROLOGUE_CB_STEP_VOICE7            = 2,
    PROLOGUE_CB_STEP_VOICE8            = 3,
    PROLOGUE_CB_STEP_VOICE9            = 4,
    PROLOGUE_CB_STEP_SLIDE0_VOICE14    = 5,
    PROLOGUE_CB_STEP_VOICE10           = 6,
    PROLOGUE_CB_STEP_VOICE11           = 7,
    PROLOGUE_CB_STEP_VOICE12_SLIDE1    = 8,
    PROLOGUE_CB_STEP_VOICE13_FADE_OUT  = 9,
    PROLOGUE_CB_STEP_START_FMV_OPENING = 10,
    PROLOGUE_CB_STEP_WAIT_FMV_OPENING  = 11,
    PROLOGUE_CB_STEP_START_FMV_INTRO   = 12,
    PROLOGUE_CB_STEP_WAIT_FMV_INTRO    = 13,
    PROLOGUE_CB_STEP_FINISH            = 14
};

typedef struct {
    u8 pad0[0x215F8];
    s16 cur_stage_id;
} PrologueMainGameState;
typedef struct {
    u8 pad0[0x25C];
    u16 pad_trigger;
    u8 pad25E[0x17FE];
    u32 voice_status_flags;
} PrologueGameStateHi;
typedef struct {
    u8 pad0[0x96];
    s16 fade_override_flag;
} PrologueFadeCtrl;
typedef struct {
    u8 b[5];
} Blk5;
typedef struct {
    s32 w[5];
    s32 pixel_data_addr;
    s32 pal_data_addr;
} PrologueTexDesc;
typedef struct {
    s32 tex_flags;
    s32 tex_width;
    s32 tex_stride;
    s32 tex_height;
    s32 tex_format;
} PrologueBlankTexDesc;
typedef struct {
    u8 pad_0[1];
    s8 slot_flags;
    u8 pad_2[2];
    s16 vol_target;
    s16 vol_cur;
} PrologueBgmSlotState;
typedef struct {
    u8 pad_0[0x18284];
    F5_PTR_CELL(u8) heap_cursor;
    u8 pad_18288[0x19A3C - 0x18288];
    s32 system_flags;
    u8 pad_19A40[0x19A5C - 0x19A40];
    s32 status_flags;
    u8 pad_19A60[0x19A74 - 0x19A60];
    u8 bg_slide_idx;
    s8 bg_slide_dirty;
    u8 pad_19A76[0x2148B - 0x19A76];
    u8 stage_id;
} PrologueInitGameState;
typedef struct {
    u16 v0, v1, v2, v3, v4, v5, v6, v7, v8, v9;
} PrologueFadeSlotParams;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flags;
} PrologueCleanupGameState;
typedef struct {
    u8 pad0[0x10];
    s16 chan0_alpha;
    u8 pad12[0x82];
    s16 fade_mask;
    s16 fade_override_flag;
} PrologueCleanupFadeCtrl;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} PrologueFadeRect;
typedef struct {
    s16 alpha;
    u8 pad02[0xE];
    union {
        s32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 code;
        } bytes;
    } color;
    union {
        PrologueFadeRect s;
        struct {
            u32 xy;
            u32 wh;
        } w;
    } rect;
    u8 pad1C[0x10];
} PrologueFadeChanSlot;
typedef struct {
    u8 pad[0x10];
    s16 alpha_cur;
    s16 alpha_step;
    u8 pad2[0x18];
} PrologueFadeChannel;
typedef struct {
    u8 pad[0x14];
    s32 pixel_data_addr;
    u8 pad2[4];
} PrologueSlideTex;
typedef struct {
    u8 pad[0x19A3C];
    s32 system_flags;
    u8 pad2[0x19A5C - 0x19A40];
    s32 status_flags;
} PrologueScenAGameState;
typedef struct {
    u8 pad0[0x19A3C];
    u32 system_flags;
    u8 pad19A40[0x1C];
    u32 status_flags;
} PrologueScenBGameState;
typedef struct {
    u8 state_flags;
    u8 layer_flags;
    u8 param_b;
    u8 sprite_idx;
    s32 timer_word;
    s32 rgb_color;
} PrologueScriptItem;
typedef struct {
    u16 tpage_ofs;
    u16 clut_ofs;
    u8 tex_u;
    u8 tex_v;
    u8 tex_w;
    u8 tex_h;
    u8 draw_w;
    u8 draw_h;
} PrologueSpriteDef;
typedef struct {
    union {
        s32 col;
        struct {
            u8 r, g, b, code;
        } c;
    } u0;
    s16 x0, y0;
    u8 u0_, v0;
    s16 clut;
    s16 x1, y1;
    u8 u1, v1;
    s16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad26;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad34;
    F5_PTR_CELL(void) tex;
} PrologueTextPoly;
typedef struct {
    u8 pad0[0x18204];
    s32 ot_gfx_ptr;
    u8 pad18208[0x330];
    u8 frame_buf_idx;
} PrologueRenderGameState;

typedef void (*PrologueHandlerFn)(void);

extern u8 g_game_state[];
extern u8 g_screen_fade_ctrl[];
extern volatile s32 g_zlib_heap_base;
extern F5_PTR_CELL(u8) g_arena_room_scratch_buf;
extern F5_PTR_CELL(void) g_bgm_room_track_pair_ptr;
extern u32 g_prologue_total_frames;
extern F5_PTR_CELL(void) g_prologue_active_script_ptr;
extern PrologueBlankTexDesc g_prologue_blank_bg_tex;
extern PrologueTexDesc g_prologue_slide0_tex;
extern PrologueTexDesc g_prologue_slide1_tex;
extern PrologueTexDesc g_prologue_slide2_tex;
extern PrologueTexDesc g_prologue_slide3_tex;
extern PrologueTexDesc g_prologue_slide4_tex;
extern PrologueTexDesc g_prologue_text_sheet_b_tex;
extern PrologueTexDesc g_prologue_active_text_tex;
extern PrologueGameStateHi g_game_state_hi;
extern F5_FPTR_CELL(PrologueHandlerFn) k_prologue_fade_handlers[];
extern F5_FPTR_CELL(PrologueHandlerFn) k_prologue_scenario_handlers[];
extern u8 g_prologue_fade_flags;
extern u8 g_prologue_skip_allowed;
extern u8 g_prologue_fade_state;
extern u8 g_prologue_fade_channel;
extern u8 g_prologue_skip_phase;
extern u16 g_prologue_step_idx;
extern u16 g_prologue_step_timer;
extern u16 g_prologue_scenario_mode;
extern u16 g_prologue_saved_scenario_mode;
extern s32 g_prologue_saved_video_mode;
extern PrologueFadeChanSlot g_fade_channels[];
extern u8 g_snd_bgm_fade_state;
extern s16 g_prologue_sprite_count;
extern s32 g_prologue_sprite_vis_mask;
extern Blk5 k_prologue_slide_counts;
extern F5_PTR_CELL(u8) g_arena_asset_work_buf;
extern s32 g_pad_rumble_stop_req;
extern u8 g_screen_overlay_mode;
extern s32 g_gfx_zbuf_addr;
extern PrologueBgmSlotState g_snd_bgm_slot_states;
extern s32 k_prologue_script_scenario_a;
extern s32 k_prologue_script_leon_b;
extern s32 k_prologue_script_claire_b;
extern u16 k_prologue_bg_tex_ids[];
extern F5_PTR_CELL(u8) g_prologue_bg_scratch_buf;
extern F5_PTR_CELL(u8) g_prologue_pal_scratch_buf;
extern PrologueTexDesc g_prologue_text_sheet_a_tex;
extern u16 g_prologue_scroll_slow_timer;
extern u16 g_prologue_scroll_fast_timer;
extern u8 g_rom_voice_volume;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern PrologueSpriteDef k_prologue_text_sprite_defs[];
extern s16 g_prologue_scroll_slow_delta;
extern s16 g_prologue_scroll_fast_delta;
extern PrologueTextPoly g_prologue_text_poly_bufs[][32];

extern s32 fade_is_channel_done(s32);
extern void fade_set_bg_clear_mode(s32, s32);
extern void fade_start_channel(s32, s32, s32, s32);
extern void task_sleep(s32);
extern void rom_voice_stop(void);
extern s32 gfx_get_video_mode_idx(void);
extern void n64_sched_set_audio_pause(s32);
extern void bgm_ctrl_select_stage_bgm_table(void);
extern void sndmgr_fade_out_bgm(s32, s32);
extern void main_queue_video_mode(s32);
extern void gfx_cam_set_projection(s32);
extern void *prim_load_rom_tex(void *, PrologueTexDesc *, s32, s32);
extern void task_suspend(s32);
extern s32 sndmgr_load_main_bgm(void);
extern void re2_memset(void *, s32, s32);
extern void gfx_reset_bg_sprite_format(void);
extern void task_exit(void);
extern void task_resume(s32);
extern void bgm_ctrl_stop_all_se(void);
extern void sndmgr_exec_bgm_cmd(s32);
extern void rom_voice_play(s32, s32);
extern void gfx_config_bg_fade_slot(s32, s32, void *);
extern void fmvplay_start_movie(s32);
extern void prim_reset_rdp_cache(void);
extern void *prim_draw_poly_ft4_quad(void *, PrologueTextPoly *, s32);
void prologue_init_sequence(void);
void prologue_cleanup_and_exit(void);
void prologue_step_fade_out(void);
void prologue_render_text_sprites(void);
void prologue_set_sprite_mask_state(s8 state_flags, u8 clear_unmasked);
void prologue_setup_fade_channel(s32 chan_idx, s16 alpha, s32 color, void *rect_ptr);

void prologue_main_entry(void) {
    u16 saved = ((PrologueMainGameState *)g_game_state)->cur_stage_id;
    s32 *pa = &g_prologue_saved_video_mode;

    *pa = gfx_get_video_mode_idx();
    ((PrologueMainGameState *)g_game_state)->cur_stage_id = -1;
    bgm_ctrl_select_stage_bgm_table();
    ((PrologueMainGameState *)g_game_state)->cur_stage_id = saved;
    prologue_init_sequence();
    n64_sched_set_audio_pause(1);
    while (1) {
        if (g_prologue_total_frames >= PROLOGUE_SKIP_MIN_FRAMES_U && g_prologue_skip_allowed != 0 && (g_game_state_hi.pad_trigger & PROLOGUE_PAD_SKIP_MASK)) {
            if (g_prologue_skip_phase == 0) {
                g_prologue_skip_phase = 1;
                if (g_game_state_hi.voice_status_flags & PROLOGUE_VOICE_ACTIVE_BIT) {
                    rom_voice_stop();
                }
                sndmgr_fade_out_bgm(PROLOGUE_BGM_FADE_FRAMES, PROLOGUE_BGM_FADE_STEP);
                g_prologue_fade_flags = 8;
                ((PrologueFadeCtrl *)g_screen_fade_ctrl)->fade_override_flag = 1;
                g_prologue_fade_channel = 0;
                g_prologue_fade_flags = 0;
                prologue_step_fade_out();
                g_prologue_fade_channel = 3;
                g_prologue_fade_flags = 0;
                prologue_step_fade_out();
                g_prologue_step_timer = 0;
                g_prologue_saved_scenario_mode = g_prologue_scenario_mode;
                switch (g_prologue_scenario_mode) {
                case PROLOGUE_SCEN_LEON_A:
                case PROLOGUE_SCEN_CLAIRE_A:
                    g_prologue_step_idx = PROLOGUE_A_STEP_START_FMV_OPENING;
                    break;
                case PROLOGUE_SCEN_LEON_B:
                    g_prologue_step_idx = PROLOGUE_LB_STEP_START_FMV_OPENING;
                    break;
                case PROLOGUE_SCEN_CLAIRE_B:
                    g_prologue_step_idx = PROLOGUE_CB_STEP_START_FMV_OPENING;
                    break;
                }
                g_prologue_scenario_mode = PROLOGUE_SCEN_SKIP;
            }
            { u8 t2c = g_prologue_skip_phase; if (t2c == 2) {
                u16 four = (u16)(PROLOGUE_SCEN_SKIP + (((u32)t2c << 1) & 1U));
                g_prologue_saved_scenario_mode = four;
                g_prologue_scenario_mode = four;
                g_prologue_skip_phase = 3;
                g_prologue_fade_state = 3;
            } }
        }
        F5_FPTR_GET(k_prologue_fade_handlers[g_prologue_fade_state], PrologueHandlerFn)();
        F5_FPTR_GET(k_prologue_scenario_handlers[g_prologue_scenario_mode], PrologueHandlerFn)();
        prologue_render_text_sprites();
        g_prologue_total_frames++;
        if (g_prologue_total_frames == PROLOGUE_FRAME_MAX_U) {
            g_prologue_total_frames = PROLOGUE_SKIP_MIN_FRAMES;
        }
        task_sleep(1);
    }
}

void prologue_handle_skip_fade(void) {
    PrologueScriptItem *item;
    u32 idx;

    item = F5_PTR_GET(g_prologue_active_script_ptr, PrologueScriptItem);
    idx = 0;
    do {
        if (item->layer_flags & PROLOGUE_SPR_LAYER_CLEAR_BIT) {
            item->state_flags = 0;
        }
        idx += 1;
        item += 1;
    } while (idx < (u32) g_prologue_sprite_count);
    if (g_prologue_skip_phase == 1) {
        g_prologue_total_frames = 0;
        if ((g_snd_bgm_fade_state == 0) && ((fade_is_channel_done(0) != 0) || (g_fade_channels[0].alpha == S16_MAX_VAL))) {
            g_prologue_sprite_vis_mask = 0;
            prologue_set_sprite_mask_state(0, 1);
            g_prologue_skip_phase = 2;
            g_prologue_step_timer = PROLOGUE_SKIP_DELAY_FRAMES;
            g_prologue_scenario_mode = g_prologue_saved_scenario_mode;
        }
    }
}

void prologue_init_sequence(void) {
    u8 pad10[16];
    u8 slide_buf[8];
    Blk5 slide_counts;
    s16 stage_bgm_pair;
    u8 *p;
    u8 *saved;

    (void)pad10;
    g_zlib_heap_base = g_gfx_zbuf_addr;
    p = F5_PTR_GET(g_arena_asset_work_buf, u8) + PROLOGUE_BG_SCRATCH_OFS;
    task_sleep(1);

    p = F5_PTR(u8, (F5_PTR_ADDR(p) + BIT_MASK_4) & ~BIT_MASK_4);
    F5_PTR_SET(g_prologue_bg_scratch_buf, u8, p);
    while (p < F5_PTR_GET(g_arena_asset_work_buf, u8) + PROLOGUE_BG_SCRATCH_END_OFS) {
        *p++ = 0;
    }
    p = F5_PTR(u8, (F5_PTR_ADDR(p) + BIT_MASK_4) & ~BIT_MASK_4);
    F5_PTR_SET(g_prologue_pal_scratch_buf, u8, p);
    while (p < F5_PTR_GET(g_arena_asset_work_buf, u8) + PROLOGUE_PAL_SCRATCH_END_OFS) {
        *p++ = 0;
    }

    g_prologue_blank_bg_tex.tex_stride = RE2_SCREEN_WIDTH;
    g_prologue_blank_bg_tex.tex_width = RE2_SCREEN_WIDTH;
    g_prologue_blank_bg_tex.tex_height = RE2_SCREEN_HEIGHT;
    g_prologue_blank_bg_tex.tex_format = 1;
    re2_memset(slide_buf, 0, 5);
    slide_counts = k_prologue_slide_counts;
    task_suspend(0);
    fade_set_bg_clear_mode(2, 1);
    g_pad_rumble_stop_req = 1;
    ((PrologueInitGameState *)g_game_state)->status_flags |= PROLOGUE_STATUS_ACTIVE_BIT;
    gfx_cam_set_projection(PROLOGUE_CAM_PROJ_DIST);

    g_screen_overlay_mode = 0;
    g_prologue_skip_allowed = 1;
    g_prologue_fade_channel = 0;
    g_prologue_fade_state = 1;
    g_prologue_step_idx = 0;
    g_prologue_step_timer = 0;
    g_prologue_sprite_vis_mask = 0;
    g_prologue_scroll_slow_timer = 0;
    g_prologue_scroll_fast_timer = 0;
    g_prologue_skip_phase = 0;
    g_prologue_total_frames = 0;
    g_prologue_fade_flags = 0;
    main_queue_video_mode(0);
    task_sleep(1);

    if (((PrologueInitGameState *)g_game_state)->system_flags & PROLOGUE_SYS_FLAG_OVERRIDE) {
        if (((PrologueInitGameState *)g_game_state)->system_flags & 8) {
            g_prologue_fade_state = 3;
            g_prologue_scenario_mode = PROLOGUE_SCEN_SKIP;
        } else if (((PrologueInitGameState *)g_game_state)->status_flags < 0) {
            if (((PrologueInitGameState *)g_game_state)->status_flags & PROLOGUE_STATUS_SCENARIO_B_BIT) {
                g_prologue_scenario_mode = PROLOGUE_SCEN_CLAIRE_B;
            } else {
                g_prologue_scenario_mode = PROLOGUE_SCEN_CLAIRE_A;
            }
        } else {
            if (((PrologueInitGameState *)g_game_state)->status_flags & PROLOGUE_STATUS_SCENARIO_B_BIT) {
                g_prologue_scenario_mode = PROLOGUE_SCEN_LEON_B;
            } else {
                g_prologue_scenario_mode = PROLOGUE_SCEN_LEON_A;
            }
        }
    } else if (((PrologueInitGameState *)g_game_state)->system_flags & 8) {
        g_prologue_fade_state = 3;
        g_prologue_scenario_mode = PROLOGUE_SCEN_SKIP;
    } else {
        stage_bgm_pair = ((PrologueInitGameState *)g_game_state)->stage_id - PROLOGUE_STAGE_BASE_ID;
        switch ((u16)stage_bgm_pair) {
        case PROLOGUE_STAGE_SCENARIO_A:
            if (((PrologueInitGameState *)g_game_state)->status_flags < 0) {
                g_prologue_scenario_mode = PROLOGUE_SCEN_CLAIRE_A;
            } else {
                g_prologue_scenario_mode = PROLOGUE_SCEN_LEON_A;
            }
            break;
        case PROLOGUE_STAGE_SCENARIO_B:
            if (((PrologueInitGameState *)g_game_state)->status_flags < 0) {
                g_prologue_scenario_mode = PROLOGUE_SCEN_CLAIRE_B;
            } else {
                g_prologue_scenario_mode = PROLOGUE_SCEN_LEON_B;
            }
            break;
        default:
            prologue_cleanup_and_exit();
            break;
        }
    }

    ((PrologueInitGameState *)g_game_state)->bg_slide_dirty = 0;
    stage_bgm_pair = 0;
    switch (g_prologue_scenario_mode) {
    case PROLOGUE_SCEN_LEON_A:
    case PROLOGUE_SCEN_CLAIRE_A: {
        u16 *t14;
        saved = F5_PTR_GET(((PrologueInitGameState *)g_game_state)->heap_cursor, u8);
        stage_bgm_pair = PROLOGUE_BGM_PAIR_SCEN_A;
        F5_PTR_SET(g_bgm_room_track_pair_ptr, void, &stage_bgm_pair);
        g_snd_bgm_slot_states.slot_flags = 0;
        g_snd_bgm_slot_states.vol_target = PROLOGUE_BGM_INIT_VOL;
        g_snd_bgm_slot_states.vol_cur = PROLOGUE_BGM_INIT_VOL;
        F5_PTR_SET(((PrologueInitGameState *)g_game_state)->heap_cursor, u8, F5_PTR_GET(g_arena_room_scratch_buf, u8) + PROLOGUE_BGM_SCRATCH_OFS);
        sndmgr_load_main_bgm();
        F5_PTR_SET(((PrologueInitGameState *)g_game_state)->heap_cursor, u8, saved);
        g_prologue_sprite_count = PROLOGUE_SPR_CNT_SCEN_A;
        F5_PTR_SET(g_prologue_active_script_ptr, void, &k_prologue_script_scenario_a);
        prim_load_rom_tex(F5_PTR_GET(g_arena_room_scratch_buf, u8), &g_prologue_slide0_tex, k_prologue_bg_tex_ids[0], 0);
        prim_load_rom_tex(F5_PTR_GET(g_arena_room_scratch_buf, u8) + PROLOGUE_SLIDE1_BUF_OFS, &g_prologue_slide1_tex, k_prologue_bg_tex_ids[1], 0);
        prim_load_rom_tex(F5_PTR_GET(g_arena_room_scratch_buf, u8) + PROLOGUE_SLIDE2_BUF_OFS, &g_prologue_slide2_tex, k_prologue_bg_tex_ids[2], 0);
        prim_load_rom_tex(F5_PTR_GET(g_arena_room_scratch_buf, u8) + PROLOGUE_SLIDE3_BUF_OFS, &g_prologue_slide3_tex, k_prologue_bg_tex_ids[3], 0);
        prim_load_rom_tex(F5_PTR_GET(g_arena_room_scratch_buf, u8) + PROLOGUE_SLIDE4_BUF_OFS, &g_prologue_slide4_tex, k_prologue_bg_tex_ids[4], 0);
        break;
    }
    case PROLOGUE_SCEN_LEON_B: {
        saved = F5_PTR_GET(((PrologueInitGameState *)g_game_state)->heap_cursor, u8);
        stage_bgm_pair = PROLOGUE_BGM_PAIR_SCEN_B;
        F5_PTR_SET(g_bgm_room_track_pair_ptr, void, &stage_bgm_pair);
        g_snd_bgm_slot_states.slot_flags = 0;
        g_snd_bgm_slot_states.vol_target = PROLOGUE_BGM_INIT_VOL;
        g_snd_bgm_slot_states.vol_cur = PROLOGUE_BGM_INIT_VOL;
        F5_PTR_SET(((PrologueInitGameState *)g_game_state)->heap_cursor, u8, F5_PTR_GET(g_arena_room_scratch_buf, u8));
        sndmgr_load_main_bgm();
        F5_PTR_SET(((PrologueInitGameState *)g_game_state)->heap_cursor, u8, saved);
        g_prologue_sprite_count = PROLOGUE_SPR_CNT_LEON_B;
        F5_PTR_SET(g_prologue_active_script_ptr, void, &k_prologue_script_leon_b);
        prim_load_rom_tex(F5_PTR_GET(g_arena_room_scratch_buf, u8), &g_prologue_slide0_tex, k_prologue_bg_tex_ids[8], 0);
        prim_load_rom_tex(F5_PTR_GET(g_arena_room_scratch_buf, u8) + PROLOGUE_SLIDE1_BUF_OFS, &g_prologue_slide1_tex, k_prologue_bg_tex_ids[9], 0);
        break;
    }
    case PROLOGUE_SCEN_CLAIRE_B: {
        ((PrologueInitGameState *)g_game_state)->bg_slide_dirty = -1;
        ((PrologueInitGameState *)g_game_state)->bg_slide_idx = slide_counts.b[4];
        task_sleep(1);
        saved = F5_PTR_GET(((PrologueInitGameState *)g_game_state)->heap_cursor, u8);
        stage_bgm_pair = PROLOGUE_BGM_PAIR_SCEN_B;
        F5_PTR_SET(g_bgm_room_track_pair_ptr, void, &stage_bgm_pair);
        g_snd_bgm_slot_states.slot_flags = 0;
        g_snd_bgm_slot_states.vol_target = PROLOGUE_BGM_INIT_VOL;
        g_snd_bgm_slot_states.vol_cur = PROLOGUE_BGM_INIT_VOL;
        F5_PTR_SET(((PrologueInitGameState *)g_game_state)->heap_cursor, u8, F5_PTR_GET(g_arena_room_scratch_buf, u8) + PROLOGUE_BGM_SCRATCH_OFS);
        sndmgr_load_main_bgm();
        F5_PTR_SET(((PrologueInitGameState *)g_game_state)->heap_cursor, u8, saved);
        g_prologue_sprite_count = PROLOGUE_SPR_CNT_CLAIRE_B;
        F5_PTR_SET(g_prologue_active_script_ptr, void, &k_prologue_script_claire_b);
        prim_load_rom_tex(F5_PTR_GET(g_arena_room_scratch_buf, u8), &g_prologue_slide0_tex, k_prologue_bg_tex_ids[7], 0);
        prim_load_rom_tex(F5_PTR_GET(g_arena_room_scratch_buf, u8) + PROLOGUE_SLIDE1_BUF_OFS, &g_prologue_slide1_tex, k_prologue_bg_tex_ids[9], 0);
        break;
    }
    }

    prim_load_rom_tex(F5_PTR(void, (F5_PTR_ADDR(prim_load_rom_tex(F5_PTR_GET(g_arena_asset_work_buf, u8) + PROLOGUE_BG_SCRATCH_OFS, &g_prologue_text_sheet_a_tex, PROLOGUE_TEX_ID_TEXT_A, 1)) + 7) & ~7), &g_prologue_text_sheet_b_tex, PROLOGUE_TEX_ID_TEXT_B, 1);
    g_prologue_active_text_tex = g_prologue_text_sheet_a_tex;
    g_zlib_heap_base = 0;
    g_prologue_slide0_tex.pixel_data_addr -= PROLOGUE_SLIDE_PIXEL_Y_BIAS;
    g_prologue_slide1_tex.pixel_data_addr -= PROLOGUE_SLIDE_PIXEL_Y_BIAS;
    g_prologue_slide2_tex.pixel_data_addr -= PROLOGUE_SLIDE_PIXEL_Y_BIAS;
    g_prologue_slide3_tex.pixel_data_addr -= PROLOGUE_SLIDE_PIXEL_Y_BIAS;
    g_prologue_slide4_tex.pixel_data_addr -= PROLOGUE_SLIDE_PIXEL_Y_BIAS;
}

void prologue_cleanup_and_exit(void) {
    u16 empty_bgm_pair;
    s32 flag;

    g_zlib_heap_base = g_gfx_bg_zbuf_scratch_addr;
    while (1) {
        flag = 0;
        if (fade_is_channel_done(0) == 0 && ((PrologueCleanupFadeCtrl *)g_screen_fade_ctrl)->chan0_alpha != S16_MAX_VAL) {
            flag = (fade_is_channel_done(3) == 0);
        }
        if (flag == 0) {
            break;
        }
        task_sleep(1);
    }
    n64_sched_set_audio_pause(0);
    task_sleep(1);
    if (((PrologueCleanupGameState *)g_game_state)->status_flags & PROLOGUE_VOICE_ACTIVE_BIT) {
        rom_voice_stop();
    }
    empty_bgm_pair = PROLOGUE_BGM_PAIR_NONE;
    F5_PTR_SET(g_bgm_room_track_pair_ptr, void, &empty_bgm_pair);
    sndmgr_load_main_bgm();
    bgm_ctrl_stop_all_se();
    g_pad_rumble_stop_req = 1;
    ((PrologueCleanupGameState *)g_game_state)->status_flags &= ~PROLOGUE_STATUS_ACTIVE_BIT;
    fade_set_bg_clear_mode(2, 1);
    gfx_reset_bg_sprite_format();
    main_queue_video_mode(PROLOGUE_VIDEO_MODE_EXIT);
    ((PrologueCleanupFadeCtrl *)g_screen_fade_ctrl)->fade_override_flag = 0;
    ((PrologueCleanupFadeCtrl *)g_screen_fade_ctrl)->fade_mask = -1;
    sndmgr_exec_bgm_cmd(PROLOGUE_BGM_CMD_VOL_NORMAL);
    g_rom_voice_volume = PROLOGUE_VOICE_VOL_NORMAL;
    task_resume(0);
    task_exit();
}

void prologue_step_fade_in(void) {
    if (g_prologue_fade_flags & 1) {
        if (fade_is_channel_done(g_prologue_fade_channel) != 0) {
            g_prologue_fade_state = 1;
            g_prologue_fade_flags ^= 1;
        }
    } else {
        fade_start_channel(g_prologue_fade_channel | PROLOGUE_FADE_CHAN_FLAG, -PROLOGUE_FADE_ALPHA_STEP, 7, 1);
        g_prologue_fade_state = 0;
        g_prologue_fade_flags |= 1;
        fade_set_bg_clear_mode(5, 0);
    }
}

void prologue_step_fade_out(void) {
    u8 flags;
    PrologueFadeChannel *base;
    PrologueFadeChannel *e;

    base = (PrologueFadeChannel *)g_screen_fade_ctrl;
    e = &base[g_prologue_fade_channel];
    if ((e->alpha_cur != S16_MAX_VAL) && ((u16) e->alpha_cur != S16_SIGN_BIT) && (e->alpha_step != PROLOGUE_FADE_ALPHA_STEP)) {
        if (g_prologue_fade_flags & 2) {
            if (fade_is_channel_done(g_prologue_fade_channel) != 0) {
                flags = g_prologue_fade_flags;
                g_prologue_fade_flags = flags & PROLOGUE_FADE_MASK_CLR_OUT;
                if (flags & 4) {
                    g_prologue_fade_state = 3;
                    g_prologue_sprite_vis_mask = 0;
                    prologue_set_sprite_mask_state(0, 1);
                } else {
                    if (flags & 8) {
                        g_prologue_fade_state = 1;
                    } else {
                        g_prologue_fade_state = 0;
                    }
                    g_prologue_fade_flags &= PROLOGUE_FADE_MASK_CLR_HOLD;
                }
                fade_set_bg_clear_mode(5, 0);
            }
        } else {
            if ((F5_PTR_ADDR(e) << 1) & 1U) {
                g_prologue_fade_channel = 0;
            }
            fade_start_channel(g_prologue_fade_channel | PROLOGUE_FADE_CHAN_FLAG, PROLOGUE_FADE_ALPHA_STEP, 7, 1);
            g_prologue_fade_state = 2;
            g_prologue_fade_flags |= 2;
        }
    }
}

void prologue_idle_noop(void) {

}

void prologue_run_scenario_a(void) {
    switch (g_prologue_step_idx) {
    case PROLOGUE_A_STEP_INIT:
        prologue_setup_fade_channel(3, 0, PROLOGUE_FADE_COLOR_MASK, 0);
        sndmgr_exec_bgm_cmd(PROLOGUE_BGM_CMD_VOL_LOWER);
        g_rom_voice_volume = PROLOGUE_VOICE_VOL_LOWER;
        g_prologue_step_timer = 0;
        g_prologue_step_idx = PROLOGUE_A_STEP_SLIDE0_VOICE1;
        g_prologue_fade_channel = 3;
        break;
    case PROLOGUE_A_STEP_SLIDE0_VOICE1:
        if (g_prologue_step_timer == PROLOGUE_CUE_INITIAL_DELAY) {
            gfx_config_bg_fade_slot(1, 2, &g_prologue_slide0_tex);
            gfx_config_bg_fade_slot(0, 2, &g_prologue_blank_bg_tex);
            prologue_step_fade_in();
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V1_PLAY) {
            rom_voice_play(1, 1);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V1_SHOW) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_0_1;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 1);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V1_HIDE) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_0_1;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_SLIDE0_END) {
            g_prologue_slide0_tex.pixel_data_addr = (s32)F5_PTR_ADDR(F5_PTR_GET(g_arena_room_scratch_buf, u8) + PROLOGUE_SLIDE1_BUF_OFS);
            gfx_config_bg_fade_slot(0, 2, &g_prologue_slide0_tex);
            prologue_step_fade_out();
            g_prologue_fade_channel = 0;
            prologue_step_fade_in();
            g_prologue_fade_flags = 8;
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_2_5;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_SCROLL_IN, 0);
            g_prologue_step_idx = PROLOGUE_A_STEP_SLIDE1_SCROLL;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_SLIDE1_SCROLL:
        if ((g_prologue_step_timer & BIT_MASK_4) == 0) {
            g_prologue_slide1_tex.pixel_data_addr += RE2_SCREEN_WIDTH;
            gfx_config_bg_fade_slot(0, 2, &g_prologue_slide1_tex);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V2_PLAY) {
            rom_voice_play(1, 2);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V2_SHOW_A) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_6_7;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V2_HIDE_A) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_6_7;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V2_SHOW_B) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_8_9;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V2_HIDE_B) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_8_9;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
            prologue_step_fade_out();
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_SLIDE1_END) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_2_5;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_SCROLL_OUT, 0);
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_10;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_ZOOM_OUT_SHOW, 0);
            g_prologue_step_idx = PROLOGUE_A_STEP_SLIDE2_VOICE3;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_SLIDE2_VOICE3:
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V3_PLAY) {
            gfx_config_bg_fade_slot(1, 2, &g_prologue_slide2_tex);
            g_prologue_fade_channel = 3;
            prologue_step_fade_in();
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_11_14;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            rom_voice_play(1, 3);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V3_SHOW) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_15_16;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V3_HIDE_TITLE) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_10;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_ZOOM_OUT_HIDE, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V3_HIDE) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_15_16;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_SLIDE2_END) {
            gfx_config_bg_fade_slot(0, 2, &g_prologue_slide3_tex);
            g_prologue_fade_channel = 3;
            g_prologue_fade_flags = 0;
            prologue_step_fade_out();
            g_prologue_fade_channel = 0;
            prologue_step_fade_in();
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_11_14;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
            g_prologue_step_idx = PROLOGUE_A_STEP_SLIDE3_VOICE4;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_SLIDE3_VOICE4:
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V4_PLAY) {
            g_prologue_sprite_vis_mask = 0;
            prologue_set_sprite_mask_state(0, 1);
            rom_voice_play(1, 4);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V4_SHOW) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_17_18;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V4_HIDE) {
            g_prologue_active_text_tex = g_prologue_text_sheet_b_tex;
            g_prologue_fade_flags ^= 2;
            prologue_step_fade_out();
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_17_18;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_SLIDE3_END) {
            g_prologue_fade_flags = 8;
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_19;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_ZOOM_IN_SHOW, 0);
            g_prologue_step_idx = PROLOGUE_A_STEP_SLIDE4_FADE_OUT;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_SLIDE4_FADE_OUT:
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V5_PLAY) {
            gfx_config_bg_fade_slot(1, 2, &g_prologue_slide4_tex);
            g_prologue_fade_channel = 3;
            g_prologue_fade_flags = 0;
            prologue_step_fade_in();
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_20_23;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            rom_voice_play(1, 5);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V5_SHOW_A) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_24_25;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V5_HIDE_A) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_24_25;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V5_SHOW_B) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_26_27;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V5_HIDE_TITLE) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_19;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_ZOOM_IN_HIDE, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_V5_HIDE_B) {
            g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_26_27;
            prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
        }
        if (g_prologue_step_timer == PROLOGUE_A_CUE_SLIDE4_FADEOUT) {
            sndmgr_fade_out_bgm(PROLOGUE_BGM_FADE_FRAMES, PROLOGUE_BGM_FADE_STEP);
            g_prologue_fade_flags = 8;
            g_prologue_skip_allowed = 0;
            g_prologue_skip_phase = 2;
            prologue_step_fade_out();
        }
        if (g_prologue_step_timer >= PROLOGUE_A_CUE_SLIDE4_WAIT_END) {
            if (fade_is_channel_done(g_prologue_fade_channel) != 0) {
                g_prologue_skip_allowed = 1;
                g_prologue_sprite_vis_mask = 0;
                prologue_set_sprite_mask_state(0, 1);
                g_prologue_step_idx = PROLOGUE_A_STEP_START_FMV_OPENING;
                g_prologue_step_timer = 0;
            }
        }
        break;
    case PROLOGUE_A_STEP_START_FMV_OPENING:
        if (g_prologue_step_timer == PROLOGUE_FMV_START_DELAY && g_snd_bgm_fade_state == 0) {
            g_pad_rumble_stop_req = 1;
            ((PrologueScenAGameState *)g_game_state)->status_flags &= ~PROLOGUE_STATUS_ACTIVE_BIT;
            n64_sched_set_audio_pause(0);
            fmvplay_start_movie(PROLOGUE_FMV_ID_OPENING);
            g_prologue_step_idx = PROLOGUE_A_STEP_WAIT_FMV_OPENING;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_WAIT_FMV_OPENING:
        if (!(((PrologueScenAGameState *)g_game_state)->system_flags & PROLOGUE_SYS_FLAG_FMV_ACTIVE)) {
            n64_sched_set_audio_pause(1);
            g_prologue_step_idx = PROLOGUE_A_STEP_START_FMV_INTRO;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_START_FMV_INTRO:
        if (g_prologue_step_timer == 1) {
            n64_sched_set_audio_pause(0);
            fmvplay_start_movie(PROLOGUE_FMV_ID_INTRO_A);
            g_prologue_step_idx = PROLOGUE_A_STEP_WAIT_FMV_INTRO;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_WAIT_FMV_INTRO:
        if (!(((PrologueScenAGameState *)g_game_state)->system_flags & PROLOGUE_SYS_FLAG_FMV_ACTIVE)) {
            n64_sched_set_audio_pause(1);
            g_prologue_step_idx = PROLOGUE_A_STEP_FINISH;
            g_prologue_step_timer = 0;
        }
        break;
    case PROLOGUE_A_STEP_FINISH:
        if (g_prologue_step_timer == PROLOGUE_CUE_FINISH_DELAY) {
            g_prologue_fade_state = 3;
            g_prologue_scenario_mode = PROLOGUE_SCEN_SKIP;
        }
        break;
    }
    g_prologue_step_timer++;
}

void prologue_run_leon_b(void) {
    switch (g_prologue_step_idx) {
        case PROLOGUE_LB_STEP_INIT:
            prologue_setup_fade_channel(3, 0, PROLOGUE_FADE_COLOR_MASK, 0);
            sndmgr_exec_bgm_cmd(PROLOGUE_BGM_CMD_VOL_LOWER);
            g_rom_voice_volume = PROLOGUE_VOICE_VOL_LOWER;
            g_prologue_step_timer = 0;
            g_prologue_step_idx = PROLOGUE_LB_STEP_VOICE6;
            g_prologue_fade_channel = 3;
            break;
        case PROLOGUE_LB_STEP_VOICE6:
            if (g_prologue_step_timer == PROLOGUE_CUE_INITIAL_DELAY) {
                rom_voice_play(1, 6);
            }
            if (g_prologue_step_timer == PROLOGUE_B_CUE_V6_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_0_1;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_B_CUE_V6_END) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_0_1;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_LB_STEP_VOICE7_8;
            }
            break;
        case PROLOGUE_LB_STEP_VOICE7_8:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, 7);
            }
            if (g_prologue_step_timer == PROLOGUE_B_CUE_SUB_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_2_3;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_V8_PLAY) {
                rom_voice_play(1, 8);
            }
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_V7_8_END) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_2_3;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
                gfx_config_bg_fade_slot(0, 2, &g_prologue_blank_bg_tex);
                gfx_config_bg_fade_slot(1, 2, &g_prologue_slide0_tex);
                prologue_step_fade_in();
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_LB_STEP_SLIDE0_VOICE9;
            }
            break;
        case PROLOGUE_LB_STEP_SLIDE0_VOICE9:
            if (g_prologue_step_timer == PROLOGUE_B_CUE_SLIDE0_VOICE) {
                rom_voice_play(1, 9);
            }
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_V9_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_4_5;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_V9_HIDE) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_4_5;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_SLIDE0_END) {
                prologue_step_fade_out();
                g_prologue_fade_flags = 8;
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_LB_STEP_VOICE10;
            }
            break;
        case PROLOGUE_LB_STEP_VOICE10:
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_V10_PLAY) {
                rom_voice_play(1, PROLOGUE_VOICE_LINE_10);
            }
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_V10_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_6_7;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_V10_END) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_6_7;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_LB_STEP_VOICE11;
            }
            break;
        case PROLOGUE_LB_STEP_VOICE11:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, PROLOGUE_VOICE_LINE_11);
            }
            if (g_prologue_step_timer == PROLOGUE_B_CUE_SUB_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_8_9;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_V11_END) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_8_9;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
                gfx_config_bg_fade_slot(1, 2, &g_prologue_slide1_tex);
                prologue_step_fade_in();
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_LB_STEP_SLIDE1_FADE_OUT;
            }
            break;
        case PROLOGUE_LB_STEP_SLIDE1_FADE_OUT:
            if (g_prologue_step_timer == PROLOGUE_B_CUE_SLIDE0_VOICE) {
                rom_voice_play(1, PROLOGUE_VOICE_LINE_12);
            }
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_V12_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_10_11;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_V12_HIDE) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_10_11;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_LB_CUE_SLIDE1_FADEOUT) {
                sndmgr_fade_out_bgm(PROLOGUE_BGM_FADE_FRAMES, PROLOGUE_BGM_FADE_STEP);
                g_prologue_fade_flags = 8;
                prologue_step_fade_out();
                g_prologue_skip_allowed = 0;
                g_prologue_skip_phase = 2;
            }
            if (g_prologue_step_timer >= PROLOGUE_LB_CUE_SLIDE1_WAIT_END) {
                if (fade_is_channel_done(g_prologue_fade_channel) != 0) {
                    g_prologue_sprite_vis_mask = 0;
                    prologue_set_sprite_mask_state(0, 1);
                    g_prologue_skip_allowed = 1;
                    g_prologue_step_idx = PROLOGUE_LB_STEP_START_FMV_OPENING;
                    g_prologue_step_timer = 0;
                }
            }
            break;
        case PROLOGUE_LB_STEP_START_FMV_OPENING:
            if (g_prologue_step_timer == PROLOGUE_FMV_START_DELAY && g_snd_bgm_fade_state == 0) {
                g_pad_rumble_stop_req = 1;
                ((PrologueScenBGameState *)g_game_state)->status_flags &= ~PROLOGUE_STATUS_ACTIVE_BIT;
                n64_sched_set_audio_pause(0);
                fmvplay_start_movie(PROLOGUE_FMV_ID_OPENING);
                g_prologue_step_idx = PROLOGUE_LB_STEP_WAIT_FMV_OPENING;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_LB_STEP_WAIT_FMV_OPENING:
            if (!(((PrologueScenBGameState *)g_game_state)->system_flags & PROLOGUE_SYS_FLAG_FMV_ACTIVE)) {
                n64_sched_set_audio_pause(1);
                g_prologue_step_idx = PROLOGUE_LB_STEP_START_FMV_INTRO;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_LB_STEP_START_FMV_INTRO:
            if (g_prologue_step_timer == 1) {
                n64_sched_set_audio_pause(0);
                fmvplay_start_movie(PROLOGUE_FMV_ID_INTRO_B);
                g_prologue_step_idx = PROLOGUE_LB_STEP_WAIT_FMV_INTRO;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_LB_STEP_WAIT_FMV_INTRO:
            if (!(((PrologueScenBGameState *)g_game_state)->system_flags & PROLOGUE_SYS_FLAG_FMV_ACTIVE)) {
                n64_sched_set_audio_pause(1);
                g_prologue_step_idx = PROLOGUE_LB_STEP_FINISH;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_LB_STEP_FINISH:
            if (g_prologue_step_timer == PROLOGUE_CUE_FINISH_DELAY) {
                g_prologue_fade_state = 3;
                g_prologue_scenario_mode = PROLOGUE_SCEN_SKIP;
            }
            break;
    }
    g_prologue_step_timer++;
}

void prologue_run_claire_b(void) {
    switch (g_prologue_step_idx) {
        case PROLOGUE_CB_STEP_INIT:
            prologue_setup_fade_channel(3, 0, PROLOGUE_FADE_COLOR_MASK, 0);
            sndmgr_exec_bgm_cmd(PROLOGUE_BGM_CMD_VOL_LOWER);
            g_rom_voice_volume = PROLOGUE_VOICE_VOL_LOWER;
            g_prologue_step_timer = 0;
            g_prologue_step_idx = PROLOGUE_CB_STEP_VOICE6;
            g_prologue_fade_channel = 3;
            break;
        case PROLOGUE_CB_STEP_VOICE6:
            if (g_prologue_step_timer == PROLOGUE_CUE_INITIAL_DELAY) {
                rom_voice_play(1, 6);
            }
            if (g_prologue_step_timer == PROLOGUE_B_CUE_V6_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_0_1;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_B_CUE_V6_END) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_0_1;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_CB_STEP_VOICE7;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE7:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, 7);
            }
            if (g_prologue_step_timer == PROLOGUE_B_CUE_SUB_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_2_3;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V7_END) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_2_3;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_CB_STEP_VOICE8;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE8:
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V8_PLAY) {
                rom_voice_play(1, 8);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V8_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_4_5;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V8_END) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_4_5;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_CB_STEP_VOICE9;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE9:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, 9);
            }
            if (g_prologue_step_timer == PROLOGUE_B_CUE_SUB_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_6_7;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V9_END) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_6_7;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
                gfx_config_bg_fade_slot(0, 2, &g_prologue_blank_bg_tex);
                gfx_config_bg_fade_slot(1, 2, &g_prologue_slide0_tex);
                prologue_step_fade_in();
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_CB_STEP_SLIDE0_VOICE14;
            }
            break;
        case PROLOGUE_CB_STEP_SLIDE0_VOICE14:
            if (g_prologue_step_timer == PROLOGUE_B_CUE_SLIDE0_VOICE) {
                rom_voice_play(1, PROLOGUE_VOICE_LINE_14);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_SLIDE0_END) {
                prologue_step_fade_out();
                g_prologue_fade_flags = 8;
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_CB_STEP_VOICE10;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE10:
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V10_PLAY) {
                rom_voice_play(1, PROLOGUE_VOICE_LINE_10);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V10_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_8_9;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V10_END) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_8_9;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_CB_STEP_VOICE11;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE11:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, PROLOGUE_VOICE_LINE_11);
            }
            if (g_prologue_step_timer == PROLOGUE_B_CUE_SUB_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_10_11;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V11_END) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_10_11;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_CB_STEP_VOICE12_SLIDE1;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE12_SLIDE1:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, PROLOGUE_VOICE_LINE_12);
            }
            if (g_prologue_step_timer == PROLOGUE_B_CUE_SUB_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_12_13;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_SLIDE1_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_12_13;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
                gfx_config_bg_fade_slot(1, 2, &g_prologue_slide1_tex);
                prologue_step_fade_in();
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V12_SHOW_B) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_14_15;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V12_HIDE_B) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_14_15;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V12_END) {
                g_prologue_step_timer = 0;
                g_prologue_step_idx = PROLOGUE_CB_STEP_VOICE13_FADE_OUT;
            }
            break;
        case PROLOGUE_CB_STEP_VOICE13_FADE_OUT:
            if (g_prologue_step_timer == 1) {
                rom_voice_play(1, PROLOGUE_VOICE_LINE_13);
            }
            if (g_prologue_step_timer == PROLOGUE_B_CUE_SUB_SHOW) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_16_17;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_IN, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_V13_HIDE) {
                g_prologue_sprite_vis_mask = PROLOGUE_SPR_MASK_16_17;
                prologue_set_sprite_mask_state(PROLOGUE_SPR_STATE_FADE_OUT, 0);
            }
            if (g_prologue_step_timer == PROLOGUE_CB_CUE_SLIDE1_FADEOUT) {
                sndmgr_fade_out_bgm(PROLOGUE_BGM_FADE_FRAMES, PROLOGUE_BGM_FADE_STEP);
                g_prologue_fade_flags = 8;
                prologue_step_fade_out();
                g_prologue_skip_allowed = 0;
                g_prologue_skip_phase = 2;
            }
            if (g_prologue_step_timer >= PROLOGUE_CB_CUE_SLIDE1_WAIT_END) {
                if (fade_is_channel_done(g_prologue_fade_channel) != 0) {
                    g_prologue_sprite_vis_mask = 0;
                    prologue_set_sprite_mask_state(0, 1);
                    g_prologue_skip_allowed = 1;
                    g_prologue_step_idx = PROLOGUE_CB_STEP_START_FMV_OPENING;
                    g_prologue_step_timer = 0;
                }
            }
            break;
        case PROLOGUE_CB_STEP_START_FMV_OPENING:
            if (g_prologue_step_timer == PROLOGUE_FMV_START_DELAY && g_snd_bgm_fade_state == 0) {
                g_pad_rumble_stop_req = 1;
                ((PrologueScenBGameState *)g_game_state)->status_flags &= ~PROLOGUE_STATUS_ACTIVE_BIT;
                n64_sched_set_audio_pause(0);
                fmvplay_start_movie(PROLOGUE_FMV_ID_OPENING);
                g_prologue_step_idx = PROLOGUE_CB_STEP_WAIT_FMV_OPENING;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_CB_STEP_WAIT_FMV_OPENING:
            if (!(((PrologueScenBGameState *)g_game_state)->system_flags & PROLOGUE_SYS_FLAG_FMV_ACTIVE)) {
                n64_sched_set_audio_pause(1);
                g_prologue_step_idx = PROLOGUE_CB_STEP_START_FMV_INTRO;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_CB_STEP_START_FMV_INTRO:
            if (g_prologue_step_timer == 1) {
                n64_sched_set_audio_pause(0);
                fmvplay_start_movie(PROLOGUE_FMV_ID_INTRO_B);
                g_prologue_step_idx = PROLOGUE_CB_STEP_WAIT_FMV_INTRO;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_CB_STEP_WAIT_FMV_INTRO:
            if (!(((PrologueScenBGameState *)g_game_state)->system_flags & PROLOGUE_SYS_FLAG_FMV_ACTIVE)) {
                n64_sched_set_audio_pause(1);
                g_prologue_step_idx = PROLOGUE_CB_STEP_FINISH;
                g_prologue_step_timer = 0;
            }
            break;
        case PROLOGUE_CB_STEP_FINISH:
            if (g_prologue_step_timer == PROLOGUE_CUE_FINISH_DELAY) {
                g_prologue_fade_state = 3;
                g_prologue_scenario_mode = PROLOGUE_SCEN_SKIP;
            }
            break;
    }
    g_prologue_step_timer++;
}

void prologue_render_text_sprites(void) {
    PrologueScriptItem *item;
    PrologueTextPoly *poly;
    s32 cnt;
    PrologueSpriteDef *spr;
    s32 col;
    s16 x, y;
    s16 x2, y2;
    s16 u2;
    u8 v2;
    PrologueTextPoly *cur;

    prim_reset_rdp_cache();
    if (g_prologue_scroll_slow_timer != 0) {
        g_prologue_scroll_slow_timer--;
        g_prologue_scroll_slow_delta = 0;
    } else {
        g_prologue_scroll_slow_timer = PROLOGUE_SCROLL_SLOW_INTERVAL;
        g_prologue_scroll_slow_delta = -1;
    }
    if (g_prologue_scroll_fast_timer != 0) {
        g_prologue_scroll_fast_timer--;
        g_prologue_scroll_fast_delta = 0;
    } else {
        g_prologue_scroll_fast_timer = 3;
        g_prologue_scroll_fast_delta = -1;
    }
    item = F5_PTR_GET(g_prologue_active_script_ptr, PrologueScriptItem);
    cnt = g_prologue_sprite_count;
    poly = g_prologue_text_poly_bufs[((PrologueRenderGameState *)g_game_state)->frame_buf_idx];
    do {
        cnt--;
        if (item->layer_flags & PROLOGUE_SPR_LAYER_CLEAR_BIT) {
            item->state_flags = 0;
        }
        if ((item->state_flags & 1) && ((item->layer_flags >> 4) == 2)) {
            spr = &k_prologue_text_sprite_defs[item->sprite_idx];
            if (item->state_flags & 4) {
                item->rgb_color += PROLOGUE_RGB_FADE_IN_STEP;
                if (item->rgb_color > PROLOGUE_RGB_MAX_THRESH) {
                    item->rgb_color = PROLOGUE_RGB_MAX_COLOR;
                    item->state_flags &= ~6;
                }
            }
            if (item->state_flags & 8) {
                item->rgb_color -= PROLOGUE_RGB_FADE_OUT_STEP;
                if (item->rgb_color <= 0) {
                    item->rgb_color = 0;
                    item->state_flags &= ~8;
                }
            }
            col = item->rgb_color + PROLOGUE_POLY_FT4_CODE_WORD;
            if (item->state_flags & PROLOGUE_SPR_FLAG_ZOOM_IN) {
                spr->draw_w -= g_prologue_scroll_fast_delta * 2;
                spr->draw_h -= g_prologue_scroll_fast_delta * 2;
            }
            if (item->state_flags & PROLOGUE_SPR_FLAG_ZOOM_OUT) {
                spr->draw_w += g_prologue_scroll_fast_delta * 2;
                spr->draw_h += g_prologue_scroll_fast_delta * 2;
            }
            x = (RE2_SCREEN_WIDTH - spr->draw_w) / 2;
            y = (RE2_SCREEN_HEIGHT - spr->draw_h) / 2;
            x2 = x + spr->draw_w;
            y2 = y + spr->draw_h;
            u2 = spr->tex_u + spr->tex_w;
            v2 = spr->tex_v + spr->tex_h;
            poly->u0.col = col;
            cur = poly;
            poly->x0 = x;
            poly->y0 = y;
            poly->u0_ = spr->tex_u;
            poly->v0 = spr->tex_v;
            poly->clut = 0;
            poly->x1 = x2;
            poly->y1 = y;
            poly->u1 = u2;
            poly->v1 = spr->tex_v;
            poly->tpage = spr->tpage_ofs + PROLOGUE_TEXT_TPAGE_BASE;
            poly->x2 = x;
            poly->y2 = y2;
            poly->u2 = spr->tex_u;
            poly->v2 = v2;
            poly->x3 = x2;
            poly->y3 = y2;
            poly->u3 = u2;
            poly->v3 = v2;
            F5_PTR_SET(poly->tex, void, &g_prologue_active_text_tex);
            poly->u0.c.code = 4;
            poly++;
            ((PrologueRenderGameState *)g_game_state)->ot_gfx_ptr = F5_PTR_ADDR(prim_draw_poly_ft4_quad(F5_PTR(void, ((PrologueRenderGameState *)g_game_state)->ot_gfx_ptr), cur, 0));
        }
        item++;
    } while (cnt != 0);
}

void prologue_set_sprite_mask_state(s8 state_flags, u8 clear_unmasked) {
    PrologueScriptItem *item;
    u32 idx;

    item = F5_PTR_GET(g_prologue_active_script_ptr, PrologueScriptItem);
    idx = 0;
    do {
        if (((u32) g_prologue_sprite_vis_mask >> idx) & 1) {
            item->state_flags = state_flags;
        } else if (clear_unmasked) {
            item->state_flags = 0;
        }
        if (item->layer_flags & PROLOGUE_SPR_LAYER_CLEAR_BIT) {
            item->state_flags = 0;
        }
        idx += 1;
        item += 1;
    } while (idx < (u32) g_prologue_sprite_count);
}

void prologue_setup_fade_channel(s32 chan_idx, s16 alpha, s32 color, void *rect_ptr) {
    PrologueFadeChanSlot *slot;
    PrologueFadeRect *rect = (PrologueFadeRect *)rect_ptr;

    slot = &g_fade_channels[chan_idx];
    slot->alpha = alpha;
    slot->color.word = color | (slot->color.bytes.code << 24);
    if (rect != NULL) {
        slot->rect.s.x = rect->x;
        slot->rect.s.y = rect->y;
        slot->rect.s.w = rect->w;
        slot->rect.s.h = rect->h;
        return;
    }
    slot->rect.w.xy = 0;
    slot->rect.w.wh = PROLOGUE_SCREEN_WH_PACKED;
}
