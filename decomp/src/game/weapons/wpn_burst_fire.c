/* game/weapons/wpn_burst_fire.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define WPN_ID_MASK                 0xFFF
#define WPN_BURST_ANIM_CMD_BASE     0x700
#define WPN_BURST_ANIM_STEP_FLAG    0x200
#define WPN_BURST_STATE_AIM_READY   0x100
#define WPN_BURST_COMMON_FLAG_LIMIT 0x7E
#define WPN_BURST_BTN_FIRE          0x40
#define WPN_BURST_BTN_AIM           0x100
#define WPN_BURST_BTN_TURN_LEFT     0x08
#define WPN_BURST_BTN_TURN_RIGHT    0x02
#define WPN_BURST_TURN_SPEED        8
#define WPN_BURST_FRAME_SHOT2       3
#define WPN_BURST_FRAME_SHOT3       6
#define WPN_BURST_FRAME_END         10
#define WPN_BURST_END_BLEND_FRAMES  3
#define WPN_BURST_ANIM_AIM_UP       14
#define WPN_BURST_ANIM_AIM_MID      10
#define WPN_BURST_ANIM_AIM_DOWN     12

typedef struct {
    u8 pad_head[0x1028];
    u8 muzzle_flash_anchor[0x4B8];
    s32 aim_elevation_src;
} WeaponPartsBuf;
typedef struct {
    u32 flags;
    u8 pad04[2];
    union {
        s16 routine_state;
        struct {
            u8 routine_2;
            u8 routine_3;
        } sub;
    } state;
    u8 pad08[0x5E];
    u16 rot_y;
    u8 pad68[0x140];
    s16 water_level_y;
    u16 weapon_id_flags;
    u8 pad1AC[0x34];
    s32 fire_timer;
    s16 fire_sub_timer;
    u8 pad1E6[2];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 anim_frame;
            u8 blend_frames;
            u8 anim_flags;
        } b;
    } anim_seq_state;
    u8 pad1EC[4];
    u16 aim_pose_flags;
    u8 pad1F2[0x42];
    F5_PTR_CELL(WeaponPartsBuf) parts_work;
    u8 pad238[0x26];
    s16 foot_y;
} PlayerWork;
typedef struct {
    u8 pad0[0x18210];
    s8 analog_stick_x;
    u8 pad18211[0x1869];
    u16 weapon_status_flags;
} GameState;
typedef struct {
    u8 pad[8];
} WpnHitConeParam;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
} WpnAimFrameParam;

extern GameState g_game_state;
extern s32 g_common_flags;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern WpnHitConeParam k_wpn_hit_cone_params[][3];
extern WpnAimFrameParam g_wpn_aim_frame_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
typedef void (*k_wpn_fire_fx_handler_table_PcFn)(PlayerWork *, s16 *);
extern F5_FPTR_CELL(k_wpn_fire_fx_handler_table_PcFn) k_wpn_fire_fx_handler_table[];
typedef void (*k_wpn_fire_end_handler_table_PcFn)(PlayerWork *);
extern F5_FPTR_CELL(k_wpn_fire_end_handler_table_PcFn) k_wpn_fire_end_handler_table[];
typedef s32 (*WpnStateFn)();
extern F5_FPTR_CELL(WpnStateFn) k_wpn_gatling_state_table[];

extern void pl_check_muzzle_screen_flash(PlayerWork *, void *);
extern void wpn_reset_hit_seq(PlayerWork *, WpnHitConeParam *);
extern s32 wpn_check_hit_enemies(PlayerWork *, u32, WpnHitConeParam *);
extern void wpn_update_aim_elevation(PlayerWork *, s32, s32);
extern void wpn_spawn_water_splash_ring(PlayerWork *);
extern void wpn_trigger_fire_rumble(PlayerWork *);
extern s32 bitflag_test(void *, s32);
extern s32 skelanim_step_euler_keyframe(PlayerWork *, void *, void *, u32);
extern s32 statmenu_has_weapon_ammo(s32);
extern s32 statmenu_consume_weapon_ammo(s32, s32);

void wpn_action_fire_burst(PlayerWork *player, s32 anim_hdr, s32 skel_data, s32 btn_held) {
    s16 aim_anim_ids[5] = { 0, WPN_BURST_ANIM_AIM_UP, WPN_BURST_ANIM_AIM_MID, 0, WPN_BURST_ANIM_AIM_DOWN };
    u32 aim_pitch;
    s32 stick_x;
    u8 st;

    if (player->state.sub.routine_3 == 0) {
        player->state.sub.routine_3 = 1;
        player->anim_seq_state.word = (aim_anim_ids[player->aim_pose_flags >> 13] << 24) + WPN_BURST_ANIM_CMD_BASE;
        g_game_state.weapon_status_flags |= 1;
        F5_FPTR_GET(k_wpn_fire_fx_handler_table[(player->weapon_id_flags & WPN_ID_MASK) - 1], k_wpn_fire_fx_handler_table_PcFn)(player, aim_anim_ids);
        player->fire_timer = 0;
        player->fire_sub_timer = 0;
    }
    wpn_update_aim_elevation(player, F5_PTR_GET(player->parts_work, WeaponPartsBuf)->aim_elevation_src, player->weapon_id_flags & WPN_ID_MASK);
    aim_pitch = player->flags >> 29;
    if (bitflag_test(&g_common_flags, WPN_BURST_COMMON_FLAG_LIMIT) != 0) {
        if (player->anim_seq_state.b.anim_frame == WPN_BURST_FRAME_SHOT2) {
            player->anim_seq_state.b.anim_frame = WPN_BURST_FRAME_END;
            player->anim_seq_state.b.blend_frames = WPN_BURST_END_BLEND_FRAMES;
        }
    }
    st = player->anim_seq_state.b.anim_frame;
    if (st == 0) {
        goto do_fire;
    }
    if (st == WPN_BURST_FRAME_SHOT2 || st == WPN_BURST_FRAME_SHOT3) {
        if (!(btn_held & WPN_BURST_BTN_FIRE) || statmenu_has_weapon_ammo(player->weapon_id_flags & WPN_ID_MASK) == 0) {
            player->anim_seq_state.b.anim_frame = WPN_BURST_FRAME_END;
            player->anim_seq_state.b.blend_frames = WPN_BURST_END_BLEND_FRAMES;
        } else {
do_fire:
            wpn_reset_hit_seq(player, &k_wpn_hit_cone_params[player->weapon_id_flags & WPN_ID_MASK][k_wpn_aim_pitch_to_cone_idx[aim_pitch]]);
            statmenu_consume_weapon_ammo(player->weapon_id_flags & WPN_ID_MASK, 0);
            pl_check_muzzle_screen_flash(player, F5_PTR_GET(player->parts_work, WeaponPartsBuf)->muzzle_flash_anchor);
            wpn_trigger_fire_rumble(player);
        }
    }
    {
        s32 w = player->weapon_id_flags & WPN_ID_MASK;
        wpn_check_hit_enemies(player, ((w - 1) << 16) | (aim_pitch & BYTE_MASK), &k_wpn_hit_cone_params[w][k_wpn_aim_pitch_to_cone_idx[aim_pitch & BYTE_MASK]]);
    }
    stick_x = g_game_state.analog_stick_x;
    if ((btn_held & WPN_BURST_BTN_TURN_LEFT) || stick_x < k_analog_stick_deadzone_neg_x) {
        player->rot_y -= WPN_BURST_TURN_SPEED;
    }
    if ((btn_held & WPN_BURST_BTN_TURN_RIGHT) || k_analog_stick_deadzone_pos_x < stick_x) {
        player->rot_y += WPN_BURST_TURN_SPEED;
    }
    if (!(btn_held & WPN_BURST_BTN_AIM)) {
        if ((u32)(g_wpn_aim_frame_params[(player->weapon_id_flags & WPN_ID_MASK) - 1].c & BIT_MASK_7) < player->anim_seq_state.b.anim_frame) {
            player->state.routine_state = WPN_BURST_STATE_AIM_READY;
            player->fire_timer = 0;
            player->fire_sub_timer = 0;
            return;
        }
    }
    if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_hdr), F5_PTR(void, skel_data), WPN_BURST_ANIM_STEP_FLAG) != 0) {
        player->state.routine_state = WPN_BURST_STATE_AIM_READY;
        player->fire_timer = 0;
        player->fire_sub_timer = 0;
    }
    if (player->water_level_y != 0 && player->water_level_y < player->foot_y) {
        u8 v = player->anim_seq_state.b.anim_frame;
        if (v < WPN_BURST_FRAME_SHOT3 && (v & 1)) {
            wpn_spawn_water_splash_ring(player);
        }
    }
    F5_FPTR_GET(k_wpn_fire_end_handler_table[(player->weapon_id_flags & WPN_ID_MASK) - 1], k_wpn_fire_end_handler_table_PcFn)(player);
}

void wpn_dispatch_gatling_state(PlayerWork *player) {
    F5_FPTR_GET(k_wpn_gatling_state_table[player->state.sub.routine_2], WpnStateFn)();
}
