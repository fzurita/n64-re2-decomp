/* Merged Pure-C TU: ovl01/game/ovl01_mod_173 (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x19C70];
    u16 pl_status_flags;
} WpnFxStatusGameView;
typedef struct {
    u8 pad0[8];
    s8 esp_delay;
    u8 pad09[3];
    s16 esp_vel_x;
    s16 esp_vel_y;
    s16 esp_vel_z;
    u8 pad12[0x6A];
} WpnEspSlot;
typedef struct {
    u8 pad0[6];
    u16 routine_sub;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x142];
    u16 wpn_flags;
    u8 pad1AC[0x34];
    s32 anim_timer;
    s16 anim_frame_lo;
    u8 pad1E6[2];
    u8 anim_state;
    u8 anim_seq_frame;
    u8 pad1EA[0x2A];
    u32 *anim_event_ptr;
    u8 pad218[0x1C];
    u8 *parts_ptr;
} WpnGrenadeExplosiveActor;
typedef struct {
    s16 vx, vy, vz, pad;
} WpnFlameVec3s;
typedef struct {
    u8 pad0[6];
    s16 routine_sub;
    u8 pad8[0x20];
    s32 pos_x[3];
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x142];
    u16 wpn_flags;
    u8 pad1AC[0x34];
    s32 anim_timer;
    s16 anim_frame_lo;
    s16 anim_frame_hi;
    u8 anim_state;
    u8 anim_seq_frame;
    u8 pad1EA[0x2A];
    u32 *anim_event_ptr;
    u8 pad218[0x1C];
    u8 *parts_ptr;
} WpnGrenadeFlameActor;
typedef struct {
    u8 pad0[6];
    s16 routine_sub;
    u8 pad8[0x20];
    u8 pos_x[0x3E];
    s16 rot_y;
    u8 pad68[0x142];
    u16 wpn_flags;
    u8 pad1AC[0x34];
    s32 anim_timer;
    s16 anim_frame_lo;
    u8 pad1E6[2];
    u8 anim_state;
    u8 anim_seq_frame;
    u8 pad1EA[0x2A];
    u32 *anim_event_ptr;
    u8 pad218[0x1C];
    u8 *parts_ptr;
} WpnGrenadeAcidActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} WpnColtVec3s;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad68[0x181];
    u8 anim_seq_frame;
    u8 pad1EA[0x4A];
    u8 *parts_ptr;
} WpnColtActor;
typedef struct {
    s16 vx, vy, vz, pad;
} WpnSmgVec3s;
typedef struct {
    u8 pad0[0x19A88];
    u8 character_id;
    u8 pad19A89[0x5D];
    u16 player_rot_y;
} WpnSmgGameView;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx;
} WpnMuzzlePart;
typedef struct {
    u8 pad0[0x1028];
    WpnMuzzlePart sub;
} WpnSmgPartsBuf;
typedef struct {
    u8 pad0[0x1E9];
    u8 anim_seq_frame;
    u8 pad1EA[0x4A];
    WpnSmgPartsBuf *parts_ptr;
} WpnSmgActor;
typedef struct {
    u8 pad0[0x19AE6];
    s16 player_rot_y;
} WpnFlameGameView;
typedef struct {
    u8 pad0[0x1E9];
    u8 anim_seq_frame;
    u8 pad1EA[0x4A];
    u8 *parts_ptr;
} WpnFlamethrowerActor;
typedef struct {
    s16 x, y, z;
} SVec3;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x181];
    u8 anim_seq_frame;
    u8 pad1EA[0x4A];
    s32 parts_ptr;
} WpnRocketActor;
typedef struct {
    s16 x, y, z, pad;
} SVEC;
typedef struct {
    u8 pad00[0x1E9];
    u8 anim_seq_frame;
    u8 pad1EA[0x4A];
    u8 *parts_ptr;
} WpnGatlingActor;
typedef struct {
    u8 pad00[0x19AE6];
    u16 player_rot_y;
} WpnGatlingGameView;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVEC3;
typedef struct {
    u8 pad0[0x1060];
    u8 muzzle_mtx[0x18];
    s32 part_a_pos_y;
    u8 pad107C[0x14C8 - 0x107C];
    u8 part_b_mtx[0x18];
    s32 part_b_pos_y;
} WpnLowerAimPartsBuf;
typedef struct {
    u8 pad0[4];
    u32 routine_word;
    u8 pad08[0x66 - 8];
    s16 rot_y;
    u8 pad68[0x1A8 - 0x68];
    s16 water_level_y;
    u8 pad1AA[0x1E8 - 0x1AA];
    u32 anim_state;
    u8 pad1EC[0x234 - 0x1EC];
    WpnLowerAimPartsBuf *parts_ptr;
    u8 pad238[0x25C - 0x238];
    u8 action_flags;
} WpnLowerAimActor;
typedef struct {
    u8 pad0[0x18210];
    s8 stick_x;
    u8 pad18211[0x19A5C - 0x18211];
    u32 game_flags;
} WpnLowerAimGameView;
typedef struct {
    u8 pad0[6];
    u16 routine_sub;
    u8 pad1[0x28 - 8];
    u8 pos_x[0x66 - 0x28];
    s16 rot_y;
    u8 pad2[0x1AA - 0x68];
    u16 wpn_flags;
    u8 pad3[0x1E8 - 0x1AC];
    s32 anim_state;
    u8 pad4[4];
    u16 reload_flags;
    u8 pad5[0x214 - 0x1F2];
    s32 *anim_event_ptr;
    u8 pad6[0x234 - 0x218];
    u8 *parts_ptr;
} WpnReloadActor;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    u8 pad00[0x4C];
    s32 world_x;
    s32 world_y;
    u8 pad54[0x124];
} Part;
typedef struct WpnTargetActor WpnTargetActor;
struct WpnTargetActor {
    s32 be_flag;
    u8 pad04[0x24];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0xEC];
    s32 center_x;
    s32 center_y;
    s32 center_z;
    u8 pad12C[0x7E];
    u16 wpn_flags;
    u8 pad1AC[0x46];
    s16 target_hp;
    u8 pad1F4[0x40];
    Part *parts_ptr;
    u8 pad238[0x18];
    WpnTargetActor *lock_target;
    u8 pad254[0x9];
    u8 aim_part_idx;
};
typedef struct {
    u8 pad00[0x1828C];
    WpnTargetActor **enemy_list_end;
    u8 pad18290[0x19A76 - 0x18290];
    u8 enemy_count;
    u8 pad19A77[0x2C1];
    WpnTargetActor *actor_ptrs[1];
} WpnTargetGameView;
typedef struct {
    s32 be_flag;
    u8 pad04[4];
    u16 m[3][3];
    u8 pad1A[2];
    s32 local_pos_x;
    s32 local_pos_y;
    s32 local_pos_z;
    u8 pad28[0x10];
    u8 world_mtx[0x2C];
    void *parent_mtx;
    u8 pad68[0xAE];
    u16 bolt_yaw;
    u8 pad118[0x14];
    void *owner_part_ptr;
    u8 bolt_state;
    u8 pad131[0x47];
    s32 bolt_active;
    u8 pad17C[0x174];
} WpnBowgunBoltSlot;
typedef struct {
    u8 pad0[0x11C];
    s16 bolt_slot_idx;
} WpnBowgunHeaderPart;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad68[0x1CC];
    u8 *parts_ptr;
} WpnBowgunActor;
typedef struct {
    u32 be_flag;
    u8 pad4[4];
    s16 m[3][3];
    u8 pad1A[0x1E];
    u8 world_mtx[0x2C];
    void *parent_mtx;
    u8 pad68[0xAE];
    u16 bolt_yaw;
    u8 pad118[0x14];
    void *owner_part_ptr;
    u8 bolt_state;
    u8 pad131[0x47];
    u32 bolt_active;
    u8 pad17C[0x174];
} WpnBowgunResetBoltSlot;
typedef struct {
    u8 pad0[0x1028];
    u8 weapon_part_hdr[0x38];
    u8 muzzle_mtx[0xE4];
    s16 bolt_slot_idx;
    u8 pad1146[0xC1A];
    WpnBowgunResetBoltSlot arr[6];
} WpnBowgunPartsBuf;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad68[0x1CC];
    WpnBowgunPartsBuf *parts_ptr;
} WpnBowgunResetActor;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    u32 be_flag;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x1AA - 0x34];
    u16 wpn_flags;
    u8 pad1AC[0x1F2 - 0x1AC];
    s16 target_hp;
} WpnHomingEnemyActor;
typedef struct {
    u8 pad0[0x18288];
    WpnHomingEnemyActor *player_actor;
    WpnHomingEnemyActor **enemy_list_end;
    u8 pad18290[0x19A76 - 0x18290];
    u8 enemy_count;
} WpnHomingGameView;

extern WpnEspSlot g_esp_slot_pool[];
extern u8 g_gameloop_muzzle_flash_flag;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern WpnHomingEnemyActor *g_enemy_ptr_list[];

extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void wpn_eject_magazine_part(WpnReloadActor *);
extern void statmenu_reload_equipped_weapon(void);
extern s32 actor_turn_toward_xz();
extern s32 sca_raycast_los(s32 *, s32 *, s32, s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern u32 gte_sqrt_u32(s32);
extern s32 wpn_step_angle_toward(s16, s16, s16, s32 *);
void wpn_select_next_target(WpnTargetActor *arg0);

void wpn_fx_grenade_explosive(WpnGrenadeExplosiveActor *arg0) {
    extern u8 esp_spawn_basic(u32, s32, void *, SVECTOR *);
    extern void wpn_reset_grenade_break_anim(WpnGrenadeExplosiveActor *);
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern s32 statmenu_has_weapon_ammo(s32);
    extern WpnFxStatusGameView g_game_state;

    SVECTOR sv;
    s16 tbl[2][3] = { { 0, -120, -240 }, { 250, 200, 150 } };
    u8 idx;
    u8 mode;
    u8 *part;
    s32 end_frame;
    u32 flags;

    if (arg0->anim_seq_frame == 1) {
        part = arg0->parts_ptr + 0x1060;
        sv.vx = 0x78;
        mode = g_game_state.pl_status_flags >> 15;
        sv.vy = 0x4B0;
        sv.vz = 0;
        esp_spawn_basic(0x01002000, 0, part, &sv);

        idx = esp_spawn_basic(0x020C0A00, arg0->rot_y, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            g_esp_slot_pool[idx].esp_delay = -10;
            v = tbl[mode][0];
            g_esp_slot_pool[idx].esp_vel_y = 600;
            g_esp_slot_pool[idx].esp_vel_z = 0;
            g_esp_slot_pool[idx].esp_vel_x = v;
        }
        idx = esp_spawn_basic(0x020C0A00, arg0->rot_y, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            g_esp_slot_pool[idx].esp_delay = -20;
            v = tbl[mode][1];
            g_esp_slot_pool[idx].esp_vel_y = 400;
            g_esp_slot_pool[idx].esp_vel_z = 100;
            g_esp_slot_pool[idx].esp_vel_x = v;
        }
        idx = esp_spawn_basic(0x020C0A00, arg0->rot_y, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            g_esp_slot_pool[idx].esp_delay = -20;
            v = tbl[mode][1];
            g_esp_slot_pool[idx].esp_vel_y = 400;
            g_esp_slot_pool[idx].esp_vel_z = -100;
            g_esp_slot_pool[idx].esp_vel_x = v;
        }
        idx = esp_spawn_basic(0x020C0A00, arg0->rot_y, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            g_esp_slot_pool[idx].esp_delay = -40;
            v = tbl[mode][2];
            g_esp_slot_pool[idx].esp_vel_y = 250;
            g_esp_slot_pool[idx].esp_vel_z = 50;
            g_esp_slot_pool[idx].esp_vel_x = v;
        }
        idx = esp_spawn_basic(0x020C0A00, arg0->rot_y, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            g_esp_slot_pool[idx].esp_delay = -40;
            v = tbl[mode][2];
            g_esp_slot_pool[idx].esp_vel_y = 250;
            g_esp_slot_pool[idx].esp_vel_z = -50;
            g_esp_slot_pool[idx].esp_vel_x = v;
        }
    }

    if (arg0->anim_seq_frame == 8 && statmenu_has_weapon_ammo(arg0->wpn_flags & 0xFFF) == 0) {
        arg0->routine_sub = 0x100;
        arg0->anim_timer = 0;
        arg0->anim_frame_lo = 0;
    }

    end_frame = 10;
    if (arg0->anim_state == 12) {
        end_frame = 9;
    }
    if (arg0->anim_seq_frame == end_frame) {
        wpn_reset_grenade_break_anim(arg0);
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(5, 150, 17);
    }

    flags = *arg0->anim_event_ptr;
    if (flags & 0x100000) {
        sndmgr_queue_sfx_3d((flags & 0xF0000) | 0x01000001, (u8 *)arg0 + 0x28);
    }
}

void wpn_fx_grenade_flame(WpnGrenadeFlameActor *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, WpnFlameVec3s *);
    extern void wpn_reset_grenade_break_anim(WpnGrenadeFlameActor *);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 statmenu_has_weapon_ammo(s32);

    WpnFlameVec3s sv;
    u8 *p;
    u32 flags;

    if (arg0->anim_seq_frame == 1) {
        p = arg0->parts_ptr;
        sv.vx = 120;
        sv.vy = 1200;
        sv.vz = 0;
        p += 0x1060;
        esp_spawn_basic(0x01002000, 0, p, &sv);
        esp_spawn_basic(0x020C1000, arg0->rot_y, p, &sv);
        esp_spawn_basic(0x03081200, 0, p, &sv);
    }
    if (arg0->anim_seq_frame == 8 && statmenu_has_weapon_ammo(arg0->wpn_flags & 0xFFF) == 0) {
        arg0->routine_sub = 0x100;
        arg0->anim_timer = 0;
        arg0->anim_frame_lo = 0;
    }
    {
        s32 target = 10;
        if (arg0->anim_state == 12) {
            target = 9;
        }
        if (arg0->anim_seq_frame == target) {
            wpn_reset_grenade_break_anim(arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, 150, 17);
        }
    }
    flags = *arg0->anim_event_ptr;
    if (flags & 0x100000) {
        sndmgr_queue_sfx_3d((flags & 0xF0000) | 0x01000001, arg0->pos_x);
    }
}

void wpn_fx_grenade_acid(WpnGrenadeAcidActor *arg0) {
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);
    extern void wpn_reset_grenade_break_anim(void *);
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern s32 statmenu_has_weapon_ammo(u32);

    SVECTOR sv;
    u8 *p;
    s32 target;
    u32 v;

    if (arg0->anim_seq_frame == 1) {
        p = arg0->parts_ptr + 0x1060;
        sv.vx = 0x78;
        sv.vy = 0x4B0;
        sv.vz = 0;
        esp_spawn_basic(0x01002000, 0, p, &sv);
        esp_spawn_basic(0x020C1000, arg0->rot_y, p, &sv);
        esp_spawn_basic(0x03081200, 0, p, &sv);
    }
    if (arg0->anim_seq_frame == 8 && statmenu_has_weapon_ammo(arg0->wpn_flags & 0xFFF) == 0) {
        arg0->routine_sub = 0x100;
        arg0->anim_timer = 0;
        arg0->anim_frame_lo = 0;
    }
    target = 0xA;
    if (arg0->anim_state == 0xC) {
        target = 9;
    }
    if (arg0->anim_seq_frame == target) {
        wpn_reset_grenade_break_anim(arg0);
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(5, 0x96, 0x11);
    }
    v = *arg0->anim_event_ptr;
    if (v & 0x100000) {
        sndmgr_queue_sfx_3d((v & 0xF0000) | 0x01000001, arg0->pos_x);
    }
}

void wpn_fx_bowgun(void *arg0) {
    extern s32 sndmgr_queue_sfx_3d();

    s32 temp_v1;

    temp_v1 = *(*(s32 **)((s8 *)(arg0) + (0x214)));
    if (temp_v1 & 0x100000) {
        sndmgr_queue_sfx_3d((temp_v1 & 0xF0000) | 0x01000001, (unsigned char *)(arg0) + 0x28);
    }
}

void wpn_fx_colt_saa(WpnColtActor *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, WpnColtVec3s *);
    extern void esp_spawn_with_rot(s32, s16, void *, WpnColtVec3s *, WpnColtVec3s *);

    WpnColtVec3s sv1;
    WpnColtVec3s sv2;
    u8 *p;

    if (arg0->anim_seq_frame == 2) {
        p = arg0->parts_ptr + 0x1060;
        sv1.vx = 0x82;
        sv1.vy = 0x2DA;
        sv1.vz = 0;
        esp_spawn_basic(0x01001000, 0, p, &sv1);
        sv1.vy = 0x118;
        esp_spawn_basic(0x01041000, 0, p, &sv1);
        esp_spawn_basic(0x01061000, (s16)(arg0->rot_y + 0x800), p, &sv1);
        esp_spawn_basic(0x030A0C00, 0, p, &sv1);
        sv1.vy = 0x33E;
        esp_spawn_basic(0x030C1000, 0, p, &sv1);
        sv1.vy = 0x38E;
        sv2.vz = 0x400;
        sv2.vx = 0;
        sv2.vy = 0;
        esp_spawn_with_rot(0x01073000, 0, p, &sv1, &sv2);
    }
}

void wpn_fx_sparkshot_noop(void) {

}

void wpn_fx_smg(WpnSmgActor *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, WpnSmgVec3s *);
    extern void wpn_trigger_fire_rumble(WpnSmgActor *);
    extern WpnSmgGameView g_game_state;

    WpnSmgVec3s sv;
    WpnMuzzlePart *p;

    if ((u8)(arg0->anim_seq_frame % 3) == 1) {
        p = &arg0->parts_ptr->sub;
        sv.vx = 70;
        sv.vy = 1000;
        if (g_game_state.character_id >= 4) {
            sv.vz = -100;
        } else {
            sv.vz = -60;
        }
        esp_spawn_basic(0x01011000, 0, &p->world_mtx, &sv);
        esp_spawn_basic(0x030C1000, 0, &p->world_mtx, &sv);
        wpn_trigger_fire_rumble(arg0);
    }
    if ((u8)(arg0->anim_seq_frame % 6) == 1) {
        WpnSmgPartsBuf *q = arg0->parts_ptr;
        sv.vx = 170;
        sv.vy = 280;
        sv.vz = 80;
        esp_spawn_basic(0x02010900, (s16)(g_game_state.player_rot_y + 0x4B0), &q->sub.world_mtx, &sv);
    }
}

void wpn_fx_flamethrower(WpnFlamethrowerActor *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void wpn_trigger_fire_rumble(WpnFlamethrowerActor *);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern WpnFlameGameView g_game_state;

    SVec3 sp10;
    s32 a1;

    if ((u8)(arg0->anim_seq_frame % 3U) == 1) {
        u8 *a2 = arg0->parts_ptr + 0x1060;
        a1 = g_game_state.player_rot_y;
        sp10.x = 0x96;
        sp10.y = 0x4B0;
        sp10.z = 0;
        esp_spawn_basic(0x031D1200, a1, a2, &sp10);
        g_gameloop_muzzle_flash_flag = 1;
    }
    if (arg0->anim_seq_frame == 1) {
        a1 = (s32)arg0->parts_ptr;
        sndmgr_queue_sfx_3d(0x01000001, (u8 *)a1 + 0x1044);
        wpn_trigger_fire_rumble(arg0);
    }
    if (arg0->anim_seq_frame == 0xB) {
        sndmgr_queue_sfx_3d(0x010B0001, arg0->parts_ptr + 0x1044);
    }
}

void wpn_fx_rocket_launcher(WpnRocketActor *arg0) {
    extern void esp_spawn_basic(s32, s32, s32, s16 *);

    s16 vec[3];

    if (arg0->anim_seq_frame == 1) {
        s32 base = arg0->parts_ptr + 0x1060;
        vec[0] = 0;
        vec[1] = 0x44C;
        vec[2] = 0;
        esp_spawn_basic(0x01002000, 0, base, vec);
        esp_spawn_basic(0x020D1000, arg0->rot_y, base, vec);
        esp_spawn_basic(0x030A1A00, 0, base, vec);
        vec[0] = 0x12C;
        vec[1] = -0x384;
        esp_spawn_basic(0x030A1500, 0, base, vec);
    }
}

void wpn_fx_gatling(WpnGatlingActor *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, SVEC *);
    extern void esp_spawn_with_rot(s32, s32, void *, SVEC *, SVEC *);
    extern void wpn_trigger_fire_rumble(WpnGatlingActor *);
    extern WpnGatlingGameView g_game_state;

    SVEC sp18;
    SVEC sp20;
    u8 *p;
    u8 m;

    if ((u8)(arg0->anim_seq_frame % 3) == 1) {
        p = arg0->parts_ptr + 0x1060;
        sp18.x = -200;
        sp18.y = 1230;
        sp18.z = 0;
        sp20.x = 0;
        sp20.y = -200;
        sp20.z = 1024;
        esp_spawn_basic(0x01001000, 0, p, &sp18);
        esp_spawn_basic(0x030C0A00, 0, p, &sp18);
        sp18.x = -150;
        sp18.y = 1490;
        esp_spawn_with_rot(0x01075000, 0, p, &sp18, &sp20);
        wpn_trigger_fire_rumble(arg0);
    }
    m = arg0->anim_seq_frame % 6;
    if (m == 1) {
        u8 *p2 = arg0->parts_ptr;
        sp18.x = -200;
        sp18.y = 400;
        sp18.z = 0;
        esp_spawn_basic(0x030C1200, 0, p2 + 0x1060, &sp18);
        if ((u8)(arg0->anim_seq_frame % 6) == m) {
            u8 *p3;
            p3 = arg0->parts_ptr;
            sp18.y = 130;
            sp18.x = -200;
            sp18.z = 20;
            {
                u32 rnd = (u8)actor_rand_u8();
                u16 v = g_game_state.player_rot_y;
                u32 off = (u8)(rnd % 10) * 20 + 0xA00;
                esp_spawn_basic(0x02010A00, (s16)(v + off), p3 + 0x1060, &sp18);
            }
        }
    }
}

void wpn_action_lower_aim(WpnLowerAimActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void esp_spawn_basic(s32, s32, void *, SVEC3 *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern WpnLowerAimGameView g_game_state;

    SVEC3 sp10;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        arg0->anim_state = 0x09010F00;
    }
    if (arg0->water_level_y != 0) {
        WpnLowerAimPartsBuf *p = arg0->parts_ptr;
        sp10.vx = 0;
        sp10.vy = 200;
        sp10.vz = 0;
        if (arg0->water_level_y < p->part_a_pos_y + 300) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->rot_y, p->muzzle_mtx, &sp10);
        }
        p = arg0->parts_ptr;
        if (arg0->water_level_y < p->part_b_pos_y + 300) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->rot_y, p->part_b_mtx, &sp10);
        }
    }
    {
        s32 x = g_game_state.stick_x;
        if ((arg3 & 8) || x < k_analog_stick_deadzone_neg_x) {
            arg0->rot_y -= 0x40;
        }
        if ((arg3 & 2) || x > k_analog_stick_deadzone_pos_x) {
            arg0->rot_y += 0x40;
        }
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10100) != 0) {
        arg0->routine_word = 0x01000000;
        arg0->action_flags &= ~0x12;
        g_game_state.game_flags &= ~0x80;
    }
}

void wpn_action_reload(WpnReloadActor *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(WpnReloadActor *, s32, s32, s32);

    Vec3s sp10;
    s32 v;

    if (*((u8 *)arg0 + 7) == 0) {
        *((u8 *)arg0 + 7) = 1;
        arg0->anim_state = 0x10000700;
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        arg0->routine_sub = 0x100;
    }
    v = *arg0->anim_event_ptr;
    if (v & 0x100000) {
        sndmgr_queue_sfx_3d((v & 0xF0000) | 0x01000001, arg0->pos_x);
    }
    if ((*arg0->anim_event_ptr & 0x200000) && (arg0->reload_flags & 1)) {
        if ((arg0->wpn_flags & 0xFFF) == 0xD) {
            u8 *p = arg0->parts_ptr;
            sp10.x = 0x64;
            sp10.y = 0xDC;
            sp10.z = 0;
            esp_spawn_basic(0x02070800, arg0->rot_y, p + 0x1060, &sp10);
        } else {
            wpn_eject_magazine_part(arg0);
        }
        arg0->reload_flags &= ~1;
    }
    if (*arg0->anim_event_ptr & 0x400000) {
        statmenu_reload_equipped_weapon();
        arg0->reload_flags |= 1;
    }
}

typedef enum WpnSwitchTargetStep {
    WPN_SWITCH_TARGET_SELECT = 0,
    WPN_SWITCH_TARGET_TURN   = 1
} WpnSwitchTargetStep;

void wpn_action_switch_target(void *arg0) {
    extern s32 actor_calc_turn_step_xz();

    u8 temp_v0;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case WPN_SWITCH_TARGET_SELECT:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        wpn_select_next_target(arg0);
        temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x250)));
        if (temp_s0 != arg0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x09030F00;
            (*(u8 *)((s8 *)(arg0) + (0x207))) = 0xCU;
turn_toward_target:
            temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x250)));
            if (temp_s0 != arg0) {
                actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(temp_s0) + (0x28))), (*(s32 *)((s8 *)(temp_s0) + (0x30))), 0xD8);
            }
            if (actor_calc_turn_step_xz(arg0, (*(s32 *)((s8 *)(temp_s0) + (0x28))), (*(s32 *)((s8 *)(temp_s0) + (0x30))), 0x10) == 0) {
                (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            }
            temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x207))) - 1;
            (*(u8 *)((s8 *)(arg0) + (0x207))) = temp_v0;
            if ((s8) temp_v0 == -1) {
                goto finish_switch;
            }
        } else {
finish_switch:
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        }
        return;
    case WPN_SWITCH_TARGET_TURN:
        goto turn_toward_target;
    }
}

void wpn_select_next_target(WpnTargetActor *arg0) {
    extern s32 actor_calc_turn_step_xz(WpnTargetActor *, s32, s32, s32);
    extern WpnTargetGameView g_game_state;

    s32 sp10[3];
    s32 idx;
    s32 seen;
    s32 best;
    s32 prev;
    s32 total;
    s32 cnt;
    s32 start;
    WpnTargetActor *e;

    idx = 2;
    seen = 0;
    best = 0;
    prev = 0;
    total = g_game_state.enemy_count;
    cnt = total;
    if (cnt == 0) {
        arg0->lock_target = arg0;
        return;
    }
    while (!((e = g_game_state.actor_ptrs[idx])->be_flag & 1) || (++seen, arg0->lock_target != e)) {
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
        e = g_game_state.actor_ptrs[idx];
        if (e->be_flag & 1) {
            s32 ok;
            sp10[0] = e->center_x;
            sp10[1] = e->parts_ptr[arg0->aim_part_idx].world_y;
            sp10[2] = e->center_z;
            ok = 0;
            if (e->target_hp >= 0 && actor_calc_turn_step_xz(arg0, e->pos_x, e->pos_z, 0x400) == 0) {
                ok = (sca_raycast_los(&arg0->parts_ptr[arg0->aim_part_idx].world_x, sp10, 0x80, 1) == 0);
            }
            if (ok != 0 && !(e->wpn_flags & 0xC000)) {
                prev = best;
                best = idx;
            }
        }
        if (&g_game_state.actor_ptrs[idx] == g_game_state.enemy_list_end) {
            idx = 2;
        } else {
            idx++;
        }
        cnt--;
    } while (cnt != 0);

    if (best == 0) {
        arg0->lock_target = arg0;
        return;
    }
    if (start == best && prev != 0) {
        best = prev;
    }
    arg0->lock_target = g_game_state.actor_ptrs[best];
}

s32 wpn_bowgun_spawn_bolt(WpnBowgunActor *arg0, s32 arg1) {
    extern u16 k_gte_identity_rot3x3[3][3];

    WpnBowgunBoltSlot *p;
    WpnBowgunHeaderPart *sub;
    s32 cnt;
    u16 k;

    { u8 *b0 = arg0->parts_ptr; p = (WpnBowgunBoltSlot *)(b0 + 0x1D60); sub = (WpnBowgunHeaderPart *)(b0 + 0x1028); }
    cnt = 6;
    k = 0;
    do {
        if (p->bolt_state == 0xFF) {
            p->bolt_state = 0;
            p->be_flag = 1;
            p->local_pos_x = 0xC8;
            p->bolt_active = 1;
            p->local_pos_y = 0x390;
            p->local_pos_z = 0;
            if (arg1 == 1) { p->local_pos_z = 0x64; }
            if (arg1 == 2) { p->local_pos_z = -0x64; }
            {
                u16 *dm = &p->m[0][0];
                s32 i = 2;
                u16 *sm = &k_gte_identity_rot3x3[0][0];
                do {
                    u16 *d = dm; s32 j = 2; u16 *s = sm;
                    do { *d++ = *s++; j--; } while (j != -1);
                    dm += 3; i--; sm += 3;
                } while (i != -1);
            }
            gte_comp_matrix_asm(p->parent_mtx, p->m, p->world_mtx);
            p->bolt_yaw = arg0->rot_y;
            {
                u8 *tmp = arg0->parts_ptr;
                u8 *t2;
                p->be_flag = 1;
                t2 = tmp + 0x1028;
                tmp += 0x1060;
                p->parent_mtx = tmp;
                p->owner_part_ptr = t2;
            }
            sub->bolt_slot_idx = k;
            return 1;
        }
        if (((u32)p << 1) & 1U) { p->owner_part_ptr = (void *)0xFF; }
        p++;
        k++;
    } while (--cnt != 0);
    sub->bolt_slot_idx++;
    if (sub->bolt_slot_idx >= 3) { sub->bolt_slot_idx = 0; }
    {
        s32 i = 2;
        u16 *sm = &k_gte_identity_rot3x3[0][0];
        s32 neg1 = -1;
        s32 one;
        u8 *tmp;
        u8 *t2;
        u16 *dm;
        p = (WpnBowgunBoltSlot *)(arg0->parts_ptr + 0x1D60) + sub->bolt_slot_idx;
        if (((u32)p << 1) & 1U) { *(s32 *)0x200 = 0; }
        one = 1;
        p->bolt_state = 0;
        if (((u32)arg0 << 1) & 1U) { *(s32 *)0x204 = 0; }
        p->be_flag = one;
        p->bolt_active = one;
        p->bolt_yaw = arg0->rot_y;
        dm = &p->m[0][0];
        tmp = arg0->parts_ptr;
        t2 = tmp + 0x1028;
        one = p->be_flag;
        one |= 0x40;
        p->be_flag = one;
        tmp += 0x1060;
        p->parent_mtx = tmp;
        p->owner_part_ptr = t2;
        if (((u32)arg1 << 1) & 1U) {
            *(s32 *)0x100 = one; *(s32 *)0x104 = one; *(s32 *)0x108 = one;
            *(u8 **)0x10C = t2;
        }
        do {
            u16 *d = dm; s32 j = 2; u16 *s = sm;
            do { *d++ = *s++; j--; } while (j != neg1);
            dm += 3; i--; sm += 3;
        } while (i != neg1);
    }
    p->local_pos_x = 0xC8;
    p->local_pos_y = 0x390;
    p->local_pos_z = 0;
    if (arg1 == 1) { p->local_pos_z = 0x64; }
    if (arg1 == 2) { p->local_pos_z = -0x64; }
    gte_comp_matrix_asm(p->parent_mtx, p->m, p->world_mtx);
    return 0;
}

s32 wpn_bowgun_reset_bolts(WpnBowgunResetActor *arg0) {
    extern s16 k_gte_identity_rot3x3[3][3];

    WpnBowgunResetBoltSlot *p = arg0->parts_ptr->arr;
    s32 k = 6;
    u8 *tmp;

    do {
        s16 *drow;
        s32 i;
        s16 *srow;

        p->bolt_state = 0xFF;
        p->be_flag = 0;
        p->bolt_active = 0;
        drow = &p->m[0][0];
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
        gte_comp_matrix_asm(p->parent_mtx, p->m, p->world_mtx);
        p->bolt_yaw = arg0->rot_y;
        tmp = (u8 *)arg0->parts_ptr;
        p->parent_mtx = tmp + 0x1060;
        tmp += 0x1028;
        p->owner_part_ptr = tmp;
        p++;
        k--;
    } while (k != 0);
    tmp = (u8 *)arg0->parts_ptr;
    ((WpnBowgunPartsBuf *)tmp)->bolt_slot_idx = 0;
    return 0;
}

WpnHomingEnemyActor *wpn_find_homing_enemy(Vec32 *arg0, s16 arg1, u32 arg2, s16 arg3) {
    extern WpnHomingGameView g_game_state;

    s32 dx;
    WpnHomingEnemyActor **ep;
    WpnHomingEnemyActor *best = NULL;
    u32 best_dist;

    if (g_game_state.enemy_count == 0) {
        return g_game_state.player_actor;
    }
    best_dist = arg2;
    ep = g_enemy_ptr_list;
    do {
        WpnHomingEnemyActor *e = *ep;
        if (!(e->be_flag & 1)) {
            ep++;
            continue;
        }
        if (!(e->wpn_flags & 0xE000)) {
            s32 dz;
            u32 dist;
            s32 ang;
            dx = arg0->x - e->x;
            dz = arg0->z - e->z;
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            ang = (s16)actor_atan2_xz((s16)arg0->x, (s16)arg0->z, (s16)e->x, (s16)e->z);
            if (e->target_hp >= 0) {
                if (wpn_step_angle_toward(ang, arg1, arg3, &dx) == 0 && dist < best_dist) {
                    best_dist = dist;
                    best = e;
                }
            }
        }
        ep++;
    } while (ep != g_game_state.enemy_list_end);
    if (best == NULL) {
        return g_game_state.player_actor;
    }
    return best;
}
