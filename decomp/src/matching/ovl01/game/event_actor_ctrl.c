/* Merged Pure-C TU: ovl01/game/ovl01_mod_096 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad_0[0x5];
    u8 f_0x5;
    u8 pad_1[0x2];
    u8 f_0x8;
    u8 pad_2[0x19B];
    s32 f_0x1A4;
    u8 pad_3[0x2];
    u16 f_0x1AA;
    u8 pad_4[0x6C];
    s32 f_0x218;
    u8 pad_5[0x4C];
    u16 f_0x268;
    u8 pad_6[0xA];
    s16 f_0x274;
    s16 f_0x276;
} S_arg0;
typedef struct {
    s16 a[3];
} Arr6;
typedef struct {
    u8 f0;
    u8 f1;
} Pair2;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 pad9[0x1D7];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} WorkObj;
typedef struct {
    s16 a[3];
} S16_3;
typedef struct {
    u8 a[3];
} U8_3;
typedef struct {
    u8 a;
    u8 b;
} PairU8;
typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 f6;
    u8 pad7;
    u8 f8;
    u8 pad9[0x1D7];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} Obj811f4;
typedef struct {
    u16 v[3];
} S6_81378;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1E1];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
} Arg81378;
typedef struct {
    u8 unk0;
    u8 unk1;
} S_11b5b0;
typedef struct {
    u8 pad0[5];
    s8 unk5;
    u8 unk6;
    u8 pad7;
    u8 unk8;
    u8 pad9[0x1D7];
    s16 unk1E0;
    u8 pad1E2[2];
    s16 unk1E4;
    u8 pad1E6[2];
    s32 unk1E8;
    u8 pad1EC[0x7B];
    u8 unk267;
    u16 unk268;
} S_arg0_u8;
typedef struct {
    u8 unk0;
    u8 unk1;
} S_11b630;
typedef struct {
    u8 pad0[5];
    s8 unk5;
    u8 unk6;
    u8 pad7;
    u8 unk8;
    u8 pad9[0x1D7];
    s16 unk1E0;
    s16 unk1E2;
    s16 unk1E4;
    u8 pad1E6[2];
    s32 unk1E8;
    u8 pad1EC[0x7B];
    u8 unk267;
    u16 unk268;
} S_arg0_u9;
typedef struct { s16 a[3]; } S6;
typedef struct {
    u8 pad0[5]; s8 f5; u8 f6; u8 pad7[0x1E1];
    s32 f1E8; u8 pad1EC[0x30];
    s32 f21C; s32 f220; u8 pad224[0x43];
    u8 f267; u16 f268;
} Obj_815e4;
typedef struct {
    u8 unk0;
    u8 unk1;
} S_11b570;
typedef struct {
    u8 pad0[5];
    s8 f05;
    u8 f06;
    u8 pad07;
    u8 f08;
    u8 pad09[0x1A3];
    u16 f1AC;
    u8 pad1AE[0x32];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} Obj81754;
typedef struct {
    s16 a[3];
} Arr818d8;
typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 f6;
    u8 pad7[0x1E1];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} Arg818d8;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 f0;
    u8 pad4[0x34];
    u8 f38;
    u8 pad39[0xF7];
    s32 f130;
    s32 f134;
    u8 pad138[0x40];
} S_part;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x25];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0x1C];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    S_part *f234;
    u8 pad238[0x24];
    u8 f25C;
} S_arg0_u26;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    u16 f66;
    u8 pad68[0x182];
    s8 f1EA;
    u8 pad1EB[0x7D];
    u16 f268;
    u8 pad26A[6];
    u16 f270;
    u16 f272;
} Arg_81bf0;
typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
} S_800c76b0;
typedef struct {
    u8 pad0[0x214];
    s32 *f214;
    u8 pad1[0x48];
    s16 f260;
    s16 f262;
    u8 pad2[0xC];
    s16 f270;
} Arg81d1c;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[0x22];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    u16 f1E0;
    u8 pad1E2[0x32];
    u32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
    u8 pad264[0xC];
    s16 f270;
} Obj81de8;
typedef struct {
    u8 pad0[0x214];
    s32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
} S_arg0_u1;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    u16 f66;
    u8 pad68[0x182];
    s8 f1EA;
    u8 pad1EB[0x29];
    u32 *f214;
    u8 pad218[0x50];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f268;
    u8 pad26A[6];
    u16 f270;
    u16 f272;
} S_arg0_u4;

extern void (*k_evtact_action_handler_table[])(S_arg0 *, s32, s32);
extern U8_3 k_evtact_run_anim_ids;
extern PairU8 k_evtact_run_speed_table[];
extern S6_81378 k_evtact_idle_anim_ids;
extern S_11b5b0 k_evtact_walk_back_speed_table[];
extern S_11b630 k_evtact_limp_back_speed_table[];
extern s32 g_sca_last_hit_col_ptr;
extern S_800c76b0 g_game_state;

extern void actor_pin_foot_ik_anchor(S_arg0 *, s32, s32);
extern void blk_path_update_enemy_route(S_arg0 *, s32 *, s32, s32);
extern s32 sca_trigger_stairs(Obj81754 *, s32, s32);
extern void actor_apply_grapple_offset(S_arg0_u26 *, s32, s32, s32);
extern u8 actor_rand_u8(void);
extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern s32 actor_calc_turn_step_xz(Arg81d1c *, s16, s16, s32);
extern void actor_apply_local_vel_xz(Obj81de8 *, s32);
extern s32 gte_sqrt_u32(s32);
extern void actor_turn_toward_yaw(S_arg0_u1 *, s32, s32);
extern s32 actor_calc_turn_step_yaw(S_arg0_u1 *, s32, s32);
extern void actor_apply_local_vel_yz(S_arg0_u4 *, s32, s32);
extern void actor_extract_anim_root_delta(S_arg0_u4 *, s32, s32, s32);
extern void *memcpy(void *, const void *, u32);
extern u8 *arena_malloc_wrap(s32);
void evtact_step_anim(Arg_81bf0 *arg0, s32 arg1, s32 arg2);
u8 evtact_turn_toward_point(Arg81d1c *arg0, s32 arg1, s32 arg2);
u8 evtact_move_toward_point(Obj81de8 *arg0, s32 arg1, s32 arg2);
u8 evtact_rotate_toward_yaw(S_arg0_u1 *arg0, s32 arg1, s32 arg2);
void evtact_step_rootmot_anim(S_arg0_u4 *arg0, s32 arg1, s32 arg2);
s32 re2_strlen(u8 *arg0);

void evtact_dispatch_action(S_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 sp10[3];
    s32 var_s1 = arg1;
    s32 var_s2 = arg2;

    if (arg0->f_0x8 < 0x10U) {
        if (!(arg0->f_0x1AA & 0x4000)) {
            arg0->f_0x1AA |= 0x5000;
        }
        if (!(arg0->f_0x1AA & 0x1000)) {
            s32 z;
            sp10[0] = arg0->f_0x274;
            z = arg0->f_0x276;
            sp10[1] = 0;
            sp10[2] = z;
            blk_path_update_enemy_route(arg0, sp10, 0, 0);
        }
    }
    if ((u32)(arg0->f_0x8 - 0x10) < 0x10U) {
        var_s1 = arg0->f_0x1A4;
        var_s2 = arg0->f_0x218;
    }
    if (arg0->f_0x268 & 0x10) {
        if (arg0->f_0x268 & 0x20) {
            goto skip_call;
        }
    }
    k_evtact_action_handler_table[arg0->f_0x5](arg0, var_s1, var_s2);
skip_call:
    arg0->f_0x268 ^= 0x20;
    if (arg0->f_0x268 & 1) {
        actor_pin_foot_ik_anchor(arg0, 0, 0);
    }
    if (arg0->f_0x268 & 2) {
        actor_pin_foot_ik_anchor(arg0, 0, 1);
    }
}

void evtact_play_bank_weapon(s32 arg0) {
    evtact_step_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))));
}

void evtact_play_bank_direct(void *arg0, s32 arg1, s32 arg2) {
    evtact_step_anim(arg0, arg1, arg2);
}

void evtact_play_bank_primary(s32 arg0) {
    evtact_step_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x21C))), (*(s32 *)((s8 *)(arg0) + (0x220))));
}

void evtact_play_bank_secondary(s32 arg0) {
    evtact_step_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))));
}

void evtact_walk_to_waypoint(WorkObj *arg0) {
    extern void col_em_check_climb_drop(WorkObj *);
    extern void bitflag_set(void *, u8);
    extern Arr6 k_evtact_walk_anim_ids;
    extern s32 g_room_flags;
    extern Pair2 k_evtact_walk_speed_table[];

    Arr6 s = k_evtact_walk_anim_ids;
    s32 idx;

    switch (arg0->f6) {
    case 0:
        if (arg0->f8 < 16) {
            arg0->f1E0 = k_evtact_walk_speed_table[arg0->f8 + 16].f0;
        } else {
            arg0->f1E0 = k_evtact_walk_speed_table[arg0->f8 - 64].f0;
        }
        arg0->f1E4 = 0;
        {
            s32 v = s.a[0];
            arg0->f6 = 1;
            arg0->f1E8 = (v << 24) + 0x700;
        }
    case 1:
        if (evtact_turn_toward_point(arg0, arg0->f21C, arg0->f220)) {
            arg0->f6 = 2;
        }
        break;
    case 2:
        col_em_check_climb_drop(arg0);
        if (evtact_move_toward_point(arg0, arg0->f21C, arg0->f220)) {
            bitflag_set(&g_room_flags, arg0->f267);
            arg0->f5 = 6;
            arg0->f6 = 0;
            if (arg0->f268 & 4) {
                arg0->f5 = 4;
                arg0->f6 = 2;
            }
        }
        break;
    }
}

void evtact_run_to_waypoint(Obj811f4 *arg0) {
    extern void col_em_check_climb_drop(Obj811f4 *);
    extern void bitflag_set(void *, u32);
    extern S16_3 k_evtact_walk_anim_ids;
    extern s32 g_room_flags;

    S16_3 sp10 = k_evtact_walk_anim_ids;
    U8_3 sp18 = k_evtact_run_anim_ids;
    s32 state = arg0->f6;

    switch (state) {
    case 0:
        if (arg0->f8 < 0x10) {
            arg0->f1E0 = k_evtact_run_speed_table[arg0->f8 + 0x10].a;
        } else {
            arg0->f1E0 = k_evtact_run_speed_table[arg0->f8 - 0x40].a;
        }
        arg0->f1E4 = 0;
        arg0->f1E8 = (sp10.a[0] << 24) + 0x700;
        arg0->f6 = 1;
    case 1:
        if (evtact_turn_toward_point(arg0, arg0->f21C, arg0->f220)) {
            arg0->f1E8 = (sp18.a[0] << 24) + 0x700;
            arg0->f6 = 2;
        }
        break;
    case 2:
        col_em_check_climb_drop(arg0);
        if (evtact_move_toward_point(arg0, arg0->f21C, arg0->f220)) {
            bitflag_set(&g_room_flags, arg0->f267);
            arg0->f5 = 6;
            arg0->f6 = 0;
            if (arg0->f268 & 4) {
                arg0->f5 = 5;
                arg0->f6 = state;
            }
        }
        break;
    }
}

void evtact_loop_idle_anim(Arg81378 *arg0) {
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    S6_81378 sp10 = k_evtact_idle_anim_ids;

    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = (sp10.v[0] << 24) + 0x700;
        arg0->f6 = 1;
    case 1:
        skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
        break;
    }
}

void evtact_walk_back_to_waypoint(S_arg0_u8 *arg0, s32 arg1, s32 arg2) {
    extern void bitflag_set(void *, u32);
    extern s32 g_room_flags;

    switch (arg0->unk6) {
    case 0:
        if (arg0->unk8 < 0x10U) {
            arg0->unk1E0 = -k_evtact_walk_back_speed_table[arg0->unk8 + 0x10].unk0;
        } else {
            arg0->unk1E0 = -k_evtact_walk_back_speed_table[arg0->unk8 - 0x40].unk0;
        }
        arg0->unk1E8 = 0x700;
        arg0->unk1E4 = 0;
        arg0->unk6 = 1;
    case 1:
        if (evtact_move_toward_point(arg0, arg1, arg2)) {
            bitflag_set(&g_room_flags, arg0->unk267);
            arg0->unk5 = 6;
            arg0->unk6 = 0;
            if (arg0->unk268 & 4) {
                arg0->unk5 = 7;
                arg0->unk6 = 2;
            }
        }
        return;
    }
}

void evtact_limp_back_to_waypoint(S_arg0_u9 *arg0, s32 arg1, s32 arg2) {
    extern void bitflag_set(void *, u32);
    extern s32 g_room_flags;

    switch (arg0->unk6) {
    case 0:
        if (arg0->unk8 < 0x10U) {
            arg0->unk1E0 = -k_evtact_limp_back_speed_table[arg0->unk8 + 0x10].unk0;
            arg0->unk1E2 = (-k_evtact_limp_back_speed_table[arg0->unk8 + 0x10].unk0) >> 16;
        } else {
            arg0->unk1E0 = -k_evtact_limp_back_speed_table[arg0->unk8 - 0x40].unk0;
            arg0->unk1E2 = (-k_evtact_limp_back_speed_table[arg0->unk8 - 0x40].unk0) >> 16;
        }
        arg0->unk1E8 = 0x01000700;
        arg0->unk1E4 = 0;
        arg0->unk6 = 1;
    case 1:
        if (evtact_move_toward_point(arg0, arg1, arg2)) {
            bitflag_set(&g_room_flags, arg0->unk267);
            arg0->unk5 = 6;
            arg0->unk6 = 0;
            if (arg0->unk268 & 4) {
                arg0->unk5 = 8;
                arg0->unk6 = 2;
            }
        }
        return;
    }
}

void evtact_turn_to_waypoint(Obj_815e4 *arg0) {
    extern void bitflag_set(void *, u8);
    extern const S6 k_evtact_walk_anim_ids;
    extern u8 g_room_flags[];

    S6 s = k_evtact_walk_anim_ids;
    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = (s.a[0] << 24) + 0x700;
        arg0->f6 = 1;
    case 1:
        if (evtact_turn_toward_point(arg0, arg0->f21C, arg0->f220)) {
            bitflag_set(g_room_flags, arg0->f267);
            arg0->f5 = 6;
            arg0->f6 = 0;
            if (arg0->f268 & 4) {
                arg0->f5 = 9;
                arg0->f6 = 2;
            }
        }
        break;
    }
}

void evtact_rootmot_bank_weapon(s32 arg0) {
    evtact_step_rootmot_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))));
}

void evtact_rootmot_bank_direct(void *arg0, s32 arg1, s32 arg2) {
    evtact_step_rootmot_anim(arg0, arg1, arg2);
}

void evtact_rootmot_bank_primary(s32 arg0) {
    evtact_step_rootmot_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x21C))), (*(s32 *)((s8 *)(arg0) + (0x220))));
}

void evtact_rootmot_bank_secondary(s32 arg0) {
    evtact_step_rootmot_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))));
}

void evtact_noop_slot_14(void) {

}

void evtact_noop_slot_15(void) {

}

void evtact_noop_slot_16(void) {

}

void evtact_noop_slot_17(void) {

}

void evtact_walk_avoid_obstacle(Obj81754 *arg0) {
    extern void bitflag_set(void *, u8);
    extern const S6 k_evtact_walk_anim_ids;
    extern u8 g_room_flags[];
    extern S_11b570 k_evtact_walk_speed_table[];

    S6 s = k_evtact_walk_anim_ids;
    s32 st = arg0->f06;

    switch (st) {
    case 0:
        if (arg0->f08 < 0x10U) {
            arg0->f1E0 = k_evtact_walk_speed_table[arg0->f08 + 0x10].unk0;
        } else {
            arg0->f1E0 = k_evtact_walk_speed_table[arg0->f08 - 0x40].unk0;
        }
        arg0->f1E4 = 0;
        arg0->f1E8 = (s.a[0] << 24) + 0x700;
        arg0->f06 = 1;
    case 1:
        if (evtact_turn_toward_point(arg0, arg0->f21C, arg0->f220)) {
            arg0->f06 = 2;
        }
        break;
    case 2:
        if ((!(arg0->f1AC & 0x10) || sca_trigger_stairs(arg0, 0x1C2, g_sca_last_hit_col_ptr) == 0) &&
            evtact_move_toward_point(arg0, arg0->f21C, arg0->f220)) {
            bitflag_set(g_room_flags, arg0->f267);
            arg0->f05 = 6;
            arg0->f06 = 0;
            if (arg0->f268 & 4) {
                arg0->f05 = 0x12;
                arg0->f06 = st;
            }
        }
        break;
    }
}

void evtact_noop_slot_19(void) {

}

void evtact_noop_slot_20(void) {

}

void evtact_turn_to_angle(Arg818d8 *arg0) {
    extern void bitflag_set(void *, u8);
    extern Arr818d8 k_evtact_walk_anim_ids;
    extern s32 g_room_flags;

    Arr818d8 tbl = k_evtact_walk_anim_ids;

    switch (arg0->f6) {
    case 0: {
        s32 v = tbl.a[0];
        arg0->f6 = 1;
        arg0->f1E8 = (v << 24) + 0x700;
    }
    case 1:
        if (evtact_rotate_toward_yaw(arg0, arg0->f21C, arg0->f220) != 0) {
            bitflag_set(&g_room_flags, arg0->f267);
            arg0->f5 = 6;
            arg0->f6 = 0;
            if (arg0->f268 & 4) {
                arg0->f5 = 0x15;
                arg0->f6 = 2;
            }
        }
        break;
    }
}

void evtact_noop_slot_22(void) {

}

void evtact_noop_slot_23(void) {

}

void evtact_noop_slot_24(void) {

}

void evtact_burn_explode_seq(S_arg0_u26 *arg0) {
    extern u8 skelanim_step_euler_keyframe(S_arg0_u26 *, s32, s32, s32);

    SVECTOR sv;
    s8 arr[2] = { 15, 17 };
    u8 v;

    switch (arg0->f6) {
    case 0:
        arg0->f1E8.w = 0x0D000F00;
        arg0->f1F4 = 0x800;
        arg0->f6 = 1;
        arg0->f206 = 6;
        arg0->f207 = 6;
        arg0->f25C |= 1;
    case 1:
        if (arg0->f206 != 0) {
            arg0->f206--;
            arg0->f2C += 50;
        }
        if (arg0->f206 == 0 && arg0->f207 != 0) {
            arg0->f207--;
            arg0->f2C -= 50;
        }
        arg0->f66 += arg0->f1F4;
        actor_apply_grapple_offset(arg0, arg0->f224, arg0->f228, 0);
        arg0->f66 -= arg0->f1F4;
        arg0->f6 += skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x100);
        v = arg0->f1E8.b.b1;
        if (v >= 0x29 && v < 0x63 && (v & 1) == 0) {
            S_part *p = arg0->f234;
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            esp_spawn_basic((actor_rand_u8() << 3) + 0x400, actor_rand_u8() << 4, &p[8].f38, &sv);
        }
        if (arg0->f1E8.b.b1 >= 0x64 && arg0->f1E8.b.b1 < 0x69) {
            S_part *q;
            {
                S_part *p = arg0->f234;
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                esp_spawn_basic(0x1000, actor_rand_u8() << 4, &p[8].f38, &sv);
            }
            {
                S_part *p = arg0->f234;
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                esp_spawn_basic(0x1400, actor_rand_u8() << 4, &p[8].f38, &sv);
            }
            q = &arg0->f234[8];
            arg0->f234[8].f0 |= 0x80;
            q->f130 = 0x40;
            q->f134 = 0x202030;
            q = &arg0->f234[0];
            q->f130 = 0x80;
            q->f134 = 0x101030;
            q->f0 |= 0x80;
        }
        break;
    case 2:
        break;
    }
}

void evtact_step_anim(Arg_81bf0 *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f1EA = 7;
        if (arg0->f268 & 0x40) {
            arg0->f1EA = 0;
        }
    case 1:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, ((((u8 *)arg0)[0x269] >> 7) << 16) | 0x200) != 0) {
            arg0->f6 = 2;
            if (arg0->f268 & 4) {
                arg0->f6 = 1;
            }
            arg0->f66 += arg0->f272;
        } else {
            u16 flg = arg0->f268;
            if (flg & 8) {
                u32 m = flg & 0x80;
                s32 b = (m != 0);
                if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (b << 16) | 0x200) != 0) {
                    arg0->f6 = 2;
                    if (arg0->f268 & 4) {
                        arg0->f6 = 1;
                    }
                    arg0->f66 += arg0->f272;
                }
            }
            arg0->f66 += arg0->f270;
        }
        break;
    case 2:
        break;
    }
}

u8 evtact_turn_toward_point(Arg81d1c *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(Arg81d1c *, s16, s16, s16);
    extern void sndmgr_play_footstep_sfx(s32, u32, Arg81d1c *);
    extern void skelanim_step_euler_keyframe(Arg81d1c *, s32, s32, s32);

    if (actor_calc_turn_step_xz(arg0, arg0->f260, arg0->f262, 0x15E) != 0) {
        s32 flags;
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, arg0->f270);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.f19A7A |= 2;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        return 0;
    }
    return 1;
}

u8 evtact_move_toward_point(Obj81de8 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(Obj81de8 *, s32, s32, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, Obj81de8 *);
    extern void skelanim_step_euler_keyframe(Obj81de8 *, s32, s32, s32);

    u32 flags;
    s32 dx;
    s32 dz;

    actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, (s16)((1 - ((arg0->f1E0 >> 15) * 2)) * arg0->f270));
    actor_apply_local_vel_xz(arg0, 0);
    flags = *arg0->f214;
    if (flags & 0x4000) {
        if (arg0->f5 == 5) {
            sndmgr_play_footstep_sfx(1, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.f19A7A |= 4;
        } else {
            sndmgr_play_footstep_sfx(0, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.f19A7A |= 2;
        }
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    dx = arg0->f28 - arg0->f260;
    dz = arg0->f30 - arg0->f262;
    return gte_sqrt_u32(dx * dx + dz * dz) < 100;
}

u8 evtact_rotate_toward_yaw(S_arg0_u1 *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_play_footstep_sfx(s32, s32, S_arg0_u1 *);
    extern void skelanim_step_euler_keyframe(S_arg0_u1 *, s32, s32, s32);

    s32 flags;

    if (actor_calc_turn_step_yaw(arg0, arg0->f260, 0x80) == 0) {
        return 1;
    }
    actor_turn_toward_yaw(arg0, arg0->f260, arg0->f262);
    flags = *arg0->f214;
    if (flags & 0x4000) {
        sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 0xD) * 3) + 4, arg0);
        g_game_state.f19A7A |= 2;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    return 0;
}

void evtact_step_rootmot_anim(S_arg0_u4 *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_play_footstep_sfx(s32, s32, S_arg0_u4 *);
    extern s32 skelanim_step_euler_keyframe(S_arg0_u4 *, s32, s32, s32);

    u32 flags;
    u32 f;
    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f1EA = 7;
        if (arg0->f268.h & 0x40) {
            arg0->f1EA = 0;
        }
        f = arg0->f268.h;
        if (f & 0x100) {
            u32 x = f & 0x80;
            actor_extract_anim_root_delta(arg0, arg1, arg2, x != 0);
        }
    case 1:
        flags = *arg0->f214;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.f19A7A |= 2;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, arg0->f268.b.lo >> 7);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, ((arg0->f268.b.lo >> 7) << 16) | 0x200) != 0) {
            arg0->f6 = 2;
            if (arg0->f268.h & 4) {
                arg0->f6 = 1;
            }
            arg0->f66 += arg0->f272;
            actor_apply_local_vel_yz(arg0, 0, 0);
            return;
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        f = arg0->f268.h;
        if (f & 8) {
            u32 x = f & 0x80;
            u32 b = (x != 0);
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (b << 16) | 0x200) != 0) {
                arg0->f6 = 2;
                if (arg0->f268.h & 4) {
                    arg0->f6 = 1;
                }
                arg0->f66 += arg0->f272;
            }
            actor_apply_local_vel_yz(arg0, 0, 0);
        }
        arg0->f66 += arg0->f270;
        break;
    case 2:
        break;
    }
}

void re2_memset(s8 *arg0, s8 arg1, s32 arg2) {
    s32 var_v0;
    s8 *var_a0;

    var_a0 = arg0;
    var_v0 = arg2 - 1;
    if (arg2 != 0) {
        do {
            *var_a0 = arg1;
            var_v0 -= 1;
            var_a0 += 1;
        } while (var_v0 != -1);
    }
}

u8 *re2_strncpy(u8 *arg0, u8 *arg1, u32 arg2) {
    u32 var_v1;
    u8 *var_a1;
    u8 *var_a3;

    var_a1 = arg1;
    var_a3 = arg0;
    var_v1 = 0;
    if (arg2 != 0) {
        do {
            *var_a3 = *var_a1;
            if (*var_a1 != 0) {
                var_a1 += 1;
            }
            var_v1 += 1;
            var_a3 += 1;
        } while (var_v1 < arg2);
    }
    return arg0;
}

s32 re2_memcpy_end(s32 arg0, s32 arg1, s32 arg2) {
    memcpy((void *)arg0, (void *)arg1, arg2);
    return arg0 + arg2;
}

u8 *re2_strdup(u8 *arg0) {
    s32 len;
    u8 *dst;
    s32 i;

    if (arg0 == NULL) {
        return NULL;
    }
    len = re2_strlen(arg0);
    dst = arena_malloc_wrap(len + 1);
    for (i = 0; i <= len; i++) {
        dst[i] = arg0[i];
    }
    return dst;
}

s32 re2_strcmp(u8 *arg0, u8 *arg1) {
    s32 diff = *arg0 - *arg1;

    if (diff == 0) {
        while (*arg0 != 0 && *arg1 != 0) {
            diff = *arg0++ - *arg1++;
            if (diff != 0) {
                break;
            }
        }
        if (diff == 0) {
            if (*arg0 != 0) {
                return *arg0;
            }
            if (*arg1 != 0) {
                return -*arg1;
            }
            return 0;
        }
    }
    return diff;
}

s32 re2_strlen(u8 *arg0) {
    s32 var_v1;

    if (arg0 == NULL) {
        return 0;
    }
    var_v1 = 0;
    while (*arg0++ != 0) {
        var_v1 += 1;
    }
    return var_v1;
}

u8 *re2_strcpy(u8 *arg0, u8 *arg1) {
    u8 *temp_v0;
    u8 *var_a0;
    u8 *var_a1;
    u8 var_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    var_v1 = *var_a1;
    temp_v0 = var_a0;
    if (var_v1 != 0) {
        do {
            var_a1 += 1;
            *var_a0 = var_v1;
            var_v1 = *var_a1;
            var_a0 += 1;
        } while (var_v1 != 0);
    }
    *var_a0 = 0;
    return temp_v0;
}
