#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define TITLE_SYS_FLAG_TOFU_MODE      0x00000001
#define TITLE_SYS_FLAG_EXTRA_MODE     0x00000008
#define TITLE_SYS_FLAG_EASY_MODE      0x00000020
#define TITLE_SYS_FLAG_DEMO_PLAYBACK  0x00002000
#define TITLE_SYS_FLAG_SKIP_INTRO_OVL (TITLE_SYS_FLAG_DEMO_PLAYBACK | TITLE_SYS_FLAG_EXTRA_MODE)
#define TITLE_SYS_FLAG_NEW_GAME       0x00020000
#define TITLE_SYS_FLAG_GAMEPLAY_READY 0x40000000

#define TITLE_STATUS_FLAG_ACTIVE      0x00000040
#define TITLE_STATUS_FLAG_EXTRA       0x02000000
#define TITLE_STATUS_FLAG_ROOKIE      0x04000000
#define TITLE_STATUS_FLAG_SCENARIO_B  0x40000000

#define TITLE_EXTRA_SPAWN_X           (-0x1CFF)
#define TITLE_EXTRA_SPAWN_Z           (-0x5FAC)
#define TITLE_SCEN_A_SPAWN_X          0x4972
#define TITLE_SCEN_A_SPAWN_Z          (-0xC5C)
#define TITLE_SCEN_B_SPAWN_X          (-0x4600)
#define TITLE_SCEN_B_SPAWN_Z          (-0x54DA)
#define TITLE_SCEN_B_SPAWN_ROT_Y      0x190

#define TITLE_PL_ID_HUNK              12
#define TITLE_PL_ID_TOFU              13
#define TITLE_HP_DEFAULT              200
#define TITLE_HP_TOFU                 400
#define TITLE_FLOOR_HEIGHT_DIV        (-1800)
#define TITLE_INV_DEFAULT_SLOTS       8

typedef struct {
    s32 w[11];
} Chunk44;

typedef struct {
    u8 loop_mode;
    u8 pad01[0x47];
    u8 stage_no;
    u8 room_no;
    u8 cut_no;
    u8 equip_weapon_id;
    u8 equip_slot_idx;
    u8 pad_config_mode;
    u8 pl_id;
    Chunk44 inv_slots;
    u8 pad7C[2];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 rot_y;
    u8 pad86[0x708];
    u8 prev_pad_config;
} SaveBuf;



extern void fade_set_bg_clear_mode(s32, s32);
extern void em_mgr_init_overlay_tables(void);
extern void shadow_system_init(void);
extern s32 esp_system_init(void);
extern s32 mode_ovl_load_and_spawn(s32, s32);
extern void task_sleep(s32);
extern void pl_init_model_and_state(void *);
extern void rdt_room_load_all(void);
extern void rdt_room_reset_heap(void);
extern s32 n64_sched_wait_retrace(s32);
extern void scd_init_all_threads(void);
extern void bgm_ctrl_reset_bgm_slots(void);
extern void bgm_ctrl_load_player_se_bank(s32, s32);
extern void npcai_register_all_handlers(void);
extern s32 camutil_check_camera_zones(s32);
extern void camutil_switch_camera_cut(s32);
extern void statcore_init_player_inventory(void);
extern void statcore_init_session_flags(void);
extern void title_load_default_save(void);

typedef struct {
    u8 v;
} ByteWrap;

extern Re2GameState g_game_state;
extern Chunk44 g_player_inventory_slots;
extern Re2ScreenFadeCtrl g_screen_fade_ctrl;
extern u8 g_pad_control_scheme;
extern u8 g_pause_disable_flag;
extern ByteWrap g_title_return_mode;
extern Re2StatusWork g_stat_work;
extern SaveBuf g_gameloop_ctrl;
extern u8 g_title_keep_files_flag;

enum TitleScenarioId {
    SCENARIO_LEON_A         = 0,
    SCENARIO_LEON_B         = 1,
    SCENARIO_CLAIRE_A       = 2,
    SCENARIO_CLAIRE_B       = 3,
    SCENARIO_EXTRA_SURVIVOR = 4
};

void title_init_game_session(void) {
    Re2GameState *pG = &g_game_state;

    g_gameloop_ctrl.loop_mode = 3;
    g_pause_disable_flag = 0;
    fade_set_bg_clear_mode(2, 1);

    if (pG->status_flg < 0) {
        pG->scenario_idx = SCENARIO_CLAIRE_A;
    } else {
        pG->scenario_idx = SCENARIO_LEON_A;
    }
    if (g_game_state.status_flg & TITLE_STATUS_FLAG_SCENARIO_B) {
        g_game_state.scenario_idx++;
    }
    if (g_game_state.sys_flags & TITLE_SYS_FLAG_EXTRA_MODE) {
        g_game_state.status_flg |= TITLE_STATUS_FLAG_EXTRA;
        g_game_state.scenario_idx = SCENARIO_EXTRA_SURVIVOR;
    }
    if (!(g_game_state.sys_flags & TITLE_SYS_FLAG_SKIP_INTRO_OVL) && !RE2_WORLDSNAP_HYDRATING()) {
        mode_ovl_load_and_spawn(1, 5);
        task_sleep(1);
    }

    g_game_state.status_flg |= TITLE_STATUS_FLAG_ACTIVE;
    if (g_game_state.sys_flags & TITLE_SYS_FLAG_NEW_GAME) {
        if (g_game_state.sys_flags & TITLE_SYS_FLAG_EASY_MODE) {
            g_game_state.status_flg |= TITLE_STATUS_FLAG_ROOKIE;
        }
        title_load_default_save();
        if (g_game_state.sys_flags & TITLE_SYS_FLAG_EXTRA_MODE) {
            pG->stage_no = 2;
            pG->room_no = 4;
            pG->pl_col_x = TITLE_EXTRA_SPAWN_X;
            pG->pl_prev_x = TITLE_EXTRA_SPAWN_X;
            pG->player_pos_x.w = TITLE_EXTRA_SPAWN_X;
            pG->pl_col_z = TITLE_EXTRA_SPAWN_Z;
            pG->pl_prev_z = TITLE_EXTRA_SPAWN_Z;
            pG->player_pos_z.w = TITLE_EXTRA_SPAWN_Z;
            pG->pl_rot_y = ANGLE_180;
            pG->player_ground_y = 0;
            pG->player_pos_y.w = 0;
            pG->player_floor_idx = 0;
            pG->cam_id = 3;
            if (g_game_state.sys_flags & TITLE_SYS_FLAG_TOFU_MODE) {
                pG->player_char_id = TITLE_PL_ID_TOFU;
                pG->pl_hp = TITLE_HP_TOFU;
            } else {
                pG->player_char_id = TITLE_PL_ID_HUNK;
                pG->pl_hp = TITLE_HP_DEFAULT;
            }
        } else {
            if (!(g_game_state.status_flg & TITLE_STATUS_FLAG_SCENARIO_B)) {
                pG->stage_no = 0;
                pG->room_no = 0;
                pG->pl_col_x = TITLE_SCEN_A_SPAWN_X;
                pG->pl_prev_x = TITLE_SCEN_A_SPAWN_X;
                pG->player_pos_x.w = TITLE_SCEN_A_SPAWN_X;
                pG->pl_col_z = TITLE_SCEN_A_SPAWN_Z;
                pG->pl_prev_z = TITLE_SCEN_A_SPAWN_Z;
                pG->player_pos_z.w = TITLE_SCEN_A_SPAWN_Z;
                pG->player_ground_y = 0;
                pG->player_pos_y.w = 0;
                pG->pl_rot_y = ANGLE_180;
                pG->player_floor_idx = 0;
                pG->cam_id = 0;
                pG->extra_flags = TITLE_HP_DEFAULT;
                pG->partner_poison_flg = 0;
            } else {
                pG->room_no = 4;
                pG->stage_no = 0;
                pG->pl_col_x = TITLE_SCEN_B_SPAWN_X;
                pG->pl_prev_x = TITLE_SCEN_B_SPAWN_X;
                pG->player_pos_x.w = TITLE_SCEN_B_SPAWN_X;
                pG->pl_col_x = TITLE_SCEN_B_SPAWN_Z;
                pG->pl_prev_z = TITLE_SCEN_B_SPAWN_Z;
                pG->player_pos_z.w = TITLE_SCEN_B_SPAWN_Z;
                pG->player_ground_y = 0;
                pG->player_pos_y.w = 0;
                pG->pl_rot_y = TITLE_SCEN_B_SPAWN_ROT_Y;
                pG->player_floor_idx = 0;
                pG->cam_id = 0;
                pG->extra_flags = TITLE_HP_DEFAULT;
                pG->partner_poison_flg = 0;
            }
            pG->player_char_id = PL_CHAR_LEON;
            if (g_game_state.status_flg < 0) {
                pG->player_char_id = PL_CHAR_CLAIRE;
            }
            g_game_state.save_player_hp = TITLE_HP_DEFAULT;
            pG->pl_hp = TITLE_HP_DEFAULT;
        }
        pG->poison_flg = 0;
        pG->player_poison_tick = 0;
        g_title_keep_files_flag = 0;
        g_game_state.control_mode = g_pad_control_scheme;
        statcore_init_player_inventory();
    } else {
        if (g_game_state.sys_flags & TITLE_SYS_FLAG_DEMO_PLAYBACK) {
            g_game_state.sys_flags &= ~TITLE_SYS_FLAG_EASY_MODE;
            g_game_state.status_flg &= ~TITLE_STATUS_FLAG_ROOKIE;
            pG->stage_no = g_gameloop_ctrl.stage_no;
            pG->room_no = g_gameloop_ctrl.room_no;
            pG->cam_id = g_gameloop_ctrl.cut_no;
            g_stat_work.equip_item_id = pG->save_inv_cursor = g_gameloop_ctrl.equip_weapon_id;
            g_stat_work.equip_slot_idx = pG->save_inv_mode = g_gameloop_ctrl.equip_slot_idx;
            pG->player_char_id = g_gameloop_ctrl.pl_id;
            pG->player_pos_x.w = g_gameloop_ctrl.pos_x;
            pG->player_pos_y.w = g_gameloop_ctrl.pos_y;
            pG->player_pos_z.w = g_gameloop_ctrl.pos_z;
            pG->pl_rot_y = g_gameloop_ctrl.rot_y;
            pG->player_floor_idx = g_gameloop_ctrl.pos_y / TITLE_FLOOR_HEIGHT_DIV;
            pG->max_inv_slots = TITLE_INV_DEFAULT_SLOTS;
            g_player_inventory_slots = g_gameloop_ctrl.inv_slots;
            g_gameloop_ctrl.prev_pad_config = g_game_state.control_mode;
            g_game_state.save_player_hp = TITLE_HP_DEFAULT;
            g_game_state.control_mode = g_gameloop_ctrl.pad_config_mode;
            pG->pl_hp = TITLE_HP_DEFAULT;
            g_title_return_mode.v = 0;
        } else {
            pG->player_char_id = pG->save_player_id;
            pG->player_pos_x.w = (s16)pG->save_pos_x;
            pG->player_pos_y.w = (s16)pG->save_pos_y;
            pG->player_pos_z.w = (s16)pG->save_pos_z;
            pG->pl_rot_y = pG->save_rot_y;
            pG->player_floor_idx = (s16)pG->save_pos_y / TITLE_FLOOR_HEIGHT_DIV;
            pG->pl_hp = pG->save_player_hp;
        }
        g_game_state.prev_room_cut = INVALID_IDX_U8;
    }

    statcore_init_session_flags();
    switch (g_game_state.scenario_idx) {
    case SCENARIO_LEON_A:
    case SCENARIO_LEON_B:
        bgm_ctrl_load_player_se_bank(PL_CHAR_LEON, 0);
        break;
    case SCENARIO_CLAIRE_A:
    case SCENARIO_CLAIRE_B:
        bgm_ctrl_load_player_se_bank(PL_CHAR_CLAIRE, 0);
        break;
    case SCENARIO_EXTRA_SURVIVOR:
        if (g_game_state.sys_flags & TITLE_SYS_FLAG_TOFU_MODE) {
            bgm_ctrl_load_player_se_bank(TITLE_PL_ID_TOFU, 0);
        } else {
            bgm_ctrl_load_player_se_bank(TITLE_PL_ID_HUNK, 0);
        }
        break;
    }
    bgm_ctrl_reset_bgm_slots();
    esp_system_init();
    em_mgr_init_overlay_tables();
    rdt_room_reset_heap();
    RE2_PTR_SET(pG->target_actor_ptrs[0], void, &pG->pl_be_flag);
    pG->pl_be_flag = BE_FLAG_ALIVE;
    pG->morph_pool_ptr = pG->rdt_base;
    pl_init_model_and_state(&pG->pl_be_flag);
    npcai_register_all_handlers();
    shadow_system_init();
    scd_init_all_threads();
    rdt_room_load_all();
    g_game_state.sys_flags |= TITLE_SYS_FLAG_GAMEPLAY_READY;
    pG->start_frame = n64_sched_wait_retrace(-1);
    g_screen_fade_ctrl.fade_mode = 2;
    fade_set_bg_clear_mode(0, 0);
    g_screen_fade_ctrl.vi_hold_flag = 1;
    camutil_switch_camera_cut(pG->cam_id);
    camutil_check_camera_zones(1);
    RE2_WORLDSNAP_POST_INIT();
}
