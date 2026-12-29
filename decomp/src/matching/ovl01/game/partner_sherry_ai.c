/* Merged Pure-C TU: ovl01/game/ovl01_mod_095 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad1[0x1E0 - 8];
    s32 f1e0;
    u8 pad2[4];
    s32 f1e8;
} S7e208;
typedef struct {
    s32 f00;
    u8 pad04[1];
    s8 f05;
    u8 f06;
    u8 pad07[0x19B];
    u8 f1A2;
    u8 pad1A3[0x45];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    union {
        s16 f1F6;
        struct {
            u8 f1F6_hi;
            u8 f1F7;
        } b;
    } u1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0xD];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[8];
    s32 f22C;
    s32 f230;
    u8 pad234[0x33];
    u8 f267;
    u8 pad268[7];
    u8 f26F;
} Obj7e2c8;
typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
} Global7e2c8;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
    u8 pad19A7C[0x2C0];
    void *f19D3C;
} GlobalC76B0;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04;
    u8 f05;             /* 0x005 */
    u8 f06;             /* 0x006 */
    u8 f07;             /* 0x007 */
    u8 f08;             /* 0x008 */
    u8 pad09[0x1F];
    s32 x;              /* 0x028 */
    s32 y;              /* 0x02C */
    s32 z;              /* 0x030 */
    u16 f34;            /* 0x034 */
    u16 f36;            /* 0x036 */
    u16 f38;            /* 0x038 */
    u8 pad3A[0x2C];
    u16 f66;            /* 0x066 */
    u8 pad68[0x13A];
    u8 f1A2;            /* 0x1A2 */
    u8 pad1A3[0x11];
    u16 f1B4;           /* 0x1B4 */
    u16 f1B6;           /* 0x1B6 */
    u8 pad1B8[0x28];
    u16 f1E0;           /* 0x1E0 */
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;             /* 0x1E8 */
    u8 pad1EC[0x28];
    u32 *f214;          /* 0x214 */
    u8 pad218[4];
    s32 f21C;           /* 0x21C */
    s32 f220;           /* 0x220 */
    u8 pad224[8];
    s32 f22C;           /* 0x22C */
    s32 f230;           /* 0x230 */
    u8 pad234[0x2A];
    s16 f25E;           /* 0x25E */
    u8 pad260[0xF];
    u8 f26F;            /* 0x26F */
    u8 pad270[0x40];
    u16 f2B0;           /* 0x2B0 */
} Obj7e590;
typedef struct {
    s32 f_0x0;
    u8 pad_04;
    u8 f_0x5;
    u8 f_0x6;
    u8 f_0x7;
    u8 f_0x8;
    u8 pad_09[0x1F];
    union {
        struct {
            s32 x;
            s32 y;
            s32 z;
        } w;
        struct {
            u16 x_hi;
            u16 x_lo;
            u16 y_hi;
            u16 y_lo;
            u16 z_hi;
            u16 z_lo;
        } h;
    } pos;
    u16 f_0x34;
    u16 f_0x36;
    u16 f_0x38;
    u8 pad_3A[0x168];
    u8 f_0x1A2;
    u8 pad_1A3[0x11];
    u16 f_0x1B4;
    u16 f_0x1B6;
    u8 pad_1B8[0x28];
    u16 f_0x1E0;
    u8 pad_1E2[2];
    s16 f_0x1E4;
    u8 pad_1E6[2];
    s8 f_0x1E8;
    u8 f_0x1E9;
    s8 f_0x1EA;
    u8 pad_1EB[9];
    s16 f_0x1F4;
    u8 pad_1F6[0x36];
    s32 f_0x22C;
    s32 f_0x230;
    u8 pad_234[0x2A];
    s16 f_0x25E;
    u8 pad_260[0xF];
    u8 f_0x26F;
} Obj7E92C;
typedef struct {
    u8 pad_0[0x19A5C];
    s32 f_0x19A5C;
    u8 pad_19A60[0x1A];
    u16 f_0x19A7A;
    u8 pad_19A7C[0x2C0];
    Obj7E92C *f_0x19D3C;
} SysC76B0;
typedef struct {
    u8 pad[0x19AE6];
    s16 unk19AE6;
} S_800c76b0;
typedef struct {
    s32 unk0;
    s32 unk4;
} S_arg0;
typedef struct {
    u8 pad[0x19AE6];
    u16 f19ae6;
} S7ed40;
typedef struct {
    u8 pad[4];
    s32 f4;
} S7ed40Arg;
typedef struct {
    u8 pad0[0x19C60];
    s16 f19C60;
} S_800c76b0_u12;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
} Sub_b54c;
typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x28];
    s32 f30;
    u8 pad34[0x178];
    u32 f1AC;
    u8 pad1B0[0x44];
    s16 f1F4;
    u8 pad1F6[0x6A];
    s16 f260;
    s16 f262;
    u8 pad264[0x56];
    u16 f2BA;
} Arg_7edc8;
typedef struct {
    u8 pad[0x19C60];
    s16 f19c60;
} S7eed0;
typedef struct {
    u8 pad0[0x1AA];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f1aa;
    u8 pad1[0x10C];
    u16 f2b8;
} Arg7efe8;
typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x1E5];
    u8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[8];
    s16 f1FE;
    u8 pad200[0xB4];
    s16 f2B4;
    s16 f2B6;
    u16 f2B8;
    u16 f2BA;
} Obj7f770;
typedef struct {
    u8 pad0[6];
    u8 f06;
} Obj7f770_06;
typedef struct {
    u8 pad0[0x2195F];
    u8 f2195F;
} GlobalC76B0_u27;
typedef struct {
    u16 a[3];
} U16x3;
typedef struct {
    u8 pad0[0x1A8];
    s16 f1A8;
    u8 pad1AA[0x36];
    s32 f1E0;
    u8 pad1E4[4];
    u32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[0x19];
    s8 f207;
    u8 pad208[0x14];
    s32 f21C;
    s32 f220;
    u8 pad224[0x38];
    u8 f25C;
    u8 pad25D[1];
    s16 f25E;
    u8 pad260[0x58];
    u16 f2B8;
    u16 f2BA;
} Obj7f958;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x1E1];
    u8 f1E8_b;
} Obj7f958_b;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GlobalC76B0_u28;
typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x20];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x66 - 0x34];
    u16 f66;
    u8 pad68[0x1AC - 0x68];
    u32 f1AC;
    u8 pad1B0[0x1F4 - 0x1B0];
    s16 f1F4;
    u8 pad1F6[0x260 - 0x1F6];
    s16 f260;
    s16 f262;
    u8 pad264[0x2B8 - 0x264];
    u16 f2B8;
    u16 f2BA;
    s16 f2BC;
    u16 pad2BE;
    s16 f2C0;
} Obj7fb80;
typedef struct {
    u8 pad0[0x19A85];
    u8 f19A85;
} GlobalC76B0_u29;
typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0x44];
    s16 f1F4;
    u8 pad1F6[0x6A];
    s16 f260;
    s16 f262;
    u8 pad264[0x54];
    u16 f2B8;
    u16 f2BA;
    s16 f2BC;
    u8 pad2BE[2];
    s16 f2C0;
} S_en;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} S_tgt;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } f4;
    u8 pad8[0x1D8];
    s32 f1E0;
    u8 pad1E4[4];
    s32 f1E8;
} Arg800b0;
typedef struct {
    u8 pad[0x19AE6];
    s16 f19AE6;
} S_800c76b0_u33;
typedef struct {
    u8 pad[0x28];
    s32 f28;
} S801d0Other;
typedef struct {
    s32 f00;
    union {
        s32 f04;
        struct {
            u8 pad[2];
            u8 f06;
            u8 f07;
        } b;
    } u04;
    u8 pad1[0x30 - 8];
    s32 f30;
    u8 pad2[0x1AC - 0x34];
    s32 f1ac;
    u8 pad3[0x1F4 - 0x1B0];
    s16 f1f4;
    u8 pad4[0x260 - 0x1F6];
    s16 f260;
    s16 f262;
    u8 pad5[0x2BA - 0x264];
    u16 f2ba;
} S801d0Obj;
typedef struct {
    u32 f0;
    union {
        s32 word;
        struct {
            s16 state_hi;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad8[0x1D8];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Obj_802ac;
typedef struct {
    u32 flags;
    union {
        s32 w;
        u8 b[4];
    } f4;
    u8 pad8[0x1D8];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    union {
        s32 w;
        u8 b[4];
    } f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} WorkObj;
typedef struct {
    u8 pad[0x19A3C];
    s32 f19a3c;
} S804d4G;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
} S_18288;
typedef struct {
    u8 pad0[0x18288];
    S_18288 *f18288;
    u8 pad1828C[0x181E];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
    u8 pad19AB4[0x32];
    s16 f19AE6;
} S_800c76b0_u40;
typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    u8 pad50[0x128];
} Part178;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s32 x;              /* 0x028 */
    s32 y;              /* 0x02C */
    s32 z;              /* 0x030 */
    u8 pad34[0x176];
    u16 f1AA;           /* 0x1AA */
    u8 pad1AC[0x46];
    s16 f1F2;           /* 0x1F2 */
    u8 pad1F4[0x40];
    Part178 *f234;      /* 0x234 */
    u8 pad238[0x25];
    u8 f25D;            /* 0x25D */
    u8 pad25E[0x32];
    u32 f290;           /* 0x290 */
    s16 f294;           /* 0x294 */
} Obj807cc;
typedef struct {
    u8 pad0[0x1828C];
    Obj807cc **f1828C;
    u8 pad18290[0x17E6];
    u8 f19A76;
} GlobalC76B0_u1;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2c[4];
    s32 f30;
} Obj80af4;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2c[4];
    s32 f30;
} Obj80c68;
typedef struct {
    u8 pad0[0x19CD0];
    s32 f19cd0;
} S80d64Glob;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } f4;
    u8 pad8[0x1EA];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
} PlayerObj;
typedef struct {
    u8 pad0[0x19D3C];
    PlayerObj *f19D3C;
    u8 pad19D40[0x7C20];
    u16 f21960;
} S_800c76b0_u1;

extern s32 g_room_flags;
extern u16 k_omodel_em_climb_dist_table[];
extern u16 k_omodel_em_drop_dist_table[];
extern u8 g_partner_ai_tactic_eval_timer;
extern void (*k_sherryai_tactic_dispatch_table[])(Arg7efe8 *, s32, s32);
extern u8 k_sherryai_tactic_flags_table[];
extern void (*k_sherryai_act_no_enemy_table[])(void *, s32, s32);
extern s32 k_sherryai_act_one_near_front_table;
extern s32 k_sherryai_act_one_far_pl_front_table;
extern void (*k_sherryai_act_one_near_back_table[])(void *, s32, s32);
extern void (*k_sherryai_act_one_far_pl_back_table[])(void *, s32, s32);
extern s32 k_sherryai_act_multi_near_front_table;
extern s32 k_sherryai_act_multi_far_pl_front_table;
extern void (*k_sherryai_act_multi_near_back_table[])(void *, s32, s32);
extern void (*k_sherryai_act_multi_far_pl_back_table[])(void *, s32, s32);
extern s32 k_sherryai_act_multi_near_both_table;
extern s32 k_sherryai_act_multi_far_pl_both_table;
extern U16x3 k_partner_idle_anim_ids;
extern s32 g_player_actor;
extern Obj807cc *g_enemy_ptr_list[];
extern u16 g_partner_ai_nearest_angles[3];

extern void actor_apply_local_vel_yz(Obj7e2c8 *, s32, s32);
extern void actor_extract_anim_root_delta(Obj7e2c8 *, s32, s32, s32);
extern void bitflag_set(void *, s32, s8);
extern void sca_check_actor_collision(void *, s32, s32, s32);
extern s16 sca_query_floor_ceil_y(void *, s32, s32, s32);
extern u8 actor_is_target_in_front(Obj7fb80 *, void *);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern void skin_update_and_draw_torso();
extern u32 gte_sqrt_u32(s32);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 sca_raycast_los(s32 *, s32 *, s32, s32);
extern void re2_memset(void *, s32, s32);
extern s32 actor_same_facing_hemi(s32, PlayerObj *);
void sherryai_anim_idle_or_crouch(Obj7f958 *arg0, s32 arg1, s32 arg2);
void partner_ai_scan_nearest_enemies(Obj807cc *arg0);
s32 partner_ai_classify_threat_state(s32 *arg0, u32 arg1);

void partner_ai_anim_crouch_cycle(void *arg0, s32 arg1, s32 arg2) {
    extern u8 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x06000700;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E0) = 0;
    case 1:
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        *(u8 *)((s8 *)arg0 + 6) = 4;
        break;
    case 4:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x06000700;
        *(u8 *)((s8 *)arg0 + 6) = 5;
    case 5:
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200);
        break;
    case 6:
        *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
        break;
    }
}

void partner_ai_noop_a(void) {

}

void partner_ai_climb_stairs(Obj7e2c8 *arg0) {
    extern void actor_turn_toward_yaw(Obj7e2c8 *, s32, s32);
    extern s32 actor_calc_turn_step_yaw(Obj7e2c8 *, s32, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, Obj7e2c8 *);
    extern s32 skelanim_step_euler_keyframe(Obj7e2c8 *, s32, s32, s32);
    extern Global7e2c8 g_game_state;

    u8 tbl[2] = { 0, 3 };
    s32 v1;
    s32 a0;
    s32 a1;
    s32 t;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x700;
        arg0->f06 = 1;
        arg0->f26F |= 0x80;
    case 1:
        actor_turn_toward_yaw(arg0, arg0->f1F4, 0x50);
        if (actor_calc_turn_step_yaw(arg0, arg0->f1F4, 0x28) == 0) {
            arg0->f06 = 2;
            actor_turn_toward_yaw(arg0, arg0->f1F4, 0x50);
        }
        skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
        break;
    case 2:
        {
            s32 tmp;
            t = tbl[arg0->f206];
            tmp = arg0->f1A2;
            a0 = arg0->u1F6.b.f1F7;
            a1 = tmp + a0;
            arg0->f06 = 3;
            arg0->f1A2 = a1;
            arg0->f1E8 = (t << 24) + 0x300;
            if (arg0->f206 != 0) {
                s32 v;
                do { do { v = a0; } while (0); } while (0);
                if (((u32)a0 << 1) & 1U) { v = 0; }
                arg0->f1A2 = a1 - (v << 1);
                if (((u32)arg0 << 1) & 1U) { tmp = arg0->f00; arg0->f1E8 = tmp; }
            }
        }
    case 3:
        actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x400) != 0) {
            arg0->f06 = 4;
            arg0->f1E8 = (tbl[arg0->f206] + 1) << 24;
            if (--arg0->u1F6.f1F6 == 0) {
                arg0->f06 = 5;
                arg0->f1E8 = (tbl[arg0->f206] + 2) << 24;
            }
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        break;
    case 4:
        actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x200) != 0) {
            if (--arg0->u1F6.f1F6 == 0) {
                arg0->f06 = 5;
                arg0->f1E8 = (tbl[arg0->f206] + 2) << 24;
            }
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        break;
    case 5:
        actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x200) != 0) {
            arg0->f00 &= ~8;
            arg0->f26F &= 0x7F;
            bitflag_set(&g_room_flags, arg0->f267, -9 | (s32)(((u32)arg0 << 1) & 1U));
            arg0->f05 = 6;
            arg0->f06 = 0;
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        break;
    }
    v1 = *arg0->f214;
    if (v1 & 0x4000) {
        sndmgr_play_footstep_sfx(1, (((u32)(v1 & 0x2000) >> 13) * 3) + 4, arg0);
        g_game_state.f19A7A |= 4;
    }
}

void partner_ai_noop_b(void) {

}

void partner_ai_climb_up_ledge(Obj7e590 *arg0) {
    extern void actor_apply_local_vel_xz(Obj7e590 *, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, Obj7e590 *);
    extern s32 skelanim_step_euler_keyframe(Obj7e590 *, s32, s32, s32);
    extern GlobalC76B0 g_game_state;

    u32 tmp;

    switch (arg0->f07) {
        case 0:
            arg0->f07 = 1;
            arg0->f1E8.b.b0 = 6;
            if (arg0->f06 & 2) {
                arg0->f1E8.b.b0 = 7;
            }
            arg0->f1E8.b.b2 = 7;
            arg0->f1E8.b.b1 = 0;
            arg0->f1E8.w = 0x700;
            arg0->f1E0 = 50;
            arg0->f66 = arg0->f2B0;
            arg0->flags |= 4;
        case 1:
            skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
            if (arg0->f66 & 0x200) {
                arg0->f66 += (arg0->f66 >> 2) & 0xFF;
            } else {
                arg0->f66 -= (arg0->f66 >> 2) & 0xFF;
            }
            if (!(arg0->f66 & 0x3E0)) {
                arg0->f66 &= 0xFF00;
                arg0->f07 = 2;
                if (arg0->f06 & 2) {
                    arg0->f07 = 0;
                    arg0->f05++;
                }
            }
            return;
        case 2:
            arg0->f07 = 3;
            arg0->f1E8.b.b0 = 6;
            arg0->f1E8.b.b2 = 3;
        case 3:
            if (arg0->f1E8.b.b1 == 0x11) {
                arg0->f26F |= 0x80;
            }
            if (arg0->f08 == 0x45 || arg0->f08 == 0x4F) {
                if (arg0->f1E8.b.b1 == 0x63) {
                    arg0->f1E8.b.b2 = 0;
                    if (arg0->f08 < 0x10) {
                        arg0->f1E0 = k_omodel_em_climb_dist_table[arg0->f08 + 0x10];
                    } else {
                        arg0->f1E0 = k_omodel_em_climb_dist_table[arg0->f08 - 0x40];
                    }
                    actor_apply_local_vel_xz(arg0, 0);
                    arg0->y -= 0x708;
                    arg0->f25E -= 0x708;
                    arg0->f1A2++;
                    arg0->f34 = arg0->f1B4 = arg0->x;
                    arg0->f38 = arg0->f1B6 = arg0->z;
                    arg0->f36 = arg0->y;
                }
                if (arg0->f1E8.b.b1 == 0x77) {
                    arg0->f26F &= 0x7F;
                    arg0->flags &= ~4;
                }
            } else {
                if (arg0->f1E8.b.b1 == 0x1D) {
                    if (arg0->f08 < 0x10) {
                        arg0->f1E0 = k_omodel_em_climb_dist_table[arg0->f08 + 0x10];
                    } else {
                        arg0->f1E0 = k_omodel_em_climb_dist_table[arg0->f08 - 0x40];
                    }
                    actor_apply_local_vel_xz(arg0, 0);
                    arg0->y -= 0x708;
                    arg0->f25E -= 0x708;
                    arg0->f1A2++;
                    arg0->f34 = arg0->f1B4 = arg0->x;
                    arg0->f38 = arg0->f1B6 = arg0->z;
                    arg0->f36 = arg0->y;
                }
                if (arg0->f1E8.b.b1 == 0x31) {
                    arg0->f26F &= 0x7F;
                    arg0->flags &= ~4;
                }
            }
            arg0->f07 += skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x400);
            break;
        case 4:
            if (!(g_game_state.f19A5C & 0x10000000) || (arg0 != g_game_state.f19D3C)) {
                if (arg0->f05 == 0x16) {
                    arg0->f05 = 4;
                } else {
                    arg0->f05 = 5;
                }
                arg0->f06 = 0;
                arg0->f07 = 0;
                return;
            }
            arg0->f05 = 0;
            arg0->f06 = 0;
            arg0->f07 = 0;
            return;
    }

    tmp = *arg0->f214;
    if (tmp & 0x4000) {
        sndmgr_play_footstep_sfx(1, (((tmp & 0x2000) >> 13) * 3) + 4, arg0);
        g_game_state.f19A7A |= 4;
    }
}

void partner_ai_noop_c(void) {

}

void partner_ai_drop_down_ledge(Obj7E92C *arg0) {
    extern void actor_apply_local_vel_xz(Obj7E92C *, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, Obj7E92C *, s32);
    extern s32 skelanim_step_euler_keyframe(Obj7E92C *, s32, s32, s32);
    extern SysC76B0 g_game_state;

    s32 y;
    switch (arg0->f_0x7) {
    case 0:
        arg0->f_0x7 = 1;
        arg0->f_0x1E8 = 7;
        arg0->f_0x1EA = 7;
        arg0->f_0x1E9 = 0;
        arg0->f_0x0 |= 4;
    case 1:
        skelanim_step_euler_keyframe(arg0, arg0->f_0x22C, arg0->f_0x230, 0x200);
        if (arg0->f_0x8 == 0x45 || arg0->f_0x8 == 0x4F) {
            if (arg0->f_0x1E9 == 0x1D) {
                arg0->f_0x7 = 2;
            }
        } else {
            if (arg0->f_0x1E9 == 0xE) {
                arg0->f_0x7 = 2;
            }
        }
        break;
    case 2:
        arg0->f_0x7 = 3;
        arg0->f_0x1E8 = 8;
        arg0->f_0x1E9 = 0;
        arg0->f_0x1EA = 0;
        arg0->f_0x1F4 = 0;
        arg0->f_0x26F |= 0x80;
        if (arg0->f_0x8 < 0x10) {
            arg0->f_0x1E0 = k_omodel_em_drop_dist_table[arg0->f_0x8 + 0x10];
        } else {
            arg0->f_0x1E0 = k_omodel_em_drop_dist_table[arg0->f_0x8 - 0x40];
        }
        arg0->f_0x1E4 = 0;
        actor_apply_local_vel_xz(arg0, 0);
        {
            s32 y = arg0->pos.w.y;
            u16 x_lo, z_lo, y_lo;
            arg0->f_0x1F4 = 5;
            x_lo = arg0->pos.h.x_lo;
            z_lo = arg0->pos.h.z_lo;
            arg0->pos.w.y = y + 0x226;
            arg0->f_0x1A2--;
            y_lo = arg0->pos.h.y_lo;
            arg0->f_0x1B4 = x_lo;
            arg0->f_0x34 = x_lo;
            arg0->f_0x1B6 = z_lo;
            arg0->f_0x38 = z_lo;
            arg0->f_0x36 = y_lo;
        }
    case 3:
        arg0->pos.w.y += arg0->f_0x1F4++ * 0x1E;
        arg0->f_0x25E = sca_query_floor_ceil_y(&arg0->pos, 0x190, 0x8000, 1);
        {
            u16 x = arg0->pos.h.x_lo;
            u16 z = arg0->pos.h.z_lo;
            u16 y = arg0->pos.h.y_lo;
            arg0->f_0x1B4 = x;
            arg0->f_0x34 = x;
            arg0->f_0x1B6 = z;
            arg0->f_0x38 = z;
            arg0->f_0x36 = y;
        }
        arg0->f_0x1A2 = arg0->pos.w.y / -1800;
        sca_check_actor_collision(&arg0->pos, 0x190, 1 << (arg0->pos.w.y / -1800), 0x8000);
        skelanim_step_euler_keyframe(arg0, arg0->f_0x22C, arg0->f_0x230, 0x200);
        if (arg0->f_0x25E - 0x12C < arg0->pos.w.y) {
            arg0->f_0x7 = 4;
        }
        break;
    case 4:
        arg0->f_0x7 = 5;
        arg0->f_0x1E8 = 9;
        if ((arg0->f_0x6 & 0xC) >= 5) {
            arg0->f_0x1E8 = 7;
        }
        {
            s32 f;
            y = arg0->f_0x25E;
            f = arg0->f_0x26F;
            arg0->f_0x1E9 = 4;
            arg0->f_0x1EA = 7;
            f &= 0x7F;
            arg0->f_0x26F = f;
            arg0->pos.w.y = y;
            arg0->f_0x0 &= ~4;
            sndmgr_play_footstep_sfx(1, 4, arg0, y);
        }
        g_game_state.f_0x19A7A |= 4;
    case 5:
        arg0->f_0x1A2 = arg0->pos.w.y / -1800;
        arg0->f_0x7 += skelanim_step_euler_keyframe(arg0, arg0->f_0x22C, arg0->f_0x230, 0x200);
        break;
    case 6:
        if (!(g_game_state.f_0x19A5C & 0x10000000) || (arg0 != g_game_state.f_0x19D3C)) {
            if (arg0->f_0x5 == 0x17) {
                arg0->f_0x5 = 4;
            } else {
                arg0->f_0x5 = 5;
            }
            arg0->f_0x6 = 0;
            arg0->f_0x7 = 0;
            return;
        }
        arg0->f_0x5 = 0;
        arg0->f_0x6 = 0;
        arg0->f_0x7 = 0;
        if (((u32)arg0 << 1) & 1U) { y = arg0->f_0x0; arg0->f_0x0 = y; }
        break;
    }
}

void partner_ai_noop_d(void) {

}

void partner_ai_noop_e(void) {

}

void partner_ai_align_player_yaw(S_arg0 *arg0) {
    extern void actor_turn_toward_yaw(S_arg0 *, s32, s32);
    extern s32 actor_calc_turn_step_yaw(S_arg0 *, s32, s32);
    extern S_800c76b0 g_game_state;

    if (actor_calc_turn_step_yaw(arg0, g_game_state.unk19AE6, 0x50) == 0) {
        arg0->unk4 = 0x01000000;
    } else {
        actor_turn_toward_yaw(arg0, g_game_state.unk19AE6, 0xA0);
    }
}

void partner_ai_align_opposite_yaw(S7ed40Arg *arg0) {
    extern void actor_turn_toward_yaw(S7ed40Arg *, s16, s32);
    extern s32 actor_calc_turn_step_yaw(S7ed40Arg *, s16, s32);
    extern S7ed40 g_game_state;

    if (actor_calc_turn_step_yaw(arg0, (s16)(g_game_state.f19ae6 + 0x800), 0x50) == 0) {
        arg0->f4 = 0x01000000;
    } else {
        actor_turn_toward_yaw(arg0, (s16)(g_game_state.f19ae6 + 0x800), 0xA0);
    }
}

void partner_ai_noop_f(void) {

}

void partner_ai_backstep_evade(Arg_7edc8 *arg0) {
    extern u16 g_partner_ai_nearest_dists;

    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern S_800c76b0_u12 g_game_state;
    extern Sub_b54c *g_partner_ai_nearest_enemies;

    Sub_b54c *p = g_partner_ai_nearest_enemies;
    u32 d = g_partner_ai_nearest_dists;

    if (((u8 *)arg0)[6] == 0) {
        arg0->f1F4 = 60;
    }
    if (arg0->f1F4 != 0) {
        arg0->f1F4--;
    }
    if (arg0->f2BA < 200) {
        arg0->f4 = 0x010B0000;
        return;
    }
    if (arg0->f1F4 < 30 && arg0->f2BA > 1000) {
        arg0->f4 = 0x010D0000;
        return;
    }
    if (arg0->f2BA > 700 && g_game_state.f19C60 > 100) {
        arg0->f4 = 0x010D0000;
    }
    if (arg0->f1F4 == 0) {
        arg0->f4 = 0x010D0000;
    }
    if (d < 1500 && !(arg0->f1AC & 1)) {
        actor_turn_toward_xz(arg0, p->f28, arg0->f30, 0x30);
    } else {
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, -0x30);
    }
}

s32 partner_ai_backstep_retreat(s32 arg0) {
    extern s32 actor_turn_toward_xz();
    extern S7eed0 g_game_state;

    u16 temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
    }
    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x2BA)));
    if (temp_v1 < 0xC8U) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010B0000;
        return 0x010B0000;
    }
    if (((*(s16 *)((s8 *)(arg0) + (0x1F4))) < 0x1E) && (temp_v1 >= 0x3E9U)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010D0000;
        return 0x010D0000;
    }
    if (((u16) (*(u16 *)((s8 *)(arg0) + (0x2BA))) >= 0x2BDU) && (g_game_state.f19c60 >= 0x65)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010D0000;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010D0000;
    }
    return actor_turn_toward_xz(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x260))), (s32) (*(s16 *)((s8 *)(arg0) + (0x262))), -0x30);
}

void partner_ai_turn_to_goal(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_xz();

    if (actor_calc_turn_step_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x2B4))), (*(s16 *)((s8 *)(arg0) + (0x2B6))), 0x50) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        return;
    }
    actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x2B4))), (*(s16 *)((s8 *)(arg0) + (0x2B6))), 0xA0);
}

void sherryai_eval_tactics_and_run(Arg7efe8 *arg0, s32 arg1, s32 arg2) {
    partner_ai_scan_nearest_enemies(arg0);
    if (g_partner_ai_tactic_eval_timer == 0) {
        u8 prev = arg0->f1aa.b.lo & 0xF;
        arg0->f1aa.h &= 0xFF00;
        arg0->f1aa.h |= partner_ai_classify_threat_state(arg0, 0xBB8);
        arg0->f2b8 &= 0x7FFF;
        if (prev != (arg0->f1aa.h & 0xF)) {
            arg0->f2b8 &= ~3;
            arg0->f2b8 = (arg0->f2b8 | k_sherryai_tactic_flags_table[arg0->f1aa.h & 0xF]) | 0x8000;
        }
        g_partner_ai_tactic_eval_timer = 0xF;
    } else {
        g_partner_ai_tactic_eval_timer--;
    }
    k_sherryai_tactic_dispatch_table[arg0->f1aa.h & 0xF](arg0, arg1, arg2);
}

void sherryai_tactic_no_enemy(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_sherryai_act_no_enemy_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void sherryai_tactic_one_near_front(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_one_near_front_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_tactic_one_far_pl_front(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_one_far_pl_front_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_tactic_one_near_back(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_sherryai_act_one_near_back_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void sherryai_tactic_one_far_pl_back(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_sherryai_act_one_far_pl_back_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void sherryai_tactic_multi_near_front(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_multi_near_front_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_tactic_multi_far_pl_front(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_multi_far_pl_front_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_tactic_multi_near_back(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_sherryai_act_multi_near_back_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void sherryai_tactic_multi_far_pl_back(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_sherryai_act_multi_far_pl_back_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void sherryai_tactic_multi_near_both(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_multi_near_both_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_tactic_multi_far_pl_both(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_multi_far_pl_both_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_decide_idle_or_hide(Obj7f770 *arg0) {
    extern u16 g_partner_ai_nearest_dists;

    extern s32 actor_calc_turn_step_xz(Obj7f770 *, s32, s32, s32);
    extern GlobalC76B0_u27 g_game_state;
    extern s32 g_partner_ai_nearest_enemies;

    s32 g1 = g_partner_ai_nearest_enemies;
    u32 g2 = g_partner_ai_nearest_dists;
    s32 res;

    res = actor_calc_turn_step_xz(arg0, arg0->f2B4, arg0->f2B6, 0x400);
    if (((Obj7f770_06 *)arg0)->f06 == 0) {
        s32 ratio;
        arg0->f1ED = 0;
        ratio = (arg0->f1F2 << 12) / arg0->f1FE;
        if (g_game_state.f2195F & 1) {
            arg0->f1ED = 1;
        }
        if (ratio < 2000) {
            arg0->f1ED = 1;
        }
        if (ratio < 800) {
            arg0->f1ED = 2;
        }
    }
    if (arg0->f2B8 & 0x2000) {
        if (g1 != 0 && g2 < 6000) {
            arg0->f04 = 0x01010000;
        }
        if (arg0->f2BA < 3000) {
            if (((Obj7f770_06 *)arg0)->f06 == 5) {
                ((Obj7f770_06 *)arg0)->f06 = 6;
            }
            if (((Obj7f770_06 *)arg0)->f06 == 1) {
                ((Obj7f770_06 *)arg0)->f06 = 0;
                arg0->f2B8 &= ~0x2000;
            }
        }
        return;
    }
    if (arg0->f2BA < 8000) {
        if (arg0->f2BA > 1500) {
            {
                u32 cmd = 0x01010000;
                if (res != 0) {
                    cmd = 0x010C0000;
                }
                arg0->f04 = cmd;
            }
            return;
        }
        if (arg0->f2BA > 2000) {
            {
                u32 cmd = 0x01020000;
                if (res != 0) {
                    cmd = 0x010D0000;
                }
                arg0->f04 = cmd;
            }
            return;
        }
    } else {
        arg0->f2B8 |= 0x2000;
        arg0->f1F4 = 0;
        arg0->f2B8 &= ~0x1000;
    }
    if (arg0->f2BA < 200 && ((Obj7f770_06 *)arg0)->f06 < 2) {
        arg0->f04 = 0x01000200;
    }
    if (arg0->f2BA > 400 && ((Obj7f770_06 *)arg0)->f06 >= 2) {
        arg0->f04 = 0x01000000;
    }
}

void sherryai_anim_idle_or_crouch(Obj7f958 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern u32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0_u28 g_game_state;

    U16x3 tbl;

    tbl = k_partner_idle_anim_ids;
    switch (((Obj7f958_b *)arg0)->f06) {
    case 0:
        arg0->f1E8 = ((u32)tbl.a[arg0->f1ED] << 24) + 0x700;
        ((Obj7f958_b *)arg0)->f06 = 1;
        arg0->f25C &= 0xED;
        if (arg0->f2B8 & 0x2000) {
            arg0->f1E8 = 0x06000700;
            ((Obj7f958_b *)arg0)->f06 = 4;
            arg0->f1E0 = 0;
            arg0->f25C |= 0x12;
            if (arg0->f1A8 != 0 && arg0->f1A8 < arg0->f25E - 500) {
                arg0->f1E8 = ((u32)tbl.a[arg0->f1ED] << 24) + 0x700;
                ((Obj7f958_b *)arg0)->f06 = 1;
            }
            break;
        }
    case 1:
        skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
        break;
    case 2:
        {
            s16 r = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 1);
            arg0->f1E8 = 0x09000700;
            if (r < 0) {
                arg0->f1E8 = 0x0B000700;
            }
        }
        ((Obj7f958_b *)arg0)->f06 = 3;
        arg0->f207 = 0;
    case 3:
        if (skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200) != 0) {
            if (arg0->f207 == 0) {
                arg0->f207 = 1;
                ((Obj7f958_b *)arg0)->f1E8_b++;
            }
        }
        break;
    case 4:
        ((Obj7f958_b *)arg0)->f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 5:
        arg0->f25C &= 0xED;
        if (arg0->f2BA > 6000) {
            arg0->f25C |= 0x12;
        }
        arg0->f1E8 = 0x06000700;
        break;
    case 6:
        ((Obj7f958_b *)arg0)->f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200);
        break;
    case 7:
        ((Obj7f958_b *)arg0)->f06 = 0;
        arg0->f2B8 &= ~0x2000;
        break;
    }
}

static __inline__ void split_cse2(Obj7fb80 *arg0, s32 flag) {
    s32 a = (flag != 0 && arg0 != NULL) ? 1 : 0;
    s32 b = (a != 0 && arg0 != NULL) ? 1 : 0;
    if (b) {
        arg0->f1F4 = 1;
    }
}

void sherryai_decide_walk_or_flee(Obj7fb80 *arg0) {
    extern u16 g_partner_ai_nearest_dists;

    extern s16 actor_atan2_xz(s32, s32, s32, s32);
    extern void actor_turn_toward_xz(Obj7fb80 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Obj7fb80 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void col_em_check_climb_drop(Obj7fb80 *);
    extern GlobalC76B0_u29 g_game_state;
    extern Obj7fb80 *g_partner_ai_nearest_enemies;

    Obj7fb80 *target = g_partner_ai_nearest_enemies;
    u32 dist = g_partner_ai_nearest_dists;
    u16 v;

    if ((arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        if (++arg0->f2C0 >= 61) {
            s32 r;
            arg0->f2B8 |= 0x1000;
            r = ((((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 1) << 8) - 0x880;
            arg0->f2C0 = 15;
            arg0->f2BC = arg0->f66 - r;
            if (target != NULL && dist < 3000) {
                arg0->f2BC = actor_atan2_xz((s16)arg0->x, (s16)arg0->z, (s16)target->x, (s16)target->z);
                arg0->f2C0 = 30;
            }
            arg0->f04 = 0x01020000;
            return;
        }
    }
    if (!(arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0 = 0;
    }
    if (arg0->f2B8 & 0x2000) {
        if (target != NULL) {
            if (dist < 5000) {
                arg0->f04 = 0x01020000;
                return;
            }
            if (dist > 7000) {
                arg0->f04 = 0x01000000;
                return;
            }
            actor_turn_toward_xz(arg0, target->x, target->z, -40);
        }
        if (arg0->f2BA < 4000) {
            arg0->f2B8 &= ~0x2000;
        }
        return;
    }
    v = arg0->f2BA;
    if (v > 8000) {
        arg0->f1F4 = 0;
        arg0->f2B8 |= 0x2000;
        split_cse2(arg0, 0);
        {
            u32 c04;
            v = arg0->f2B8;
            do { c04 = 0x01000000; } while (0);
            do { v &= ~0x1000; } while (0);
            arg0->f04 = c04;
            arg0->f2B8 = v;
        }
        return;
    }
    if (v < 150) {
        arg0->f04 = 0x010B0000;
        return;
    }
    if (v > 2000) {
        arg0->f04 = 0x01020000;
        return;
    }
    if (v < 2000 && g_game_state.f19A85 == 2 && actor_is_target_in_front(arg0, &g_player_actor) == 0) {
        arg0->f04 = 0x01030000;
        return;
    }
    if (target != NULL && dist < 1500 && actor_calc_turn_step_xz(arg0, target->x, target->z, 1200) == 0 && !(arg0->f1AC & 1)) {
        actor_turn_toward_xz(arg0, target->x, target->z, -40);
    } else {
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 40);
    }
    col_em_check_climb_drop(arg0);
}

void sherryai_decide_run_or_flee(S_en *arg0) {
    extern u16 g_partner_ai_nearest_dists;

    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern void actor_turn_toward_xz(S_en *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(S_en *, s32, s32, s32);
    extern void actor_turn_toward_yaw(S_en *, s16, s32);
    extern s32 actor_rand_u8(void);
    extern void col_em_check_climb_drop(S_en *);
    extern S_tgt *g_partner_ai_nearest_enemies;

    S_tgt *tgt;
    u32 dist;
    u8 r;
    s32 ang;
    u16 fl;
    u32 res;

    tgt = g_partner_ai_nearest_enemies;
    dist = g_partner_ai_nearest_dists;
    if ((arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0++;
        if (arg0->f2C0 >= 0x3D) {
            arg0->f2B8 |= 0x1000;
            r = actor_rand_u8();
            ang = ((((s32)r >> (actor_rand_u8() & 3)) & 1) << 8) - 0x880;
            arg0->f2C0 = 0xF;
            arg0->f2BC = arg0->f66 - ang;
            if (tgt != NULL && dist < 0xBB8) {
                arg0->f2BC = actor_atan2_xz((s16)arg0->f28, (s16)arg0->f30, (s16)tgt->f28, (s16)tgt->f30);
                arg0->f2C0 = 0x1E;
            }
            arg0->f4 = 0x01020000;
            return;
        }
    }
    if (!(arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0 = 0;
    }
    if ((arg0->f2B8 & 0x1000) && arg0->f2C0 != 0) {
        actor_turn_toward_yaw(arg0, arg0->f2BC, 0x50);
        arg0->f2C0--;
        if (arg0->f2C0 == 0) {
            arg0->f2B8 &= ~0x1000;
        }
        return;
    }
    if (arg0->f2B8 & 0x2000) {
        if (tgt != NULL) {
            if (dist >= 0x1B59) {
                arg0->f4 = 0x01000000;
                return;
            }
            actor_turn_toward_xz(arg0, tgt->f28, tgt->f30, -0x38);
        }
        if (arg0->f2BA < 0xBB8) {
            arg0->f2B8 &= ~0x2000;
        }
        return;
    }
    if (arg0->f2BA >= 0x1F41) {
        arg0->f1F4 = 0;
        arg0->f2B8 |= 0x2000;
        arg0->f4 = 0x01000000;
        fl = arg0->f2B8;
        res = fl & 0xEFFF;
        arg0->f2B8 = res;
        return;
    }
    if (arg0->f2BA < 0x3E8) {
        arg0->f4 = 0x01010000;
        return;
    }
    if (tgt != NULL && dist < 0x7D0 && actor_calc_turn_step_xz(arg0, tgt->f28, tgt->f30, 0x400) == 0 && !(arg0->f1AC & 1)) {
        actor_turn_toward_xz(arg0, tgt->f28, tgt->f30, -0x48);
    } else {
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x48);
    }
    if (((u32)arg0 << 1) & 1U) {
        u32 t = arg0->f4;
        fl = arg0->f2B8;
        res = fl & 0xEFFF;
        arg0->f2BA = res + t;
    }
    col_em_check_climb_drop(arg0);
}

void sherryai_noop_g(void) {

}

void sherryai_anim_crouch_alt(Arg800b0 *arg0) {
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    s32 dummy1;
    s32 dummy2;

    switch (arg0->f4.b[2]) {
    case 0:
        arg0->f1E8 = 0x06000700;
        arg0->f4.b[2] = 1;
        arg0->f1E0 = 0;
    case 1:
        arg0->f4.b[2] += skelanim_step_euler_keyframe(arg0, dummy1, dummy2, 0x200);
        break;
    case 2:
        arg0->f4.b[2] = 4;
        break;
    case 4:
        arg0->f1E8 = 0x06000700;
        arg0->f4.b[2] = 5;
    case 5:
        arg0->f4.b[2] += skelanim_step_euler_keyframe(arg0, dummy1, dummy2, 0x10200);
        break;
    case 6:
        arg0->f4.w = 0x01000000;
        break;
    }
}

void sherryai_align_player_yaw(void *arg0) {
    extern s32 actor_turn_toward_yaw();
    extern s32 actor_calc_turn_step_yaw();
    extern S_800c76b0_u33 g_game_state;

    if (actor_calc_turn_step_yaw(arg0, g_game_state.f19AE6, 0x50) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    } else {
        actor_turn_toward_yaw(arg0, g_game_state.f19AE6, 0xA0);
    }
}

void sherryai_backstep_evade(S801d0Obj *arg0) {
    extern u16 g_partner_ai_nearest_dists;

    extern void actor_turn_toward_xz(S801d0Obj *, s32, s32, s32);
    extern S801d0Other *g_partner_ai_nearest_enemies;

    S801d0Other *other = g_partner_ai_nearest_enemies;
    u32 dist = g_partner_ai_nearest_dists;

    if (arg0->u04.b.f06 == 0) {
        arg0->f1f4 = 0x32;
    }
    if (arg0->f1f4 != 0) {
        arg0->f1f4--;
    }
    if (arg0->f2ba < 100) {
        arg0->u04.f04 = 0x010B0000;
        return;
    }
    if (arg0->f1f4 < 30 && arg0->f2ba > 1000) {
        arg0->u04.f04 = 0x010D0000;
        return;
    }
    if (arg0->f1f4 == 0) {
        arg0->u04.f04 = 0x010D0000;
    }
    if (dist < 1500 && !(arg0->f1ac & 1)) {
        if (other != NULL) {
            actor_turn_toward_xz(arg0, other->f28, arg0->f30, 0x30);
        }
    } else {
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, -0x30);
    }
}

void partner_ai_damage_stagger(Obj_802ac *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern u8 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->state.parts.sub_state) {
    case 0:
        arg0->f1E8 = 0x05000300;
        arg0->state.parts.sub_state = 1;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        sndmgr_queue_actor_sfx(0, arg0);
        arg0->f0 &= ~4;
    case 1:
        arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        arg0->state.word = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= ~0x12;
        break;
    }
}

void partner_ai_damage_knockback(WorkObj *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(WorkObj *, s32);
    extern void sndmgr_queue_actor_sfx(u8, WorkObj *);
    extern s32 skelanim_step_euler_keyframe(WorkObj *, s32, s32, s32);

    switch (arg0->f4.b[2]) {
    case 0:
        arg0->f4.b[2] = 1;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1E8.w = (((arg0->f4.b[1] & 1) + 3) << 24) + 0x300;
        arg0->f1E0 = ((arg0->f4.b[1] & 1) * 400) - 200;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        sndmgr_queue_actor_sfx(arg0->f4.b[2] - 1, arg0);
        arg0->flags &= ~4;
    case 1:
        if (arg0->f1E8.b[2] != 0) {
            actor_apply_local_vel_xz(arg0, 0);
        }
        arg0->f4.b[2] += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        arg0->f4.w = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= ~0x12;
        break;
    }
}

void partner_ai_death_sequence(void *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern u8 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern S804d4G g_game_state;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x02000700;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E0) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s8 *)((s8 *)arg0 + 0x25C) = 1;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        sndmgr_queue_actor_sfx(3, arg0);
        g_game_state.f19a3c |= 0x04000000;
    case 1:
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x07000000;
        break;
    }
    if (*(u8 *)((s8 *)arg0 + 0x1EA) == 0) {
        actor_pin_foot_ik_anchor(arg0, 0, 1);
    }
}

void partner_ai_pre_render_hook(void) {
    skin_update_and_draw_torso();
}

void partner_ai_post_render_noop(void) {

}

u32 partner_ai_pick_closer_offset(s16 arg0, s32 arg1, s32 arg2, SVECTOR *arg3) {
    extern S_800c76b0_u40 g_game_state;

    MATRIX mtx;
    SVECTOR rot;
    SVECTOR in;
    SVECTOR out1;
    SVECTOR out2;
    s16 dx, dz;
    u32 d1, d2;

    rot.vz = 0;
    rot.vx = 0;
    rot.vy = g_game_state.f19AE6 + arg1;
    gte_rot_matrix_yxz(&rot, &mtx);
    in.vx = arg0;
    in.vz = 0;
    in.vy = 0;
    gte_apply_matrix_sv_asm(&mtx, &in, &out1);
    dx = g_game_state.f18288->f2A - (g_game_state.f19AAA + out1.vx);
    dz = g_game_state.f18288->f32 - (g_game_state.f19AB2 + out1.vz);
    d1 = gte_sqrt_u32(dx * dx + dz * dz);

    rot.vy = g_game_state.f19AE6 + arg2;
    gte_rot_matrix_yxz(&rot, &mtx);
    gte_apply_matrix_sv_asm(&mtx, &in, &out2);
    dx = g_game_state.f18288->f2A - (g_game_state.f19AAA + out2.vx);
    dz = g_game_state.f18288->f32 - (g_game_state.f19AB2 + out2.vz);
    d2 = gte_sqrt_u32(dx * dx + dz * dz);

    arg3->vx = g_game_state.f19AAA + out1.vx;
    arg3->vz = g_game_state.f19AB2 + out1.vz;
    if (d2 < d1) {
        arg3->vx = g_game_state.f19AAA + out2.vx;
        d1 = d2;
        arg3->vz = g_game_state.f19AB2 + out2.vz;
    }
    return d1;
}

void partner_ai_scan_nearest_enemies(Obj807cc *arg0) {
    extern u16 g_partner_ai_nearest_dists[3];
    extern u16 actor_atan2_xz(s16, s16, s16, s16);

    extern GlobalC76B0_u1 g_game_state;
    extern Obj807cc *g_partner_ai_nearest_enemies[3];

    Obj807cc *best[3];
    Obj807cc **pp;
    Obj807cc *obj;
    GlobalC76B0_u1 *g = &g_game_state;
    u32 d0 = 0x7FFFFFFF;
    u32 d1 = 0x7FFFFFFF;
    u32 d2 = 0x7FFFFFFF;
    s32 dx;
    s32 dz;
    u32 dist;

    re2_memset(best, 0, sizeof(best));
    g_partner_ai_nearest_enemies[0] = 0;
    g_partner_ai_nearest_enemies[1] = 0;
    g_partner_ai_nearest_enemies[2] = 0;

    if (g->f19A76 == 0) {
        return;
    }

    pp = g_enemy_ptr_list;
    do {
        obj = *pp;
        if (!(obj->flags & 1)) {
            pp++;
            continue;
        }
        if (obj->f1AA & 0xC000) { pp++; continue; }
        {
            dx = obj->x - arg0->x;
            dz = obj->z - arg0->z;
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            obj->f290 = dist;
            if (sca_raycast_los(&arg0->f234[arg0->f25D].f4C, &obj->f234[obj->f25D].f4C, 0x2080, 1) == 0 && obj->f1F2 >= 0) {
                if (dist < d0) {
                    d2 = d1;
                    d1 = d0;
                    pp++;
                    best[2] = best[1];
                    best[1] = best[0];
                    d0 = dist;
                    best[0] = obj;
                    continue;
                }
                if (dist < d1) {
                    d2 = d1;
                    pp++;
                    best[2] = best[1];
                    d1 = dist;
                    best[1] = obj;
                    continue;
                }
                if (dist < d2) {
                    pp++;
                    best[2] = obj;
                    d2 = dist;
                    continue;
                }
            }
        }
        pp++;
    } while (pp != g->f1828C);

    g_partner_ai_nearest_dists[0] = d0;
    g_partner_ai_nearest_dists[1] = d1;
    g_partner_ai_nearest_dists[2] = d2;
    g_partner_ai_nearest_enemies[0] = best[0];
    g_partner_ai_nearest_enemies[1] = best[1];
    g_partner_ai_nearest_enemies[2] = best[2];

    if (best[0] != 0) {
        g_partner_ai_nearest_angles[0] = actor_atan2_xz(arg0->x, arg0->z, best[0]->x, best[0]->z);
        best[0]->f290 |= 0x40000000;
        best[0]->f294 = (g_partner_ai_nearest_angles[0] + 0x800) & 0xFFF;
    }
    if (best[1] != 0) {
        g_partner_ai_nearest_angles[1] = actor_atan2_xz(arg0->x, arg0->z, best[1]->x, best[1]->z);
        best[1]->f290 |= 0x80000000;
        best[1]->f294 = (g_partner_ai_nearest_angles[1] + 0x800) & 0xFFF;
    }
    if (best[2] != 0) {
        g_partner_ai_nearest_angles[2] = actor_atan2_xz(arg0->x, arg0->z, best[2]->x, best[2]->z);
        best[2]->f290 |= 0xC0000000;
        best[2]->f294 = (g_partner_ai_nearest_angles[2] + 0x800) & 0xFFF;
    }
}

s32 partner_ai_classify_threat_state(s32 *arg0, u32 arg1) {
    extern u16 g_partner_ai_nearest_dists[3];
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);

    extern Obj80af4 *g_partner_ai_nearest_enemies[3];

    u32 flags = 0;
    u32 count = 0;
    s32 i = 3;
    u32 hits;
    u32 idx;
    void *player = &g_player_actor;

    do {
        s32 next = i - 1;
        if (g_partner_ai_nearest_enemies[next] != NULL) {
            count++;
        }
        i = next;
    } while (i != 0);
    hits = 0;
    idx = 0;
    for (i = count - 1; i != -1; i--) {
        Obj80af4 *o = g_partner_ai_nearest_enemies[idx];
        if (g_partner_ai_nearest_dists[idx] < arg1) {
            if (actor_calc_turn_step_xz(arg0, o->f28, o->f30, 0x400) == 0) {
                flags |= 0x10000;
            } else {
                flags |= 0x20000;
            }
            hits++;
        }
        if (actor_calc_turn_step_xz(player, o->f28, o->f30, 0x400) == 0) {
            flags |= 1;
        } else {
            flags |= 2;
        }
        idx++;
    }
    if (count == 0) {
        return 0;
    }
    if (flags & 0xFFFF0000) {
        if (hits >= 2U) {
            return (flags >> 15) + 3;
        }
        return (flags >> 15) - 1;
    }
    if (count >= 2U) {
        return flags * 2 + 4;
    }
    return flags * 2;
}

Obj80c68 *partner_ai_pick_best_front_enemy(void *arg0) {
    extern u16 g_partner_ai_nearest_dists[3];
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);

    extern Obj80c68 *g_partner_ai_nearest_enemies[3];

    u32 min0 = 0x7FFFFFFF;
    u32 min1 = 0x7FFFFFFF;
    Obj80c68 *best0 = NULL;
    Obj80c68 *best1 = NULL;
    s32 cnt;
    s32 idx = 0;

    for (cnt = 2; cnt != -1; cnt--) {
        Obj80c68 *o = g_partner_ai_nearest_enemies[idx];
        if (o == NULL) {
            break;
        }
        if (actor_calc_turn_step_xz(arg0, o->f28, o->f30, 0x400) == 0) {
            if (g_partner_ai_nearest_dists[idx] < min0) {
                best0 = o;
            }
        } else {
            if (g_partner_ai_nearest_dists[idx] < min1) {
                best1 = o;
            }
        }
        idx++;
    }

    if (best0 != NULL) {
        return best0;
    }
    return best1;
}

s32 partner_ai_pick_alternate_enemy(s32 arg0, s32 arg1) {
    extern S80d64Glob g_game_state;
    extern s32 g_partner_ai_nearest_enemies[3];

    s32 found_cur = 0;
    s32 other = 0;
    s32 i = 0;
    s32 cnt;

    for (cnt = 2; cnt != -1; cnt--) {
        s32 v = g_partner_ai_nearest_enemies[i];
        if (v == 0) {
            i++;
            continue;
        }
        if (g_game_state.f19cd0 == v) {
            i++;
            found_cur = 1;
            continue;
        }
        if (arg1 != v) {
            other = v;
        }
        i++;
    }
    if (other != 0) {
        return other;
    }
    if (found_cur != 0) {
        return g_game_state.f19cd0;
    }
    return 0;
}

s32 partner_ai_apply_damage(s32 arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0_u1 g_game_state;

    PlayerObj *p = g_game_state.f19D3C;

    if (p->f26F != 0) {
        return 0;
    }
    p->f1F2 -= arg1;
    g_game_state.f21960 -= arg1;
    p->f4.w = 0x02000000;
    if (arg2 & 2) {
        p->f4.b[1] = 2;
    }
    p->f4.b[1] += actor_same_facing_hemi(arg0, p);
    if (arg2 & 1) {
        if (p->f1F2 < 0) {
            p->f1F2 = 0;
            g_game_state.f21960 = 0;
        }
        return 0;
    }
    if (arg2 == 0) {
        if (p->f1F2 < 0) {
            p->f4.w = 0x03000000;
            return 2;
        }
        return 0;
    }
}
