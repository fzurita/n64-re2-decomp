/* Merged Pure-C TU: ovl01/game/ovl01_mod_212 (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct S7db74Obj S7db74Obj;
struct S7db74Obj {
    u8 pad0[6];
    union {
        s16 f06;
        struct {
            u8 f06_b;
            u8 f07;
        } b;
    } u06;
    u8 pad1[0x28 - 8];
    s32 f28;
    u8 pad2[4];
    s32 f30;
    u8 pad3[0x1A8 - 0x34];
    s16 f1a8;
    u8 pad4[0x1E8 - 0x1AA];
    union {
        s32 f1e8;
        struct {
            u8 pad[2];
            s8 f1ea;
        } b;
    } u1e8;
    u8 pad5[0x207 - 0x1EC];
    s8 f207;
    u8 pad6[0x250 - 0x208];
    S7db74Obj *f250;
    u8 pad7[0x25C - 0x254];
    u8 f25c;
    u8 pad8[1];
    s16 f25e;
    u8 pad9[0x2B8 - 0x260];
    u16 f2b8;
};
typedef struct S7dc7c S7dc7c;
struct S7dc7c {
    u8 pad0[6];
    s16 f06;
    u8 pad1[0x1AA - 8];
    u16 f1aa;
    u8 pad2[0x1F0 - 0x1AC];
    u16 f1f0;
    s16 f1f2;
    u8 pad3[0x207 - 0x1F4];
    s8 f207;
    u8 pad4[0x250 - 0x208];
    S7dc7c *f250;
    u8 pad5[0x26F - 0x254];
    u8 f26f;
};
typedef struct {
    u8 pad[8];
    u8 f8;
} Sub250;
typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3E];
    u8 f1EA;
    u8 pad1EB[5];
    u16 f1F0;
    u8 pad1F2[0x5E];
    Sub250 *f250;
    u8 pad254[0x64];
    u16 f2B8;
} Arg7dd40;
typedef void (*Fn7dd40)(Arg7dd40 *, u16);
typedef struct {
    s16 a[5];
} Arr7ddc0;
typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
    u8 pad1F2[2];
    s16 f1F4;
} Arg7ddc0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x1B];
    s8 f1B;
    u8 pad1C[0x60];
} S_eff;
typedef struct {
    u8 pad0[0x1060];
    u8 f1060;
    u8 pad1061[0x47F];
    s32 f14E0;
} S_f234;
typedef struct {
    u32 f0;
    u8 pad4[2];
    union {
        s16 s;
        struct {
            u8 b0;
            u8 b1;
        } b;
    } f6;
    u8 f8;
    u8 pad9[0x19F];
    s16 f1A8;
    u8 pad1AA[0x3E];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
    u8 pad1F2[0x42];
    S_f234 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x58];
    u16 f2B8;
} S_arg0;
typedef struct {
    s32 w0;
    s32 w1;
} S_801103b8;

extern s32 k_partner_gun_state_table;
extern u8 k_adaai_enemy_class_table[];
extern Fn7dd40 k_partner_gun_fire_angle_table[];
extern Arr7ddc0 k_partner_aim_anim_ids;
extern S_eff g_esp_slot_pool[];
extern S_801103b8 k_partner_gun_hit_cone_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];

extern u8 esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern void wpn_reset_hit_seq(S_arg0 *, S_801103b8 *);
extern s32 wpn_check_hit_enemies(S_arg0 *, u32, S_801103b8 *);
extern void wpn_update_aim_elevation(S_arg0 *, s32, s32);
extern s32 actor_calc_turn_step_xz();

void partner_gun_dispatch_state(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)()) (&k_partner_gun_state_table)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void partner_gun_noop_a(void) {

}

void partner_gun_draw_weapon(S7db74Obj *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(S7db74Obj *, s32, s32, s32);
    extern void wpn_spawn_water_splash_ring(S7db74Obj *);
    extern u8 skelanim_step_euler_keyframe(S7db74Obj *, s32, s32, s32);

    switch (arg0->u06.b.f07) {
    case 0:
        arg0->u1e8.f1e8 = 0x09000700;
        arg0->f25c |= 0x12;
        arg0->u06.b.f07 = 1;
        arg0->f207 = 6;
        arg0->f2b8 |= 0x4000;
        if (arg0->f1a8 != 0 && arg0->f1a8 < arg0->f25e) {
            wpn_spawn_water_splash_ring(arg0);
        }
    case 1:
        if (arg0->f250 != arg0) {
            actor_turn_toward_xz(arg0, arg0->f250->f28, arg0->f250->f30, 0xD8);
        }
        arg0->u06.b.f07 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        arg0->u06.f06 = 0x100;
        arg0->u1e8.b.f1ea = 7;
        break;
    }
}

void partner_gun_check_target_alive(S7dc7c *arg0) {
    S7dc7c *p = arg0->f250;

    if (p->f26f == 0 && p->f1f2 >= 0) {
        if (!(p->f1aa & 0x2000)) {
            if (--arg0->f207 >= 0) {
                arg0->f06 = 0x200;
            } else {
                arg0->f06 = 0x200;
                arg0->f207 = 13;
            }
            return;
        }
        if ((arg0->f1aa & 1) && (arg0->f1f0 & 0x2000)) {
            if (--arg0->f207 >= 0) {
                arg0->f06 = 0x200;
            } else {
                arg0->f06 = 0x200;
                arg0->f207 = 13;
            }
            return;
        }
        if (p->f1f2 < 0 || (p->f1aa & 0x2000)) {
            arg0->f06 = 0x300;
        }
    } else {
        arg0->f06 = 0x300;
    }
}

void partner_gun_check_fire_angle(Arg7dd40 *arg0) {
    if (!(arg0->f2B8 & 0x4000)) {
        arg0->f6 = 0x300;
        return;
    }
    if (!(arg0->f1F0 & 0xA000) || (arg0->f1EA == 0)) {
        k_partner_gun_fire_angle_table[k_adaai_enemy_class_table[arg0->f250->f8 - 0x10]](arg0, arg0->f1AA);
    }
}

void partner_gun_hold_aim_wait(Arg7ddc0 *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(Arg7ddc0 *, s32, s32, s32);

    Arr7ddc0 tbl = k_partner_aim_anim_ids;
    s32 idx = arg0->f1F0 >> 13;

    if (*((u8 *)arg0 + 7) == 0) {
        s32 v;
        *((u8 *)arg0 + 7) = 1;
        if (((u32)arg0 << 1) & 1U) { idx = arg1; }
        v = tbl.a[idx & 0xFFFF];
        arg0->f1F4 = 30;
        arg0->f1E8 = (v << 24) + 0x700;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    if (--arg0->f1F4 == 0) {
        arg0->f6 = 0x300;
    }
}

void partner_gun_noop_b(void) {

}

void partner_gun_fire_shot(S_arg0 *arg0, s32 arg1, s32 arg2) {
    extern void wpn_spawn_water_splash_ring(S_arg0 *);
    extern s32 skelanim_step_euler_keyframe(S_arg0 *, s32, s32, s32);

    s16 arr[5] = { 0, 14, 10, 0, 12 };
    SVECTOR sv;
    u8 saved;
    void *p;
    u32 idx;
    s32 res;

    if (arg0->f6.b.b1 == 0) {
        saved = arg0->f8;
        arg0->f6.b.b1 = 1;
        arg0->f1E8 = (arr[arg0->f1F0 >> 13] << 24) + 0x700;
        arg0->f8 = 1;
        wpn_update_aim_elevation(arg0, arg0->f234->f14E0, 3);
        arg0->f8 = saved;
        wpn_reset_hit_seq(arg0, &k_partner_gun_hit_cone_params[k_wpn_aim_pitch_to_cone_idx[arg0->f0 >> 29]]);
        arg0->f2B8 &= 0xBFFF;
        if (arg0->f1A8 != 0 && arg0->f1A8 < arg0->f25E) {
            wpn_spawn_water_splash_ring(arg0);
        }
        p = &arg0->f234->f1060;
        sv.vx = 0x8A;
        sv.vy = 0x267;
        sv.vz = 8;
        esp_spawn_basic(0x030A0E00, 0, p, &sv);
        g_esp_slot_pool[esp_spawn_basic(0x01000E00, 0, p, &sv)].f1B = 1;
    }
    idx = arg0->f0 >> 29;
    res = wpn_check_hit_enemies(arg0, idx | 0x20000, &k_partner_gun_hit_cone_params[k_wpn_aim_pitch_to_cone_idx[idx]]);
    if (res != 0 && res != 0xFF) {
        arg0->f2B8 |= 0x4000;
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        arg0->f6.s = 0x100;
    }
}

void partner_gun_noop_c(void) {

}

void partner_gun_holster_weapon(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x09010F00;
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10100) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s8 *)((s8 *)(arg0) + (0x2C6))) = 0x1E;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xED);
    }
}

void partner_gun_noop_d(void) {

}

void partner_gun_recoil_recover(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x10000700;
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}

void partner_gun_noop_e(void) {

}

void partner_gun_track_target_yaw(void *arg0) {
    extern s32 actor_turn_toward_xz();

    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x09030F00;
        
    case 1:
        temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x250)));
        actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(temp_s0) + (0x28))), (*(s32 *)((s8 *)(temp_s0) + (0x30))), 0xD8);
        if (actor_calc_turn_step_xz(arg0, (*(s32 *)((s8 *)(temp_s0) + (0x28))), (*(s32 *)((s8 *)(temp_s0) + (0x30))), 0x10) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        }
        return;
    }
}

void partner_gun_noop_f(void) {

}
