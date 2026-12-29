/* game/weapons/wpn_fire_fx.c (34 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Weapon ID / aim-pitch / routine_23 / input masks */
#define WPN_ID_MASK                 0xFFF
#define WPN_BE_FLG_PITCH_CLEAR      0x1FFFFFFF
#define WPN_AIM_PITCH_MASK          0xE000
#define WPN_AIM_PITCH_CLEAR         0x1FFF
#define WPN_AIM_PITCH_UP            0x2000
#define WPN_AIM_PITCH_MID           0x4000
#define WPN_AIM_PITCH_DOWN          0x8000

#define WPN_RTN23_HOLD_AIM          0x100
#define WPN_RTN23_FIRE              0x200
#define WPN_RTN23_LOWER_AIM         0x300
#define WPN_RTN23_RELOAD            0x400
#define WPN_RTN23_SWITCH_TARGET     0x500
#define WPN_RTN23_KNIFE_RECOIL      0x600

#define WPN_KEY_RIGHT               0x002
#define WPN_KEY_TARGET_SWITCH       0x004
#define WPN_KEY_LEFT                0x008
#define WPN_KEY_DOWN                0x010
#define WPN_KEY_UP                  0x020
#define WPN_KEY_UP_DOWN             0x030
#define WPN_KEY_ACTION              0x040
#define WPN_KEY_AIM                 0x100

#define WPN_ANIM_STATE_FLAGS_STD    0x700
#define WPN_ANIM_RAISE_AIM          0x09000700
#define WPN_ANIM_KNIFE_RECOIL       0x10000300
#define WPN_ANIM_STEP_NORMAL        0x200
#define WPN_ANIM_STEP_FAST          0x400
#define WPN_PLAYER_ANIM_FRAME_OFF   0x1E9
#define WPN_PARTS_RHAND_WORLD_OFF   0x1060

/* Status / HUD / IK / SCA / hitbox flags */
#define WPN_HUD_FLG_CLEAR_FIRE      0xFFFE
#define WPN_HUD_FLG_AMMO_DISP       0x10
#define WPN_HUD_FLG_AIM_SET         0x18
#define WPN_STATUS_AIM_ACTIVE       0xC0
#define WPN_STATUS_RECOIL_LOCK      0x80
#define WPN_STATUS_ROCKET_AIM       0x40000
#define WPN_IK_FLG_AIM              0x12
#define WPN_ACTOR_ID_ADA            8
#define WPN_ACTOR_ID_SHERRY         10
#define WPN_ACTOR_ID_TOFU           13

#define WPN_KNIFE_HIT_FLG_MID       0x20001
#define WPN_KNIFE_HIT_FLG_UP        0x60001
#define WPN_KNIFE_HIT_Y_OFS         200
#define WPN_KNIFE_BOX_OFS_X         (-200)
#define WPN_KNIFE_BOX_WIDTH         250
#define WPN_KNIFE_BOX_DEPTH         125
#define WPN_HGC_SHELL_FRAME_3       10
#define WPN_SG_SHELL_EJECT_FRAME    26
#define WPN_SG_SHELL_SMOKE_FRAME    27
#define WPN_KNIFE_REACH_BASE        300
#define WPN_KNIFE_REACH_STEP        15
#define WPN_KNIFE_WALL_SCA_RAD      10
#define WPN_KNIFE_WALL_SCA_MASK     0x2080
#define WPN_HIT_NON_ENEMY_PTR       ((u32 *)INVALID_IDX_U8)
#define WPN_RUMBLE_POWER_CLANK      200
#define WPN_RUMBLE_POWER_SLASH      160
#define WPN_BLOOD_OFS_X             50
#define WPN_BLOOD_OFS_Y             100
#define WPN_SPLASH_HAND_Y_OFS       300
#define WPN_SPLASH_LHAND_Y_OFS      200

#define WPN_STAGE_ROOM_3_0A         0x3000A
#define WPN_STAGE_ROOM_6_04         0x60004
#define WPN_KNIFE_AUTOAIM_DIST_LONG 30000
#define WPN_KNIFE_AUTOAIM_DIST_STD  5000
#define WPN_AUTOAIM_RESCAN_DIST     3000
#define WPN_AUTOAIM_TURN_STD        0xD8
#define WPN_AUTOAIM_TURN_COLT       0x120
#define WPN_RAISE_AIM_TURN_SPEED    0x20
#define WPN_HOLD_AIM_TURN_SPEED     0x40
#define WPN_FIRE_TURN_SPEED         8

/* Sound & ESP effect IDs */
#define WPN_SFX_WPN_BASE            0x01000001
#define WPN_SFX_DRY_FIRE            0x01010001
#define WPN_SFX_KNIFE_HIT           0x01060001
#define WPN_SFX_WATER_SPLASH        0x01070001
#define WPN_ANIM_SND_TRIGGER_BIT    0x100000
#define WPN_ANIM_SND_ID_MASK        0xF0000

#define WPN_ESP_SPLASH_BASE         0x1A000000
#define WPN_ESP_SPLASH_MIN_SCALE    0x60C
#define WPN_ESP_BLOOD_BASE          0xB50
#define WPN_ESP_BLOOD_COLOR_MASK    0x18
#define WPN_ESP_TOFU_CRUMB          0x01262000
#define WPN_TOFU_CRUMB_XY_BIAS      0x100
#define WPN_TOFU_CRUMB_Y_BIAS       0x2E8
#define WPN_TOFU_CRUMB_ANGLE_BIAS   0x900

#define WPN_SHELL_YAW_STD           1300
#define WPN_SHELL_YAW_MAGNUM        1684

#define WPN_ESP_MUZZLE_HG_SMOKE     0x030A0E00
#define WPN_ESP_MUZZLE_HG_FLASH     0x01000E00
#define WPN_ESP_MUZZLE_HGC_SMOKE    0x030A0D00
#define WPN_ESP_MUZZLE_HGC_FLASH    0x01000D00
#define WPN_ESP_MUZZLE_MAG_SMOKE    0x030A1400
#define WPN_ESP_MUZZLE_MAG_FLASH    0x01001D00
#define WPN_ESP_MUZZLE_MAGC_SMOKE   0x030A1800
#define WPN_ESP_MUZZLE_MAGC_FLASH1  0x01002000
#define WPN_ESP_MUZZLE_MAGC_FLASH2  0x01023000
#define WPN_ESP_MUZZLE_SG_FLASH1    0x01001D00
#define WPN_ESP_MUZZLE_SG_SPARK     0x01041000
#define WPN_ESP_MUZZLE_SG_SMOKE1    0x030C1800
#define WPN_ESP_MUZZLE_SG_SMOKE2    0x030E1000
#define WPN_ESP_MUZZLE_SG_BLAST     0x01025000
#define WPN_ESP_MUZZLE_SG_SMOKE3    0x030E1D00
#define WPN_ESP_MUZZLE_SGC_FLASH1   0x01002900
#define WPN_ESP_MUZZLE_SGC_SPARK1   0x01041600
#define WPN_ESP_MUZZLE_SGC_BLAST1   0x01054000
#define WPN_ESP_MUZZLE_SGC_SMOKE1   0x030C1600
#define WPN_ESP_MUZZLE_SGC_SMOKE2   0x030E0E00
#define WPN_ESP_MUZZLE_SGC_SPARK2   0x01041800
#define WPN_ESP_MUZZLE_SGC_SMOKE3   0x030E1600
#define WPN_ESP_MUZZLE_SGC_BLAST2   0x01035900
#define WPN_ESP_MUZZLE_SGC_SPARK3   0x01041A00
#define WPN_ESP_MUZZLE_SGC_SMOKE4   0x030E2000
#define WPN_ESP_SHELL_SMOKE_STD     0x03080900
#define WPN_ESP_SHELL_SMOKE_SG      0x03080D00
#define WPN_ESP_SHELL_CASING_HG     0x02000700
#define WPN_ESP_SHELL_CASING_MAG    0x02000900
#define WPN_ESP_SHELL_CASING_SG     0x02020900

/* Weapon muzzle / ejection port local-space millimeter offsets */
#define WPN_FX_HG_MUZZLE_X          138
#define WPN_FX_HG_MUZZLE_Y          615
#define WPN_FX_HG_MUZZLE_Z          8
#define WPN_FX_HGL_SHELL_X          350
#define WPN_FX_HGL_SHELL_Y          40
#define WPN_FX_HGL_SHELL_Z          (-15)
#define WPN_FX_HGC_SHELL_X          160
#define WPN_FX_HGC_SHELL_Y          200
#define WPN_FX_HGC_SHELL_Z          60
#define WPN_FX_HGC_MUZZLE_X         120
#define WPN_FX_HGC_MUZZLE_Y         600
#define WPN_FX_HGC_MUZZLE_Z         (-138)
#define WPN_FX_MAG_MUZZLE_X         110
#define WPN_FX_MAG_MUZZLE_Y         670
#define WPN_FX_MAG_MUZZLE_Z         (-10)
#define WPN_FX_MAG_SHELL_X          330
#define WPN_FX_MAG_SHELL_Y          50
#define WPN_FX_MAGC_MUZZLE_X        130
#define WPN_FX_MAGC_MUZZLE_Y1       900
#define WPN_FX_MAGC_MUZZLE_Y2       1100
#define WPN_FX_SG_MUZZLE_X          150
#define WPN_FX_SG_MUZZLE_Y1         1300
#define WPN_FX_SG_MUZZLE_Y2         1800
#define WPN_FX_SG_MUZZLE_Y3         2300
#define WPN_FX_SG_SHELL_X           184
#define WPN_FX_SG_SHELL_Y1          558
#define WPN_FX_SG_SHELL_Y2          538
#define WPN_FX_SG_SHELL_Z           (-80)
#define WPN_FX_SGC_MUZZLE_X1        780
#define WPN_FX_SGC_MUZZLE_Y1        1330
#define WPN_FX_SGC_MUZZLE_X2        959
#define WPN_FX_SGC_MUZZLE_Y2        1630
#define WPN_FX_SGC_MUZZLE_X3        1253
#define WPN_FX_SGC_MUZZLE_Y3        2130
#define WPN_FX_SGC_MUZZLE_X4        1606
#define WPN_FX_SGC_MUZZLE_Y4        2730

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
    F5_PTR_CELL(WpnKnifeParts) parts;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0x14];
    F5_PTR_CELL(u32) hit_target;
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
    F5_PTR_CELL(WpnAimParts) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(struct WpnAimPlayer) aim_target;
    u8 pad254[0x8];
    u8 ik_flg;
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
    union {
        s32 w;
        struct {
            u8 b0;
            u8 anim_frame;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[4];
    u16 aim_flg;
    u8 pad1F2[0x42];
    F5_PTR_CELL(WpnFireParts) parts;
    u8 pad238[0x26];
    s16 ground_y;
} WpnFirePlayer;
typedef struct {
    u32 a, b;
} WpnHitConeParam;
typedef struct {
    u8 pad0[0x1AA];
    union {
        u16 id;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } wpn_id;
} WpnRumblePlayer;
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
    F5_PTR_CELL(u8) parts;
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
    F5_PTR_CELL(u8) parts;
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
    F5_PTR_CELL(u8) parts;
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
    F5_PTR_CELL(u8) parts;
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
    F5_PTR_CELL(u32) anim_snd_flags;
    u8 pad218[0x1C];
    F5_PTR_CELL(u8) parts;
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
    F5_PTR_CELL(u8) parts;
} WpnShotgunCustomPlayer;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flg;
    u8 pad19A60[0x86];
    u16 cam_yaw;
} WpnShotgunCustomGameState;

extern s32 g_sca_query_hit_flags;
typedef s32 (*WpnGunStateFn)();
typedef void (*WpnFireHandlerFn)(void *);
extern F5_FPTR_CELL(WpnGunStateFn) k_wpn_gun_state_table[];
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;
extern WpnHoldAimAnimIds k_wpn_hold_aim_anim_ids;
extern WpnHitConeParam k_wpn_hit_cone_params[][3];
extern u8 k_wpn_aim_pitch_to_cone_idx[];
extern WpnRumbleParam k_wpn_fire_rumble_params[];
typedef void (*k_wpn_aim_handler_table_PcFn)(WpnAimMainPlayer *, s32, s32, s32);
extern F5_FPTR_CELL(k_wpn_aim_handler_table_PcFn) k_wpn_aim_handler_table[];

extern void gte_rot_matrix_yxz(s16 *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, Vec3s *, Vec3s *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern u32 *wpn_check_box_hit_enemies(s32 *, s16, s16 *, s32);
extern s16 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern void actor_turn_toward_xz(WpnAimPlayer *, s32, s32, s32);
extern s32 wpn_find_autoaim_target(WpnAimPlayer *, u32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);
extern void actor_apply_local_vel_xz(WpnFirePlayer *, s32);
extern void actor_extract_anim_root_delta(WpnFirePlayer *, void *, void *, s32);
extern void pl_check_muzzle_screen_flash(WpnFirePlayer *, void *);
extern void wpn_reset_hit_seq(WpnFirePlayer *, void *);
extern s32 wpn_check_hit_enemies(WpnFirePlayer *, u32, void *);
extern void wpn_update_aim_elevation(WpnFirePlayer *, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern s32 wpn_bowgun_spawn_bolt(void *, s32);
extern s32 actor_rand_u8(void);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 statmenu_consume_weapon_ammo(s32, s32);
extern void wpn_spawn_water_splash_ring(void *);
extern u8 g_game_state[];
typedef union {
    WpnAimFrameParams s;
    u8 raw[3];
} WpnAimFrameSlot;
extern WpnAimFrameSlot g_wpn_aim_frame_params[];
extern const u8 k_wpn_fire_aim_anim_ids[];
extern F5_FPTR_CELL(WpnFireHandlerFn) k_wpn_fire_fx_handler_table[];
extern F5_FPTR_CELL(WpnFireHandlerFn) k_wpn_fire_end_handler_table[];
void wpn_trigger_fire_rumble(WpnRumblePlayer *player);

void wpn_action_knife_slash(WpnKnifePlayer *player, s32 skel_data, s32 anim_data, s32 key_held) {

    WpnFireAnimTable arr1 = *(const WpnFireAnimTable *)k_wpn_fire_aim_anim_ids;
    WpnMatrix mat;
    Vec3s vec;
    s16 arr2[4] = { WPN_KNIFE_BOX_OFS_X, 0, WPN_KNIFE_BOX_WIDTH, WPN_KNIFE_BOX_DEPTH };
    u32 *hit;
    WpnKnifeParts *sub;

    if (((u8 *)player)[7] == 0) {
        ((u8 *)player)[7] = 1;
        player->anim_state = (arr1.v[player->aim_flg >> 13] << 24) + WPN_ANIM_STATE_FLAGS_STD;
        F5_FPTR_GET(k_wpn_fire_fx_handler_table[(player->wpn_id & WPN_ID_MASK) - 1], WpnFireHandlerFn)(player);
        player->fx_state_flg = 0;
        player->splash_se_flg = 0;
        player->be_flg &= WPN_BE_FLG_PITCH_CLEAR;
        player->be_flg |= (player->aim_flg & WPN_AIM_PITCH_MASK) << 16;
    }
    if (!(key_held & WPN_KEY_AIM)) {
        if ((u32)(g_wpn_aim_frame_params[(player->wpn_id & WPN_ID_MASK) - 1].s.fire_end_frame & BIT_MASK_7) < ((u8 *)player)[WPN_PLAYER_ANIM_FRAME_OFF]) {
            player->routine_23 = WPN_RTN23_HOLD_AIM;
            return;
        }
    }
    if (skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), WPN_ANIM_STEP_NORMAL) != 0) {
        player->routine_23 = WPN_RTN23_HOLD_AIM;
    }
    sub = F5_PTR_GET(player->parts, WpnKnifeParts);
    gte_rot_matrix_yxz(&player->cdir_x, player->rot_mat);
    vec.x = 0;
    vec.z = WPN_KNIFE_REACH_BASE - ((((u8 *)player)[WPN_PLAYER_ANIM_FRAME_OFF] - 5) * WPN_KNIFE_REACH_STEP);
    vec.y = 0;
    gte_apply_matrix_sv_asm(player->rot_mat, &vec, &vec);
    gte_comp_matrix_asm(player->rot_mat, sub->part0_mat, &mat);
    gte_comp_matrix_asm(&mat, sub->part9_mat, &mat);
    gte_comp_matrix_asm(&mat, sub->part10_mat, &mat);
    gte_comp_matrix_asm(&mat, sub->part11_mat, &mat);
    if (player->water_y != 0) {
        if (player->water_y < player->ground_y) {
            u8 st = ((u8 *)player)[WPN_PLAYER_ANIM_FRAME_OFF];
            if ((st < 6) && (st & 1)) {
                wpn_spawn_water_splash_ring(player);
            }
        }
        if (player->water_y < mat.t[1]) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + WPN_ESP_SPLASH_MIN_SCALE) | WPN_ESP_SPLASH_BASE, player->cdir_y, &mat, NULL);
            if (player->splash_se_flg == 0) {
                player->splash_se_flg = 1;
                sndmgr_queue_sfx_3d(WPN_SFX_WATER_SPLASH, &player->pos_x);
            }
        }
    }
    hit = NULL;
    if ((u32)(((u8 *)player)[WPN_PLAYER_ANIM_FRAME_OFF] - 7) < 5U) {
        s32 flags = WPN_KNIFE_HIT_FLG_MID;
        mat.t[1] += WPN_KNIFE_HIT_Y_OFS;
        if (player->aim_flg & WPN_AIM_PITCH_UP) {
            flags = WPN_KNIFE_HIT_FLG_UP;
        }
        hit = wpn_check_box_hit_enemies(mat.t, player->cdir_y, arr2, flags);
        if (hit != NULL) {
            F5_PTR_SET(player->hit_target, u32, hit);
        }
        mat.t[1] -= WPN_KNIFE_HIT_Y_OFS;
    }
    mat.t[0] += vec.x;
    mat.t[2] += vec.z;
    sca_query_floor_ceil_y(mat.t, WPN_KNIFE_WALL_SCA_RAD, WPN_KNIFE_WALL_SCA_MASK, 0);
    if (((u32)(((u8 *)player)[WPN_PLAYER_ANIM_FRAME_OFF] - 7) < 6U) && (g_sca_query_hit_flags != 0)) {
        player->routine_23 = WPN_RTN23_KNIFE_RECOIL;
        player->anim_state = WPN_ANIM_KNIFE_RECOIL;
        skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), WPN_ANIM_STEP_FAST);
        sndmgr_queue_sfx_3d(WPN_SFX_WPN_BASE, &player->pos_x);
        pad_rumble_add_small(6, 0);
        pad_rumble_add_large(3, WPN_RUMBLE_POWER_CLANK, 0);
        return;
    }
    if ((hit != NULL) && (hit != WPN_HIT_NON_ENEMY_PTR)) {
        sndmgr_queue_sfx_3d(WPN_SFX_KNIFE_HIT, &player->pos_x);
        player->fx_state_flg = 2;
        pad_rumble_add_large(8, WPN_RUMBLE_POWER_SLASH, 0);
    }
    if ((player->fx_state_flg != 0) && (F5_PTR_GET(player->hit_target, u32) != NULL)) {
        WpnKnifeParts *p = F5_PTR_GET(player->parts, WpnKnifeParts);
        vec.x = WPN_BLOOD_OFS_X;
        vec.y = WPN_BLOOD_OFS_Y;
        vec.z = 0;
        esp_spawn_basic(((((*F5_PTR_GET(player->hit_target, u32)) >> 19) & WPN_ESP_BLOOD_COLOR_MASK) << 16) | WPN_ESP_BLOOD_BASE, player->cdir_y, p->rhand_world, &vec);
        player->fx_state_flg--;
    }
    if ((player->actor_id == WPN_ACTOR_ID_TOFU) && !(((u8 *)player)[WPN_PLAYER_ANIM_FRAME_OFF] & 7)) {
        s32 ang;
        sub = F5_PTR_GET(player->parts, WpnKnifeParts);
        vec.x = WPN_TOFU_CRUMB_XY_BIAS - ((actor_rand_u8() & BYTE_MASK) * 2);
        vec.y = -WPN_TOFU_CRUMB_Y_BIAS - ((actor_rand_u8() & BYTE_MASK) * 2);
        vec.z = WPN_TOFU_CRUMB_XY_BIAS - ((actor_rand_u8() & BYTE_MASK) * 2);
        ang = ((actor_rand_u8() & BYTE_MASK) * 2) - WPN_TOFU_CRUMB_ANGLE_BIAS;
        esp_spawn_basic(WPN_ESP_TOFU_CRUMB, player->cdir_y - ang, sub->part0_world, &vec);
    }
    F5_FPTR_GET(k_wpn_fire_end_handler_table[(player->wpn_id & WPN_ID_MASK) - 1], WpnFireHandlerFn)(player);
}

void wpn_action_knife_recoil(WpnKnifePlayer *player, s32 skel_data, s32 anim_data) {

    if (skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), WPN_ANIM_STEP_FAST) != 0) {
        player->routine_23 = WPN_RTN23_HOLD_AIM;
    }
}

void wpn_dispatch_gun_state(WpnAimMainPlayer *player) {
    F5_FPTR_GET(k_wpn_gun_state_table[player->routine_2], WpnGunStateFn)();
}

void wpn_action_raise_aim(WpnAimPlayer *player, s32 skel_data, s32 anim_data, s32 key_held) {

    Vec3s splash_ofs;
    s32 sx;
    s32 sy;
    s32 wep;

    switch (((u8 *)player)[7]) {
    case WPN_RAISE_AIM_INIT:
        player->anim_state = WPN_ANIM_RAISE_AIM;
        ((u8 *)player)[7] = 1;
        player->aim_flg = (player->aim_flg & WPN_AIM_PITCH_CLEAR) | WPN_AIM_PITCH_MID;
        if ((player->wpn_id & WPN_ID_MASK) == WPN_KNIFE) {
            if ((((WpnAimGameState *)g_game_state)->stage_room_code == WPN_STAGE_ROOM_3_0A) || (((WpnAimGameState *)g_game_state)->stage_room_code == WPN_STAGE_ROOM_6_04)) {
                wpn_find_autoaim_target(player, WPN_KNIFE_AUTOAIM_DIST_LONG);
            } else {
                wpn_find_autoaim_target(player, WPN_KNIFE_AUTOAIM_DIST_STD);
            }
        } else {
            wpn_find_autoaim_target(player, 0);
        }
        player->fx_state_flg = 0;
        player->aim_timer = 0;
        player->ik_flg |= WPN_IK_FLG_AIM;

    case WPN_RAISE_AIM_STEP:
        if (player->water_y != 0) {
            if (player->water_y < player->ground_y) {
                u8 st = ((u8 *)player)[WPN_PLAYER_ANIM_FRAME_OFF];
                if ((st < 6) && (st & 1)) {
                    wpn_spawn_water_splash_ring(player);
                }
            }
            {
                WpnAimParts *sub = F5_PTR_GET(player->parts, WpnAimParts);
                splash_ofs.x = 0;
                splash_ofs.y = WPN_SPLASH_HAND_Y_OFS;
                splash_ofs.z = 0;
                if (player->water_y < (sub->rhand_pos_y + WPN_SPLASH_HAND_Y_OFS)) {
                    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + WPN_ESP_SPLASH_MIN_SCALE) | WPN_ESP_SPLASH_BASE, player->cdir_y, sub->rhand_world, &splash_ofs);
                }
                sub = F5_PTR_GET(player->parts, WpnAimParts);
                if (player->water_y < (sub->lhand_pos_y + WPN_SPLASH_HAND_Y_OFS)) {
                    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + WPN_ESP_SPLASH_MIN_SCALE) | WPN_ESP_SPLASH_BASE, player->cdir_y, sub->lhand_world, &splash_ofs);
                }
            }
        }
        if (!(((WpnAimGameState *)g_game_state)->ctrl_flg & 1)) {
            WpnAimPlayer *tgt = F5_PTR_GET(player->aim_target, WpnAimPlayer);
            if (tgt != player) {
                if ((player->wpn_id & WPN_ID_MASK) != WPN_COLT_SAA) {
                    actor_turn_toward_xz(player, tgt->tgt_x, tgt->tgt_z, WPN_AUTOAIM_TURN_STD);
                } else {
                    actor_turn_toward_xz(player, tgt->tgt_x, tgt->tgt_z, WPN_AUTOAIM_TURN_COLT);
                }
            }
        }
        if ((((WpnAimGameState *)g_game_state)->key_trg & WPN_KEY_UP) && (player->fx_state_flg == 0)) {
            wpn_find_autoaim_target(player, WPN_AUTOAIM_RESCAN_DIST);
            player->fx_state_flg = 1;
        }
        sx = ((WpnAimGameState *)g_game_state)->stick_x;
        if ((key_held & WPN_KEY_LEFT) || (sx < k_analog_stick_deadzone_neg_x)) {
            player->cdir_y -= WPN_RAISE_AIM_TURN_SPEED;
        }
        if ((key_held & WPN_KEY_RIGHT) || (k_analog_stick_deadzone_pos_x < sx)) {
            player->cdir_y += WPN_RAISE_AIM_TURN_SPEED;
        }
        ((u8 *)player)[7] += skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), WPN_ANIM_STEP_NORMAL);
        wep = player->wpn_id & WPN_ID_MASK;
        if ((wep != WPN_SPARK_SHOT) && (wep != WPN_ROCKET_LAUNCHER)) {
            sy = ((WpnAimGameState *)g_game_state)->stick_y;
            if ((u32)(g_wpn_aim_frame_params[wep - 1].s.up_frame & BIT_MASK_7) < ((u8 *)player)[WPN_PLAYER_ANIM_FRAME_OFF]) {
                if ((key_held & WPN_KEY_UP) || (sy < k_analog_stick_deadzone_neg_y)) {
                    player->routine_23 = WPN_RTN23_HOLD_AIM;
                    player->aim_flg = (player->aim_flg & WPN_AIM_PITCH_CLEAR) | WPN_AIM_PITCH_UP;
                    return;
                }
            }
            if (((u32)(g_wpn_aim_frame_params[(player->wpn_id & WPN_ID_MASK) - 1].s.down_frame & BIT_MASK_7) < ((u8 *)player)[WPN_PLAYER_ANIM_FRAME_OFF]) &&
                ((key_held & WPN_KEY_DOWN) || (k_analog_stick_deadzone_pos_y < sy))) {
                player->routine_23 = WPN_RTN23_HOLD_AIM;
                player->aim_flg = (player->aim_flg & WPN_AIM_PITCH_CLEAR) | WPN_AIM_PITCH_DOWN;
                return;
            }
        }
        break;

    case WPN_RAISE_AIM_DONE:
        player->routine_23 = WPN_RTN23_HOLD_AIM;
        break;
    }
}

void wpn_action_hold_aim(WpnHoldAimPlayer *player, s32 skel_data, s32 anim_data, u32 key_held) {

    WpnHoldAimAnimIds tbl = k_wpn_hold_aim_anim_ids;
    u16 idx = player->aim_flg >> 13;
    s32 joy_x;

    if (((u8 *)player)[7] == 0) {
        if ((F5_PTR_ADDR(player) << 1) & 1U) {
            idx = key_held;
        }
        ((u8 *)player)[7] = 1;
        player->anim_state = (tbl.v[idx] << 24) + WPN_ANIM_STATE_FLAGS_STD;
        ((WpnHoldAimGameState *)g_game_state)->hud_flg |= WPN_HUD_FLG_AIM_SET;
        if ((player->wpn_id & WPN_ID_MASK) == WPN_KNIFE) {
            ((WpnHoldAimGameState *)g_game_state)->hud_flg &= ~WPN_HUD_FLG_AMMO_DISP;
        }
    }
    if (!(key_held & WPN_KEY_AIM)) {
        player->routine_23 = WPN_RTN23_LOWER_AIM;
        return;
    }
    if ((player->wpn_id & WPN_ID_MASK) != WPN_ROCKET_LAUNCHER) {
        s32 joy_y = ((WpnHoldAimGameState *)g_game_state)->stick_y;
        if ((key_held & WPN_KEY_DOWN) || (k_analog_stick_deadzone_pos_y < joy_y)) {
            if (!(player->aim_flg & WPN_AIM_PITCH_DOWN)) {
                ((u8 *)player)[7] = 0;
                player->aim_flg = (player->aim_flg & WPN_AIM_PITCH_CLEAR) | WPN_AIM_PITCH_DOWN;
                return;
            }
        }
        if ((key_held & WPN_KEY_UP) || (joy_y < k_analog_stick_deadzone_neg_y)) {
            if (!(player->aim_flg & WPN_AIM_PITCH_UP)) {
                ((u8 *)player)[7] = 0;
                player->aim_flg = (player->aim_flg & WPN_AIM_PITCH_CLEAR) | WPN_AIM_PITCH_UP;
                return;
            }
        }
        if (!(key_held & WPN_KEY_UP_DOWN) && (k_analog_stick_deadzone_pos_y >= joy_y) && (joy_y >= k_analog_stick_deadzone_neg_y)) {
            if (!(player->aim_flg & WPN_AIM_PITCH_MID)) {
                ((u8 *)player)[7] = 0;
                player->aim_flg = (player->aim_flg & WPN_AIM_PITCH_CLEAR) | WPN_AIM_PITCH_MID;
                return;
            }
        }
    } else {
        ((WpnHoldAimGameState *)g_game_state)->status_flg |= WPN_STATUS_ROCKET_AIM;
    }
    if (!(((WpnHoldAimGameState *)g_game_state)->ctrl_flg & 1)) {
        if (((WpnHoldAimGameState *)g_game_state)->key_state & WPN_KEY_TARGET_SWITCH) {
            player->routine_23 = WPN_RTN23_SWITCH_TARGET;
        }
    }
    if (key_held & WPN_KEY_ACTION) {
        if (statmenu_has_weapon_ammo(player->wpn_id & WPN_ID_MASK) != 0) {
            player->routine_23 = WPN_RTN23_FIRE;
            return;
        }
        if (((WpnHoldAimGameState *)g_game_state)->key_trg & WPN_KEY_ACTION) {
            if (statmenu_can_reload_equipped() != 0 && ((u32)((player->wpn_id & WPN_ID_MASK) - WPN_GRENADE_EXPL) >= 3U)) {
                player->routine_23 = WPN_RTN23_RELOAD;
            } else {
                sndmgr_queue_sfx_3d(WPN_SFX_DRY_FIRE, &player->pos_x);
            }
        }
    }
    joy_x = ((WpnHoldAimGameState *)g_game_state)->stick_x;
    if ((key_held & WPN_KEY_LEFT) || (joy_x < k_analog_stick_deadzone_neg_x)) {
        player->cdir_y -= WPN_HOLD_AIM_TURN_SPEED;
    }
    if ((key_held & WPN_KEY_RIGHT) || (k_analog_stick_deadzone_pos_x < joy_x)) {
        player->cdir_y += WPN_HOLD_AIM_TURN_SPEED;
    }
    skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), WPN_ANIM_STEP_NORMAL);
}

void wpn_action_fire_gun(WpnFirePlayer *player, s32 skel_data, s32 anim_data, s32 key_held) {

    WpnFireAimAnimIds anim_ids = *(const WpnFireAimAnimIds *)k_wpn_fire_aim_anim_ids;
    WpnSplashOffset splash_ofs;
    s32 stick;

    if (player->routine_23.b.lo == 0) {
        player->routine_23.b.lo = 1;
        player->anim_state.w = (anim_ids.v[player->aim_flg >> 13] << 24) + WPN_ANIM_STATE_FLAGS_STD;
        ((WpnFireGameState *)g_game_state)->hud_flg |= 1;
        F5_FPTR_GET(k_wpn_fire_fx_handler_table[(player->wpn_id & WPN_ID_MASK) - 1], WpnFireHandlerFn)(player);
        {
            s32 a2;
            if ((player->actor_id == WPN_ACTOR_ID_ADA || player->actor_id == WPN_ACTOR_ID_SHERRY) && (a2 = player->wpn_id & WPN_ID_MASK) == WPN_HANDGUN_LEON) {
                { u32 z = F5_PTR_ADDR(player); if ((z << 1) & 1U) { a2 = 0; } }
                wpn_update_aim_elevation(player, F5_PTR_GET(player->parts, WpnFireParts)->rhand_pos_y, a2);
            } else {
                wpn_update_aim_elevation(player, F5_PTR_GET(player->parts, WpnFireParts)->lhand_pos_y, player->wpn_id & WPN_ID_MASK);
            }
        }
        wpn_reset_hit_seq(player, &k_wpn_hit_cone_params[player->wpn_id & WPN_ID_MASK][k_wpn_aim_pitch_to_cone_idx[player->be_flg >> 29]]);
        player->aim_timer = 0;
        player->recoil_timer = 0;
        pl_check_muzzle_screen_flash(player, F5_PTR_GET(player->parts, WpnFireParts)->muzzle_ref);
        wpn_trigger_fire_rumble((WpnRumblePlayer *)player);
    }

    {
        s32 wpn = player->wpn_id & WPN_ID_MASK;
        if (wpn < WPN_GRENADE_EXPL || wpn >= WPN_COLT_SAA) {
            u32 idx = wpn & HALFWORD_MASK;
            wpn_check_hit_enemies(player, ((idx - 1) << 16) | (player->be_flg >> 29), &k_wpn_hit_cone_params[idx][k_wpn_aim_pitch_to_cone_idx[player->be_flg >> 29]]);
        }
    }

    stick = ((WpnFireGameState *)g_game_state)->stick_x;
    if ((key_held & WPN_KEY_LEFT) || stick < k_analog_stick_deadzone_neg_x) {
        player->cdir_y -= WPN_FIRE_TURN_SPEED;
    }
    if ((key_held & WPN_KEY_RIGHT) || k_analog_stick_deadzone_pos_x < stick) {
        player->cdir_y += WPN_FIRE_TURN_SPEED;
    }
    if ((key_held & WPN_KEY_AIM) == 0 && (u32)(g_wpn_aim_frame_params[(player->wpn_id & WPN_ID_MASK) - 1].s.fire_end_frame & BIT_MASK_7) < player->anim_state.b.anim_frame) {
        player->routine_23.s = WPN_RTN23_HOLD_AIM;
        player->aim_timer = 0;
        player->recoil_timer = 0;
        return;
    }

    {
        s32 wpn2 = player->wpn_id & WPN_ID_MASK;
        if (wpn2 == WPN_SHOTGUN_CUSTOM || wpn2 == WPN_MAGNUM_CUSTOM) {
            actor_extract_anim_root_delta(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        }
    }
    if (skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), WPN_ANIM_STEP_NORMAL) != 0) {
        player->routine_23.s = WPN_RTN23_HOLD_AIM;
        player->aim_timer = 0;
        player->recoil_timer = 0;
    }
    if (player->water_y != 0) {
        if (player->water_y < player->ground_y) {
            u8 t = player->anim_state.b.anim_frame;
            if (t < 6U && (t & 1)) {
                wpn_spawn_water_splash_ring(player);
            }
        }
        {
            WpnFireParts *sub = F5_PTR_GET(player->parts, WpnFireParts);
            splash_ofs.x = 0;
            splash_ofs.y = WPN_SPLASH_HAND_Y_OFS;
            splash_ofs.z = 0;
            if (player->water_y < sub->rhand_pos_y + WPN_SPLASH_HAND_Y_OFS) {
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4 + WPN_ESP_SPLASH_MIN_SCALE) | WPN_ESP_SPLASH_BASE, player->cdir_y, sub->rhand_world, &splash_ofs);
            }
            sub = F5_PTR_GET(player->parts, WpnFireParts);
            if (player->water_y < sub->lhand_pos_y + WPN_SPLASH_LHAND_Y_OFS) {
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4 + WPN_ESP_SPLASH_MIN_SCALE) | WPN_ESP_SPLASH_BASE, player->cdir_y, sub->lhand_world, &splash_ofs);
            }
        }
    }
    actor_apply_local_vel_xz(player, 0);
    F5_FPTR_GET(k_wpn_fire_end_handler_table[(player->wpn_id & WPN_ID_MASK) - 1], WpnFireHandlerFn)(player);
}

void wpn_trigger_fire_rumble(WpnRumblePlayer *player) {
    WpnRumbleParam *p;
    u32 idx;

    p = &k_wpn_fire_rumble_params[(u8)(player->wpn_id.b.lo - 2)];
    pad_rumble_add_small(p->small_dur, 0);
    idx = player->wpn_id.id - 2;
    pad_rumble_add_large(p->large_dur, k_wpn_fire_rumble_params[idx].large_power, 0);
    pad_rumble_add_ramp(p->ramp_dur, p->ramp_start, p->ramp_end, p->large_dur);
}

void wpn_state_aim_main(WpnAimMainPlayer *player) {

    ((WpnAimMainGameState *)g_game_state)->status_flg |= WPN_STATUS_AIM_ACTIVE;
    F5_FPTR_GET(k_wpn_aim_handler_table[(player->wpn_id & WPN_ID_MASK) - 1], k_wpn_aim_handler_table_PcFn)(player, player->anim_data_a, player->anim_data_b, ((WpnAimMainGameState *)g_game_state)->key_held);
    if (player->aim_timer == 0 && (player->routine_2 != 0 || player->hokan_flg == 0)) {
        actor_pin_foot_ik_anchor(player, 0, g_wpn_aim_frame_params[(player->wpn_id & WPN_ID_MASK) - 1].raw[player->actor_id & 1] >> 7);
    }
}

void wpn_fire_ammo_knife_noop(void) {

}

void wpn_fire_ammo_handgun_leon(WpnAimMainPlayer *player) {

    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_handgun_claire(WpnAimMainPlayer *player) {

    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_handgun_custom_noop(void) {

}

void wpn_fire_ammo_magnum(WpnAimMainPlayer *player) {

    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_magnum_custom(WpnAimMainPlayer *player) {

    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_shotgun(WpnAimMainPlayer *player) {

    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_shotgun_custom(WpnAimMainPlayer *player) {

    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_grenade_explosive(WpnAimMainPlayer *player) {

    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_grenade_flame(WpnAimMainPlayer *player) {

    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_grenade_acid(WpnAimMainPlayer *player) {

    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_bowgun(WpnAimMainPlayer *player) {

    ((WpnBowgunGameState *)g_game_state)->hud_flg &= WPN_HUD_FLG_CLEAR_FIRE;
    wpn_bowgun_spawn_bolt(player, 0);
    wpn_bowgun_spawn_bolt(player, 1);
    wpn_bowgun_spawn_bolt(player, 2);
    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_colt_saa(WpnAimMainPlayer *player) {

    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_sparkshot_noop(void) {

}

void wpn_fire_ammo_smg_noop(void) {

}

void wpn_fire_ammo_flamethrower_noop(void) {

}

void wpn_fire_ammo_rocket_launcher(WpnAimMainPlayer *player) {

    statmenu_consume_weapon_ammo(player->wpn_id & WPN_ID_MASK, 0);
}

void wpn_fire_ammo_gatling_noop(void) {

}

void wpn_fx_knife(WpnShotgunPlayer *player) {

    s32 snd_flags;

    snd_flags = *F5_PTR_GET(player->anim_snd_flags, u32);
    if (snd_flags & WPN_ANIM_SND_TRIGGER_BIT) {
        sndmgr_queue_sfx_3d((snd_flags & WPN_ANIM_SND_ID_MASK) | WPN_SFX_WPN_BASE, player->pos);
    }
}

void wpn_fx_handgun_leon(WpnFxPlayer *player) {

    SVECTOR sv;
    u8 *p;

    if (player->anim_frame == 1) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_HG_MUZZLE_X;
        sv.vy = WPN_FX_HG_MUZZLE_Y;
        sv.vz = WPN_FX_HG_MUZZLE_Z;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_MUZZLE_HG_SMOKE, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_HG_FLASH, 0, p, &sv);
    }
    if (player->anim_frame == 3) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_HGL_SHELL_X;
        sv.vy = WPN_FX_HGL_SHELL_Y;
        sv.vz = WPN_FX_HGL_SHELL_Z;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_STD, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_STD, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_CASING_HG, (s16)(((WpnHandgunLeonGameState *)g_game_state)->cam_yaw + WPN_SHELL_YAW_STD), p, &sv);
    }
}

void wpn_fx_handgun_claire(WpnHandgunClairePlayer *player) {

    WpnFxVec4 sv;
    u8 *p;

    if (player->anim_frame == 1) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_HG_MUZZLE_X;
        sv.vy = WPN_FX_HG_MUZZLE_Y;
        sv.vz = WPN_FX_HG_MUZZLE_Z;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_MUZZLE_HG_SMOKE, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_HG_FLASH, 0, p, &sv);
    }
    if (player->anim_frame == 3) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_HGC_SHELL_X;
        sv.vy = WPN_FX_HGC_SHELL_Y;
        sv.vz = WPN_FX_HGC_SHELL_Z;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_STD, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_STD, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_CASING_HG, (s16)(((WpnHandgunClaireGameState *)g_game_state)->cam_yaw + WPN_SHELL_YAW_STD), p, &sv);
    }
}

void wpn_fx_handgun_custom(WpnHandgunCustomPlayer *player) {

    WpnFxVec3Custom sv;
    u8 *p;
    u8 t;

    t = player->anim_frame;
    if (t == 1 || t == 4 || t == 7) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_HGC_MUZZLE_X;
        sv.vy = WPN_FX_HGC_MUZZLE_Y;
        sv.vz = WPN_FX_HGC_MUZZLE_Z;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_MUZZLE_HGC_SMOKE, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_HGC_FLASH, 0, p, &sv);
    }
    t = player->anim_frame;
    if (t == 3 || t == 6 || t == WPN_HGC_SHELL_FRAME_3) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_HGC_SHELL_X;
        sv.vy = WPN_FX_HGC_SHELL_Y;
        sv.vz = WPN_FX_HGC_SHELL_Z;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_STD, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_STD, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_CASING_HG, (s16)(((WpnHandgunCustomGameState *)g_game_state)->cam_yaw + WPN_SHELL_YAW_STD), p, &sv);
    }
}

void wpn_fx_magnum(WpnFxPlayer *player) {

    SVECTOR sv;
    u8 *p;

    if (player->anim_frame == 1) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_MAG_MUZZLE_X;
        sv.vy = WPN_FX_MAG_MUZZLE_Y;
        sv.vz = WPN_FX_MAG_MUZZLE_Z;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_MUZZLE_MAG_SMOKE, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_MAG_FLASH, 0, p, &sv);
    }
    if (player->anim_frame == 4) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_MAG_SHELL_X;
        sv.vy = WPN_FX_MAG_SHELL_Y;
        sv.vz = 0;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_STD, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_STD, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_CASING_MAG, (s16)(((WpnMagnumGameState *)g_game_state)->cam_yaw + WPN_SHELL_YAW_MAGNUM), p, &sv);
    }
}

void wpn_fx_magnum_custom(WpnMagnumCustomPlayer *player) {

    WpnFxVec3Magnum sv;
    u8 *p;

    if (player->anim_frame == 1) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_MAGC_MUZZLE_X;
        sv.vy = WPN_FX_MAGC_MUZZLE_Y1;
        sv.vz = WPN_FX_MAG_MUZZLE_Z;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_MUZZLE_MAGC_SMOKE, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_MAGC_FLASH1, 0, p, &sv);
        sv.vy = WPN_FX_MAGC_MUZZLE_Y2;
        esp_spawn_basic(WPN_ESP_MUZZLE_MAGC_FLASH2, 0, p, &sv);
    }
    if (player->anim_frame == 4) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_MAG_SHELL_X;
        sv.vy = WPN_FX_MAG_SHELL_Y;
        sv.vz = 0;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_STD, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_STD, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_CASING_MAG, (s16)(((WpnMagnumCustomGameState *)g_game_state)->cam_yaw + WPN_SHELL_YAW_MAGNUM), p, &sv);
    }
    ((WpnMagnumCustomGameState *)g_game_state)->status_flg &= ~WPN_STATUS_RECOIL_LOCK;
}

void wpn_fx_shotgun(WpnShotgunPlayer *player) {

    WpnFxVec3Shotgun sv;
    u8 *p;
    u32 flags;

    if (player->anim_frame == 1) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_SG_MUZZLE_X;
        sv.vy = WPN_FX_SG_MUZZLE_Y1;
        sv.vz = 0;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_MUZZLE_SG_FLASH1, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_SG_SPARK, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_SG_SMOKE1, 0, p, &sv);
        sv.vy = WPN_FX_SG_MUZZLE_Y2;
        esp_spawn_basic(WPN_ESP_MUZZLE_SG_SMOKE2, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_SG_BLAST, 0, p, &sv);
        sv.vy = WPN_FX_SG_MUZZLE_Y3;
        esp_spawn_basic(WPN_ESP_MUZZLE_SG_SMOKE3, 0, p, &sv);
    }
    if (player->anim_frame == WPN_SG_SHELL_EJECT_FRAME) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_SG_SHELL_X;
        sv.vy = WPN_FX_SG_SHELL_Y1;
        sv.vz = WPN_FX_SG_SHELL_Z;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_SG, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_CASING_SG, (s16)(((WpnShotgunGameState *)g_game_state)->cam_yaw + WPN_SHELL_YAW_STD), p, &sv);
    }
    if (player->anim_frame == WPN_SG_SHELL_SMOKE_FRAME) {
        u8 *q = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_SG_SHELL_X;
        sv.vy = WPN_FX_SG_SHELL_Y2;
        sv.vz = WPN_FX_SG_SHELL_Z;
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_SG, 0, q + WPN_PARTS_RHAND_WORLD_OFF, &sv);
    }
    flags = *F5_PTR_GET(player->anim_snd_flags, u32);
    if (flags & WPN_ANIM_SND_TRIGGER_BIT) {
        sndmgr_queue_sfx_3d((flags & WPN_ANIM_SND_ID_MASK) | WPN_SFX_WPN_BASE, player->pos);
    }
}

void wpn_fx_shotgun_custom(WpnShotgunCustomPlayer *player) {

    WpnFxVec3ShotgunCustom sv;
    u8 *p;

    if (player->anim_frame == 1) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_SGC_MUZZLE_X1;
        sv.vy = WPN_FX_SGC_MUZZLE_Y1;
        sv.vz = 0;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_MUZZLE_SGC_FLASH1, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_SGC_SPARK1, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_SGC_BLAST1, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_SGC_SMOKE1, 0, p, &sv);
        sv.vx = WPN_FX_SGC_MUZZLE_X2;
        sv.vy = WPN_FX_SGC_MUZZLE_Y2;
        esp_spawn_basic(WPN_ESP_MUZZLE_SGC_SMOKE2, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_SGC_SPARK2, 0, p, &sv);
        sv.vx = WPN_FX_SGC_MUZZLE_X3;
        sv.vy = WPN_FX_SGC_MUZZLE_Y3;
        esp_spawn_basic(WPN_ESP_MUZZLE_SGC_SMOKE3, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_SGC_BLAST2, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_MUZZLE_SGC_SPARK3, 0, p, &sv);
        sv.vx = WPN_FX_SGC_MUZZLE_X4;
        sv.vy = WPN_FX_SGC_MUZZLE_Y4;
        esp_spawn_basic(WPN_ESP_MUZZLE_SGC_SMOKE4, 0, p, &sv);
    }
    if (player->anim_frame == 5) {
        p = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_SG_SHELL_X;
        sv.vy = WPN_FX_SG_SHELL_Y1;
        sv.vz = WPN_FX_SG_SHELL_Z;
        p += WPN_PARTS_RHAND_WORLD_OFF;
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_SG, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_SHELL_CASING_SG, (s16)(((WpnShotgunCustomGameState *)g_game_state)->cam_yaw + WPN_SHELL_YAW_STD), p, &sv);
    }
    if (player->anim_frame == 6) {
        u8 *q = F5_PTR_GET(player->parts, u8);
        sv.vx = WPN_FX_SG_SHELL_X;
        sv.vy = WPN_FX_SG_SHELL_Y2;
        sv.vz = WPN_FX_SG_SHELL_Z;
        esp_spawn_basic(WPN_ESP_SHELL_SMOKE_SG, 0, q + WPN_PARTS_RHAND_WORLD_OFF, &sv);
    }
    ((WpnShotgunCustomGameState *)g_game_state)->status_flg &= ~WPN_STATUS_RECOIL_LOCK;
}
