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
    u16 f19C70;
} GlobalC76B0;
typedef struct {
    u8 pad0[8];
    s8 f08;
    u8 pad09[3];
    s16 f0C;
    s16 f0E;
    s16 f10;
    u8 pad12[0x6A];
} Eff7C;
typedef struct {
    u8 pad0[6];
    u16 f06;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0x2A];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
} Obj5e530;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u1;
typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[0x20];
    s32 f28[3];
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s32 f1E0;
    s16 f1E4;
    s16 f1E6;
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0x2A];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
} WorkObj;
typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[0x20];
    u8 f28[0x3E];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0x2A];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
} Arg_5ea10;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u4;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} Arg5eb98;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u6;
typedef struct {
    u8 pad0[0x19A88];
    u8 f19A88;
    u8 pad19A89[0x5D];
    u16 f19AE6;
} S_800c76b0;
typedef struct {
    u8 pad0[0x38];
    u8 f38;
} S_sub;
typedef struct {
    u8 pad0[0x1028];
    S_sub sub;
} S_f234;
typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    S_f234 *f234;
} S_arg0;
typedef struct {
    u8 pad0[0x19AE6];
    s16 f19AE6;
} S_800c76b0_u7;
typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} S_arg0_u7;
typedef struct {
    s16 x, y, z;
} SVec3;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0x4A];
    s32 f234;
} Arg5ef08;
typedef struct {
    s16 x, y, z, pad;
} SVEC;
typedef struct {
    u8 pad00[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} Obj;
typedef struct {
    u8 pad00[0x19AE6];
    u16 f19AE6;
} GlobalC76B0_u9;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVEC3;
typedef struct {
    u8 pad0[0x1060];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x14C8 - 0x107C];
    u8 f14C8[0x18];
    s32 f14E0;
} Sub234;
typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x66 - 8];
    s16 f66;
    u8 pad68[0x1A8 - 0x68];
    s16 f1A8;
    u8 pad1AA[0x1E8 - 0x1AA];
    u32 f1E8;
    u8 pad1EC[0x234 - 0x1EC];
    Sub234 *f234;
    u8 pad238[0x25C - 0x238];
    u8 f25C;
} Obj5f1d0;
typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    u8 pad18211[0x19A5C - 0x18211];
    u32 f19A5C;
} GlobalC76B0_u10;
typedef struct {
    u8 pad0[6];
    u16 f6;
    u8 pad1[0x28 - 8];
    u8 f28[0x66 - 0x28];
    s16 f66;
    u8 pad2[0x1AA - 0x68];
    u16 f1aa;
    u8 pad3[0x1E8 - 0x1AC];
    s32 f1e8;
    u8 pad4[4];
    u16 f1f0;
    u8 pad5[0x214 - 0x1F2];
    s32 *f214;
    u8 pad6[0x234 - 0x218];
    u8 *f234;
} S5f39c;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    u8 pad54[0x124];
} Part;
typedef struct Obj_u13 Obj_u13;
struct Obj_u13 {
    s32 f00;
    u8 pad04[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0xEC];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x7E];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part *f234;
    u8 pad238[0x18];
    Obj_u13 *f250;
    u8 pad254[0x9];
    u8 f25D;
};
typedef struct {
    u8 pad00[0x1828C];
    Obj_u13 **f1828C;
    u8 pad18290[0x19A76 - 0x18290];
    u8 f19A76;
    u8 pad19A77[0x2C1];
    Obj_u13 *f19D38[1];
} GlobalC76B0_u13;
typedef struct {
    s32 f00;
    u8 pad04[4];
    u16 m[3][3];
    u8 pad1A[2];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    u8 f38[0x2C];
    void *f64;
    u8 pad68[0xAE];
    u16 f116;
    u8 pad118[0x14];
    void *f12C;
    u8 f130;
    u8 pad131[0x47];
    s32 f178;
    u8 pad17C[0x174];
} Slot2F0;
typedef struct {
    u8 pad0[0x11C];
    s16 f11C;
} Sub1028;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Arg5F808;
typedef struct {
    u32 f0;
    u8 pad4[4];
    s16 m[3][3];
    u8 pad1A[0x1E];
    u8 f38[0x2C];
    void *f64;
    u8 pad68[0xAE];
    u16 f116;
    u8 pad118[0x14];
    void *f12C;
    u8 f130;
    u8 pad131[0x47];
    u32 f178;
    u8 pad17C[0x174];
} Elem_2F0;
typedef struct {
    u8 pad0[0x1028];
    u8 f1028[0x38];
    u8 f1060[0xE4];
    s16 f1144;
    u8 pad1146[0xC1A];
    Elem_2F0 arr[6];
} Sub_5fa54;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x1CC];
    Sub_5fa54 *f234;
} Arg_5fa54;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    u32 f00;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x1AA - 0x34];
    u16 f1AA;
    u8 pad1AC[0x1F2 - 0x1AC];
    s16 f1F2;
} Ent5fb54;
typedef struct {
    u8 pad0[0x18288];
    Ent5fb54 *f18288;
    Ent5fb54 **f1828C;
    u8 pad18290[0x19A76 - 0x18290];
    u8 f19A76;
} GlobalC76B0_u16;

extern Eff7C g_esp_slot_pool[];
extern u8 g_gameloop_muzzle_flash_flag;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern Ent5fb54 *g_enemy_ptr_list[];

extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void wpn_eject_magazine_part(S5f39c *);
extern void statmenu_reload_equipped_weapon(void);
extern s32 actor_turn_toward_xz();
extern s32 sca_raycast_los(s32 *, s32 *, s32, s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern u32 gte_sqrt_u32(s32);
extern s32 wpn_step_angle_toward(s16, s16, s16, s32 *);
void wpn_select_next_target(Obj_u13 *arg0);

void wpn_fx_grenade_explosive(Obj5e530 *arg0) {
    extern u8 esp_spawn_basic(u32, s32, void *, SVECTOR *);
    extern void wpn_reset_grenade_break_anim(Obj5e530 *);
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern s32 statmenu_has_weapon_ammo(s32);
    extern GlobalC76B0 g_game_state;

    SVECTOR sv;
    s16 tbl[2][3] = { { 0, -120, -240 }, { 250, 200, 150 } };
    u8 idx;
    u8 mode;
    u8 *part;
    s32 end_frame;
    u32 flags;

    if (arg0->f1E9 == 1) {
        part = arg0->f234 + 0x1060;
        sv.vx = 0x78;
        mode = g_game_state.f19C70 >> 15;
        sv.vy = 0x4B0;
        sv.vz = 0;
        esp_spawn_basic(0x01002000, 0, part, &sv);

        idx = esp_spawn_basic(0x020C0A00, arg0->f66, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            g_esp_slot_pool[idx].f08 = -10;
            v = tbl[mode][0];
            g_esp_slot_pool[idx].f0E = 600;
            g_esp_slot_pool[idx].f10 = 0;
            g_esp_slot_pool[idx].f0C = v;
        }
        idx = esp_spawn_basic(0x020C0A00, arg0->f66, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            g_esp_slot_pool[idx].f08 = -20;
            v = tbl[mode][1];
            g_esp_slot_pool[idx].f0E = 400;
            g_esp_slot_pool[idx].f10 = 100;
            g_esp_slot_pool[idx].f0C = v;
        }
        idx = esp_spawn_basic(0x020C0A00, arg0->f66, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            g_esp_slot_pool[idx].f08 = -20;
            v = tbl[mode][1];
            g_esp_slot_pool[idx].f0E = 400;
            g_esp_slot_pool[idx].f10 = -100;
            g_esp_slot_pool[idx].f0C = v;
        }
        idx = esp_spawn_basic(0x020C0A00, arg0->f66, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            g_esp_slot_pool[idx].f08 = -40;
            v = tbl[mode][2];
            g_esp_slot_pool[idx].f0E = 250;
            g_esp_slot_pool[idx].f10 = 50;
            g_esp_slot_pool[idx].f0C = v;
        }
        idx = esp_spawn_basic(0x020C0A00, arg0->f66, part, &sv);
        if (idx < 0xFF) {
            s16 v;
            g_esp_slot_pool[idx].f08 = -40;
            v = tbl[mode][2];
            g_esp_slot_pool[idx].f0E = 250;
            g_esp_slot_pool[idx].f10 = -50;
            g_esp_slot_pool[idx].f0C = v;
        }
    }

    if (arg0->f1E9 == 8 && statmenu_has_weapon_ammo(arg0->f1AA & 0xFFF) == 0) {
        arg0->f06 = 0x100;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
    }

    end_frame = 10;
    if (arg0->f1E8 == 12) {
        end_frame = 9;
    }
    if (arg0->f1E9 == end_frame) {
        wpn_reset_grenade_break_anim(arg0);
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(5, 150, 17);
    }

    flags = *arg0->f214;
    if (flags & 0x100000) {
        sndmgr_queue_sfx_3d((flags & 0xF0000) | 0x01000001, (u8 *)arg0 + 0x28);
    }
}

void wpn_fx_grenade_flame(WorkObj *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u1 *);
    extern void wpn_reset_grenade_break_anim(WorkObj *);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 statmenu_has_weapon_ammo(s32);

    SVECTOR_u1 sv;
    u8 *p;
    u32 flags;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 120;
        sv.vy = 1200;
        sv.vz = 0;
        p += 0x1060;
        esp_spawn_basic(0x01002000, 0, p, &sv);
        esp_spawn_basic(0x020C1000, arg0->f66, p, &sv);
        esp_spawn_basic(0x03081200, 0, p, &sv);
    }
    if (arg0->f1E9 == 8 && statmenu_has_weapon_ammo(arg0->f1AA & 0xFFF) == 0) {
        arg0->f6 = 0x100;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
    }
    {
        s32 target = 10;
        if (arg0->f1E8 == 12) {
            target = 9;
        }
        if (arg0->f1E9 == target) {
            wpn_reset_grenade_break_anim(arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, 150, 17);
        }
    }
    flags = *arg0->f214;
    if (flags & 0x100000) {
        sndmgr_queue_sfx_3d((flags & 0xF0000) | 0x01000001, arg0->f28);
    }
}

void wpn_fx_grenade_acid(Arg_5ea10 *arg0) {
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);
    extern void wpn_reset_grenade_break_anim(void *);
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern s32 statmenu_has_weapon_ammo(u32);

    SVECTOR sv;
    u8 *p;
    s32 target;
    u32 v;

    if (arg0->f1E9 == 1) {
        p = arg0->f234 + 0x1060;
        sv.vx = 0x78;
        sv.vy = 0x4B0;
        sv.vz = 0;
        esp_spawn_basic(0x01002000, 0, p, &sv);
        esp_spawn_basic(0x020C1000, arg0->f66, p, &sv);
        esp_spawn_basic(0x03081200, 0, p, &sv);
    }
    if (arg0->f1E9 == 8 && statmenu_has_weapon_ammo(arg0->f1AA & 0xFFF) == 0) {
        arg0->f6 = 0x100;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
    }
    target = 0xA;
    if (arg0->f1E8 == 0xC) {
        target = 9;
    }
    if (arg0->f1E9 == target) {
        wpn_reset_grenade_break_anim(arg0);
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(5, 0x96, 0x11);
    }
    v = *arg0->f214;
    if (v & 0x100000) {
        sndmgr_queue_sfx_3d((v & 0xF0000) | 0x01000001, arg0->f28);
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

void wpn_fx_colt_saa(Arg5eb98 *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, SVECTOR_u4 *);
    extern void esp_spawn_with_rot(s32, s16, void *, SVECTOR_u4 *, SVECTOR_u4 *);

    SVECTOR_u4 sv1;
    SVECTOR_u4 sv2;
    u8 *p;

    if (arg0->f1E9 == 2) {
        p = arg0->f234 + 0x1060;
        sv1.vx = 0x82;
        sv1.vy = 0x2DA;
        sv1.vz = 0;
        esp_spawn_basic(0x01001000, 0, p, &sv1);
        sv1.vy = 0x118;
        esp_spawn_basic(0x01041000, 0, p, &sv1);
        esp_spawn_basic(0x01061000, (s16)(arg0->f66 + 0x800), p, &sv1);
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

void wpn_fx_smg(S_arg0 *arg0) {
    extern void esp_spawn_basic(s32, s16, void *, SVECTOR_u6 *);
    extern void wpn_trigger_fire_rumble(S_arg0 *);
    extern S_800c76b0 g_game_state;

    SVECTOR_u6 sv;
    S_sub *p;

    if ((u8)(arg0->f1E9 % 3) == 1) {
        p = &arg0->f234->sub;
        sv.vx = 70;
        sv.vy = 1000;
        if (g_game_state.f19A88 >= 4) {
            sv.vz = -100;
        } else {
            sv.vz = -60;
        }
        esp_spawn_basic(0x01011000, 0, &p->f38, &sv);
        esp_spawn_basic(0x030C1000, 0, &p->f38, &sv);
        wpn_trigger_fire_rumble(arg0);
    }
    if ((u8)(arg0->f1E9 % 6) == 1) {
        S_f234 *q = arg0->f234;
        sv.vx = 170;
        sv.vy = 280;
        sv.vz = 80;
        esp_spawn_basic(0x02010900, (s16)(g_game_state.f19AE6 + 0x4B0), &q->sub.f38, &sv);
    }
}

void wpn_fx_flamethrower(S_arg0_u7 *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void wpn_trigger_fire_rumble(S_arg0_u7 *);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern S_800c76b0_u7 g_game_state;

    SVec3 sp10;
    s32 a1;

    if ((u8)(arg0->f1E9 % 3U) == 1) {
        u8 *a2 = arg0->f234 + 0x1060;
        a1 = g_game_state.f19AE6;
        sp10.x = 0x96;
        sp10.y = 0x4B0;
        sp10.z = 0;
        esp_spawn_basic(0x031D1200, a1, a2, &sp10);
        g_gameloop_muzzle_flash_flag = 1;
    }
    if (arg0->f1E9 == 1) {
        a1 = (s32)arg0->f234;
        sndmgr_queue_sfx_3d(0x01000001, (u8 *)a1 + 0x1044);
        wpn_trigger_fire_rumble(arg0);
    }
    if (arg0->f1E9 == 0xB) {
        sndmgr_queue_sfx_3d(0x010B0001, arg0->f234 + 0x1044);
    }
}

void wpn_fx_rocket_launcher(Arg5ef08 *arg0) {
    extern void esp_spawn_basic(s32, s32, s32, s16 *);

    s16 vec[3];

    if (arg0->f1E9 == 1) {
        s32 base = arg0->f234 + 0x1060;
        vec[0] = 0;
        vec[1] = 0x44C;
        vec[2] = 0;
        esp_spawn_basic(0x01002000, 0, base, vec);
        esp_spawn_basic(0x020D1000, arg0->f66, base, vec);
        esp_spawn_basic(0x030A1A00, 0, base, vec);
        vec[0] = 0x12C;
        vec[1] = -0x384;
        esp_spawn_basic(0x030A1500, 0, base, vec);
    }
}

void wpn_fx_gatling(Obj *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, SVEC *);
    extern void esp_spawn_with_rot(s32, s32, void *, SVEC *, SVEC *);
    extern void wpn_trigger_fire_rumble(Obj *);
    extern GlobalC76B0_u9 g_game_state;

    SVEC sp18;
    SVEC sp20;
    u8 *p;
    u8 m;

    if ((u8)(arg0->f1E9 % 3) == 1) {
        p = arg0->f234 + 0x1060;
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
    m = arg0->f1E9 % 6;
    if (m == 1) {
        u8 *p2 = arg0->f234;
        sp18.x = -200;
        sp18.y = 400;
        sp18.z = 0;
        esp_spawn_basic(0x030C1200, 0, p2 + 0x1060, &sp18);
        if ((u8)(arg0->f1E9 % 6) == m) {
            u8 *p3;
            p3 = arg0->f234;
            sp18.y = 130;
            sp18.x = -200;
            sp18.z = 20;
            {
                u32 rnd = (u8)actor_rand_u8();
                u16 v = g_game_state.f19AE6;
                u32 off = (u8)(rnd % 10) * 20 + 0xA00;
                esp_spawn_basic(0x02010A00, (s16)(v + off), p3 + 0x1060, &sp18);
            }
        }
    }
}

void wpn_action_lower_aim(Obj5f1d0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void esp_spawn_basic(s32, s32, void *, SVEC3 *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0_u10 g_game_state;

    SVEC3 sp10;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        arg0->f1E8 = 0x09010F00;
    }
    if (arg0->f1A8 != 0) {
        Sub234 *p = arg0->f234;
        sp10.vx = 0;
        sp10.vy = 200;
        sp10.vz = 0;
        if (arg0->f1A8 < p->f1078 + 300) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, p->f1060, &sp10);
        }
        p = arg0->f234;
        if (arg0->f1A8 < p->f14E0 + 300) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x60C) | 0x1A000000, arg0->f66, p->f14C8, &sp10);
        }
    }
    {
        s32 x = g_game_state.f18210;
        if ((arg3 & 8) || x < k_analog_stick_deadzone_neg_x) {
            arg0->f66 -= 0x40;
        }
        if ((arg3 & 2) || x > k_analog_stick_deadzone_pos_x) {
            arg0->f66 += 0x40;
        }
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10100) != 0) {
        arg0->f04 = 0x01000000;
        arg0->f25C &= ~0x12;
        g_game_state.f19A5C &= ~0x80;
    }
}

void wpn_action_reload(S5f39c *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(S5f39c *, s32, s32, s32);

    Vec3s sp10;
    s32 v;

    if (*((u8 *)arg0 + 7) == 0) {
        *((u8 *)arg0 + 7) = 1;
        arg0->f1e8 = 0x10000700;
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        arg0->f6 = 0x100;
    }
    v = *arg0->f214;
    if (v & 0x100000) {
        sndmgr_queue_sfx_3d((v & 0xF0000) | 0x01000001, arg0->f28);
    }
    if ((*arg0->f214 & 0x200000) && (arg0->f1f0 & 1)) {
        if ((arg0->f1aa & 0xFFF) == 0xD) {
            u8 *p = arg0->f234;
            sp10.x = 0x64;
            sp10.y = 0xDC;
            sp10.z = 0;
            esp_spawn_basic(0x02070800, arg0->f66, p + 0x1060, &sp10);
        } else {
            wpn_eject_magazine_part(arg0);
        }
        arg0->f1f0 &= ~1;
    }
    if (*arg0->f214 & 0x400000) {
        statmenu_reload_equipped_weapon();
        arg0->f1f0 |= 1;
    }
}

void wpn_action_switch_target(void *arg0) {
    extern s32 actor_calc_turn_step_xz();

    u8 temp_v0;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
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
    case 1:
        goto turn_toward_target;
    }
}

void wpn_select_next_target(Obj_u13 *arg0) {
    extern s32 actor_calc_turn_step_xz(Obj_u13 *, s32, s32, s32);
    extern GlobalC76B0_u13 g_game_state;

    s32 sp10[3];
    s32 idx;
    s32 seen;
    s32 best;
    s32 prev;
    s32 total;
    s32 cnt;
    s32 start;
    Obj_u13 *e;

    idx = 2;
    seen = 0;
    best = 0;
    prev = 0;
    total = g_game_state.f19A76;
    cnt = total;
    if (cnt == 0) {
        arg0->f250 = arg0;
        return;
    }
    while (!((e = g_game_state.f19D38[idx])->f00 & 1) || (++seen, arg0->f250 != e)) {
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
        e = g_game_state.f19D38[idx];
        if (e->f00 & 1) {
            s32 ok;
            sp10[0] = e->f120;
            sp10[1] = e->f234[arg0->f25D].f50;
            sp10[2] = e->f128;
            ok = 0;
            if (e->f1F2 >= 0 && actor_calc_turn_step_xz(arg0, e->f28, e->f30, 0x400) == 0) {
                ok = (sca_raycast_los(&arg0->f234[arg0->f25D].f4C, sp10, 0x80, 1) == 0);
            }
            if (ok != 0 && !(e->f1AA & 0xC000)) {
                prev = best;
                best = idx;
            }
        }
        if (&g_game_state.f19D38[idx] == g_game_state.f1828C) {
            idx = 2;
        } else {
            idx++;
        }
        cnt--;
    } while (cnt != 0);

    if (best == 0) {
        arg0->f250 = arg0;
        return;
    }
    if (start == best && prev != 0) {
        best = prev;
    }
    arg0->f250 = g_game_state.f19D38[best];
}

s32 wpn_bowgun_spawn_bolt(Arg5F808 *arg0, s32 arg1) {
    extern u16 k_gte_identity_rot3x3[3][3];

    Slot2F0 *p;
    Sub1028 *sub;
    s32 cnt;
    u16 k;

    { u8 *b0 = arg0->f234; p = (Slot2F0 *)(b0 + 0x1D60); sub = (Sub1028 *)(b0 + 0x1028); }
    cnt = 6;
    k = 0;
    do {
        if (p->f130 == 0xFF) {
            p->f130 = 0;
            p->f00 = 1;
            p->f1C = 0xC8;
            p->f178 = 1;
            p->f20 = 0x390;
            p->f24 = 0;
            if (arg1 == 1) { p->f24 = 0x64; }
            if (arg1 == 2) { p->f24 = -0x64; }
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
            gte_comp_matrix_asm(p->f64, p->m, p->f38);
            p->f116 = arg0->f66;
            {
                u8 *tmp = arg0->f234;
                u8 *t2;
                p->f00 = 1;
                t2 = tmp + 0x1028;
                tmp += 0x1060;
                p->f64 = tmp;
                p->f12C = t2;
            }
            sub->f11C = k;
            return 1;
        }
        if (((u32)p << 1) & 1U) { p->f12C = (void *)0xFF; }
        p++;
        k++;
    } while (--cnt != 0);
    sub->f11C++;
    if (sub->f11C >= 3) { sub->f11C = 0; }
    {
        s32 i = 2;
        u16 *sm = &k_gte_identity_rot3x3[0][0];
        s32 neg1 = -1;
        s32 one;
        u8 *tmp;
        u8 *t2;
        u16 *dm;
        p = (Slot2F0 *)(arg0->f234 + 0x1D60) + sub->f11C;
        if (((u32)p << 1) & 1U) { *(s32 *)0x200 = 0; }
        one = 1;
        p->f130 = 0;
        if (((u32)arg0 << 1) & 1U) { *(s32 *)0x204 = 0; }
        p->f00 = one;
        p->f178 = one;
        p->f116 = arg0->f66;
        dm = &p->m[0][0];
        tmp = arg0->f234;
        t2 = tmp + 0x1028;
        one = p->f00;
        one |= 0x40;
        p->f00 = one;
        tmp += 0x1060;
        p->f64 = tmp;
        p->f12C = t2;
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
    p->f1C = 0xC8;
    p->f20 = 0x390;
    p->f24 = 0;
    if (arg1 == 1) { p->f24 = 0x64; }
    if (arg1 == 2) { p->f24 = -0x64; }
    gte_comp_matrix_asm(p->f64, p->m, p->f38);
    return 0;
}

s32 wpn_bowgun_reset_bolts(Arg_5fa54 *arg0) {
    extern s16 k_gte_identity_rot3x3[3][3];

    Elem_2F0 *p = arg0->f234->arr;
    s32 k = 6;
    u8 *tmp;

    do {
        s16 *drow;
        s32 i;
        s16 *srow;

        p->f130 = 0xFF;
        p->f0 = 0;
        p->f178 = 0;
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
        gte_comp_matrix_asm(p->f64, p->m, p->f38);
        p->f116 = arg0->f66;
        tmp = (u8 *)arg0->f234;
        p->f64 = tmp + 0x1060;
        tmp += 0x1028;
        p->f12C = tmp;
        p++;
        k--;
    } while (k != 0);
    tmp = (u8 *)arg0->f234;
    ((Sub_5fa54 *)tmp)->f1144 = 0;
    return 0;
}

Ent5fb54 *wpn_find_homing_enemy(Vec32 *arg0, s16 arg1, u32 arg2, s16 arg3) {
    extern GlobalC76B0_u16 g_game_state;

    s32 dx;
    Ent5fb54 **ep;
    Ent5fb54 *best = NULL;
    u32 best_dist;

    if (g_game_state.f19A76 == 0) {
        return g_game_state.f18288;
    }
    best_dist = arg2;
    ep = g_enemy_ptr_list;
    do {
        Ent5fb54 *e = *ep;
        if (!(e->f00 & 1)) {
            ep++;
            continue;
        }
        if (!(e->f1AA & 0xE000)) {
            s32 dz;
            u32 dist;
            s32 ang;
            dx = arg0->x - e->x;
            dz = arg0->z - e->z;
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            ang = (s16)actor_atan2_xz((s16)arg0->x, (s16)arg0->z, (s16)e->x, (s16)e->z);
            if (e->f1F2 >= 0) {
                if (wpn_step_angle_toward(ang, arg1, arg3, &dx) == 0 && dist < best_dist) {
                    best_dist = dist;
                    best = e;
                }
            }
        }
        ep++;
    } while (ep != g_game_state.f1828C);
    if (best == NULL) {
        return g_game_state.f18288;
    }
    return best;
}
