/* Merged Pure-C TU: ovl21/ovl21_mod_01 (27 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    u8 pad08[6];
} Entry21;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x288];
        u8 *f288;
        u8 pad28C[0x2AC];
        u8 f538;
        u8 pad539[0x1503];
        u32 f1A3C;
        u8 pad1A40[0x20];
        u32 f1A60;
        u8 pad1A64[0x21];
        u8 f1A85;
        u8 pad1A86[0x26];
        s32 f1AAC;
        u8 pad1AB0[0x1C2];
        s16 f1C72;
        u8 pad1C74[0xCC];
        void *f1D40;
    } s18000;
} GameState;
typedef struct {
    u32 mask;
} RoachLatchMask;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x4A];
    s16 f1F2;
    u8 pad1F4[0x24];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x2A];
    u16 f2BA;
    u8 pad2BC[6];
    u8 f2C2;
    u8 f2C3;
    u8 f2C4;
} Work21;
typedef struct {
    u8 pad0[4];
    u8 f04_b0;
    u8 f05;
    u8 f06;
    u8 f07;
} Work21Bytes;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    u8 pad00[0x182FC];
    void (*f182FC)(void);
} GState;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    s16 f0C;
    u8 f0E;
    u8 f0F;
    u8 f10;
} Sub2B4;
typedef struct {
    u8 pad00[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x174];
    s32 f468;
} Parts;
typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    s16 f66;
    s16 f68;
    u8 pad6A[0xC2];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0xC];
    Chunk32 f1B8;
    s16 f1D8;
    s16 f1DA;
    s16 f1DC;
    u8 pad1DE[0xA];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Parts *f234;
    u8 pad238[0x25];
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[0x16];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    Sub2B4 f2B4;
} Work;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 f28;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x8];
    void *f70;
    u8 pad74[0x164];
    s16 f1D8;
    s16 f1DA;
    s16 f1DC;
    u8 pad1DE[0x2];
    s16 f1E0;
    u8 pad1E2[0xD2];
    s16 f2B4;
    s16 f2B6;
    s16 f2B8;
    u16 f2BA;
} Work_u6;
typedef struct {
    s16 vx, vy, vz;
} SVECTOR3;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u16 idx;
    s16 x, y, z;
    SVECTOR3 rot;
} TargetInfo;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x44];
        s8 f1A84;
        s8 f1A85;
        u8 pad1A86[0x22];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1BE];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[8];
        u8 *f1CB4;
        u8 pad1CB8[0x18];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u8;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[0xE];
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x1D];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Parts *f234;
    u8 pad238[0x82];
    u16 f2BA;
    s16 f2BC;
    s16 f2BE;
    s16 f2C0;
    u8 f2C2;
} Work_u8;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 b0, b1, sub, b3;
        } b;
    } state;
    u8 pad08[0x20];
    union {
        s32 l;
        struct {
            s16 hi, lo;
        } s;
    } pos_x;
    s32 pos_y;
    union {
        s32 l;
        struct {
            s16 hi, lo;
        } s;
    } pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[6];
    void *rot_mtx_ptr;
    u8 pad74[0x144];
    u8 local_mtx[0x20];
    s16 local_rot_x;
    s16 local_rot_y;
    s16 local_rot_z;
    u8 pad1DE[2];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[0xE];
    u16 fall_accel;
    u8 pad1F6[0x3E];
    Parts *parts;
    u8 pad238[0x82];
    u16 ai_flags;
    u8 pad2BC[6];
    u8 latch_slot;
} RoachDetachWork;
typedef struct {
    u16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    u16 f08;
    u16 f0A;
    u16 f0C;
} Entry14;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x140];
} Part178;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    u16 f68;
    u8 pad6A[6];
    void *f70;
    u8 pad74[0x180];
    s16 f1F4;
    u8 pad1F6[0xCC];
    u8 f2C2;
} Work_u10;
typedef struct {
    u8 pad00[0x1825E];
    u16 f1825E;
    u8 pad18260[0x19A84 - 0x18260];
    s8 f19A84;
    s8 f19A85;
    u8 pad19A86[0x19CB4 - 0x19A86];
    Part178 *f19CB4;
} GState_u10;
typedef struct {
    u16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08[3];
} Ovl21Tbl;
typedef struct {
    u8 pad0[0x19AAA];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
    u8 pad19AB4[0x200];
    u8 *f19CB4;
} GlobalC76B0;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR_u12;
typedef struct {
    u8 pad00[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x468 - 0x2F4];
    s32 f468;
} Parts_u17;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[4];
    s16 f38;
    u8 pad3A[0x36];
    void *f70;
    u8 pad74[0x164];
    s16 f1D8;
    s16 f1DA;
    s16 f1DC;
    s16 f1DE;
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[0x10];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Parts_u17 *f234;
} Work_u17;
typedef union {
    s32 w;
    struct {
        s16 hi;
        s16 lo;
    } h;
} U32_16;
typedef struct {
    u8 pad[0x19A88];
    u8 f19A88;
} S_800c76b0;
typedef struct {
    u8 pad[0x2C4];
    s8 f2C4;
} Obj_ovl21_80163638;
typedef struct {
    u8 pad0[0x21962];
    u8 unk21962;
} S_800c76b0_u26;

extern s32 g_roach_rumble_power_tbl[];
extern void (*k_roach_main_state_tbl[])(void *, s32, s32);
extern s32 g_roach_swarm_kill_flag;
extern u32 g_roach_rumble_decay_timer;
extern void (*k_roach_move_think_tbl[])(void *);
extern void (*k_roach_move_exec_tbl[])(void *, s32, s32);
extern s32 g_player_state_word;
extern u16 g_player_routine_sub;
extern s32 g_pad_stick_dir_pressed;
extern const SVECTOR_u12 k_roach_detach_fall_vel;
extern s32 k_roach_death_tbl;
extern void (*k_roach_pl_grab_tbl[])(void *, s32, s32, s32);

extern void actor_trigger_anim_sfx(void *);
extern void col_update_actor_cylinders(void *, void *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s16 actor_calc_turn_step_yaw(Work_u6 *, s16, s32);
extern void actor_turn_toward_xz(Work_u8 *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 sndmgr_queue_sfx_3d();
extern void re2_memset();
void roach_player_grab_update(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void roach_snap_to_pipe(void *arg0);
u32 roach_alloc_latch_slot(void);
void roach_spawn_hit_effect(Obj_ovl21_80163638 *arg0, s32 arg1);
void roach_spawn_esp(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void roach_update(Work21 *arg0) {
    extern GameState g_game_state;
    extern Entry21 k_roach_latch_point_tbl[];
    extern u32 g_roach_latched_count;
    extern s32 g_roach_swarm_drain_timer;

    Entry21 *ent = &k_roach_latch_point_tbl[arg0->f2C2];

    if (arg0 == g_game_state.s18000.f1D40) {
        if (g_roach_latched_count != 0) {
            if (g_game_state.s18000.f1C72 > 0 && !(g_game_state.s18000.f1A3C & 0x04000000)) {
                pad_rumble_add_large(1, g_roach_rumble_power_tbl[g_roach_latched_count], 0);
                g_roach_rumble_power_tbl[32] = 0xBE;
            } else {
                pad_rumble_add_large(1, g_roach_rumble_power_tbl[32], 0);
                if (g_game_state.s18000.f538 != 0 && g_roach_rumble_power_tbl[31] != 0) {
                    g_roach_rumble_power_tbl[32]--;
                }
                g_roach_rumble_decay_timer++;
            }
        }
    }
    if ((arg0->f04 & ~0xFF) == 0x01030100) {
        arg0->f28 = ent->f02;
        arg0->f2C = ent->f04;
        arg0->f30 = ent->f06;
    }
    if (!(g_game_state.s18000.f1A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        k_roach_main_state_tbl[((Work21Bytes *)arg0)->f04_b0](arg0, arg0->f1A4, arg0->f218);
        actor_trigger_anim_sfx(arg0);
        if (arg0->f2BA & 8) {
            if (arg0->f28 >= -0x1C83) {
                arg0->f28 = -0x1C84;
            }
            if (arg0->f28 < -0x6978) {
                arg0->f28 = -0x6978;
            }
            if (arg0->f28C < 0x226U && (g_game_state.s18000.f1AAC - 0x20) < arg0->f2C && arg0->f2C3 == 0) {
                if ((u32)(g_game_state.s18000.f1A85 - 1) < 4U) {
                    arg0->f2C3 = 1;
                    arg0->f1F2 = -1;
                    arg0->f2BA |= 4;
                    arg0->f00 |= 0xA;
                    if (g_roach_rumble_decay_timer < 0xA0U) {
                        pad_rumble_add_small(2, 0);
                    }
                    arg0->f04 = 0x03000000;
                }
            }
        }
        if (g_roach_latched_count < 3U) {
            g_roach_swarm_drain_timer = 0;
        }
        if (g_roach_swarm_kill_flag != 0 && !(arg0->f2BA & 1)) {
            arg0->f04 = 0x01020000;
        }
        if (arg0->f2C4 != 0) {
            if (arg0->f2C4 == 1) {
                roach_spawn_esp(arg0, 6, 0, 0xC00);
            }
            arg0->f2C4--;
        }
        col_update_actor_cylinders(arg0, g_game_state.s18000.f288 + 0x28);
    }
}

void roach_init(Work *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void em_util_reset_local_rot_mtx(Work *);
    extern void skelanim_step_euler_keyframe(Work *, s32, s32, s32);
    extern GState g_game_state;
    extern Chunk32 k_gte_identity_mtx;
    extern s32 g_roach_latch_slot_mask;
    extern s32 g_roach_latched_count;
    extern s32 g_roach_swarm_drain_timer;

    Parts *parts = arg0->f234;
    Sub2B4 *sub;

    g_game_state.f182FC = roach_player_grab_update;
    *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
    arg0->f1F2 = 0xA;
    arg0->f25D = 0;
    g_roach_latch_slot_mask = 0;
    g_roach_latched_count = 0;
    g_roach_swarm_drain_timer = 0;
    g_roach_swarm_kill_flag = 0;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f2B4.f00 = 0;
    arg0->f2B4.f02 = 0;
    arg0->f2B4.f04 = 0;
    arg0->f2B4.f06 = 0;
    arg0->f2B4.f0E = 0;
    arg0->f1AA |= 0x2000;
    arg0->f00 |= 0x800000;
    sub = &arg0->f2B4;
    sub->f0C = 0;
    sub->f0A = 0;
    arg0->f2B4.f08 = 0;
    arg0->f2B4.f0F = 0;
    arg0->f2B4.f10 = 0;
    arg0->f1E8 = 0x01000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    parts->f2F0 = 0;
    parts->f468 = 0;
    arg0->f1DA = 0xC00;
    arg0->f1D8 = 0;
    arg0->f1DC = 0;
    arg0->f00 |= 0x02000000;
    arg0->f1B8 = k_gte_identity_mtx;
    arg0->f284 = 1;
    arg0->f13A = 0x64;
    arg0->f130 = 0;
    arg0->f134 = 0;
    arg0->f132 = 0;
    arg0->f12C = 1;
    arg0->f136 = 1;
    arg0->f12E = 1;
    arg0->f138 = 1;
    arg0->f28A = 0x320;
    em_util_reset_local_rot_mtx(arg0);
    arg0->f66 = (actor_rand_u8() & 0xFF) * 0x10;
    arg0->f68 = 0;
    roach_snap_to_pipe(arg0);
    arg0->f00 |= 0x1C000002;
    shadow_alloc_slot(arg0->f208, 0, 0, 0, &arg0->f28);
}

void roach_move(void *arg0, s32 arg1, s32 arg2) {
    k_roach_move_think_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_roach_move_exec_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void roach_idle_think(void) {

}

void roach_idle_exec(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 em_util_step_anim_primary();

    *(u16 *)((u8 *)arg0 + 0x2BA) |= 8;
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        if (em_util_step_anim_primary(arg0, 1, 0, 0) != 0) {
            if (!(actor_rand_u8() & 2)) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            } else {
                *(u8 *)((u8 *)arg0 + 6) += 1;
            }
        }
        break;
    case 1:
        *(u8 *)((u8 *)arg0 + 6) -= em_util_step_anim_primary(arg0, 0, 0, 0);
        if (*(u8 *)((u8 *)arg0 + 6) != 0) {
            if (!(actor_rand_u8() & 2)) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            } else {
                *(u8 *)((u8 *)arg0 + 6) -= 1;
            }
        }
        break;
    }
}

void roach_crawl_think(void) {

}

void roach_crawl_exec(Work_u6 *arg0) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern s32 actor_rand_u8(void);
    extern s32 gte_rcos(s16);
    extern s32 gte_rsin(s16);
    extern void gte_rot_matrix_yxz(s16 *, void *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u6 *);
    extern void camutil_rotate_vec_y(s16, SVECTOR *, SVECTOR *);

    SVECTOR sp10;
    s16 d;

    arg0->f2BA |= 8;
    switch (arg0->state.b.b2) {
    case 0:
        arg0->f2B4 = actor_atan2_xz(-0x6270, -0x708, arg0->z.s.lo, arg0->y.s.lo);
        arg0->f1E0 = 0;
        arg0->state.b.b2++;
    case 1:
        if (!(actor_rand_u8() & 3)) {
            if (arg0->y.l < -0x708 && !(actor_rand_u8() & 3)) {
                arg0->state.w = 0x01020000;
            } else {
                arg0->state.w = 0x01000000;
            }
            return;
        }
        if ((actor_rand_u8() & 3) == 2) {
            sndmgr_queue_actor_sfx(0, arg0);
        }
        arg0->f2B8 = (s16)(arg0->f66 - 0x400) + (actor_rand_u8() & 0xFF) * 8;
        arg0->state.b.b2++;
    case 2:
        if (arg0->f1E0 < 0x8C) {
            arg0->f1E0 += 0x14;
        }
        sp10.vz = arg0->f1E0;
        sp10.vx = 0;
        sp10.vy = 0;
        d = actor_calc_turn_step_yaw(arg0, arg0->f2B8, 0x20);
        if (d == 0) {
            arg0->state.b.b2 = 1;
        }
        arg0->f66 += d;
        camutil_rotate_vec_y(arg0->f66, &sp10, &sp10);
        arg0->f2B6 = (sp10.vz * 0x64000) / 1130400;
        arg0->f2B4 = (arg0->f2B4 + arg0->f2B6) & 0xFFF;
        arg0->f28 += sp10.vx;
        arg0->z.l = (gte_rcos(arg0->f2B4) * 0x708) / 4096 - 0x6270;
        arg0->y.l = (-(gte_rsin(arg0->f2B4) * 0x708)) / 4096 - 0x708;
        arg0->f1DA = 0xC00;
        arg0->f1DC = 0xC00 - arg0->f2B4;
        gte_rot_matrix_yxz(&arg0->f1D8, arg0->f70);
        break;
    }
}

void roach_fly_attack_think(void) {

}

void roach_fly_attack_exec(Work_u8 *arg0) {
    extern void actor_apply_local_vel_xz(Work_u8 *, s32);
    extern s32 em_util_step_anim_primary(Work_u8 *, s32, s32, s32);
    extern void em_util_reset_local_rot_mtx(Work_u8 *);
    extern void gte_rot_matrix_yxz(SVECTOR3 *, MATRIX *);
    extern void gte_comp_matrix_asm(void *, MATRIX *, MATRIX *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u8 *);
    extern GameState_u8 g_game_state;
    extern TargetInfo k_roach_latch_point_tbl[];
    extern u32 g_roach_latch_slot_mask;
    extern s32 g_roach_latched_count;
    extern u32 g_roach_swarm_drain_timer;

    MATRIX mat2;
    MATRIX mat1;
    s32 pad[4];
    Parts *parts;

    parts = arg0->f234;
    arg0->f2BA |= 8;
    switch (arg0->state.b.b2) {
    case 0:
        sndmgr_queue_actor_sfx(3, arg0);
        parts->f2F0 = 1;
        parts->f468 = 1;
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f206 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f2C2 = roach_alloc_latch_slot();
        arg0->f2BA |= 1;
        arg0->state.b.b2++;
    case 1:
        if (em_util_step_anim_primary(arg0, 2, 0, 0) != 0) {
            em_util_reset_local_rot_mtx(arg0);
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x800);
            arg0->f1F4 = 0;
            arg0->f00 |= 0x2000;
            arg0->state.b.b2++;
        }
        break;
    case 2:
        {
            s32 dy, dist, dz;
            TargetInfo *ti;
            u8 *p;
            s32 dx, dz2;
            s32 hit;

            em_util_step_anim_primary(arg0, 3, 0, 0);
            dz = -0x6270 - arg0->f30;
            dy = -0x708 - arg0->f2C;
            dist = gte_sqrt_u32(dz * dz + dy * dy);
            if (++arg0->f206 == 0x10) {
                arg0->f206 = 0;
                sndmgr_queue_actor_sfx(3, arg0);
            }
            if (dist >= 0x709) {
                if ((arg0->f2BA & 2) || arg0->f1F4 >= 0x5A) {
                    arg0->f2BA &= ~2;
                    roach_snap_to_pipe(arg0);
                    parts->f2F0 = 0;
                    parts->f468 = 0;
                    arg0->f2BA &= ~1;
                    g_roach_latch_slot_mask &= ~(1 << arg0->f2C2);
                    arg0->f00 &= ~0x2000;
                    {
                        s32 *st = &arg0->state.w;
                        *st = 0x01000000;
                    }
                    return;
                }
                arg0->f1E2 = 0;
                arg0->f30 = -0x6270 - (dz * 0x708) / dist;
                arg0->f2C = -0x708 - (dy * 0x708) / dist;
            }
            if (arg0->f1F4 < 0x5A) {
                arg0->f1F4++;
            }
            ti = &k_roach_latch_point_tbl[arg0->f2C2];
            p = g_game_state.s18000.f1CB4;
            gte_rot_matrix_yxz(&ti->rot, &mat1);
            mat1.t[0] = ti->x;
            mat1.t[1] = ti->y;
            mat1.t[2] = ti->z;
            gte_comp_matrix_asm(p + ti->idx * 0x178 + 0x38, &mat1, &mat2);
            arg0->f2BC = mat2.t[0];
            arg0->f2BE = mat2.t[1];
            arg0->f2C0 = mat2.t[2];
            dx = arg0->f28 - mat2.t[0];
            dz2 = arg0->f30 - mat2.t[2];
            hit = 0;
            if (gte_sqrt_u32(dx * dx + dz2 * dz2) < 0xC8) {
                s32 ady = arg0->f2C - arg0->f2BE;
                if (ady < 0) {
                    ady = -ady;
                }
                if (ady < 0xC8) {
                    hit = 1;
                }
            }
            if (hit != 0) {
                arg0->f2BA = (arg0->f2BA | 2) & ~8;
                g_roach_latched_count++;
                if (g_game_state.s18000.f1CEF == 0) {
                    g_game_state.s18000.f1A84 = 5;
                    g_game_state.s18000.f1A85 = 0;
                    g_game_state.s18000.f1CD0 = arg0;
                    g_game_state.s18000.f1CA4 = arg0->f224;
                    g_player_routine_sub = 0;
                    g_game_state.s18000.f1CA8 = arg0->f228;
                    if (g_roach_swarm_drain_timer >= 0xE2U) {
                        g_player_state_word = 0x03000000;
                        g_game_state.s18000.f1C72 = -1;
                        g_game_state.s18000.f1CEF = 0x80;
                        g_roach_swarm_kill_flag = 1;
                        g_game_state.s18000.f1A3C |= 0x04000000;
                    }
                }
                arg0->state.w = 0x01030000;
                arg0->f00 &= ~0x2000;
                if (g_roach_rumble_decay_timer < 0xA0U) {
                    pad_rumble_add_small(4, 0);
                    pad_rumble_add_ramp(0xC, 0x8C, 0x32, 1);
                }
            } else {
                if (!(arg0->f2BA & 2) && arg0->f1F4 < 0x5A) {
                    actor_turn_toward_xz(arg0, arg0->f2BC, arg0->f2C0, 0x40);
                    dy = arg0->f2BE - (arg0->f2C + arg0->f1E2);
                    if (dy >= 0x65) {
                        dy = 0x64;
                    }
                    if (dy < -0x64) {
                        dy = -0x64;
                    }
                    arg0->f1E2 = dy;
                } else {
                    arg0->f1E2++;
                }
                arg0->f2C += arg0->f1E2;
                if (arg0->f1E0 < 0xC8) {
                    arg0->f1E0 += arg0->f1F6++;
                }
                actor_apply_local_vel_xz(arg0, 0);
            }
        }
        break;
    }
}

void roach_latch_think(void) {

}

void roach_latch_exec(Work_u10 *arg0) {
    extern u32 actor_rand_u8(void);
    extern void em_util_step_anim_primary(Work_u10 *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u10 *);
    extern GState_u10 g_game_state;
    extern Entry14 k_roach_latch_point_tbl[];
    extern u32 g_roach_latched_count[1];
    extern s32 g_roach_swarm_drain_timer;

    Part178 *base = g_game_state.f19CB4;
    Entry14 *p = &k_roach_latch_point_tbl[arg0->f2C2];

    switch (arg0->f04.b.b2) {
    case 0:
        sndmgr_queue_actor_sfx(3, arg0);
        arg0->f00 |= 0x03000000;
        arg0->f64 = p->f08;
        arg0->f66 = p->f0A;
        arg0->f68 = p->f0C;
        arg0->f70 = base[p->f00].f38;
        arg0->f1F4 = ((u8)actor_rand_u8() >> 4) + 0x5A;
        arg0->f04.b.b2++;
    case 1:
        arg0->f28 = p->f02;
        arg0->f2C = p->f04;
        arg0->f30 = p->f06;
        em_util_step_anim_primary(arg0, 2, 0, 0);
        if (g_game_state.f1825E != 0 || g_pad_stick_dir_pressed != 0) {
            arg0->f1F4 -= 8;
        } else {
            arg0->f1F4--;
        }
        if (arg0->f1F4 < 0 && g_roach_swarm_kill_flag == 0) {
            arg0->f04.w = 0x01040000;
            if (--g_roach_latched_count[0] == 0) {
                g_game_state.f19A84 = 1;
                g_game_state.f19A85 = 0;
                g_player_routine_sub = 0;
            }
        }
        break;
    }
    if (g_roach_latched_count[0] >= 3U) {
        g_roach_swarm_drain_timer++;
    }
}

void roach_detach_fall_think(void) {

}

void roach_detach_fall_exec(RoachDetachWork *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s16 actor_atan2_xz();
    extern void em_util_reset_local_rot_mtx();
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_comp_matrix_asm();
    extern s32 sca_query_floor_ceil_y();
    extern s32 sndmgr_queue_actor_sfx();
    extern void camutil_rotate_vec_y();
    extern GlobalC76B0 g_game_state;
    extern s32 g_sca_query_ceil_y;
    extern Ovl21Tbl k_roach_latch_point_tbl[];
    extern RoachLatchMask g_roach_latch_slot_mask;

    SVECTOR_u12 sv;
    MATRIX m0;
    MATRIX m1;
    s32 pad[4];
    Parts *parts;

    parts = arg0->parts;
    sv = k_roach_detach_fall_vel;
    switch (arg0->state.b.sub) {
    case 0: {
        Ovl21Tbl *tbl = &k_roach_latch_point_tbl[arg0->latch_slot];
        u8 *p;
        s16 ang;
        arg0->flags &= 0xFEFFFFFF;
        p = g_game_state.f19CB4;
        gte_rot_matrix_yxz(tbl->f08, &m0);
        m0.t[0] = tbl->f02;
        m0.t[1] = tbl->f04;
        m0.t[2] = tbl->f06;
        gte_comp_matrix_asm(p + tbl->f00 * 0x178 + 0x38, &m0, &m1);
        arg0->pos_x.l = m1.t[0];
        arg0->pos_y = m1.t[1];
        arg0->pos_z.l = m1.t[2];
        ang = actor_atan2_xz(g_game_state.f19AAA, g_game_state.f19AB2, arg0->pos_x.s.lo, arg0->pos_z.s.lo);
        arg0->vel_x = 0x32;
        arg0->vel_z = 0;
        camutil_rotate_vec_y(ang, &arg0->vel_x, &arg0->vel_x);
        arg0->rot_x = 0;
        arg0->rot_y = 0;
        arg0->rot_z = 0;
        arg0->rot_mtx_ptr = arg0->local_mtx;
        em_util_reset_local_rot_mtx(arg0);
        arg0->fall_accel = 0;
        arg0->vel_y = 0x14;
        arg0->state.b.sub += 1;
    }
    case 1: {
        s32 diff;
        s16 flr;
        actor_apply_local_vel_xz(arg0, 0);
        arg0->fall_accel += 2;
        arg0->vel_y += arg0->fall_accel;
        arg0->pos_y += arg0->vel_y;
        diff = arg0->local_rot_z - 0xC00;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff > 0x10) {
            if (arg0->local_rot_z >= 0xC00) {
                arg0->local_rot_z += 0x10;
            } else {
                arg0->local_rot_z -= 0x10;
            }
            gte_rot_matrix_yxz(&arg0->local_rot_x, arg0->rot_mtx_ptr);
        }
        flr = sca_query_floor_ceil_y(&arg0->pos_x, 1, 0x400, 0);
        if (g_sca_query_ceil_y < flr) {
            flr = g_sca_query_ceil_y;
        }
        if (arg0->pos_y >= flr) {
            sndmgr_queue_actor_sfx(1, arg0);
            arg0->pos_y = flr;
            roach_snap_to_pipe(arg0);
            parts->f2F0 = 0;
            parts->f468 = 0;
            arg0->ai_flags &= 0xFFFE;
            g_roach_latch_slot_mask.mask &= ~(1 << arg0->latch_slot);
            arg0->state.w = 0x01000000;
        }
        break;
    }
    }
}

void roach_select_death_type(void *arg0) {
    if ((*(u16 *)((s8 *)(arg0) + (0x2BA))) & 4) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

s32 roach_die(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
        roach_spawn_hit_effect(arg0, (*(u8 *)((s8 *)(arg0) + (5))));
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        roach_select_death_type(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&k_roach_death_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void roach_event_noop(void) {

}

void roach_dead_noop(void) {

}

void roach_die_fall(Work_u17 *arg0) {
    extern s32 em_util_step_anim_primary(Work_u17 *, s32, s32, s32);
    extern void gte_rot_matrix_yxz(s16 *, void *);
    extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern U32_16 g_sca_query_ceil_y;

    Parts_u17 *parts = arg0->f234;
    s32 diff;
    s16 y;

    switch (arg0->f06) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E2 = 0x32;
        arg0->f06++;
    case 1:
        arg0->f1F4 += 2;
        arg0->f1E2 += arg0->f1F4;
        arg0->f2C += arg0->f1E2;
        diff = arg0->f1DC - 0xC00;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff >= 0x11) {
            if (arg0->f1DC < 0xC00) {
                arg0->f1DC -= 0x10;
            } else {
                arg0->f1DC += 0x10;
            }
            gte_rot_matrix_yxz(&arg0->f1D8, arg0->f70);
        }
        y = sca_query_floor_ceil_y(&arg0->f28, 1, 0x400, 0);
        if (g_sca_query_ceil_y.w < y) {
            y = g_sca_query_ceil_y.w;
        }
        if (y >= -0x1C1F && arg0->f2C >= y) {
            arg0->f2C = y;
            parts->f2F0 = 1;
            parts->f468 = 1;
            arg0->f1E2 = 0x14;
            arg0->f06++;
        }
        break;
    case 2:
        arg0->f06 += em_util_step_anim_primary(arg0, 4, 0, 0);
    case 3:
        arg0->f2C += arg0->f1E2;
        roach_snap_to_pipe(arg0);
        if (arg0->f30 == arg0->f38) {
            arg0->f06++;
        }
        break;
    case 4:
        break;
    }
}

void roach_die_stomp(void *arg0) {
    extern s32 em_util_step_anim_primary();
    extern s32 esp_spawn_basic();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 k_gte_identity_mtx;

    u16 sp10[3];
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    switch (temp_v1) {
    case 0:
        sndmgr_queue_actor_sfx(2, arg0);
        sp10[0] = (*(u16 *)((s8 *)(arg0) + (0x2A)));
        sp10[1] = (*(u16 *)((s8 *)(arg0) + (0x2E)));
        sp10[2] = (*(u16 *)((s8 *)(arg0) + (0x32)));
        (*(s32 *)((s8 *)(temp_s1) + (0x2F0))) = 1;
        (*(s32 *)((s8 *)(temp_s1) + (0x468))) = 1;
        esp_spawn_basic(0x100C00, 0, &k_gte_identity_mtx, sp10);
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
    case 1:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        em_util_step_anim_primary(arg0, 4, 0, 0);
        return;
    }
}

void roach_player_grab_update(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern S_800c76b0 g_game_state;

    s32 idx = (g_game_state.f19A88 == 0xF);
    k_roach_pl_grab_tbl[idx](arg0, arg1, arg2, arg3);
}

void roach_player_shake_default(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
        sndmgr_queue_sfx_3d(0x04000001, (unsigned char *)(arg0) + 0x28);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000000;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        return;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    }
}

void roach_player_shake_sherry(void *arg0) {
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0F000000;
        sndmgr_queue_sfx_3d(0x04000001, (unsigned char *)(arg0) + 0x28);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        return;
    }
}

void roach_snap_to_pipe(void *arg0) {
    extern s32 actor_atan2_xz();
    extern s32 gte_rcos();
    extern s32 gte_rsin();
    extern s32 gte_rot_matrix_yxz();

    s16 temp_v0;
    s32 var_v0;

    temp_v0 = actor_atan2_xz(-0x6270, -0x708, (*(s16 *)((s8 *)(arg0) + (0x32))), (*(s16 *)((s8 *)(arg0) + (0x2E))));
    (*(s16 *)((s8 *)(arg0) + (0x2B4))) = temp_v0;
    (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) (((s32) (gte_rcos(temp_v0) * 0x708) / 4096) - 0x6270);
    var_v0 = -(gte_rsin((*(s16 *)((s8 *)(arg0) + (0x2B4)))) * 0x708);
    if (var_v0 < 0) {
        var_v0 += 0xFFF;
    }
    (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) ((var_v0 >> 0xC) - 0x708);
    (*(s16 *)((s8 *)(arg0) + (0x1DA))) = 0xC00;
    (*(s16 *)((s8 *)(arg0) + (0x1DC))) = (s16) (0xC00 - (u16) (*(s16 *)((s8 *)(arg0) + (0x2B4))));
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x1D8, (*(s32 *)((s8 *)(arg0) + (0x70))));
}

u32 roach_alloc_latch_slot(void) {
    extern s32 actor_rand_u8();
    extern u32 g_roach_latch_slot_mask;

    u32 i;
    u32 r;
    u32 mask;

    for (i = 0; i < 0x20U; i++) {
        r = (u32)(actor_rand_u8() & 0xFF) >> 3;
        mask = 1U << r;
        if (!(g_roach_latch_slot_mask & mask)) {
            g_roach_latch_slot_mask |= mask;
            return r;
        }
    }
    mask = 1;
    for (r = 0; r < 0x20U; r++) {
        if (!(g_roach_latch_slot_mask & mask)) {
            g_roach_latch_slot_mask |= r;
            return r;
        }
        mask <<= 1;
    }
}

void roach_spawn_hit_effect(Obj_ovl21_80163638 *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        roach_spawn_esp(arg0, 0, 0x10, 0x1000);
        break;
    case 11:
        roach_spawn_esp(arg0, 4, 9, 0x800);
        break;
    case 13:
        roach_spawn_esp(arg0, 0, 0x10, 0x1000);
        break;
    case 14:
        arg0->f2C4 = 7;
        break;
    case 15:
        roach_spawn_esp(arg0, 0, 0x10, 0x1000);
        break;
    case 18:
        roach_spawn_esp(arg0, 0, 0x10, 0x1000);
        break;
    case 9:
    case 10:
    case 16:
    case 17:
    case 19:
        roach_spawn_esp(arg0, 5, 4, 0x1300);
        break;
    }
}

void roach_spawn_esp(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 actor_rand_u8();
    extern void esp_spawn_basic();

    s16 sp10[4];
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    re2_memset(sp10, 0, 8);
    esp_spawn_basic((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s32) (actor_rand_u8() << 0x18) >> 0x14, temp_s3 + 0x38, sp10);
}

void roach_update_part_flags(void *arg0, void *arg1) {
    extern S_800c76b0_u26 g_game_state;

    u16 rot;

    if (g_game_state.unk21962 & 8) {
        (*(s32 *)(arg1)) |= 0x4A;
    } else {
        (*(s32 *)(arg1)) = 0;
    }
    rot = (*(u16 *)((s8 *)(arg0) + (0x66)));
    (*(s16 *)((s8 *)(arg1) + (0x138))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x134))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x132))) = -0xA;
    (*(s16 *)((s8 *)(arg1) + (0x136))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x13C))) = 0;
    (*(s16 *)((s8 *)(arg1) + (0x130))) = (s16) (rot + 0x800);
}
