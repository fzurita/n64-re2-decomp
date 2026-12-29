/* Merged Pure-C TU: ovl01/game/ovl01_mod_172 (34 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef enum WpnRaiseAimStep {
    WPN_RAISE_AIM_INIT = 0,
    WPN_RAISE_AIM_STEP = 1,
    WPN_RAISE_AIM_DONE = 2
} WpnRaiseAimStep;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} WpnMatrix;
typedef struct {
    u8 pad0[0x8];
    u8 part0_mat[0x30];
    u8 part0_world[0xD08];
    u8 part9_mat[0x178];
    u8 part10_mat[0x178];
    u8 part11_mat[0x30];
    u8 rhand_world[0x18];
} WpnKnifeParts;
typedef struct {
    u32 be_flg;
    u8 pad04[0x2];
    s16 routine_23;
    u8 actor_id;
    u8 pad09[0xB];
    u8 rot_mat[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 cdir_x;
    s16 cdir_y;
    u8 pad68[0x140];
    s16 water_y;
    u16 wpn_id;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[0x4];
    u16 aim_flg;
    u8 pad1F2[0x14];
    s8 splash_se_flg;
    s8 fx_state_flg;
    u8 pad208[0x2C];
    WpnKnifeParts *parts;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0x14];
    u32 *hit_target;
} WpnKnifePlayer;
typedef struct {
    u8 up_frame;
    u8 down_frame;
    u8 fire_end_frame;
} WpnKnifeAimFrames;
typedef struct {
    s16 v[5];
} WpnFireAnimTable;
typedef struct {
    u8 pad0[0x1060];
    u8 rhand_world[0x18];
    s32 rhand_pos_y;
    u8 pad107C[0x44C];
    u8 lhand_world[0x18];
    s32 lhand_pos_y;
} WpnAimParts;
typedef struct WpnAimPlayer {
    u8 pad0[0x6];
    s16 routine_23;
    u8 pad08[0x5E];
    s16 cdir_y;
    u8 pad68[0xB8];
    s32 tgt_x;
    s32 tgt_y;
    s32 tgt_z;
    u8 pad12C[0x7C];
    s16 water_y;
    u16 wpn_id;
    u8 pad1AC[0x34];
    s16 aim_timer;
    u8 pad1E2[0x6];
    s32 anim_state;
    u8 pad1EC[0x4];
    u16 aim_flg;
    u8 pad1F2[0x15];
    s8 fx_state_flg;
    u8 pad208[0x2C];
    WpnAimParts *parts;
    u8 pad238[0x18];
    struct WpnAimPlayer *aim_target;
    u8 pad254[0x8];
    u8 ik_flg;
    u8 pad25D;
    s16 ground_y;
} WpnAimPlayer;
typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    s8 stick_y;
    u8 pad18212[0x56];
    s32 key_trg;
    u8 pad1826C[0x923C];
    s32 ctrl_flg;
    u8 pad214AC[0x14C];
    s32 stage_room_code;
} WpnAimGameState;
typedef struct {
    u8 up_frame;
    u8 down_frame;
    u8 fire_end_frame;
} WpnAimFrameParams;
typedef struct {
    u8 pad0[6];
    s16 routine_23;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    u16 cdir_y;
    u8 pad68[0x142];
    u16 wpn_id;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[4];
    u16 aim_flg;
} WpnHoldAimPlayer;
typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    s8 stick_y;
    u8 pad18212[0x4C];
    u16 key_state;
    u8 pad18260[8];
    s32 key_trg;
    u8 pad1826C[0x17F0];
    s32 status_flg;
    u8 pad19A60[0x1A];
    u16 hud_flg;
    u8 pad19A7C[0x7A2C];
    s32 ctrl_flg;
} WpnHoldAimGameState;
typedef struct {
    s16 v[5];
} WpnHoldAimAnimIds;
typedef struct {
    s16 v[5];
} WpnFireAimAnimIds;
typedef struct {
    s16 x, y, z;
} WpnSplashOffset;
typedef struct {
    u8 up_frame, down_frame, fire_end_frame;
} WpnFireFrameParams;
typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    u8 pad18211[0x1869];
    u16 hud_flg;
} WpnFireGameState;
typedef struct {
    u8 pad0[0x1028];
    u8 muzzle_ref[0x38];
    u8 rhand_world[0x18];
    s32 rhand_pos_y;
    u8 pad107C[0x44C];
    u8 lhand_world[0x18];
    s32 lhand_pos_y;
} WpnFireParts;
typedef struct {
    u32 be_flg;
    u8 pad4[2];
    union {
        s16 s;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } routine_23;
    u8 actor_id;
    u8 pad9[0x5D];
    s16 cdir_y;
    u8 pad68[0x140];
    s16 water_y;
    u16 wpn_id;
    u8 pad1AC[0x34];
    s32 aim_timer;
    s16 recoil_timer;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[4];
    u16 aim_flg;
    u8 pad1F2[0x42];
    WpnFireParts *parts;
    u8 pad238[0x26];
    s16 ground_y;
} WpnFirePlayer;
typedef struct {
    u32 a, b;
} WpnHitConeParam;
typedef struct {
    u8 small_dur;
    u8 large_dur;
    u8 large_power;
    u8 ramp_start;
    u8 ramp_end;
    u8 ramp_dur;
} WpnRumbleParam;
typedef struct {
    u8 pad0[0x18264];
    s32 key_held;
    u8 pad1[0x17F4];
    u32 status_flg;
} WpnAimMainGameState;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7;
    u8 actor_id;
    u8 pad9[0x1A1];
    u16 wpn_id;
    u8 pad1AC[0x34];
    s16 aim_timer;
    u8 pad1E2[8];
    u8 hokan_flg;
    u8 pad1EB[0x31];
    s32 anim_data_a;
    s32 anim_data_b;
} WpnAimMainPlayer;
typedef struct {
    u8 pad[0x19A7A];
    u16 hud_flg;
} WpnBowgunGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x19AE6];
    u16 cam_yaw;
} WpnHandgunLeonGameState;
typedef struct {
    u8 pad0[0x1E9];
    u8 anim_frame;
    u8 pad1EA[0x4A];
    u8 *parts;
} WpnFxPlayer;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} WpnFxVec4;
typedef struct {
    u8 pad0[0x1E9];
    u8 anim_frame;
    u8 pad1EA[0x4A];
    u8 *parts;
} WpnHandgunClairePlayer;
typedef struct {
    u8 pad0[0x19AE6];
    u16 cam_yaw;
} WpnHandgunClaireGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} WpnFxVec3Custom;
typedef struct {
    u8 pad0[0x1E9];
    u8 anim_frame;
    u8 pad1EA[0x4A];
    u8 *parts;
} WpnHandgunCustomPlayer;
typedef struct {
    u8 pad0[0x19AE6];
    u16 cam_yaw;
} WpnHandgunCustomGameState;
typedef struct {
    u8 pad0[0x19AE6];
    u16 cam_yaw;
} WpnMagnumGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} WpnFxVec3Magnum;
typedef struct {
    u8 pad0[0x1E9];
    u8 anim_frame;
    u8 pad1EA[0x4A];
    u8 *parts;
} WpnMagnumCustomPlayer;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
    u8 pad19A60[0x86];
    u16 cam_yaw;
} WpnMagnumCustomGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} WpnFxVec3Shotgun;
typedef struct {
    u8 pad0[0x28];
    s32 pos[3];
    u8 pad34[0x1B5];
    u8 anim_frame;
    u8 pad1EA[0x2A];
    u32 *anim_snd_flags;
    u8 pad218[0x1C];
    u8 *parts;
} WpnShotgunPlayer;
typedef struct {
    u8 pad0[0x19AE6];
    u16 cam_yaw;
} WpnShotgunGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} WpnFxVec3ShotgunCustom;
typedef struct {
    u8 pad0[0x1E9];
    u8 anim_frame;
    u8 pad1EA[0x4A];
    u8 *parts;
} WpnShotgunCustomPlayer;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
    u8 pad19A60[0x86];
    u16 cam_yaw;
} WpnShotgunCustomGameState;

extern s32 g_sca_query_hit_flags;
extern s32 k_wpn_gun_state_table;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;
extern WpnHoldAimAnimIds k_wpn_hold_aim_anim_ids;
extern WpnHitConeParam k_wpn_hit_cone_params[][3];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
extern WpnRumbleParam k_wpn_fire_rumble_params[];
extern void (*k_wpn_aim_handler_table[])(WpnAimMainPlayer *, s32, s32, s32);

extern void gte_rot_matrix_yxz(s16 *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, Vec3s *, Vec3s *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern u32 *wpn_check_box_hit_enemies(s32 *, s16, s16 *, s32);
extern void sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern void actor_turn_toward_xz(WpnAimPlayer *, s32, s32, s32);
extern void wpn_find_autoaim_target(WpnAimPlayer *, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);
extern void actor_apply_local_vel_xz(WpnFirePlayer *, s32);
extern void actor_extract_anim_root_delta(WpnFirePlayer *, s32, s32, s32);
extern void pl_check_muzzle_screen_flash(WpnFirePlayer *, void *);
extern void wpn_reset_hit_seq(WpnFirePlayer *, void *);
extern void wpn_check_hit_enemies(WpnFirePlayer *, u32, void *);
extern void wpn_update_aim_elevation(WpnFirePlayer *, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern void wpn_bowgun_spawn_bolt(void *, s32);
void wpn_trigger_fire_rumble(void *arg0);

void wpn_action_knife_slash(WpnKnifePlayer *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s16, void *, Vec3s *);
    extern void wpn_spawn_water_splash_ring(WpnKnifePlayer *);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern s32 skelanim_step_euler_keyframe(WpnKnifePlayer *, s32, s32, s32);
    extern const WpnFireAnimTable k_wpn_fire_aim_anim_ids;
    extern WpnKnifeAimFrames g_wpn_aim_frame_params[];
    extern void (*k_wpn_fire_fx_handler_table[])(WpnKnifePlayer *);
    extern void (*k_wpn_fire_end_handler_table[])(WpnKnifePlayer *);

    WpnFireAnimTable arr1 = k_wpn_fire_aim_anim_ids;
    WpnMatrix mat;
    Vec3s vec;
    s16 arr2[4] = { -200, 0, 250, 125 };
    u32 *hit;
    WpnKnifeParts *sub;

    if (((u8 *)arg0)[7] == 0) {
        ((u8 *)arg0)[7] = 1;
        arg0->anim_state = (arr1.v[arg0->aim_flg >> 13] << 24) + 0x700;
        k_wpn_fire_fx_handler_table[(arg0->wpn_id & 0xFFF) - 1](arg0);
        arg0->fx_state_flg = 0;
        arg0->splash_se_flg = 0;
        arg0->be_flg &= 0x1FFFFFFF;
        arg0->be_flg |= (arg0->aim_flg & 0xE000) << 16;
    }
    if (!(arg3 & 0x100)) {
        if ((u32)(g_wpn_aim_frame_params[(arg0->wpn_id & 0xFFF) - 1].fire_end_frame & 0x7F) < ((u8 *)arg0)[0x1E9]) {
            arg0->routine_23 = 0x100;
            return;
        }
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        arg0->routine_23 = 0x100;
    }
    sub = arg0->parts;
    gte_rot_matrix_yxz(&arg0->cdir_x, arg0->rot_mat);
    vec.x = 0;
    vec.z = 0x12C - ((((u8 *)arg0)[0x1E9] - 5) * 0xF);
    vec.y = 0;
    gte_apply_matrix_sv_asm(arg0->rot_mat, &vec, &vec);
    gte_comp_matrix_asm(arg0->rot_mat, sub->part0_mat, &mat);
    gte_comp_matrix_asm(&mat, sub->part9_mat, &mat);
    gte_comp_matrix_asm(&mat, sub->part10_mat, &mat);
    gte_comp_matrix_asm(&mat, sub->part11_mat, &mat);
    if (arg0->water_y != 0) {
        if (arg0->water_y < arg0->ground_y) {
            u8 st = ((u8 *)arg0)[0x1E9];
            if ((st < 6) && (st & 1)) {
                wpn_spawn_water_splash_ring(arg0);
            }
        }
        if (arg0->water_y < mat.t[1]) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->cdir_y, &mat, NULL);
            if (arg0->splash_se_flg == 0) {
                arg0->splash_se_flg = 1;
                sndmgr_queue_sfx_3d(0x01070001, &arg0->pos_x);
            }
        }
    }
    hit = NULL;
    if ((u32)(((u8 *)arg0)[0x1E9] - 7) < 5U) {
        s32 flags = 0x20001;
        mat.t[1] += 0xC8;
        if (arg0->aim_flg & 0x2000) {
            flags = 0x60001;
        }
        hit = wpn_check_box_hit_enemies(mat.t, arg0->cdir_y, arr2, flags);
        if (hit != NULL) {
            arg0->hit_target = hit;
        }
        mat.t[1] -= 0xC8;
    }
    mat.t[0] += vec.x;
    mat.t[2] += vec.z;
    sca_query_floor_ceil_y(mat.t, 0xA, 0x2080, 0);
    if (((u32)(((u8 *)arg0)[0x1E9] - 7) < 6U) && (g_sca_query_hit_flags != 0)) {
        arg0->routine_23 = 0x600;
        arg0->anim_state = 0x10000300;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        sndmgr_queue_sfx_3d(0x01000001, &arg0->pos_x);
        pad_rumble_add_small(6, 0);
        pad_rumble_add_large(3, 0xC8, 0);
        return;
    }
    if ((hit != NULL) && (hit != (u32 *)0xFF)) {
        sndmgr_queue_sfx_3d(0x01060001, &arg0->pos_x);
        arg0->fx_state_flg = 2;
        pad_rumble_add_large(8, 0xA0, 0);
    }
    if ((arg0->fx_state_flg != 0) && (arg0->hit_target != NULL)) {
        WpnKnifeParts *p = arg0->parts;
        vec.x = 0x32;
        vec.y = 0x64;
        vec.z = 0;
        esp_spawn_basic(((((*arg0->hit_target) >> 19) & 0x18) << 16) | 0xB50, arg0->cdir_y, p->rhand_world, &vec);
        arg0->fx_state_flg--;
    }
    if ((arg0->actor_id == 0xD) && !(((u8 *)arg0)[0x1E9] & 7)) {
        s32 ang;
        sub = arg0->parts;
        vec.x = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        vec.y = -0x2E8 - ((actor_rand_u8() & 0xFF) * 2);
        vec.z = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        ang = ((actor_rand_u8() & 0xFF) * 2) - 0x900;
        esp_spawn_basic(0x01262000, arg0->cdir_y - ang, sub->part0_world, &vec);
    }
    k_wpn_fire_end_handler_table[(arg0->wpn_id & 0xFFF) - 1](arg0);
}

void wpn_action_knife_recoil(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}

void wpn_dispatch_gun_state(void *arg0) {
    ((s32 (*)()) (&k_wpn_gun_state_table)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void wpn_action_raise_aim(WpnAimPlayer *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s16, void *, Vec3s *);
    extern void wpn_spawn_water_splash_ring(WpnAimPlayer *);
    extern s32 skelanim_step_euler_keyframe(WpnAimPlayer *, s32, s32, s32);
    extern WpnAimGameState g_game_state;
    extern WpnAimFrameParams g_wpn_aim_frame_params[];

    Vec3s sp10;
    s32 sx;
    s32 sy;
    s32 wep;

    switch (((u8 *)arg0)[7]) {
    case WPN_RAISE_AIM_INIT:
        arg0->anim_state = 0x09000700;
        ((u8 *)arg0)[7] = 1;
        arg0->aim_flg = (arg0->aim_flg & 0x1FFF) | 0x4000;
        if ((arg0->wpn_id & 0xFFF) == 1) {
            if ((g_game_state.stage_room_code == 0x3000A) || (g_game_state.stage_room_code == 0x60004)) {
                wpn_find_autoaim_target(arg0, 0x7530);
            } else {
                wpn_find_autoaim_target(arg0, 0x1388);
            }
        } else {
            wpn_find_autoaim_target(arg0, 0);
        }
        arg0->fx_state_flg = 0;
        arg0->aim_timer = 0;
        arg0->ik_flg |= 0x12;

    case WPN_RAISE_AIM_STEP:
        if (arg0->water_y != 0) {
            if (arg0->water_y < arg0->ground_y) {
                u8 st = ((u8 *)arg0)[0x1E9];
                if ((st < 6) && (st & 1)) {
                    wpn_spawn_water_splash_ring(arg0);
                }
            }
            {
                WpnAimParts *sub = arg0->parts;
                sp10.x = 0;
                sp10.y = 0x12C;
                sp10.z = 0;
                if (arg0->water_y < (sub->rhand_pos_y + 0x12C)) {
                    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->cdir_y, sub->rhand_world, &sp10);
                }
                sub = arg0->parts;
                if (arg0->water_y < (sub->lhand_pos_y + 0x12C)) {
                    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->cdir_y, sub->lhand_world, &sp10);
                }
            }
        }
        if (!(g_game_state.ctrl_flg & 1)) {
            WpnAimPlayer *tgt = arg0->aim_target;
            if (tgt != arg0) {
                if ((arg0->wpn_id & 0xFFF) != 0xD) {
                    actor_turn_toward_xz(arg0, tgt->tgt_x, tgt->tgt_z, 0xD8);
                } else {
                    actor_turn_toward_xz(arg0, tgt->tgt_x, tgt->tgt_z, 0x120);
                }
            }
        }
        if ((g_game_state.key_trg & 0x20) && (arg0->fx_state_flg == 0)) {
            wpn_find_autoaim_target(arg0, 0xBB8);
            arg0->fx_state_flg = 1;
        }
        sx = g_game_state.stick_x;
        if ((arg3 & 8) || (sx < k_analog_stick_deadzone_neg_x)) {
            arg0->cdir_y -= 0x20;
        }
        if ((arg3 & 2) || (k_analog_stick_deadzone_pos_x < sx)) {
            arg0->cdir_y += 0x20;
        }
        ((u8 *)arg0)[7] += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        wep = arg0->wpn_id & 0xFFF;
        if ((wep != 0xE) && (wep != 0x11)) {
            sy = g_game_state.stick_y;
            if ((u32)(g_wpn_aim_frame_params[wep - 1].up_frame & 0x7F) < ((u8 *)arg0)[0x1E9]) {
                if ((arg3 & 0x20) || (sy < k_analog_stick_deadzone_neg_y)) {
                    arg0->routine_23 = 0x100;
                    arg0->aim_flg = (arg0->aim_flg & 0x1FFF) | 0x2000;
                    return;
                }
            }
            if (((u32)(g_wpn_aim_frame_params[(arg0->wpn_id & 0xFFF) - 1].down_frame & 0x7F) < ((u8 *)arg0)[0x1E9]) &&
                ((arg3 & 0x10) || (k_analog_stick_deadzone_pos_y < sy))) {
                arg0->routine_23 = 0x100;
                arg0->aim_flg = (arg0->aim_flg & 0x1FFF) | 0x8000;
                return;
            }
        }
        break;

    case WPN_RAISE_AIM_DONE:
        arg0->routine_23 = 0x100;
        break;
    }
}

void wpn_action_hold_aim(WpnHoldAimPlayer *arg0, s32 arg1, s32 arg2, u32 arg3) {
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern void skelanim_step_euler_keyframe(WpnHoldAimPlayer *, s32, s32, s32);
    extern WpnHoldAimGameState g_game_state;

    WpnHoldAimAnimIds tbl = k_wpn_hold_aim_anim_ids;
    u16 idx = arg0->aim_flg >> 13;
    s32 joy_x;

    if (((u8 *)arg0)[7] == 0) {
        if (((u32)arg0 << 1) & 1U) {
            idx = arg3;
        }
        ((u8 *)arg0)[7] = 1;
        arg0->anim_state = (tbl.v[idx] << 24) + 0x700;
        g_game_state.hud_flg |= 0x18;
        if ((arg0->wpn_id & 0xFFF) == 1) {
            g_game_state.hud_flg &= ~0x10;
        }
    }
    if (!(arg3 & 0x100)) {
        arg0->routine_23 = 0x300;
        return;
    }
    if ((arg0->wpn_id & 0xFFF) != 0x11) {
        s32 joy_y = g_game_state.stick_y;
        if ((arg3 & 0x10) || (k_analog_stick_deadzone_pos_y < joy_y)) {
            if (!(arg0->aim_flg & 0x8000)) {
                ((u8 *)arg0)[7] = 0;
                arg0->aim_flg = (arg0->aim_flg & 0x1FFF) | 0x8000;
                return;
            }
        }
        if ((arg3 & 0x20) || (joy_y < k_analog_stick_deadzone_neg_y)) {
            if (!(arg0->aim_flg & 0x2000)) {
                ((u8 *)arg0)[7] = 0;
                arg0->aim_flg = (arg0->aim_flg & 0x1FFF) | 0x2000;
                return;
            }
        }
        if (!(arg3 & 0x30) && (k_analog_stick_deadzone_pos_y >= joy_y) && (joy_y >= k_analog_stick_deadzone_neg_y)) {
            if (!(arg0->aim_flg & 0x4000)) {
                ((u8 *)arg0)[7] = 0;
                arg0->aim_flg = (arg0->aim_flg & 0x1FFF) | 0x4000;
                return;
            }
        }
    } else {
        g_game_state.status_flg |= 0x40000;
    }
    if (!(g_game_state.ctrl_flg & 1)) {
        if (g_game_state.key_state & 4) {
            arg0->routine_23 = 0x500;
        }
    }
    if (arg3 & 0x40) {
        if (statmenu_has_weapon_ammo(arg0->wpn_id & 0xFFF) != 0) {
            arg0->routine_23 = 0x200;
            return;
        }
        if (g_game_state.key_trg & 0x40) {
            if (statmenu_can_reload_equipped() != 0 && ((u32)((arg0->wpn_id & 0xFFF) - 9) >= 3U)) {
                arg0->routine_23 = 0x400;
            } else {
                sndmgr_queue_sfx_3d(0x01010001, &arg0->pos_x);
            }
        }
    }
    joy_x = g_game_state.stick_x;
    if ((arg3 & 8) || (joy_x < k_analog_stick_deadzone_neg_x)) {
        arg0->cdir_y -= 0x40;
    }
    if ((arg3 & 2) || (k_analog_stick_deadzone_pos_x < joy_x)) {
        arg0->cdir_y += 0x40;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
}

void wpn_action_fire_gun(WpnFirePlayer *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, WpnSplashOffset *);
    extern void wpn_spawn_water_splash_ring(WpnFirePlayer *);
    extern s32 skelanim_step_euler_keyframe(WpnFirePlayer *, s32, s32, s32);
    extern WpnFireAimAnimIds k_wpn_fire_aim_anim_ids;
    extern WpnFireGameState g_game_state;
    extern WpnFireFrameParams g_wpn_aim_frame_params[];
    extern void (*k_wpn_fire_fx_handler_table[])(WpnFirePlayer *);
    extern void (*k_wpn_fire_end_handler_table[])(WpnFirePlayer *);

    WpnFireAimAnimIds sp10 = k_wpn_fire_aim_anim_ids;
    WpnSplashOffset sp20;
    s32 stick;

    if (arg0->routine_23.b.lo == 0) {
        arg0->routine_23.b.lo = 1;
        arg0->anim_state = (sp10.v[arg0->aim_flg >> 13] << 24) + 0x700;
        g_game_state.hud_flg |= 1;
        k_wpn_fire_fx_handler_table[(arg0->wpn_id & 0xFFF) - 1](arg0);
        {
            s32 a2;
            if ((arg0->actor_id == 8 || arg0->actor_id == 10) && (a2 = arg0->wpn_id & 0xFFF) == 2) {
                { u32 z = (u32)arg0; if ((z << 1) & 1U) { a2 = 0; } }
                wpn_update_aim_elevation(arg0, arg0->parts->rhand_pos_y, a2);
            } else {
                wpn_update_aim_elevation(arg0, arg0->parts->lhand_pos_y, arg0->wpn_id & 0xFFF);
            }
        }
        wpn_reset_hit_seq(arg0, &k_wpn_hit_cone_params[arg0->wpn_id & 0xFFF][k_wpn_aim_pitch_to_cone_idx[arg0->be_flg >> 29]]);
        arg0->aim_timer = 0;
        arg0->recoil_timer = 0;
        pl_check_muzzle_screen_flash(arg0, arg0->parts->muzzle_ref);
        wpn_trigger_fire_rumble(arg0);
    }

    {
        s32 wpn = arg0->wpn_id & 0xFFF;
        if (wpn < 9 || wpn >= 13) {
            u32 idx = wpn & 0xFFFF;
            wpn_check_hit_enemies(arg0, ((idx - 1) << 16) | (arg0->be_flg >> 29), &k_wpn_hit_cone_params[idx][k_wpn_aim_pitch_to_cone_idx[arg0->be_flg >> 29]]);
        }
    }

    stick = g_game_state.stick_x;
    if ((arg3 & 8) || stick < k_analog_stick_deadzone_neg_x) {
        arg0->cdir_y -= 8;
    }
    if ((arg3 & 2) || k_analog_stick_deadzone_pos_x < stick) {
        arg0->cdir_y += 8;
    }
    if ((arg3 & 0x100) == 0 && (u32)(g_wpn_aim_frame_params[(arg0->wpn_id & 0xFFF) - 1].fire_end_frame & 0x7F) < *((u8 *)arg0 + 0x1E9)) {
        arg0->routine_23.s = 0x100;
        arg0->aim_timer = 0;
        arg0->recoil_timer = 0;
        return;
    }

    {
        s32 wpn2 = arg0->wpn_id & 0xFFF;
        if (wpn2 == 8 || wpn2 == 6) {
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        }
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        arg0->routine_23.s = 0x100;
        arg0->aim_timer = 0;
        arg0->recoil_timer = 0;
    }
    if (arg0->water_y != 0) {
        if (arg0->water_y < arg0->ground_y) {
            u8 t = *((u8 *)arg0 + 0x1E9);
            if (t < 6U && (t & 1)) {
                wpn_spawn_water_splash_ring(arg0);
            }
        }
        {
            WpnFireParts *sub = arg0->parts;
            sp20.x = 0;
            sp20.y = 300;
            sp20.z = 0;
            if (arg0->water_y < sub->rhand_pos_y + 300) {
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4 + 0x60C) | 0x1A000000, arg0->cdir_y, sub->rhand_world, &sp20);
            }
            sub = arg0->parts;
            if (arg0->water_y < sub->lhand_pos_y + 200) {
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4 + 0x60C) | 0x1A000000, arg0->cdir_y, sub->lhand_world, &sp20);
            }
        }
    }
    actor_apply_local_vel_xz(arg0, 0);
    k_wpn_fire_end_handler_table[(arg0->wpn_id & 0xFFF) - 1](arg0);
}

void wpn_trigger_fire_rumble(void *arg0) {
    WpnRumbleParam *p;
    u32 idx;

    p = &k_wpn_fire_rumble_params[(u8)((*(u8 *)((s8 *)arg0 + 0x1AB)) - 2)];
    pad_rumble_add_small(p->small_dur, 0);
    idx = (*(u16 *)((s8 *)arg0 + 0x1AA)) - 2;
    pad_rumble_add_large(p->large_dur, k_wpn_fire_rumble_params[idx].large_power, 0);
    pad_rumble_add_ramp(p->ramp_dur, p->ramp_start, p->ramp_end, p->large_dur);
}

void wpn_state_aim_main(WpnAimMainPlayer *arg0) {
    extern WpnAimMainGameState g_game_state;
    extern u8 g_wpn_aim_frame_params[][3];

    g_game_state.status_flg |= 0xC0;
    k_wpn_aim_handler_table[(arg0->wpn_id & 0xFFF) - 1](arg0, arg0->anim_data_a, arg0->anim_data_b, g_game_state.key_held);
    if (arg0->aim_timer == 0 && (arg0->routine_2 != 0 || arg0->hokan_flg == 0)) {
        actor_pin_foot_ik_anchor(arg0, 0, g_wpn_aim_frame_params[(arg0->wpn_id & 0xFFF) - 1][arg0->actor_id & 1] >> 7);
    }
}

void wpn_fire_ammo_knife_noop(void) {

}

void wpn_fire_ammo_handgun_leon(void *arg0) {
    extern s32 statmenu_consume_weapon_ammo();

    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_handgun_claire(void *arg0) {
    extern s32 statmenu_consume_weapon_ammo();

    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_handgun_custom_noop(void) {

}

void wpn_fire_ammo_magnum(void *arg0) {
    extern s32 statmenu_consume_weapon_ammo();

    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_magnum_custom(void *arg0) {
    extern s32 statmenu_consume_weapon_ammo();

    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_shotgun(void *arg0) {
    extern s32 statmenu_consume_weapon_ammo();

    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_shotgun_custom(void *arg0) {
    extern s32 statmenu_consume_weapon_ammo();

    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_grenade_explosive(void *arg0) {
    extern s32 statmenu_consume_weapon_ammo();

    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_grenade_flame(void *arg0) {
    extern s32 statmenu_consume_weapon_ammo();

    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_grenade_acid(void *arg0) {
    extern s32 statmenu_consume_weapon_ammo();

    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_bowgun(void *arg0) {
    extern void statmenu_consume_weapon_ammo(u32, s32);
    extern WpnBowgunGameState g_game_state;

    g_game_state.hud_flg &= 0xFFFE;
    wpn_bowgun_spawn_bolt(arg0, 0);
    wpn_bowgun_spawn_bolt(arg0, 1);
    wpn_bowgun_spawn_bolt(arg0, 2);
    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_colt_saa(void *arg0) {
    extern s32 statmenu_consume_weapon_ammo();

    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_sparkshot_noop(void) {

}

void wpn_fire_ammo_smg_noop(void) {

}

void wpn_fire_ammo_flamethrower_noop(void) {

}

void wpn_fire_ammo_rocket_launcher(void *arg0) {
    extern s32 statmenu_consume_weapon_ammo();

    statmenu_consume_weapon_ammo((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF, 0);
}

void wpn_fire_ammo_gatling_noop(void) {

}

void wpn_fx_knife(void *arg0) {
    extern s32 sndmgr_queue_sfx_3d();

    s32 temp_v1;

    temp_v1 = *(*(s32 **)((s8 *)(arg0) + (0x214)));
    if (temp_v1 & 0x100000) {
        sndmgr_queue_sfx_3d((temp_v1 & 0xF0000) | 0x01000001, (unsigned char *)(arg0) + 0x28);
    }
}

void wpn_fx_handgun_leon(WpnFxPlayer *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern WpnHandgunLeonGameState g_game_state;

    SVECTOR sv;
    u8 *p;

    if (arg0->anim_frame == 1) {
        p = arg0->parts;
        sv.vx = 138;
        sv.vy = 615;
        sv.vz = 8;
        p += 0x1060;
        esp_spawn_basic(0x030A0E00, 0, p, &sv);
        esp_spawn_basic(0x01000E00, 0, p, &sv);
    }
    if (arg0->anim_frame == 3) {
        p = arg0->parts;
        sv.vx = 350;
        sv.vy = 40;
        sv.vz = -15;
        p += 0x1060;
        esp_spawn_basic(0x03080900, 0, p, &sv);
        esp_spawn_basic(0x03080900, 0, p, &sv);
        esp_spawn_basic(0x02000700, (s16)(g_game_state.cam_yaw + 1300), p, &sv);
    }
}

void wpn_fx_handgun_claire(WpnHandgunClairePlayer *arg0) {
    extern void esp_spawn_basic(u32, s32, void *, WpnFxVec4 *);
    extern WpnHandgunClaireGameState g_game_state;

    WpnFxVec4 sv;
    u8 *p;

    if (arg0->anim_frame == 1) {
        p = arg0->parts;
        sv.vx = 0x8A;
        sv.vy = 0x267;
        sv.vz = 8;
        p += 0x1060;
        esp_spawn_basic(0x030A0E00, 0, p, &sv);
        esp_spawn_basic(0x01000E00, 0, p, &sv);
    }
    if (arg0->anim_frame == 3) {
        p = arg0->parts;
        sv.vx = 0xA0;
        sv.vy = 0xC8;
        sv.vz = 0x3C;
        p += 0x1060;
        esp_spawn_basic(0x03080900, 0, p, &sv);
        esp_spawn_basic(0x03080900, 0, p, &sv);
        esp_spawn_basic(0x02000700, (s16)(g_game_state.cam_yaw + 0x514), p, &sv);
    }
}

void wpn_fx_handgun_custom(WpnHandgunCustomPlayer *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, WpnFxVec3Custom *);
    extern WpnHandgunCustomGameState g_game_state;

    WpnFxVec3Custom sv;
    u8 *p;
    u8 t;

    t = arg0->anim_frame;
    if (t == 1 || t == 4 || t == 7) {
        p = arg0->parts;
        sv.vx = 0x78;
        sv.vy = 0x258;
        sv.vz = -0x8A;
        p += 0x1060;
        esp_spawn_basic(0x030A0D00, 0, p, &sv);
        esp_spawn_basic(0x01000D00, 0, p, &sv);
    }
    t = arg0->anim_frame;
    if (t == 3 || t == 6 || t == 10) {
        p = arg0->parts;
        sv.vx = 0xA0;
        sv.vy = 0xC8;
        sv.vz = 0x3C;
        p += 0x1060;
        esp_spawn_basic(0x03080900, 0, p, &sv);
        esp_spawn_basic(0x03080900, 0, p, &sv);
        esp_spawn_basic(0x02000700, (s16)(g_game_state.cam_yaw + 0x514), p, &sv);
    }
}

void wpn_fx_magnum(WpnFxPlayer *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern WpnMagnumGameState g_game_state;

    SVECTOR sv;
    u8 *p;

    if (arg0->anim_frame == 1) {
        p = arg0->parts;
        sv.vx = 110;
        sv.vy = 670;
        sv.vz = -10;
        p += 0x1060;
        esp_spawn_basic(0x030A1400, 0, p, &sv);
        esp_spawn_basic(0x01001D00, 0, p, &sv);
    }
    if (arg0->anim_frame == 4) {
        p = arg0->parts;
        sv.vx = 330;
        sv.vy = 50;
        sv.vz = 0;
        p += 0x1060;
        esp_spawn_basic(0x03080900, 0, p, &sv);
        esp_spawn_basic(0x03080900, 0, p, &sv);
        esp_spawn_basic(0x02000900, (s16)(g_game_state.cam_yaw + 1684), p, &sv);
    }
}

void wpn_fx_magnum_custom(WpnMagnumCustomPlayer *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, WpnFxVec3Magnum *);
    extern WpnMagnumCustomGameState g_game_state;

    WpnFxVec3Magnum sv;
    u8 *p;

    if (arg0->anim_frame == 1) {
        p = arg0->parts;
        sv.vx = 0x82;
        sv.vy = 0x384;
        sv.vz = -0xA;
        p += 0x1060;
        esp_spawn_basic(0x030A1800, 0, p, &sv);
        esp_spawn_basic(0x01002000, 0, p, &sv);
        sv.vy = 0x44C;
        esp_spawn_basic(0x01023000, 0, p, &sv);
    }
    if (arg0->anim_frame == 4) {
        p = arg0->parts;
        sv.vx = 0x14A;
        sv.vy = 0x32;
        sv.vz = 0;
        p += 0x1060;
        esp_spawn_basic(0x03080900, 0, p, &sv);
        esp_spawn_basic(0x03080900, 0, p, &sv);
        esp_spawn_basic(0x02000900, (s16)(g_game_state.cam_yaw + 0x694), p, &sv);
    }
    g_game_state.status_flg &= ~0x80;
}

void wpn_fx_shotgun(WpnShotgunPlayer *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, WpnFxVec3Shotgun *);
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern WpnShotgunGameState g_game_state;

    WpnFxVec3Shotgun sv;
    u8 *p;
    u32 flags;

    if (arg0->anim_frame == 1) {
        p = arg0->parts;
        sv.vx = 0x96;
        sv.vy = 0x514;
        sv.vz = 0;
        p += 0x1060;
        esp_spawn_basic(0x01001D00, 0, p, &sv);
        esp_spawn_basic(0x01041000, 0, p, &sv);
        esp_spawn_basic(0x030C1800, 0, p, &sv);
        sv.vy = 0x708;
        esp_spawn_basic(0x030E1000, 0, p, &sv);
        esp_spawn_basic(0x01025000, 0, p, &sv);
        sv.vy = 0x8FC;
        esp_spawn_basic(0x030E1D00, 0, p, &sv);
    }
    if (arg0->anim_frame == 26) {
        p = arg0->parts;
        sv.vx = 0xB8;
        sv.vy = 0x22E;
        sv.vz = -0x50;
        p += 0x1060;
        esp_spawn_basic(0x03080D00, 0, p, &sv);
        esp_spawn_basic(0x02020900, (s16)(g_game_state.cam_yaw + 0x514), p, &sv);
    }
    if (arg0->anim_frame == 27) {
        u8 *q = arg0->parts;
        sv.vx = 0xB8;
        sv.vy = 0x21A;
        sv.vz = -0x50;
        esp_spawn_basic(0x03080D00, 0, q + 0x1060, &sv);
    }
    flags = *arg0->anim_snd_flags;
    if (flags & 0x100000) {
        sndmgr_queue_sfx_3d((flags & 0xF0000) | 0x01000001, arg0->pos);
    }
}

void wpn_fx_shotgun_custom(WpnShotgunCustomPlayer *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, WpnFxVec3ShotgunCustom *);
    extern WpnShotgunCustomGameState g_game_state;

    WpnFxVec3ShotgunCustom sv;
    u8 *p;

    if (arg0->anim_frame == 1) {
        p = arg0->parts;
        sv.vx = 0x30C;
        sv.vy = 0x532;
        sv.vz = 0;
        p += 0x1060;
        esp_spawn_basic(0x01002900, 0, p, &sv);
        esp_spawn_basic(0x01041600, 0, p, &sv);
        esp_spawn_basic(0x01054000, 0, p, &sv);
        esp_spawn_basic(0x030C1600, 0, p, &sv);
        sv.vx = 0x3BF;
        sv.vy = 0x65E;
        esp_spawn_basic(0x030E0E00, 0, p, &sv);
        esp_spawn_basic(0x01041800, 0, p, &sv);
        sv.vx = 0x4E5;
        sv.vy = 0x852;
        esp_spawn_basic(0x030E1600, 0, p, &sv);
        esp_spawn_basic(0x01035900, 0, p, &sv);
        esp_spawn_basic(0x01041A00, 0, p, &sv);
        sv.vx = 0x646;
        sv.vy = 0xAAA;
        esp_spawn_basic(0x030E2000, 0, p, &sv);
    }
    if (arg0->anim_frame == 5) {
        p = arg0->parts;
        sv.vx = 0xB8;
        sv.vy = 0x22E;
        sv.vz = -0x50;
        p += 0x1060;
        esp_spawn_basic(0x03080D00, 0, p, &sv);
        esp_spawn_basic(0x02020900, (s16)(g_game_state.cam_yaw + 0x514), p, &sv);
    }
    if (arg0->anim_frame == 6) {
        u8 *q = arg0->parts;
        sv.vx = 0xB8;
        sv.vy = 0x21A;
        sv.vz = -0x50;
        esp_spawn_basic(0x03080D00, 0, q + 0x1060, &sv);
    }
    g_game_state.status_flg &= ~0x80;
}
