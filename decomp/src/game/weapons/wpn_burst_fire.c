/* game/weapons/wpn_burst_fire.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#define WPN_ID_MASK                 0xFFF
#define WPN_BURST_ANIM_CMD_BASE     0x700
#define WPN_BURST_ANIM_STEP_FLAG    0x200
#define WPN_BURST_STATE_AIM_READY   RE2_BE2(0x100)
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
    u32 a;
    u32 b;
} WpnHitConeParam;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
} WpnAimFrameParam;

extern Re2GameState g_game_state;
extern s32 g_common_flags;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern WpnHitConeParam k_wpn_hit_cone_params[][3];
extern WpnAimFrameParam g_wpn_aim_frame_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
typedef void (*k_wpn_fire_fx_handler_table_PcFn)(Re2Actor *, s16 *);
extern RE2_FPTR_CELL(k_wpn_fire_fx_handler_table_PcFn) k_wpn_fire_fx_handler_table[];
typedef void (*k_wpn_fire_end_handler_table_PcFn)(Re2Actor *);
extern RE2_FPTR_CELL(k_wpn_fire_end_handler_table_PcFn) k_wpn_fire_end_handler_table[];
typedef void (*WpnStateFn)(Re2Actor *, s32, s32, s32);
extern RE2_FPTR_CELL(WpnStateFn) k_wpn_gatling_state_table[];

extern void pl_check_muzzle_screen_flash(Re2Actor *, void *);
extern void wpn_reset_hit_seq(Re2Actor *, WpnHitConeParam *);
extern s32 wpn_check_hit_enemies(Re2Actor *, u32, WpnHitConeParam *);
extern void wpn_update_aim_elevation(Re2Actor *, s32, s32);
extern void wpn_spawn_water_splash_ring(Re2Actor *);
extern void wpn_trigger_fire_rumble(Re2Actor *);
extern s32 bitflag_test(void *, s32);
extern s32 skelanim_step_euler_keyframe(Re2Actor *, void *, void *, u32);
extern s32 statmenu_has_weapon_ammo(s32);
extern s32 statmenu_consume_weapon_ammo(s32, s32);

void wpn_action_fire_burst(Re2Actor *player, s32 anim_hdr, s32 skel_data, s32 btn_held) {
    s16 aim_anim_ids[5] = { 0, WPN_BURST_ANIM_AIM_UP, WPN_BURST_ANIM_AIM_MID, 0, WPN_BURST_ANIM_AIM_DOWN };
    u32 aim_pitch;
    s32 stick_x;
    u8 st;

    if (player->routine.bytes.routine_3 == 0) {
        player->routine.bytes.routine_3 = 1;
        player->anim_state.s_word = RE2_BE4((aim_anim_ids[player->target_dist >> 13] << 24) + WPN_BURST_ANIM_CMD_BASE);
        g_game_state.hud_flg |= 1;
        RE2_FPTR_GET(k_wpn_fire_fx_handler_table[(player->status_flags & WPN_ID_MASK) - 1], k_wpn_fire_fx_handler_table_PcFn)(player, aim_anim_ids);
        *(s32 *)&player->vel_x = 0;
        player->spd_z = 0;
    }
    wpn_update_aim_elevation(player, RE2_PTR_GET(player->parts, Re2PartsWork)[14].world_y.w, player->status_flags & WPN_ID_MASK);
    aim_pitch = (u32)player->be_flg >> 29;
    if (bitflag_test(&g_common_flags, WPN_BURST_COMMON_FLAG_LIMIT) != 0) {
        if (player->anim_state.bytes.routine_1 == WPN_BURST_FRAME_SHOT2) {
            player->anim_state.bytes.routine_1 = WPN_BURST_FRAME_END;
            player->anim_state.bytes.routine_2 = WPN_BURST_END_BLEND_FRAMES;
        }
    }
    st = player->anim_state.bytes.routine_1;
    if (st == 0) {
        goto do_fire;
    }
    if (st == WPN_BURST_FRAME_SHOT2 || st == WPN_BURST_FRAME_SHOT3) {
        if (!(btn_held & WPN_BURST_BTN_FIRE) || statmenu_has_weapon_ammo(player->status_flags & WPN_ID_MASK) == 0) {
            player->anim_state.bytes.routine_1 = WPN_BURST_FRAME_END;
            player->anim_state.bytes.routine_2 = WPN_BURST_END_BLEND_FRAMES;
        } else {
do_fire:
            wpn_reset_hit_seq(player, &k_wpn_hit_cone_params[player->status_flags & WPN_ID_MASK][k_wpn_aim_pitch_to_cone_idx[aim_pitch]]);
            statmenu_consume_weapon_ammo(player->status_flags & WPN_ID_MASK, 0);
            pl_check_muzzle_screen_flash(player, &RE2_PTR_GET(player->parts, Re2PartsWork)[11]);
            wpn_trigger_fire_rumble(player);
        }
    }
    {
        s32 w = player->status_flags & WPN_ID_MASK;
        wpn_check_hit_enemies(player, ((w - 1) << 16) | (aim_pitch & BYTE_MASK), &k_wpn_hit_cone_params[w][k_wpn_aim_pitch_to_cone_idx[aim_pitch & BYTE_MASK]]);
    }
    stick_x = g_game_state.stick_x;
    if ((btn_held & WPN_BURST_BTN_TURN_LEFT) || stick_x < k_analog_stick_deadzone_neg_x) {
        player->rot_y.u -= WPN_BURST_TURN_SPEED;
    }
    if ((btn_held & WPN_BURST_BTN_TURN_RIGHT) || k_analog_stick_deadzone_pos_x < stick_x) {
        player->rot_y.u += WPN_BURST_TURN_SPEED;
    }
    if (!(btn_held & WPN_BURST_BTN_AIM)) {
        if ((u32)(g_wpn_aim_frame_params[(player->status_flags & WPN_ID_MASK) - 1].c & BIT_MASK_7) < player->anim_state.bytes.routine_1) {
            player->routine.s16s.lo = WPN_BURST_STATE_AIM_READY;
            *(s32 *)&player->vel_x = 0;
            player->spd_z = 0;
            return;
        }
    }
    if (skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_hdr), RE2_PTR(void, skel_data), WPN_BURST_ANIM_STEP_FLAG) != 0) {
        player->routine.s16s.lo = WPN_BURST_STATE_AIM_READY;
        *(s32 *)&player->vel_x = 0;
        player->spd_z = 0;
    }
    if (player->water_y != 0 && player->water_y < player->ground_y) {
        u8 v = player->anim_state.bytes.routine_1;
        if (v < WPN_BURST_FRAME_SHOT3 && (v & 1)) {
            wpn_spawn_water_splash_ring(player);
        }
    }
    RE2_FPTR_GET(k_wpn_fire_end_handler_table[(player->status_flags & WPN_ID_MASK) - 1], k_wpn_fire_end_handler_table_PcFn)(player);
}

void wpn_dispatch_gatling_state(Re2Actor *player, s32 anim_hdr, s32 anim_data, s32 input_bits) {
    RE2_FPTR_GET(k_wpn_gatling_state_table[player->routine.bytes.routine_2], WpnStateFn)(player, anim_hdr, anim_data, input_bits);
}
