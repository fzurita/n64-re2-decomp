/* game/weapons/wpn_heavy_fx.c (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define WPN_ID_MASK                   0xFFF
#define WPN_RTN_SUB_NEXT              RE2_BE2(0x100)
#define WPN_GRENADE_MUZZLE_X          0x78
#define WPN_GRENADE_MUZZLE_Y          0x4B0
#define WPN_GRENADE_END_FRAME         10
#define WPN_GRENADE_ALT_ANIM_STATE    12
#define WPN_GRENADE_RUMBLE_AMP        150
#define WPN_GRENADE_RUMBLE_DUR        17
#define WPN_GRENADE_PUFF_MID_VX_LO    120
#define WPN_GRENADE_PUFF_FAR_VX_LO    240
#define WPN_GRENADE_PUFF_NEAR_VX_HI   250
#define WPN_GRENADE_PUFF_MID_VX_HI    200
#define WPN_GRENADE_PUFF_FAR_VX_HI    150
#define WPN_GRENADE_PUFF_NEAR_DELAY   10
#define WPN_GRENADE_PUFF_NEAR_VY      600
#define WPN_GRENADE_PUFF_MID_DELAY    20
#define WPN_GRENADE_PUFF_MID_VY       400
#define WPN_GRENADE_PUFF_MID_VZ       100
#define WPN_GRENADE_PUFF_FAR_DELAY    40
#define WPN_GRENADE_PUFF_FAR_VY       250
#define WPN_GRENADE_PUFF_FAR_VZ       50

#define WPN_ANIM_EVT_SFX_FLAG         0x100000
#define WPN_ANIM_EVT_SFX_ID_MASK      0xF0000
#define WPN_ANIM_EVT_EJECT_FLAG       0x200000
#define WPN_ANIM_EVT_RELOAD_FLAG      0x400000
#define WPN_SFX_BASE_ID               0x01000001
#define WPN_SFX_FLAME_LOOP            0x010B0001
#define WPN_FLAME_LOOP_FRAME          0xB

#define WPN_ESP_MUZZLE_FLASH_LG       0x01002000
#define WPN_ESP_MUZZLE_FLASH_MD       0x01001000
#define WPN_ESP_MUZZLE_FLASH_SMG      0x01011000
#define WPN_ESP_COLT_FLASH_B          0x01041000
#define WPN_ESP_COLT_FLASH_C          0x01061000
#define WPN_ESP_COLT_SPARK            0x01073000
#define WPN_ESP_GATLING_SPARK         0x01075000
#define WPN_ESP_GRENADE_PUFF          0x020C0A00
#define WPN_ESP_GRENADE_FLAME_PUFF    0x020C1000
#define WPN_ESP_GRENADE_GLOW          0x03081200
#define WPN_ESP_COLT_SMOKE_A          0x030A0C00
#define WPN_ESP_COLT_SMOKE_B          0x030C1000
#define WPN_ESP_SMG_SHELL             0x02010900
#define WPN_ESP_GATLING_SHELL         0x02010A00
#define WPN_ESP_GATLING_SMOKE_A       0x030C0A00
#define WPN_ESP_GATLING_SMOKE_B       0x030C1200
#define WPN_ESP_FLAME_JET             0x031D1200
#define WPN_ESP_ROCKET_EXHAUST        0x020D1000
#define WPN_ESP_ROCKET_SMOKE_A        0x030A1A00
#define WPN_ESP_ROCKET_SMOKE_B        0x030A1500
#define WPN_ESP_COLT_RELOAD_SHELL     0x02070800
#define WPN_ESP_WATER_SPLASH_BASE     0x60C
#define WPN_ESP_WATER_SPLASH_TYPE     0x1A000000

#define WPN_COLT_MUZZLE_X             0x82
#define WPN_COLT_MUZZLE_Y1            0x2DA
#define WPN_COLT_MUZZLE_Y2            0x118
#define WPN_COLT_MUZZLE_Y3            0x33E
#define WPN_COLT_MUZZLE_Y4            0x38E
#define WPN_SMG_SHELL_ANGLE_OFS       0x4B0
#define WPN_SMG_MUZZLE_X              70
#define WPN_SMG_MUZZLE_Y              1000
#define WPN_SMG_MUZZLE_Z_HUNK         100
#define WPN_SMG_MUZZLE_Z_STD          60
#define WPN_SMG_SHELL_X               170
#define WPN_SMG_SHELL_Y               280
#define WPN_SMG_SHELL_Z               80
#define WPN_FLAME_MUZZLE_X            0x96
#define WPN_ROCKET_MUZZLE_Y           0x44C
#define WPN_ROCKET_BACKBLAST_X        0x12C
#define WPN_ROCKET_BACKBLAST_Y        0x384
#define WPN_GATLING_SHELL_ANGLE_BASE  0xA00
#define WPN_GATLING_MUZZLE_X          200
#define WPN_GATLING_MUZZLE_Y          1230
#define WPN_GATLING_MUZZLE_ROT_Y      200
#define WPN_GATLING_SPARK_X           150
#define WPN_GATLING_SPARK_Y           1490
#define WPN_GATLING_SMOKE_Y           400
#define WPN_GATLING_SHELL_Y           130
#define WPN_GATLING_SHELL_Z           20
#define WPN_GATLING_SHELL_ANGLE_MOD   10
#define WPN_GATLING_SHELL_ANGLE_STEP  20
#define WPN_WATER_SPLASH_OFS_Y        200
#define WPN_WATER_SPLASH_MARGIN_Y     300

#define WPN_ANIM_LOWER_AIM            RE2_BE4(0x09010F00)
#define WPN_ANIM_RELOAD               RE2_BE4(0x10000700)
#define WPN_ANIM_SWITCH_TARGET        RE2_BE4(0x09030F00)
#define WPN_LOWER_AIM_TURN_STEP       0x40
#define WPN_ANIM_RATE_LOWER_AIM       0x10100
#define WPN_ANIM_RATE_RELOAD          0x200
#define WPN_ACT_FLG_AIM_CLEAR         0x12
#define WPN_GAME_FLG_AIM_CLEAR        0x80
#define WPN_COLT_SHELL_OFS_X          0x64
#define WPN_COLT_SHELL_OFS_Y          0xDC
#define WPN_SWITCH_TIMER_INIT_U       0xCU
#define WPN_SWITCH_TURN_STEP          0xD8
#define WPN_SWITCH_ALIGN_TOL          0x10
#define WPN_TARGET_LOS_RADIUS         0x80
#define WPN_TARGET_IGNORE_MASK        0xC000
#define WPN_HOMING_IGNORE_MASK        0xE000

#define WPN_BOWGUN_BOLT_X             0xC8
#define WPN_BOWGUN_BOLT_Y             0x390
#define WPN_BOWGUN_BOLT_SPREAD_Z      0x64
#define WPN_BOWGUN_REUSE_FLAG         0x40
#define WPN_BOWGUN_DEAD_PTR_100       0x100
#define WPN_BOWGUN_DEAD_PTR_104       0x104
#define WPN_BOWGUN_DEAD_PTR_108       0x108
#define WPN_BOWGUN_DEAD_PTR_10C       0x10C
#define WPN_BOWGUN_DEAD_PTR_200       0x200
#define WPN_BOWGUN_DEAD_PTR_204       0x204

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 vx, vy, vz, pad;
} WpnFlameVec3s;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} WpnColtVec3s;
typedef struct {
    s16 vx, vy, vz, pad;
} WpnSmgVec3s;
typedef struct {
    s16 x, y, z;
} SVec3;
typedef struct {
    s16 x, y, z, pad;
} SVEC;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVEC3;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    s32 be_flag;
    u8 pad04[4];
    u16 m[3][3];
    s32 local_pos_x;
    s32 local_pos_y;
    s32 local_pos_z;
    u8 pad28[0x10];
    u8 world_mtx[0x2C];
    RE2_PTR_CELL(void) parent_mtx;
    u8 pad68[0xAE];
    u16 bolt_yaw;
    u8 pad118[0x14];
    RE2_PTR_CELL(void) owner_part_ptr;
    u8 bolt_state;
    u8 pad131[0x47];
    s32 bolt_active;
    u8 pad17C[0x174];
} WpnBowgunBoltSlot;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;

extern u8 g_game_state[];
extern Re2EspWork g_esp_slot_pool[];
extern u8 g_gameloop_muzzle_flash_flag;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern RE2_PTR_CELL(Re2Actor) g_enemy_ptr_list[];
extern s16 k_gte_identity_rot3x3[3][3];

extern u8 esp_spawn_basic(u32, s32, void *, void *);
extern s32 esp_spawn_with_rot(u32, u16, void *, void *, void *);
extern void wpn_reset_grenade_break_anim(void *);
extern void wpn_trigger_fire_rumble(void *);
extern void sndmgr_queue_sfx_3d(u32, void *);
extern s32 statmenu_has_weapon_ammo(s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void wpn_eject_magazine_part(Re2Actor *);
extern void statmenu_reload_equipped_weapon(void);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 sca_raycast_los(s32 *, s32 *, s32, s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern u32 gte_sqrt_u32(s32);
extern s32 wpn_step_angle_toward(s16, s16, s16, s32 *);
void wpn_select_next_target(Re2Actor *actor);

void wpn_fx_grenade_explosive(Re2Actor *actor) {
    SVECTOR sv;
    s16 tbl[2][3] = {
        { 0, -WPN_GRENADE_PUFF_MID_VX_LO, -WPN_GRENADE_PUFF_FAR_VX_LO },
        { WPN_GRENADE_PUFF_NEAR_VX_HI, WPN_GRENADE_PUFF_MID_VX_HI, WPN_GRENADE_PUFF_FAR_VX_HI }
    };
    u8 idx;
    u8 mode;
    u8 *part;
    s32 end_frame;
    u32 flags;

    if (actor->anim_state.bytes.routine_1 == 1) {
        part = RE2_PTR_GET(actor->parts, Re2PartsWork)[11].world_mtx;
        sv.vx = WPN_GRENADE_MUZZLE_X;
        mode = ((Re2GameState *)g_game_state)->player_aim_flg >> 15;
        sv.vy = WPN_GRENADE_MUZZLE_Y;
        sv.vz = 0;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_LG, 0, part, &sv);

        idx = esp_spawn_basic(WPN_ESP_GRENADE_PUFF, actor->rot_y.s, part, &sv);
        if (idx < INVALID_IDX_U8) {
            s16 v;
            g_esp_slot_pool[idx].acc_x = -WPN_GRENADE_PUFF_NEAR_DELAY;
            v = tbl[mode][0];
            g_esp_slot_pool[idx].vel_y = WPN_GRENADE_PUFF_NEAR_VY;
            g_esp_slot_pool[idx].vel_z = 0;
            g_esp_slot_pool[idx].vel_x = v;
        }
        idx = esp_spawn_basic(WPN_ESP_GRENADE_PUFF, actor->rot_y.s, part, &sv);
        if (idx < INVALID_IDX_U8) {
            s16 v;
            g_esp_slot_pool[idx].acc_x = -WPN_GRENADE_PUFF_MID_DELAY;
            v = tbl[mode][1];
            g_esp_slot_pool[idx].vel_y = WPN_GRENADE_PUFF_MID_VY;
            g_esp_slot_pool[idx].vel_z = WPN_GRENADE_PUFF_MID_VZ;
            g_esp_slot_pool[idx].vel_x = v;
        }
        idx = esp_spawn_basic(WPN_ESP_GRENADE_PUFF, actor->rot_y.s, part, &sv);
        if (idx < INVALID_IDX_U8) {
            s16 v;
            g_esp_slot_pool[idx].acc_x = -WPN_GRENADE_PUFF_MID_DELAY;
            v = tbl[mode][1];
            g_esp_slot_pool[idx].vel_y = WPN_GRENADE_PUFF_MID_VY;
            g_esp_slot_pool[idx].vel_z = -WPN_GRENADE_PUFF_MID_VZ;
            g_esp_slot_pool[idx].vel_x = v;
        }
        idx = esp_spawn_basic(WPN_ESP_GRENADE_PUFF, actor->rot_y.s, part, &sv);
        if (idx < INVALID_IDX_U8) {
            s16 v;
            g_esp_slot_pool[idx].acc_x = -WPN_GRENADE_PUFF_FAR_DELAY;
            v = tbl[mode][2];
            g_esp_slot_pool[idx].vel_y = WPN_GRENADE_PUFF_FAR_VY;
            g_esp_slot_pool[idx].vel_z = WPN_GRENADE_PUFF_FAR_VZ;
            g_esp_slot_pool[idx].vel_x = v;
        }
        idx = esp_spawn_basic(WPN_ESP_GRENADE_PUFF, actor->rot_y.s, part, &sv);
        if (idx < INVALID_IDX_U8) {
            s16 v;
            g_esp_slot_pool[idx].acc_x = -WPN_GRENADE_PUFF_FAR_DELAY;
            v = tbl[mode][2];
            g_esp_slot_pool[idx].vel_y = WPN_GRENADE_PUFF_FAR_VY;
            g_esp_slot_pool[idx].vel_z = -WPN_GRENADE_PUFF_FAR_VZ;
            g_esp_slot_pool[idx].vel_x = v;
        }
    }

    if (actor->anim_state.bytes.routine_1 == 8 && statmenu_has_weapon_ammo(actor->status_flags & WPN_ID_MASK) == 0) {
        actor->routine.u16s.lo = WPN_RTN_SUB_NEXT;
        *(s32 *)&actor->vel_x = 0;
        actor->spd_z = 0;
    }

    end_frame = WPN_GRENADE_END_FRAME;
    if (actor->anim_state.bytes.routine_0 == WPN_GRENADE_ALT_ANIM_STATE) {
        end_frame = 9;
    }
    if (actor->anim_state.bytes.routine_1 == end_frame) {
        wpn_reset_grenade_break_anim(actor);
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(5, WPN_GRENADE_RUMBLE_AMP, WPN_GRENADE_RUMBLE_DUR);
    }

    flags = *RE2_PTR_GET(actor->keyframe_flg_ptr, u32);
    if (flags & WPN_ANIM_EVT_SFX_FLAG) {
        sndmgr_queue_sfx_3d((flags & WPN_ANIM_EVT_SFX_ID_MASK) | WPN_SFX_BASE_ID, &actor->pos_x);
    }
}

void wpn_fx_grenade_flame(Re2Actor *actor) {
    WpnFlameVec3s sv;
    u8 *p;
    u32 flags;

    if (actor->anim_state.bytes.routine_1 == 1) {
        Re2PartsWork *parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
        sv.vx = WPN_GRENADE_MUZZLE_X;
        sv.vy = WPN_GRENADE_MUZZLE_Y;
        sv.vz = 0;
        p = parts[11].world_mtx;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_LG, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_GRENADE_FLAME_PUFF, actor->rot_y.s, p, &sv);
        esp_spawn_basic(WPN_ESP_GRENADE_GLOW, 0, p, &sv);
    }
    if (actor->anim_state.bytes.routine_1 == 8 && statmenu_has_weapon_ammo(actor->status_flags & WPN_ID_MASK) == 0) {
        actor->routine.s16s.lo = WPN_RTN_SUB_NEXT;
        *(s32 *)&actor->vel_x = 0;
        actor->spd_z = 0;
    }
    {
        s32 target = WPN_GRENADE_END_FRAME;
        if (actor->anim_state.bytes.routine_0 == WPN_GRENADE_ALT_ANIM_STATE) {
            target = 9;
        }
        if (actor->anim_state.bytes.routine_1 == target) {
            wpn_reset_grenade_break_anim(actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, WPN_GRENADE_RUMBLE_AMP, WPN_GRENADE_RUMBLE_DUR);
        }
    }
    flags = *RE2_PTR_GET(actor->keyframe_flg_ptr, u32);
    if (flags & WPN_ANIM_EVT_SFX_FLAG) {
        sndmgr_queue_sfx_3d((flags & WPN_ANIM_EVT_SFX_ID_MASK) | WPN_SFX_BASE_ID, &actor->pos_x);
    }
}

void wpn_fx_grenade_acid(Re2Actor *actor) {
    SVECTOR sv;
    u8 *p;
    s32 target;
    u32 v;

    if (actor->anim_state.bytes.routine_1 == 1) {
        p = RE2_PTR_GET(actor->parts, Re2PartsWork)[11].world_mtx;
        sv.vx = WPN_GRENADE_MUZZLE_X;
        sv.vy = WPN_GRENADE_MUZZLE_Y;
        sv.vz = 0;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_LG, 0, p, &sv);
        esp_spawn_basic(WPN_ESP_GRENADE_FLAME_PUFF, actor->rot_y.s, p, &sv);
        esp_spawn_basic(WPN_ESP_GRENADE_GLOW, 0, p, &sv);
    }
    if (actor->anim_state.bytes.routine_1 == 8 && statmenu_has_weapon_ammo(actor->status_flags & WPN_ID_MASK) == 0) {
        actor->routine.s16s.lo = WPN_RTN_SUB_NEXT;
        *(s32 *)&actor->vel_x = 0;
        actor->spd_z = 0;
    }
    target = WPN_GRENADE_END_FRAME;
    if (actor->anim_state.bytes.routine_0 == WPN_GRENADE_ALT_ANIM_STATE) {
        target = 9;
    }
    if (actor->anim_state.bytes.routine_1 == target) {
        wpn_reset_grenade_break_anim(actor);
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(5, WPN_GRENADE_RUMBLE_AMP, WPN_GRENADE_RUMBLE_DUR);
    }
    v = *RE2_PTR_GET(actor->keyframe_flg_ptr, u32);
    if (v & WPN_ANIM_EVT_SFX_FLAG) {
        sndmgr_queue_sfx_3d((v & WPN_ANIM_EVT_SFX_ID_MASK) | WPN_SFX_BASE_ID, &actor->pos_x);
    }
}

void wpn_fx_bowgun(Re2Actor *actor) {
    s32 event_flags;

    event_flags = *RE2_PTR_GET(actor->keyframe_flg_ptr, s32);
    if (event_flags & WPN_ANIM_EVT_SFX_FLAG) {
        sndmgr_queue_sfx_3d((event_flags & WPN_ANIM_EVT_SFX_ID_MASK) | WPN_SFX_BASE_ID, &actor->pos_x);
    }
}

void wpn_fx_colt_saa(Re2Actor *actor) {
    WpnColtVec3s sv1;
    WpnColtVec3s sv2;
    u8 *p;

    if (actor->anim_state.bytes.routine_1 == 2) {
        p = RE2_PTR_GET(actor->parts, Re2PartsWork)[11].world_mtx;
        sv1.vx = WPN_COLT_MUZZLE_X;
        sv1.vy = WPN_COLT_MUZZLE_Y1;
        sv1.vz = 0;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_MD, 0, p, &sv1);
        sv1.vy = WPN_COLT_MUZZLE_Y2;
        esp_spawn_basic(WPN_ESP_COLT_FLASH_B, 0, p, &sv1);
        esp_spawn_basic(WPN_ESP_COLT_FLASH_C, (s16)(actor->rot_y.u + ANGLE_180), p, &sv1);
        esp_spawn_basic(WPN_ESP_COLT_SMOKE_A, 0, p, &sv1);
        sv1.vy = WPN_COLT_MUZZLE_Y3;
        esp_spawn_basic(WPN_ESP_COLT_SMOKE_B, 0, p, &sv1);
        sv1.vy = WPN_COLT_MUZZLE_Y4;
        sv2.vz = ANGLE_90;
        sv2.vx = 0;
        sv2.vy = 0;
        esp_spawn_with_rot(WPN_ESP_COLT_SPARK, 0, p, &sv1, &sv2);
    }
}

void wpn_fx_sparkshot_noop(void) {

}

void wpn_fx_smg(Re2Actor *actor) {
    WpnSmgVec3s sv;
    Re2PartsWork *p;

    if ((u8)(actor->anim_state.bytes.routine_1 % 3) == 1) {
        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[11];
        sv.vx = WPN_SMG_MUZZLE_X;
        sv.vy = WPN_SMG_MUZZLE_Y;
        if (((Re2GameState *)g_game_state)->player_char_id >= PL_CHAR_HUNK) {
            sv.vz = -WPN_SMG_MUZZLE_Z_HUNK;
        } else {
            sv.vz = -WPN_SMG_MUZZLE_Z_STD;
        }
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_SMG, 0, p->world_mtx, &sv);
        esp_spawn_basic(WPN_ESP_COLT_SMOKE_B, 0, p->world_mtx, &sv);
        wpn_trigger_fire_rumble(actor);
    }
    if ((u8)(actor->anim_state.bytes.routine_1 % 6) == 1) {
        Re2PartsWork *q = RE2_PTR_GET(actor->parts, Re2PartsWork);
        sv.vx = WPN_SMG_SHELL_X;
        sv.vy = WPN_SMG_SHELL_Y;
        sv.vz = WPN_SMG_SHELL_Z;
        esp_spawn_basic(WPN_ESP_SMG_SHELL, (s16)(((Re2GameState *)g_game_state)->pl_rot_y + WPN_SMG_SHELL_ANGLE_OFS), q[11].world_mtx, &sv);
    }
}

void wpn_fx_flamethrower(Re2Actor *actor) {
    SVec3 muzzle_ofs;
    s32 a1;

    if ((u8)(actor->anim_state.bytes.routine_1 % 3U) == 1) {
        u8 *a2 = RE2_PTR_GET(actor->parts, Re2PartsWork)[11].world_mtx;
        a1 = (s16)((Re2GameState *)g_game_state)->pl_rot_y;
        muzzle_ofs.x = WPN_FLAME_MUZZLE_X;
        muzzle_ofs.y = WPN_GRENADE_MUZZLE_Y;
        muzzle_ofs.z = 0;
        esp_spawn_basic(WPN_ESP_FLAME_JET, a1, a2, &muzzle_ofs);
        g_gameloop_muzzle_flash_flag = 1;
    }
    if (actor->anim_state.bytes.routine_1 == 1) {
        a1 = (s32)RE2_PTR_ADDR(RE2_PTR_GET(actor->parts, Re2PartsWork));
        sndmgr_queue_sfx_3d(WPN_SFX_BASE_ID, &RE2_PTR(Re2PartsWork, a1)[11].local_tx);
        wpn_trigger_fire_rumble(actor);
    }
    if (actor->anim_state.bytes.routine_1 == WPN_FLAME_LOOP_FRAME) {
        sndmgr_queue_sfx_3d(WPN_SFX_FLAME_LOOP, &RE2_PTR_GET(actor->parts, Re2PartsWork)[11].local_tx);
    }
}

void wpn_fx_rocket_launcher(Re2Actor *actor) {
    s16 vec[3];

    if (actor->anim_state.bytes.routine_1 == 1) {
        u8 *base = RE2_PTR_GET(actor->parts, Re2PartsWork)[11].world_mtx;
        vec[0] = 0;
        vec[1] = WPN_ROCKET_MUZZLE_Y;
        vec[2] = 0;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_LG, 0, base, vec);
        esp_spawn_basic(WPN_ESP_ROCKET_EXHAUST, actor->rot_y.s, base, vec);
        esp_spawn_basic(WPN_ESP_ROCKET_SMOKE_A, 0, base, vec);
        vec[0] = WPN_ROCKET_BACKBLAST_X;
        vec[1] = -WPN_ROCKET_BACKBLAST_Y;
        esp_spawn_basic(WPN_ESP_ROCKET_SMOKE_B, 0, base, vec);
    }
}

void wpn_fx_gatling(Re2Actor *actor) {
    SVEC muzzle_ofs;
    SVEC muzzle_rot;
    u8 *p;
    u8 m;

    if ((u8)(actor->anim_state.bytes.routine_1 % 3) == 1) {
        p = RE2_PTR_GET(actor->parts, Re2PartsWork)[11].world_mtx;
        muzzle_ofs.x = -WPN_GATLING_MUZZLE_X;
        muzzle_ofs.y = WPN_GATLING_MUZZLE_Y;
        muzzle_ofs.z = 0;
        muzzle_rot.x = 0;
        muzzle_rot.y = -WPN_GATLING_MUZZLE_ROT_Y;
        muzzle_rot.z = ANGLE_90;
        esp_spawn_basic(WPN_ESP_MUZZLE_FLASH_MD, 0, p, &muzzle_ofs);
        esp_spawn_basic(WPN_ESP_GATLING_SMOKE_A, 0, p, &muzzle_ofs);
        muzzle_ofs.x = -WPN_GATLING_SPARK_X;
        muzzle_ofs.y = WPN_GATLING_SPARK_Y;
        esp_spawn_with_rot(WPN_ESP_GATLING_SPARK, 0, p, &muzzle_ofs, &muzzle_rot);
        wpn_trigger_fire_rumble(actor);
    }
    m = actor->anim_state.bytes.routine_1 % 6;
    if (m == 1) {
        Re2PartsWork *p2 = RE2_PTR_GET(actor->parts, Re2PartsWork);
        muzzle_ofs.x = -WPN_GATLING_MUZZLE_X;
        muzzle_ofs.y = WPN_GATLING_SMOKE_Y;
        muzzle_ofs.z = 0;
        esp_spawn_basic(WPN_ESP_GATLING_SMOKE_B, 0, p2[11].world_mtx, &muzzle_ofs);
        if ((u8)(actor->anim_state.bytes.routine_1 % 6) == m) {
            Re2PartsWork *p3;
            p3 = RE2_PTR_GET(actor->parts, Re2PartsWork);
            muzzle_ofs.y = WPN_GATLING_SHELL_Y;
            muzzle_ofs.x = -WPN_GATLING_MUZZLE_X;
            muzzle_ofs.z = WPN_GATLING_SHELL_Z;
            {
                u32 rnd = (u8)actor_rand_u8();
                u16 v = ((Re2GameState *)g_game_state)->pl_rot_y;
                u32 off = (u8)(rnd % WPN_GATLING_SHELL_ANGLE_MOD) * WPN_GATLING_SHELL_ANGLE_STEP + WPN_GATLING_SHELL_ANGLE_BASE;
                esp_spawn_basic(WPN_ESP_GATLING_SHELL, (s16)(v + off), p3[11].world_mtx, &muzzle_ofs);
            }
        }
    }
}

void wpn_action_lower_aim(Re2Actor *actor, s32 anim_bank_a, s32 anim_bank_b, s32 input_mask) {
    SVEC3 splash_ofs;

    if (actor->routine.bytes.routine_3 == 0) {
        actor->routine.bytes.routine_3 = 1;
        actor->anim_state.word = WPN_ANIM_LOWER_AIM;
    }
    if (actor->water_y != 0) {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        splash_ofs.vx = 0;
        splash_ofs.vy = WPN_WATER_SPLASH_OFS_Y;
        splash_ofs.vz = 0;
        if (actor->water_y < p[11].world_y.w + WPN_WATER_SPLASH_MARGIN_Y) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + WPN_ESP_WATER_SPLASH_BASE) | WPN_ESP_WATER_SPLASH_TYPE, actor->rot_y.s, p[11].world_mtx, &splash_ofs);
        }
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        if (actor->water_y < p[14].world_y.w + WPN_WATER_SPLASH_MARGIN_Y) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + WPN_ESP_WATER_SPLASH_BASE) | WPN_ESP_WATER_SPLASH_TYPE, actor->rot_y.s, p[14].world_mtx, &splash_ofs);
        }
    }
    {
        s32 x = ((Re2GameState *)g_game_state)->stick_x;
        if ((input_mask & 8) || x < k_analog_stick_deadzone_neg_x) {
            actor->rot_y.s -= WPN_LOWER_AIM_TURN_STEP;
        }
        if ((input_mask & 2) || x > k_analog_stick_deadzone_pos_x) {
            actor->rot_y.s += WPN_LOWER_AIM_TURN_STEP;
        }
    }
    if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), WPN_ANIM_RATE_LOWER_AIM) != 0) {
        actor->routine.word = RE2_RTN_MOVE_0;
        actor->ik_flg &= ~WPN_ACT_FLG_AIM_CLEAR;
        ((Re2GameState *)g_game_state)->status_flg &= ~WPN_GAME_FLG_AIM_CLEAR;
    }
}

void wpn_action_reload(Re2Actor *actor, s32 anim_bank_a, s32 anim_bank_b) {
    Vec3s shell_ofs;
    s32 v;

    if (actor->routine.bytes.routine_3 == 0) {
        actor->routine.bytes.routine_3 = 1;
        actor->anim_state.s_word = WPN_ANIM_RELOAD;
    }
    if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), WPN_ANIM_RATE_RELOAD) != 0) {
        actor->routine.u16s.lo = WPN_RTN_SUB_NEXT;
    }
    v = *RE2_PTR_GET(actor->keyframe_flg_ptr, s32);
    if (v & WPN_ANIM_EVT_SFX_FLAG) {
        sndmgr_queue_sfx_3d((v & WPN_ANIM_EVT_SFX_ID_MASK) | WPN_SFX_BASE_ID, &actor->pos_x);
    }
    if ((*RE2_PTR_GET(actor->keyframe_flg_ptr, s32) & WPN_ANIM_EVT_EJECT_FLAG) && (actor->target_dist & 1)) {
        if ((actor->status_flags & WPN_ID_MASK) == WPN_COLT_SAA) {
            Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            shell_ofs.x = WPN_COLT_SHELL_OFS_X;
            shell_ofs.y = WPN_COLT_SHELL_OFS_Y;
            shell_ofs.z = 0;
            esp_spawn_basic(WPN_ESP_COLT_RELOAD_SHELL, actor->rot_y.s, p[11].world_mtx, &shell_ofs);
        } else {
            wpn_eject_magazine_part(actor);
        }
        actor->target_dist &= ~1;
    }
    if (*RE2_PTR_GET(actor->keyframe_flg_ptr, s32) & WPN_ANIM_EVT_RELOAD_FLAG) {
        statmenu_reload_equipped_weapon();
        actor->target_dist |= 1;
    }
}

typedef enum WpnSwitchTargetStep {
    WPN_SWITCH_TARGET_SELECT = 0,
    WPN_SWITCH_TARGET_TURN   = 1
} WpnSwitchTargetStep;

void wpn_action_switch_target(Re2Actor *actor) {
    u8 next_timer;
    u8 step;
    Re2Actor *target;

    step = actor->routine.bytes.routine_3;
    switch (step) {                              
    case WPN_SWITCH_TARGET_SELECT:
        actor->routine.bytes.routine_3 = 1U;
        wpn_select_next_target(actor);
        target = RE2_PTR_GET(actor->target_actor, Re2Actor);
        if (target != actor) {
            actor->anim_state.s_word = WPN_ANIM_SWITCH_TARGET;
            actor->swing_hit_flg = WPN_SWITCH_TIMER_INIT_U;
turn_toward_target:
            target = RE2_PTR_GET(actor->target_actor, Re2Actor);
            if (target != actor) {
                actor_turn_toward_xz(actor, target->pos_x.w, target->pos_z.w, WPN_SWITCH_TURN_STEP);
            }
            if (actor_calc_turn_step_xz(actor, target->pos_x.w, target->pos_z.w, WPN_SWITCH_ALIGN_TOL) == 0) {
                actor->routine.s16s.lo = WPN_RTN_SUB_NEXT;
            }
            next_timer = (u8)actor->swing_hit_flg - 1;
            actor->swing_hit_flg = next_timer;
            if ((s8) next_timer == -1) {
                goto finish_switch;
            }
        } else {
finish_switch:
            actor->routine.s16s.lo = WPN_RTN_SUB_NEXT;
        }
        return;
    case WPN_SWITCH_TARGET_TURN:
        goto turn_toward_target;
    }
}

void wpn_select_next_target(Re2Actor *actor) {
    s32 target_pos[3];
    s32 idx;
    s32 seen;
    s32 best;
    s32 prev;
    s32 total;
    s32 cnt;
    s32 start;
    Re2Actor *e;

    idx = 2;
    seen = 0;
    best = 0;
    prev = 0;
    total = ((Re2GameState *)g_game_state)->enemy_count;
    cnt = total;
    if (cnt == 0) {
        RE2_PTR_SET(actor->target_actor, Re2Actor, actor);
        return;
    }
    while (!((e = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[idx], Re2Actor))->be_flg & 1) || (++seen, RE2_PTR_GET(actor->target_actor, Re2Actor) != e)) {
        idx++;
        if (--cnt == 0) {
            break;
        }
    }
    start = idx;
    idx = start + 1;
    if (total == seen) {
        idx = 2;
    }
    cnt = total;
    do {
        e = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[idx], Re2Actor);
        if (e->be_flg & 1) {
            s32 ok;
            target_pos[0] = e->col_x;
            target_pos[1] = RE2_PTR_GET(e->parts, Re2PartsWork)[actor->head_part_idx].world_y.w;
            target_pos[2] = e->col_z;
            ok = 0;
            if (e->hp >= 0 && actor_calc_turn_step_xz(actor, e->pos_x.w, e->pos_z.w, ANGLE_90) == 0) {
                ok = (sca_raycast_los(&RE2_PTR_GET(actor->parts, Re2PartsWork)[actor->head_part_idx].world_x.w, target_pos, WPN_TARGET_LOS_RADIUS, 1) == 0);
            }
            if (ok != 0 && !(e->status_flags & WPN_TARGET_IGNORE_MASK)) {
                prev = best;
                best = idx;
            }
        }
        if (&((Re2GameState *)g_game_state)->target_actor_ptrs[idx] == RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(void))) {
            idx = 2;
        } else {
            idx++;
        }
        cnt--;
    } while (cnt != 0);

    if (best == 0) {
        RE2_PTR_SET(actor->target_actor, Re2Actor, actor);
        return;
    }
    if (start == best && prev != 0) {
        best = prev;
    }
    RE2_PTR_SET(actor->target_actor, Re2Actor, RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[best], Re2Actor));
}

s32 wpn_bowgun_spawn_bolt(Re2Actor *actor, s32 bolt_slot) {
    WpnBowgunBoltSlot *p;
    Re2PartsWork *sub;
    s32 cnt;
    u16 k;

    { Re2PartsWork *b0 = RE2_PTR_GET(actor->parts, Re2PartsWork); p = (WpnBowgunBoltSlot *)&b0[20]; sub = &b0[11]; }
    cnt = 6;
    k = 0;
    do {
        if (p->bolt_state == INVALID_IDX_U8) {
            p->bolt_state = 0;
            p->be_flag = 1;
            p->local_pos_x = WPN_BOWGUN_BOLT_X;
            p->bolt_active = 1;
            p->local_pos_y = WPN_BOWGUN_BOLT_Y;
            p->local_pos_z = 0;
            if (bolt_slot == 1) { p->local_pos_z = WPN_BOWGUN_BOLT_SPREAD_Z; }
            if (bolt_slot == 2) { p->local_pos_z = -WPN_BOWGUN_BOLT_SPREAD_Z; }
            {
                u16 *dm = &p->m[0][0];
                s32 i = 2;
                u16 *sm = (u16 *)&k_gte_identity_rot3x3[0][0];
                do {
                    u16 *d = dm; s32 j = 2; u16 *s = sm;
                    do { *d++ = *s++; j--; } while (j != -1);
                    dm += 3; i--; sm += 3;
                } while (i != -1);
            }
            gte_comp_matrix_asm(RE2_PTR_GET(p->parent_mtx, void), p->m, p->world_mtx);
            p->bolt_yaw = actor->rot_y.u;
            {
                void *tmp = RE2_PTR_GET(actor->parts, Re2PartsWork);
                void *t2;
                p->be_flag = 1;
                t2 = &((Re2PartsWork *)tmp)[11];
                tmp = ((Re2PartsWork *)tmp)[11].world_mtx;
                RE2_PTR_SET(p->parent_mtx, void, tmp);
                RE2_PTR_SET(p->owner_part_ptr, void, t2);
            }
            sub->organ_weight = k;
            return 1;
        }
        if ((RE2_PTR_ADDR(p) << 1) & 1U) { RE2_PTR_SET(p->owner_part_ptr, void, RE2_PTR(void, INVALID_IDX_U8)); }
        p++;
        k++;
    } while (--cnt != 0);
    sub->organ_weight++;
    if (sub->organ_weight >= 3) { sub->organ_weight = 0; }
    {
        s32 i = 2;
        u16 *sm = (u16 *)&k_gte_identity_rot3x3[0][0];
        s32 neg1 = -1;
        s32 one;
        Re2PartsWork *tmp;
        Re2PartsWork *t2;
        u8 *mtx;
        u16 *dm;
        p = &((WpnBowgunBoltSlot *)&RE2_PTR_GET(actor->parts, Re2PartsWork)[20])[sub->organ_weight];
        if ((RE2_PTR_ADDR(p) << 1) & 1U) { *(s32 *)WPN_BOWGUN_DEAD_PTR_200 = 0; }
        one = 1;
        p->bolt_state = 0;
        if ((RE2_PTR_ADDR(actor) << 1) & 1U) { *(s32 *)WPN_BOWGUN_DEAD_PTR_204 = 0; }
        p->be_flag = one;
        p->bolt_active = one;
        p->bolt_yaw = actor->rot_y.u;
        dm = &p->m[0][0];
        tmp = RE2_PTR_GET(actor->parts, Re2PartsWork);
        one = p->be_flag;
        one |= WPN_BOWGUN_REUSE_FLAG;
        p->be_flag = one;
        t2 = &tmp[11];
        mtx = tmp[11].world_mtx;
        if ((RE2_PTR_ADDR(t2) << 1) & 1U) { RE2_PTR_SET(p->owner_part_ptr, void, mtx); }
        RE2_PTR_SET(p->parent_mtx, void, mtx);
        RE2_PTR_SET(p->owner_part_ptr, void, t2);
        if (((u32)bolt_slot << 1) & 1U) {
            *(s32 *)WPN_BOWGUN_DEAD_PTR_100 = one; *(s32 *)WPN_BOWGUN_DEAD_PTR_104 = one; *(s32 *)WPN_BOWGUN_DEAD_PTR_108 = one;
            RE2_PTR_STORE(WPN_BOWGUN_DEAD_PTR_10C, void, t2);
        }
        do {
            u16 *d = dm; s32 j = 2; u16 *s = sm;
            do { *d++ = *s++; j--; } while (j != neg1);
            dm += 3; i--; sm += 3;
        } while (i != neg1);
    }
    p->local_pos_x = WPN_BOWGUN_BOLT_X;
    p->local_pos_y = WPN_BOWGUN_BOLT_Y;
    p->local_pos_z = 0;
    if (bolt_slot == 1) { p->local_pos_z = WPN_BOWGUN_BOLT_SPREAD_Z; }
    if (bolt_slot == 2) { p->local_pos_z = -WPN_BOWGUN_BOLT_SPREAD_Z; }
    gte_comp_matrix_asm(RE2_PTR_GET(p->parent_mtx, void), p->m, p->world_mtx);
    return 0;
}

s32 wpn_bowgun_reset_bolts(Re2Actor *actor) {
    WpnBowgunBoltSlot *p = (WpnBowgunBoltSlot *)&RE2_PTR_GET(actor->parts, Re2PartsWork)[20];
    s32 k = 6;
    void *tmp;

    do {
        s16 *drow;
        s32 i;
        s16 *srow;

        p->bolt_state = INVALID_IDX_U8;
        p->be_flag = 0;
        p->bolt_active = 0;
        drow = (s16 *)&p->m[0][0];
        i = 2;
        srow = &k_gte_identity_rot3x3[0][0];
        do {
            s16 *d = drow;
            s32 j = 2;
            s16 *s = srow;
            do {
                *d++ = *s++;
                j--;
            } while (j != -1);
            drow += 3;
            srow += 3;
            i--;
        } while (i != -1);
        gte_comp_matrix_asm(RE2_PTR_GET(p->parent_mtx, void), p->m, p->world_mtx);
        p->bolt_yaw = actor->rot_y.u;
        tmp = RE2_PTR_GET(actor->parts, Re2PartsWork);
        RE2_PTR_SET(p->parent_mtx, void, ((Re2PartsWork *)tmp)[11].world_mtx);
        tmp = &((Re2PartsWork *)tmp)[11];
        RE2_PTR_SET(p->owner_part_ptr, void, tmp);
        p++;
        k--;
    } while (k != 0);
    tmp = RE2_PTR_GET(actor->parts, Re2PartsWork);
    ((Re2PartsWork *)tmp)[11].organ_weight = 0;
    return 0;
}

Re2Actor *wpn_find_homing_enemy(Vec32 *origin, s16 aim_yaw, u32 max_dist, s16 max_angle) {
    s32 dx;
    Re2Actor *best = NULL;
    RE2_PTR_CELL(Re2Actor) *ep;
    u32 best_dist;

    if (((Re2GameState *)g_game_state)->enemy_count == 0) {
        return RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor);
    }
    best_dist = max_dist;
    ep = g_enemy_ptr_list;
    do {
        Re2Actor *e = RE2_PTR_GET(*ep, Re2Actor);
        if (!(e->be_flg & 1)) {
            ep++;
            continue;
        }
        if (!(e->status_flags & WPN_HOMING_IGNORE_MASK)) {
            s32 dz;
            u32 dist;
            s32 ang;
            dx = origin->x - e->pos_x.w;
            dz = origin->z - e->pos_z.w;
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            ang = (s16)actor_atan2_xz((s16)origin->x, (s16)origin->z, (s16)e->pos_x.w, (s16)e->pos_z.w);
            if (e->hp >= 0) {
                if (wpn_step_angle_toward(ang, aim_yaw, max_angle, &dx) == 0 && dist < best_dist) {
                    best_dist = dist;
                    best = e;
                }
            }
        }
        ep++;
    } while (ep != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(Re2Actor)));
    if (best == NULL) {
        return RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor);
    }
    return best;
}
