/* Merged Pure-C TU: ovl11/ovl11_mod_03 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        u8 pad1AAC[4];
        s32 f1AB0;
        u8 pad1AB4[0x16E];
        u8 f1C22;
        u8 pad1C23[0xCC];
        u8 f1CEF;
        u8 pad1CF0[0x4C];
        u32 *f1D3C;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 pad1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x23B];
        u8 f1CEF;
    } s18000;
} GameState_u1;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u2;
typedef struct {
    s32 f00;
    u8 pad04[0x34];
    u8 f38[0x28];
    s32 f60;
    u8 pad64[0x114];
} Part;
typedef struct {
    u8 pad00[5];
    u8 f05;
    u8 pad06[0x60];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x88];
    Part *f234;
} Work;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u5;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part_u5;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Part_u5 *f234;
} Work_u5;
typedef struct {
    s32 w[5];
} Chunk20;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x1A80 - 0x1A60];
        s32 f1A80;
        u8 pad1A84[0x20000 - 0x19A84];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 f1962;
    } s20000;
} GameState_u6;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
    } s18000;
} GameState_u8;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x1A5C];
        u32 f1A5C;
    } s18000;
    u8 pad19A60[0x65A0];
    struct {
        u8 pad[0x1962];
        u8 f1962;
    } s20000;
} GameState_u9;
typedef struct {
    u8 pad00[0x38];
    s32 f38;
} Part38;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[0x48];
    Part38 *f234;
    u8 pad238[0x7E];
    u16 f2B6;
    u8 pad2B8[0x1D];
    u8 f2D5;
    u8 f2D6;
} Work_u10;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u12;
typedef struct {
    u8 b[8];
} Chunk8;
typedef union {
    s32 w;
    struct { s16 hi, lo; } h;
} WordHalf;
typedef struct {
    u8 pad0[0x19AA8];
    WordHalf f19AA8;
    s32 f19AAC;
    WordHalf f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GlobalC76B0;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x140];
} Part_u1;
typedef struct Work_u1 {
    u32 f00;
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x88];
    Part_u1 *f234;
    u8 pad238[0x36];
    u8 f26E;
    u8 pad26F[0x47];
    u16 f2B6;
} Work_u1;
typedef struct {
    u8 pad0[0x19A80];
    u32 f19A80;
    u8 f19A84;
    u8 pad19A85[0x24B];
    Work_u1 *f19CD0;
    u8 pad19CD4[0x8];
    u8 f19CDC;
    u8 pad19CDD[0x12];
    u8 f19CEF;
    u8 pad19CF0[0x77AC];
    u16 f2149C;
} GState;

extern s32 g_player_pos;
extern u8 k_zombie_flinch_stagger_tbl[];
extern s32 k_gte_identity_mtx;
extern const Chunk8 k_zombie_spin_hit_anim_tbl;
extern s32 g_player_state_word;
extern void (*k_zombie_die_weapon_tbl[][9])(Work_u1 *, s32, s32);
extern void (*k_zombie_die_posture_tbl[])(Work_u1 *, s32, s32);

extern s32 actor_turn_toward_xz();
extern s32 actor_calc_turn_step_xz();
extern s32 actor_is_outside_yaw_cone();
extern u32 actor_rand_u8(void);
extern void gte_comp_matrix_asm(void *, void *, MATRIX *);
extern void zombie_die_blast(void *, s32, s32);
extern void zombie_die_back_fall(void *, s32, s32);
extern s32 gte_apply_matrix_sv_asm();
extern s32 skelanim_lerp_rot_matrix();
extern s32 esp_kill_by_bank_id();
extern void zombie_down_die(Work_u1 *, s32, s32);
void zombie_damage_knockback(u8 *arg0, s32 arg1, s32 arg2);
void zombie_apply_burn_fx(Work *arg0);
void zombie_apply_acid_fx(void *arg0);
void zombie_spawn_spark_fx(Work_u5 *arg0);

void zombie_damage_flinch(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 esp_spawn_basic();
    extern s32 gte_mtx_mul_inplace();
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_mul_matrix_asm();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState g_game_state;

    SVECTOR sp10;
    MATRIX sp18;
    s32 pad[4];
    u32 dist = *(u32 *)(arg0 + 0x28C);
    u8 *p;

    if (*(u8 *)(arg0 + 0x2BE) == 1) {
        zombie_damage_knockback(arg0, arg1, arg2);
        return;
    }
    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 saved;
        s32 off;
        u8 v;
        if (*(u8 *)(arg0 + 0x2B4) != *(u8 *)(arg0 + 0x1E8)) {
            *(s32 *)(arg0 + 0x1E8) = (*(u8 *)(arg0 + 0x2B4) << 24) + 0xF00;
        }
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            sndmgr_queue_actor_sfx(!(actor_rand_u8() & 1) ? 0xC : 0xB, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        *(s8 *)(arg0 + 0x207) = 0x18;
        if (*(u8 *)(arg0 + 5) == 0x10) {
            if (!(*(u16 *)(arg0 + 0x1AA) & 0x80) && *(u8 *)(arg0 + 0x2D6) >= 9U) {
                zombie_apply_burn_fx(arg0);
                *(u16 *)(arg0 + 0x2B6) |= 0x800;
            }
            *(s8 *)(arg0 + 0x207) = 2;
            *(u8 *)(arg0 + 0x2D6) += 1;
        }
        saved = *(u8 *)(arg0 + 0x1E9);
        *(u8 *)(arg0 + 0x1E9) = 0;
        actor_extract_anim_root_delta(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        off = 0;
        *(u8 *)(arg0 + 0x1E9) = saved;
        actor_extract_anim_root_delta(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        *(u8 *)(arg0 + 6) = 1;
        *(s16 *)(arg0 + 0x1F6) = 1;
        *(s16 *)(arg0 + 0x1F4) = 0;
        v = *(u8 *)(arg0 + 0x2BF) - k_zombie_flinch_stagger_tbl[*(u8 *)(arg0 + 5) - 1];
        *(u8 *)(arg0 + 0x2BF) = v;
        if (!(*(u16 *)(arg0 + 0x1AA) & 0x40) && (s8)v <= 0 && *(s16 *)(arg0 + 0x1F2) >= 0x51) {
            *(u8 *)(arg0 + 0x2BF) = (actor_rand_u8() & 0xF) + 0x10;
        }
        if (*(u16 *)(arg0 + 0x26C) & 0x20) {
            *(s16 *)(arg0 + 0x1F6) = -1;
            off = 0x800;
        }
        if (*(u8 *)(arg0 + 5) != 0x10) {
            if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) != 0) {
                p = *(u8 **)(arg0 + 0x234) + 0xBC0;
                sp10.vx = *(u16 *)(p + 0x1E) - (*(s16 *)(arg0 + 0x1F6) * 0x64);
                sp10.vy = *(u16 *)(p + 0x22) + 0x12C;
                sp10.vz = *(u16 *)(p + 0x26);
                p = *(u8 **)(arg0 + 0x234);
                esp_spawn_basic(0x17D0, (s16)(*(u16 *)(arg0 + 0x66) - off), p + 0x38, &sp10);
            } else {
                u8 *p2 = *(u8 **)(arg0 + 0x234);
                sp10.vx = 0;
                sp10.vy = 0x320;
                sp10.vz = 0;
                esp_spawn_basic(0x17D0, (s16)(*(u16 *)(arg0 + 0x66) - off), p2 + 0x1B0, &sp10);
            }
        }
        actor_turn_toward_xz(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x10);
        if (*(u8 *)(arg0 + 5) == 0xE) {
            zombie_spawn_spark_fx(arg0);
        }
    }
    case 1:
        actor_turn_toward_xz(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x10);
        actor_extract_anim_root_delta(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        *(s16 *)(arg0 + 0x1E0) >>= 1;
        *(s16 *)(arg0 + 0x1E4) >>= 1;
        skelanim_step_euler_keyframe(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        p = *(u8 **)(arg0 + 0x234);
        sp10.vx = 0;
        sp10.vy = 0;
        sp10.vz = -(*(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207) * 8) * *(s16 *)(arg0 + 0x1F6);
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mul_matrix_asm(p + 8, &sp18);
        sp10.vx = 0;
        sp10.vy = 0;
        {
            s32 k = *(s16 *)(arg0 + 0x1F6) * 8;
            sp10.vz = (*(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207)) * k;
        }
        p += 0x178;
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mtx_mul_inplace(&sp18, p + 8);
        if ((*(s16 *)(arg0 + 0x1F4))++ >= 3) {
            *(u8 *)(arg0 + 6) = 2;
            *(s16 *)(arg0 + 0x1F4) = 0x10;
            if (*(u8 *)(arg0 + 5) == 0xE) {
                zombie_spawn_spark_fx(arg0);
            }
        }
        break;
    case 2:
        actor_turn_toward_xz(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x10);
        actor_extract_anim_root_delta(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        skelanim_step_euler_keyframe(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        p = *(u8 **)(arg0 + 0x234);
        sp10.vx = 0;
        sp10.vy = 0;
        sp10.vz = -(*(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207)) * *(s16 *)(arg0 + 0x1F6);
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mul_matrix_asm(p + 8, &sp18);
        sp10.vx = 0;
        sp10.vy = 0;
        sp10.vz = *(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207) * *(s16 *)(arg0 + 0x1F6);
        p += 0x178;
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mtx_mul_inplace(&sp18, p + 8);
        *(s16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x1F4) == -1) {
            *(u8 *)(arg0 + 6) = 3;
        }
        if (dist < 0x514U && !(g_game_state.s18000.f1CEF & 0x80) && *(u8 *)(arg0 + 0x1A2) == g_game_state.s18000.f1C22 && !(*g_game_state.s18000.f1D3C & 1)) {
            if (!(*(u16 *)(arg0 + 0x2B6) & 0x20) && actor_is_outside_yaw_cone(arg0 + 0x28, &g_player_pos, (s16)(*(u16 *)(arg0 + 0x66) + 0x100), 0x120) == 0) {
                *(s32 *)(arg0 + 4) = 0x01030000;
            }
            if (!(*(u16 *)(arg0 + 0x2B6) & 0x40) && actor_is_outside_yaw_cone(arg0 + 0x28, &g_player_pos, (s16)(*(u16 *)(arg0 + 0x66) - 0x100), 0x120) == 0) {
                *(s32 *)(arg0 + 4) = 0x01030000;
            }
        }
        break;
    case 3: {
        s32 flag1, flag2;
        if (*(u8 *)(arg0 + 5) == 0xE) {
            zombie_spawn_spark_fx(arg0);
        }
        flag1 = 0;
        if (actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x200) == 0 && *(u32 *)(arg0 + 0x28C) < 0xFA0U && !(g_game_state.s18000.f1CEF & 0x80)) {
            u32 r = actor_rand_u8() & 0xF;
            flag1 = (r == 0);
        }
        if (flag1 != 0) {
            *(s32 *)(arg0 + 4) = 0x010B0000;
            return;
        }
        flag2 = 0;
        if (actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x400) != 0) {
            flag2 = actor_rand_u8() & 1;
        }
        if (flag2 != 0) {
            *(s32 *)(arg0 + 4) = 0x010C0000;
            return;
        }
        if (actor_rand_u8() & 1) {
            *(s32 *)(arg0 + 4) = 0x01020000;
            return;
        }
        *(s32 *)(arg0 + 4) = 0x01010000;
        if (*(u8 *)(arg0 + 0x2B4) == *(u8 *)(arg0 + 0x1E8)) {
            *(s32 *)(arg0 + 4) = 0x01010100;
            *(s8 *)(arg0 + 0x207) = (actor_rand_u8() & 0xF) * 2;
            *(s16 *)(arg0 + 0x1F4) = 0x1E;
            *(s8 *)(arg0 + 0x206) = (actor_rand_u8() & 0x1F) + 0x1E;
            *(s16 *)(arg0 + 0x1F6) = (actor_rand_u8() & 0xFF) + 0x12C;
            break;
        }
        return;
    }
    }
    if (*(u8 *)(arg0 + 0x2B4) == *(u8 *)(arg0 + 0x1E8)) {
        actor_apply_local_vel_xz(arg0, 0);
    }
}

void zombie_damage_knockback(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 esp_spawn_basic();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState_u1 g_game_state;

    s16 sp10[2] = { -450, 0 };
    SVECTOR sp18;
    u8 *p;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u32 flg;
        s32 off;
        *(s16 *)(arg0 + 0x1F6) = 0xA;
        *(u8 *)(arg0 + 6) = 1;
        flg = *(u16 *)(arg0 + 0x26C) & 0x20;
        {
            s32 d = (flg != 0);
            *(s32 *)(arg0 + 0x1E8) = ((4 - d) << 24) + 0x300;
        }
        *(s16 *)(arg0 + 0x1E0) = sp10[(*(u16 *)(arg0 + 0x26C) >> 5) & 1];
        *(s16 *)(arg0 + 0x1E4) = 0;
        actor_apply_local_vel_xz(arg0, 0);
        actor_turn_toward_xz(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x10);
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        off = 0;
        *(s8 *)(arg0 + 0x206) = 1;
        if (*(u16 *)(arg0 + 0x26C) & 0x20) {
            off = 0x800;
            *(s8 *)(arg0 + 0x206) = -1;
        }
        if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) != 0) {
            p = *(u8 **)(arg0 + 0x234) + 0xBC0;
            sp18.vx = *(u16 *)(p + 0x1E) - *(s8 *)(arg0 + 0x206) * 0x64;
            sp18.vy = *(u16 *)(p + 0x22) + 0x12C;
            sp18.vz = *(u16 *)(p + 0x26);
            p = *(u8 **)(arg0 + 0x234);
            esp_spawn_basic(0x17D0, (s16)(*(u16 *)(arg0 + 0x66) - off), p + 0x38, &sp18);
        } else {
            u8 *q = *(u8 **)(arg0 + 0x234);
            sp18.vx = 0;
            sp18.vy = 0x320;
            sp18.vz = 0;
            esp_spawn_basic(0x17D0, (s16)(*(u16 *)(arg0 + 0x66) - off), q + 0x1B0, &sp18);
            *(s8 *)(arg0 + 0x206) = 0;
        }
        if (*(u8 *)(arg0 + 5) == 0xA && !(*(u16 *)(arg0 + 0x1AA) & 0x80)) {
            zombie_apply_burn_fx(arg0);
            *(u16 *)(arg0 + 0x2B6) |= 0x800;
        }
        if (*(u8 *)(arg0 + 5) == 0xB) {
            if (!(*(u16 *)(arg0 + 0x2B6) & 0x1000) && !(actor_rand_u8() & 1)) {
                s32 bit = ((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 1;
                *(u16 *)(arg0 + 0x2B6) |= 0x20;
                if (bit != 0) {
                    *(u16 *)(arg0 + 0x2B6) = (*(u16 *)(arg0 + 0x2B6) & 0xFFDF) | 0x40;
                }
                p = *(u8 **)(arg0 + 0x234) + (bit * 0x468 + 0xEB0);
                *(s16 *)(p + 0x130) = 0;
                *(s16 *)(p + 0x132) = 0;
                *(s16 *)(p + 0x136) = -0x7FCE;
                *(s8 *)(p + 0x134) = 5;
                *(s8 *)(p + 0x135) = 5;
                *(s32 *)(p + 0x60) = 0x304040;
                *(u32 *)p |= 0x10;
                esp_spawn_basic(0x040F0BB8, *(s16 *)(arg0 + 0x66), p + 0x38, 0);
                p += 0x178;
                *(s16 *)(p + 0x130) = 0;
                *(s16 *)(p + 0x132) = 0;
                *(s16 *)(p + 0x136) = -0x7FCE;
                *(s8 *)(p + 0x134) = 5;
                *(s8 *)(p + 0x135) = 5;
                *(s32 *)(p + 0x60) = 0x304040;
                *(u32 *)p |= 0x10;
                esp_spawn_basic(0x040F07D0, *(s16 *)(arg0 + 0x66), p + 0x38, 0);
            }
            zombie_apply_acid_fx(arg0);
        }
    }
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        actor_apply_local_vel_xz(arg0, 0);
        if (*(s16 *)(arg0 + 0x1F6) != 0 && *(s8 *)(arg0 + 0x206) != 0) {
            if (!(*(u16 *)(arg0 + 0x1F6) & 1)) {
                p = *(u8 **)(arg0 + 0x234);
                if (*(u8 *)(arg0 + 0x2BE) == 0) {
                    s32 r1 = actor_rand_u8();
                    s32 r2 = actor_rand_u8();
                    esp_spawn_basic(0x1F40, (s16)((*(u16 *)(arg0 + 0x66) + (r1 & 0xFF) * 0x10) - (r2 & 0xFF) * 0x10), p + 0x38, arg0 + 0x1E0);
                } else {
                    s32 r1, r2;
                    *(u16 *)(arg0 + 0x1E2) -= 0x1F4;
                    r1 = actor_rand_u8();
                    r2 = actor_rand_u8();
                    esp_spawn_basic(0x13E8, (s16)((*(u16 *)(arg0 + 0x66) + (r1 & 0xFF) * 0x10) - (r2 & 0xFF) * 0x10), p + 0x38, arg0 + 0x1E0);
                }
            }
            *(s16 *)(arg0 + 0x1F6) -= 1;
        }
        break;
    case 2: {
        s32 f1;
        *(s32 *)(arg0 + 4) = 0x01010000;
        if (*(s8 *)(arg0 + 0x2BF) <= 0) {
            *(s8 *)(arg0 + 0x2BF) = (actor_rand_u8() & 0x10) + 0xF;
            *(u8 *)(arg0 + 0x2BE) = 0;
        }
        f1 = 0;
        if (actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x200) == 0 &&
            *(u32 *)(arg0 + 0x28C) < 0xFA0U &&
            !(g_game_state.s18000.f1CEF & 0x80)) {
            u32 r = actor_rand_u8() & 3;
            f1 = (r == 0);
        }
        if (f1 != 0) {
            *(s32 *)(arg0 + 4) = 0x010B0000;
        } else {
            s32 f2 = 0;
            if (*(u32 *)(arg0 + 0x28C) < 0xBB8U &&
                actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x384) != 0) {
                f2 = actor_rand_u8() & 1;
            }
            if (f2 != 0) {
                *(s32 *)(arg0 + 4) = 0x010C0000;
            } else if (actor_rand_u8() & 1) {
                *(s32 *)(arg0 + 4) = 0x01020000;
            }
        }
        break;
    }
    }
}

void zombie_apply_burn_fx(Work *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u2 *);

    SVECTOR_u2 sv;
    Part *p;

    arg0->f1AA |= 0x80;
    sv.vx = 0;
    sv.vy = 0xC8;
    sv.vz = 0;
    p = arg0->f234;
    if (actor_rand_u8() & 1) {
        esp_spawn_basic(0x05032710, arg0->f66, p->f38, &sv);
        if (arg0->f234[8].f00 & 1) {
            esp_spawn_basic(0x05031388, arg0->f66, arg0->f234[8].f38, NULL);
        }
        if (arg0->f234[3].f00 & 1) {
            esp_spawn_basic(0x050313E8, arg0->f66, arg0->f234[3].f38, &sv);
        }
    } else {
        esp_spawn_basic(0x05032710, arg0->f66, p->f38, NULL);
        if (arg0->f234[3].f00 & 1) {
            esp_spawn_basic(0x05031388, arg0->f66, arg0->f234[3].f38, &sv);
        }
        {
            Part *q = arg0->f234;
            sv.vy = -0xC8;
            if (q[6].f00 & 1) {
                esp_spawn_basic(0x050313E8, arg0->f66, q[6].f38, &sv);
            }
        }
    }
    if (arg0->f05 != 0x10) {
        p = arg0->f234;
        p[0].f60 = 0x404040;
        arg0->f234[1].f60 = 0x484848;
        arg0->f234[2].f60 = 0x707070;
        arg0->f234[5].f60 = 0x707070;
        arg0->f234[8].f60 = 0x505050;
        arg0->f234[9].f60 = 0x505050;
        arg0->f234[10].f60 = 0x484848;
        arg0->f234[11].f60 = 0x404040;
        arg0->f234[12].f60 = 0x505050;
        arg0->f234[13].f60 = 0x404040;
        arg0->f234[14].f60 = 0x404040;
    }
}

void zombie_apply_acid_fx(void *arg0) {
    extern s32 esp_spawn_basic();

    u8 pad[4];
    u8 *p;
    (void)pad;
    (*(u16 *)((s8 *)(arg0) + (0x2B6))) |= 0x1800;
    p = *(u8 **)((s8 *)(arg0) + (0x234));
    (*(s32 *)(p + 0x60)) = 0x304040;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x1D8))) = 0x304040;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x350))) = 0x405050;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x7B8))) = 0x405050;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0xC20))) = 0x304040;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0xD98))) = 0x506060;
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x1200))) = 0x506060;
    esp_spawn_basic(0x040F1770, (*(s16 *)((s8 *)(arg0) + (0x66))), (u8 *)(*(s32 **)((s8 *)(arg0) + (0x234))) + 0x38, 0);
    p = *(u8 **)((s8 *)(arg0) + (0x234));
    if ((*(s32 *)(p + 0x11A0)) & 1) {
        esp_spawn_basic(0x040F0FA0, (*(s16 *)((s8 *)(arg0) + (0x66))), p + 0x11D8, 0);
    }
    if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x468))) & 1) {
        esp_spawn_basic(0x040F0FA0, (*(s16 *)((s8 *)(arg0) + (0x66))), (u8 *)(*(s32 **)((s8 *)(arg0) + (0x234))) + 0x4A0, 0);
    }
}

void zombie_apply_char_fx(void *arg0) {
    extern void esp_spawn_basic();

    SVECTOR sv;
    u8 *p0;
    u8 *p;

    sv.vx = 0;
    sv.vy = 0xC8;
    sv.vz = 0;
    p0 = *(u8 **)((u8 *)arg0 + 0x234);
    esp_spawn_basic(0x05032710, *(s16 *)((u8 *)arg0 + 0x66), p0 + 0x38, &sv);
    p = *(u8 **)((u8 *)arg0 + 0x234);
    if (*(s32 *)(p + 0x468) & 1) {
        esp_spawn_basic(0x050313E8, *(s16 *)((u8 *)arg0 + 0x66), p + 0x4A0, &sv);
    }
    p0 = *(u8 **)((u8 *)arg0 + 0x234);
    *(s32 *)(p0 + 0x60) = 0x404040;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x1D8) = 0x484848;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x350) = 0x707070;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x7B8) = 0x707070;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0xD98) = 0x505050;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0xF10) = 0x484848;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x1088) = 0x404040;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x1200) = 0x505050;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x1378) = 0x404040;
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x234) + 0x14F0) = 0x404040;
}

void zombie_spawn_spark_fx(Work_u5 *arg0) {
    extern void esp_spawn_basic(u32, s16, void *, SVECTOR_u5 *);

    SVECTOR_u5 sp10;
    Part_u5 *p;

    p = arg0->f234;
    sp10.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, &p[0].f38, &sp10);

    p = arg0->f234;
    sp10.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1000) | 0x06000000, arg0->f66, &p[0].f38, &sp10);

    p = arg0->f234;
    sp10.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1000) | 0x06000000, arg0->f66, &p[0].f38, &sp10);

    p = arg0->f234;
    sp10.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0xC18) | 0x06000000, arg0->f66, &p[0].f38, &sp10);

    p = arg0->f234;
    esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) | 0x040C1000, arg0->f66, &p[0].f38, NULL);

    {
        Part_u5 *p2;
        p2 = arg0->f234;
        esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0xC18) | 0x06000000, arg0->f66, &p2[9].f38, &sp10);

        p2 = arg0->f234;
        esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0xC18) | 0x06000000, arg0->f66, &p2[3].f38, &sp10);
    }
}

void zombie_damage_bisect(u8 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern void actor_set_defeated_flag(void *);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void gte_mtx_mul_inplace(MATRIX *, void *);
    extern void gte_rot_matrix_yxz(void *, MATRIX *);
    extern void gte_mtx_transpose(MATRIX *, MATRIX *);
    extern void gte_mul_matrix_asm(void *, MATRIX *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState_u6 g_game_state;

    s16 spd[2] = { -0xFA, 0x64 };
    s32 pad[2];
    MATRIX m1;
    MATRIX m2;
    u8 *p;
    s32 cnt;

    if (*(u8 *)(arg0 + 0x2CD) == 1) {
        zombie_die_back_fall(arg0, arg1, arg2);
        return;
    }
    if (*(u8 *)(arg0 + 0x2CD) == 2) {
        zombie_die_blast(arg0, arg1, arg2);
        return;
    }

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        if (g_game_state.s18000.f1A80 < 0) {
            *(u8 *)(arg0 + 0x2CD) = 2;
            zombie_die_blast(arg0, arg1, arg2);
            return;
        }
        if (*(s16 *)(arg0 + 0x1A8) != 0) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            zombie_die_back_fall(arg0, arg1, arg2);
            return;
        }
        if (g_game_state.s18000.f1A5C & 0x10000000) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            zombie_die_back_fall(arg0, arg1, arg2);
            return;
        }
        if (!(g_game_state.s20000.f1962 & 8)) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            zombie_die_back_fall(arg0, arg1, arg2);
            return;
        }
        if ((actor_rand_u8() & 3) && *(u8 *)(arg0 + 4) == 3) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            zombie_die_back_fall(arg0, arg1, arg2);
            return;
        }
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x1D8) = 0;
        *(u16 *)(arg0 + 0x1DA) = 0;
        *(u16 *)(arg0 + 0x1DC) = 0;
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(s8 *)(arg0 + 0x207) = 0;
        { s32 f = *(u16 *)(arg0 + 0x26C) & 0x20; f = (f > 0); *(s32 *)(arg0 + 0x1E8) = ((4 - f) << 24) + 0x300; }
        *(s16 *)(arg0 + 0x1E0) = spd[(*(u16 *)(arg0 + 0x26C) >> 5) & 1];
        *(s16 *)(arg0 + 0x1E4) = 0;
        actor_apply_local_vel_xz(arg0, 0);
        p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(p + 0x130) = 0x40;
        *(s32 *)(p + 0x134) = 0x101030;
        *(u32 *)(p) |= 0x80;
        esp_spawn_basic(0x1770, (actor_rand_u8() & 0xFF) * 0x10, p + 0x38, NULL);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) + 0x7D0) * 2) | 0x08000000, (actor_rand_u8() & 0xFF) * 0x10, p + 0x38, NULL);
        cnt = (actor_rand_u8() & 3) + 2;
        do {
            cnt--;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) + 0xC00) | 0x09020000, (actor_rand_u8() & 0xFF) * 0x10, p + 0x38, NULL);
        } while (cnt != 0);
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        sndmgr_queue_actor_sfx(9, arg0);
        *(u16 *)(arg0 + 0x2CE) = *(u16 *)(arg0 + 0x25E);
        actor_set_defeated_flag(arg0);
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        /* fallthrough */
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        actor_apply_local_vel_xz(arg0, 0);
        if (*(u8 *)(arg0 + 6) == 2) {
            p = *(u8 **)(arg0 + 0x234);
            gte_rot_matrix_yxz(arg0 + 0x1D8, &m1);
            gte_mul_matrix_asm(p + 8, &m1);
            p += 0x178;
            gte_mtx_transpose(&m1, &m2);
            gte_mtx_mul_inplace(&m2, p + 8);
        }
        if (*(u8 *)(arg0 + 0x1E9) != 0 && !(*(u8 *)(arg0 + 0x1E9) & 3)) {
            p = *(u8 **)(arg0 + 0x234);
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x1770, (actor_rand_u8() & 0xFF) * 0x10, p + 0x38, arg0 + 0x1E0);
        }
        break;
    case 2:
        p = *(u8 **)(arg0 + 0x234);
        *(u16 *)(arg0 + 0x2B6) &= 0xFFFB;
        *(u8 *)(arg0 + 0x26F) &= 0x7F;
        *(s16 *)(p + 0x2A) = -0xC8;
        *(s16 *)(p + 0x58) = 0;
        *(s16 *)(p + 0x5A) = 0;
        *(s16 *)(p + 0x5C) = 0x400;
        *(s32 *)(arg0 + 0x2C) = *(s16 *)(arg0 + 0x2CE);
        *(u16 *)(arg0 + 0x2B6) |= 1;
        if (*(u8 *)(arg0 + 4) == 3) {
            *(s16 *)(arg0 + 0x1F2) = 0xA;
        }
        *(s16 *)(arg0 + 0x1AA) = 0x2001;
        *(s16 *)(arg0 + 0x136) = 0xC8;
        *(s16 *)(arg0 + 0x138) = 0xC8;
        *(s16 *)(arg0 + 0x12C) = 0xC8;
        *(s16 *)(arg0 + 0x12E) = 0xC8;
        *(s16 *)(arg0 + 0x134) = -0x15E;
        *(s16 *)(arg0 + 0x13A) = 0x15E;
        *(u32 *)(arg0 + 4) = 0x01000000;
        *(u32 *)(arg0) = (*(u32 *)(arg0) & 0xF3FFFFFF) | 0x04000000;
        *(s32 *)(arg0 + 0x1E8) = 0x05000F00;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        return;
    }

    if (*(u8 *)(arg0 + 6) < 2) {
        p = *(u8 **)(arg0 + 0x234);
        if (*(u8 *)(arg0 + 0x1E9) < 0xA) {
            *(u16 *)(arg0 + 0x1DA) = 0;
            *(u16 *)(arg0 + 0x1D8) -= *(s8 *)(arg0 + 0x207) * 0x10;
            *(u16 *)(arg0 + 0x1DC) += *(s8 *)(arg0 + 0x207) * 0x18;
            (*(s8 *)(arg0 + 0x207))++;
        }
        if (*(u8 *)(arg0 + 0x1E9) >= 0xB && *(u8 *)(arg0 + 0x1E9) < 0x1E) {
            *(u16 *)(arg0 + 0x1D8) += *(s8 *)(arg0 + 0x207) * 8;
            *(u16 *)(arg0 + 0x1DA) -= *(s16 *)(arg0 + 0x1F4) * 2;
            *(u16 *)(arg0 + 0x1DC) -= *(s8 *)(arg0 + 0x207) * 2;
            (*(s8 *)(arg0 + 0x207))--;
            (*(s16 *)(arg0 + 0x1F4))++;
        }
        if (*(u8 *)(arg0 + 0x1E9) >= 0x1F && *(u8 *)(arg0 + 0x1E9) < 0x32) {
            *(u16 *)(arg0 + 0x1D8) -= *(s8 *)(arg0 + 0x207) * 4;
            *(u16 *)(arg0 + 0x1DA) += *(s16 *)(arg0 + 0x1F4) * 2;
            *(u16 *)(arg0 + 0x1DC) -= *(s8 *)(arg0 + 0x207) * 2;
            (*(s8 *)(arg0 + 0x207))++;
            (*(s16 *)(arg0 + 0x1F4))--;
        }
        {
            gte_rot_matrix_yxz(arg0 + 0x1D8, &m1);
            gte_mul_matrix_asm(p + 8, &m1);
            p += 0x178;
            gte_mtx_transpose(&m1, &m2);
            gte_mtx_mul_inplace(&m2, p + 8);
        }
    }
    if (*(u8 *)(arg0 + 0x1E9) == 0x14 && *(u8 *)(arg0 + 6) == 1) {
        u8 *q = *(u8 **)(arg0 + 0x234);
        *(void **)(q + 0x1DC) = arg0 + 0x1B8;
        *(Chunk32 *)(arg0 + 0x1B8) = *(Chunk32 *)(q + 0x38);
        *(s16 *)(arg0 + 0x1F6) = 0xA;
        *(s8 *)(arg0 + 0x206) = 2;
        *(s32 *)(arg0 + 0x1CC) = *(s32 *)(arg0 + 0x28);
        *(s32 *)(arg0 + 0x1D4) = *(s32 *)(arg0 + 0x30);
        {
            u8 *r = *(u8 **)(arg0 + 0x234);
            esp_spawn_basic(0x31000, (actor_rand_u8() & 0xFF) * 0x10, r + 0x1B0, NULL);
        }
        sndmgr_queue_actor_sfx(9, arg0);
    }
    if (*(u8 *)(arg0 + 0x1E9) >= 0x14 && *(u8 *)(arg0 + 6) == 1) {
        p = *(u8 **)(arg0 + 0x234);
        *(u32 *)(p + 0x178) |= 0x9000;
        *(u32 *)(p + 0x2F0) |= 0x9000;
        *(u32 *)(p + 0x468) |= 0x9000;
        *(u32 *)(p + 0x5E0) |= 0x9000;
        *(u32 *)(p + 0x758) |= 0x9000;
        *(u32 *)(p + 0x8D0) |= 0x9000;
        *(u32 *)(p + 0xA48) |= 0x9000;
        gte_rot_matrix_yxz(arg0 + 0x64, (MATRIX *)(arg0 + 0x14));
        gte_comp_matrix_asm(arg0 + 0x14, p + 8, &m1);
        *(s32 *)(arg0 + 0x1B8) = ((s32 *)&m1)[0];
        *(s32 *)(arg0 + 0x1BC) = ((s32 *)&m1)[1];
        *(s32 *)(arg0 + 0x1C0) = ((s32 *)&m1)[2];
        *(s32 *)(arg0 + 0x1C4) = ((s32 *)&m1)[3];
        *(s32 *)(arg0 + 0x1C8) = ((s32 *)&m1)[4];
        *(s32 *)(arg0 + 0x1D0) = *(s32 *)(p + 0x20) + *(s16 *)(arg0 + 0x2CE);
        if (*(s8 *)(arg0 + 0x206) != 0) {
            *(s32 *)(arg0 + 0x2C) += *(s16 *)(arg0 + 0x1F6);
            *(s16 *)(arg0 + 0x1F6) += 5;
            if (*(u8 *)(arg0 + 0x1E9) >= 0x23) {
                *(s16 *)(arg0 + 0x1F6) += 0x32;
            }
        }
        {
            s32 y0 = *(s16 *)(arg0 + 0x2CE) - 0xC8;
            if (y0 - *(s32 *)(p + 0x20) < *(s32 *)(arg0 + 0x2C) && *(s8 *)(arg0 + 0x206) != 0) {
                s32 y1;
                *(s16 *)(arg0 + 0x1F6) = -(*(s16 *)(arg0 + 0x1F6) >> 3);
                y1 = *(s16 *)(arg0 + 0x2CE) - 0x12C;
                *(s32 *)(arg0 + 0x2C) = y1 - *(s32 *)(p + 0x20);
                (*(s8 *)(arg0 + 0x206))--;
                sndmgr_queue_actor_sfx(4, arg0);
            }
        }
    }
}

static inline s32 is_nz(u32 v) { return v != 0; }

void zombie_damage_stagger(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    s16 unused[2] = { -450, 250 };
    s32 pad[2];
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = ((4 - is_nz(*(u16 *)((s8 *)arg0 + 0x26C) & 0x20)) << 0x18) + 0x300;
        *(s16 *)((s8 *)arg0 + 0x1F6) = 0xA;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        actor_apply_local_vel_xz(arg0, 0);
        return;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        return;
    }
}

void zombie_damage_wall_slam(u8 *arg0) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern s32 esp_spawn_basic();
    extern void gte_rot_matrix_yxz(void *, void *);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState_u8 g_game_state;

    MATRIX sp10;
    SVECTOR sp30;
    u8 *p;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        s32 ang;
        p = *(u8 **)(arg0 + 0x29C);
        *(u8 *)(arg0 + 0x206) = *(u8 *)(p + 0x131);
        if (*(u8 *)(p + 0x131) == 3 || *(u8 *)(p + 0x131) == 6) {
            *(u8 *)(arg0 + 0x26E) = 3;
            return;
        }
        *(u16 *)(arg0 + 0x1F4) = *(u16 *)(p + 0x132);
        p = *(u8 **)(arg0 + 0x234);
        *(u8 *)(arg0 + 6) = 1;
        *(s32 *)(arg0 + 0x1E8) = (*(u8 *)(arg0 + 0x2B4) << 24) + 0xF00;
        *(u32 *)p &= ~0x40;
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        *(s16 *)(arg0 + 0x1E0) = 0x12C;
        *(s8 *)(arg0 + 0x207) = 0x32;
        *(s16 *)(arg0 + 0x1E2) = 0;
        *(s16 *)(arg0 + 0x1E4) = 0;
        *(s16 *)(arg0 + 0x1F6) = 0;
        ang = actor_atan2_xz(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), (s16)g_game_state.s18000.f1AA8, (s16)g_game_state.s18000.f1AB0);
        p = *(u8 **)(arg0 + 0x234) + *(s8 *)(arg0 + 0x206) * 0x178;
        esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x1770, (s16)ang, p + 0x38, 0);
    }
    case 1:
        sp30.vx = 0;
        sp30.vy = *(u16 *)(arg0 + 0x1F4);
        sp30.vz = 0;
        gte_rot_matrix_yxz(&sp30, &sp10);
        gte_apply_matrix_sv_asm(&sp10, arg0 + 0x1E0, &sp30);
        skelanim_step_euler_keyframe(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        *(s32 *)(arg0 + 0x28) += sp30.vx;
        *(s32 *)(arg0 + 0x30) += sp30.vz;
        *(s16 *)(arg0 + 0x1E0) -= *(s16 *)(arg0 + 0x1F6);
        *(s16 *)(arg0 + 0x1F6) += *(s8 *)(arg0 + 0x207);
        if (*(s16 *)(arg0 + 0x1E0) < 0) {
            *(u8 *)(arg0 + 6) = 6;
        }
        break;
    case 2:
        p = *(u8 **)(arg0 + 0x234);
        *(u8 *)(arg0 + 6) = 3;
        *(u8 *)(arg0 + 0x207) = (actor_rand_u8() & 0x3F) + 0x1E;
        *(u16 *)(arg0 + 0x1F6) = *(u16 *)(p + 0x22);
        *(s16 *)(arg0 + 0x1F4) = 0x1000;
    case 3:
        *(s8 *)(arg0 + 0x207) -= 1;
        if (*(s8 *)(arg0 + 0x207) == -1) {
            *(u8 *)(arg0 + 6) = 4;
        }
        skelanim_step_euler_keyframe(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        p = *(u8 **)(arg0 + 0x234);
        sp10 = *(MATRIX *)(p + 8);
        skelanim_lerp_rot_matrix(&k_gte_identity_mtx, &sp10, p + 8, *(s16 *)(arg0 + 0x1F4));
        *(s32 *)(p + 0x20) = *(s16 *)(arg0 + 0x1F6);
        if (*(s16 *)(arg0 + 0x1F4) >= 0x401) {
            *(s16 *)(arg0 + 0x1F4) -= 0x200;
        }
        break;
    case 4:
        *(u8 *)(arg0 + 6) = 5;
        *(u8 *)(arg0 + 0x207) = 0x14;
    case 5:
        *(s8 *)(arg0 + 0x207) -= 1;
        if (*(s8 *)(arg0 + 0x207) == -1) {
            *(u8 *)(arg0 + 6) = 6;
        }
        skelanim_step_euler_keyframe(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        p = *(u8 **)(arg0 + 0x234);
        sp10 = *(MATRIX *)(p + 8);
        skelanim_lerp_rot_matrix(&k_gte_identity_mtx, &sp10, p + 8, *(s16 *)(arg0 + 0x1F4));
        *(s32 *)(p + 0x20) = *(s16 *)(arg0 + 0x1F6);
        *(s16 *)(arg0 + 0x1F4) += 0x99;
        break;
    case 6:
        p = *(u8 **)(arg0 + 0x234);
        *(u32 *)p &= ~0x40;
        *(s32 *)(arg0 + 4) = 0x01010000;
        if (actor_rand_u8() & 1) {
            *(s32 *)(arg0 + 4) = 0x01020000;
        }
        break;
    }
}

void zombie_damage_headshot(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_set_defeated_flag();
    extern s32 esp_spawn_basic();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState_u9 g_game_state;

    s16 sp10[2] = { -450, 250 };
    SVECTOR sp18;
    u8 *q;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x01000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        *(s8 *)(arg0 + 0x1E9) = actor_rand_u8() & 7;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) = 1;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        if (*(u8 *)(arg0 + 5) != 0xC) {
            if ((*(s8 *)(arg0 + 0x207) = actor_rand_u8() & 1) != 0) {
                {
                    u8 *p = *(u8 **)(arg0 + 0x234);
                    u32 flg = *(u32 *)(p + 0x468);
                    u16 rot;
                    q = p + 0x468;
                    if (g_game_state.s20000.f1962 & 8) {
                        flg |= 0x4A;
                    }
                    *(u32 *)(p + 0x468) = flg;
                    rot = *(u16 *)(arg0 + 0x66);
                    *(s16 *)(q + 0x138) = 0;
                    *(s16 *)(q + 0x134) = 0;
                    *(s16 *)(q + 0x132) = -0xA;
                    *(s16 *)(q + 0x136) = 0;
                    *(s16 *)(q + 0x13C) = 0;
                    *(s32 *)(q + 0x60) = 0x10104F;
                    *(s16 *)(q + 0x130) = rot + 0x800;
                    esp_kill_by_bank_id(5, 3, p + 0x4A0);
                }
                *(s32 *)(*(u8 **)(arg0 + 0x234) + 0x5E0) = 0;
                sndmgr_queue_actor_sfx(2, arg0);
                if (actor_rand_u8() & 1) {
                    {
                        u8 *p = *(u8 **)(arg0 + 0x234);
                        u32 flg = *(u32 *)(p + 0x758);
                        u16 rot;
                        q = p + 0x758;
                        if (g_game_state.s20000.f1962 & 8) {
                            flg |= 0x4A;
                        }
                        *(u32 *)(p + 0x758) = flg;
                        rot = *(u16 *)(arg0 + 0x66);
                        *(s16 *)(q + 0x138) = 0;
                        *(s16 *)(q + 0x134) = 0;
                        *(s16 *)(q + 0x132) = -0xA;
                        *(s16 *)(q + 0x136) = 0;
                        *(s16 *)(q + 0x13C) = 0;
                        *(s32 *)(q + 0x60) = 0x10104F;
                        *(s16 *)(q + 0x130) = rot + 0x800;
                        esp_spawn_basic(0x1770, 0, p + 0x790, 0);
                        esp_spawn_basic(0x08001000, (actor_rand_u8() & 0xFF) * 0x10, p + 0x790, 0);
                        esp_kill_by_bank_id(5, 3, p + 0x790);
                    }
                    {
                        u8 *p = *(u8 **)(arg0 + 0x234);
                        u32 flg = *(u32 *)(p + 0x8D0);
                        u16 rot;
                        q = p + 0x8D0;
                        if (g_game_state.s20000.f1962 & 8) {
                            flg |= 0x4A;
                        }
                        *(u32 *)(p + 0x8D0) = flg;
                        rot = *(u16 *)(arg0 + 0x66);
                        *(s16 *)(q + 0x138) = 0;
                        *(s16 *)(q + 0x134) = 0;
                        *(s16 *)(q + 0x132) = -0xA;
                        *(s16 *)(q + 0x136) = 0;
                        *(s16 *)(q + 0x13C) = 0;
                        *(s32 *)(q + 0x60) = 0x10104F;
                        *(s16 *)(q + 0x130) = rot + 0x800;
                        esp_spawn_basic(0x1770, 0, p + 0x908, 0);
                        esp_kill_by_bank_id(5, 3, p + 0x908);
                    }
                    *(s32 *)(*(u8 **)(arg0 + 0x234) + 0xA48) = 0;
                }
            }
            {
                u8 *s = *(u8 **)(arg0 + 0x234) + 0x4A0;
                sp18.vx = 0;
                sp18.vy = 0;
                sp18.vz = 0;
                esp_spawn_basic(0x1388, 0, s, &sp18);
                sp18.vy = 0x190;
                esp_spawn_basic(0x1770, (actor_rand_u8() & 0xFF) * 4, s, &sp18);
                sp18.vy = 0x320;
                esp_spawn_basic(0xFA0, (actor_rand_u8() & 0xFF) * 0x10, s, &sp18);
                esp_spawn_basic(0x08001000, (actor_rand_u8() & 0xFF) * 0x10, s, 0);
            }
        }
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            sndmgr_queue_actor_sfx(0xC, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        actor_set_defeated_flag(arg0);
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 2:
        if (*(u8 *)(arg0 + 4) == 3) {
            if ((actor_rand_u8() & 3) || *(s8 *)(arg0 + 0x207) == 0) {
                *(s16 *)(arg0 + 0x1F2) = 0xA;
            } else {
                goto dead;
            }
        }
        if (*(s16 *)(arg0 + 0x1A8) != 0 || (g_game_state.s18000.f1A5C & 0x10000000)) {
        dead:
            *(s32 *)(arg0 + 4) = 0x07000000;
            *(u16 *)(arg0 + 0x2B6) &= 0xFFFB;
            break;
        }
        *(s16 *)(arg0 + 0x136) = 0xC8;
        *(s16 *)(arg0 + 0x138) = 0xC8;
        *(s16 *)(arg0 + 0x12C) = 0xC8;
        *(s16 *)(arg0 + 0x12E) = 0xC8;
        *(s16 *)(arg0 + 0x134) = -0x15E;
        *(s16 *)(arg0 + 0x13A) = 0x15E;
        *(s16 *)(arg0 + 0x1AA) = 0x2001;
        *(u32 *)arg0 = (*(u32 *)arg0 & 0xF3FFFFFF) | 0x04000000;
        if (actor_rand_u8() & 1) {
            *(s32 *)(arg0 + 4) = 0x01000000;
        } else {
            *(s32 *)(arg0 + 4) = 0x01020000;
        }
        *(u8 *)(arg0 + 0x26F) &= 0x7F;
        break;
    }
}

void zombie_crawl_damage(Work_u10 *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u10 *);
    extern s32 skelanim_step_euler_keyframe(Work_u10 *, s32, s32, s32);

    s16 tbl[2] = { -0x1C2, 0xFA };
    SVECTOR sv;

    switch (arg0->f04.b.b2) {
    case 0:
        {
            Part38 *p;
            arg0->f1E8 = ((actor_rand_u8() & 7) << 16) + 0x06000300;
            p = arg0->f234;
            arg0->f04.b.b2 = 1;
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            esp_spawn_basic(0x1770, 0, &p->f38, &sv);
        }
        if (arg0->f2D5 == 0) {
            sndmgr_queue_actor_sfx(0xC, arg0);
            arg0->f2D5 = 0x96;
        }
        if (arg0->f04.b.b1 == 0xA && !(arg0->f1AA & 0x80)) {
            zombie_apply_burn_fx(arg0);
            arg0->f2B6 |= 0x800;
        }
        if (arg0->f04.b.b1 == 0xB) {
            zombie_apply_acid_fx(arg0);
        }
        if (arg0->f04.b.b1 == 0xE) {
            zombie_spawn_spark_fx(arg0);
        }
        if (arg0->f04.b.b1 == 0x10) {
            if (!(arg0->f1AA & 0x80) && arg0->f2D6 >= 9) {
                zombie_apply_burn_fx(arg0);
                arg0->f2B6 |= 0x800;
            }
            arg0->f2D6++;
        }
    case 1:
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        arg0->f1AA = 1;
        arg0->f04.w = 0x01000000;
        break;
    }
}

void zombie_down_damage(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 esp_spawn_basic();
    extern s32 gte_mtx_mul_inplace();
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_mtx_transpose();
    extern s32 gte_mul_matrix_asm();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    SVECTOR sp10;
    MATRIX sp18;
    MATRIX sp38;
    s32 pad[4];
    u8 *p;

    sp10.vx = 0;
    sp10.vy = 0;
    sp10.vz = 0;
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(u8 *)(arg0 + 6) = 1;
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(s16 *)(arg0 + 0x1F6) = 1;
        *(s8 *)(arg0 + 0x206) = 0;
        if (*(u16 *)(arg0 + 0x26C) & 0x20) {
            *(s16 *)(arg0 + 0x1F6) = -1;
        }
        {
            u8 *q = *(u8 **)(arg0 + 0x234);
            sp10.vy = 0x12C;
            esp_spawn_basic(0x17D0, *(s16 *)(arg0 + 0x66), q + 0xBF8, &sp10);
        }
        *(s8 *)(arg0 + 0x1EA) = 0xF;
        if ((*(u32 *)(arg0 + 0x2C4) & 0xFF000000) == 0x01000000) {
            *(u32 *)(arg0 + 0x2C8) = *(u32 *)(arg0 + 0x2C4);
        }
        if (*(s16 *)(arg0 + 0x1F2) < 0) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            *(s16 *)(arg0 + 0x1F2) = 0;
            *(s8 *)(arg0 + 0x206) = 1;
            esp_spawn_basic(0x31F40, (actor_rand_u8() & 0xFF) * 0x10, p + 0xBF8, &sp10);
            *(s8 *)(arg0 + 0x1EA) = 0xF;
        }
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            sndmgr_queue_actor_sfx(0xC, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        if (*(u8 *)(arg0 + 5) == 0xA && !(*(u16 *)(arg0 + 0x1AA) & 0x80) && *(u8 *)(arg0 + 0x26E) < 3) {
            zombie_apply_burn_fx(arg0);
            *(u16 *)(arg0 + 0x2B6) |= 0x800;
        }
        *(s8 *)(arg0 + 0x207) = 0x18;
        if (*(u8 *)(arg0 + 5) == 0x10) {
            if (!(*(u16 *)(arg0 + 0x1AA) & 0x80) && *(u8 *)(arg0 + 0x2D6) >= 9) {
                zombie_apply_burn_fx(arg0);
                *(u16 *)(arg0 + 0x2B6) |= 0x800;
            }
            *(s8 *)(arg0 + 0x207) = 2;
            *(u8 *)(arg0 + 0x2D6) += 1;
        }
        if (*(u8 *)(arg0 + 5) == 0xF || *(u8 *)(arg0 + 5) == 0x12) {
            *(s8 *)(arg0 + 0x207) = 2;
        }
        if (*(u8 *)(arg0 + 5) == 0xB && *(u8 *)(arg0 + 0x26E) < 3) {
            zombie_apply_acid_fx(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            zombie_spawn_spark_fx(arg0);
        }
    case 1:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            goto done;
        }
        p = *(u8 **)(arg0 + 0x234);
        sp10.vz = -(*(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207) * 8) * *(s16 *)(arg0 + 0x1F6);
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mul_matrix_asm(p + 8, &sp18);
        p += 0x178;
        gte_mtx_transpose(&sp18, &sp38);
        gte_mtx_mul_inplace(&sp38, p + 8);
        if ((*(s16 *)(arg0 + 0x1F4))++ >= 3) {
            *(u8 *)(arg0 + 6) = 2;
            *(s16 *)(arg0 + 0x1F4) = 0x10;
        }
        break;
    case 2:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            goto done;
        }
        p = *(u8 **)(arg0 + 0x234);
        sp10.vz = -(*(s16 *)(arg0 + 0x1F4) * *(s8 *)(arg0 + 0x207)) * *(s16 *)(arg0 + 0x1F6);
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mul_matrix_asm(p + 8, &sp18);
        p += 0x178;
        gte_mtx_transpose(&sp18, &sp38);
        gte_mtx_mul_inplace(&sp38, p + 8);
        if (--(*(s16 *)(arg0 + 0x1F4)) == -1) {
            *(u8 *)(arg0 + 6) = 3;
        }
        break;
    case 3:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) == 0) {
            break;
        }
    done:
        *(u32 *)(arg0 + 4) = *(u32 *)(arg0 + 0x2C8);
        *(s16 *)(arg0 + 0x136) = 0x1F4;
        *(s16 *)(arg0 + 0x138) = 0x1F4;
        *(s16 *)(arg0 + 0x12C) = 0x1F4;
        *(s16 *)(arg0 + 0x12E) = 0x1F4;
        *(s16 *)(arg0 + 0x134) = -0x5DC;
        *(s16 *)(arg0 + 0x13A) = 0x5DC;
        *(u16 *)(arg0 + 0x2B6) &= 0xFFED;
        *(u32 *)arg0 |= 0x0C000000;
        *(u16 *)(arg0 + 0x1AA) &= 0xDFFF;
        *(u8 *)(arg0 + 6) += 1;
        break;
    }
}

void zombie_damage_spin_hit(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_atan2_xz();
    extern s32 esp_spawn_basic();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern GlobalC76B0 g_game_state;

    SVECTOR_u12 sp10;
    Chunk8 sp18 = k_zombie_spin_hit_anim_tbl;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 v = sp18.b[actor_rand_u8() & 7];
        *(u8 *)(arg0 + 6) = 1;
        *(s32 *)(arg0 + 0x1E8) = (v << 24) + 0x700;
        *(s16 *)(arg0 + 0x1F4) = actor_atan2_xz(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo);
        if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) != 0) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            u32 r;
            sp10.vx = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            sp10.vy = 0x138 - ((actor_rand_u8() & 0xFF) * 4);
            sp10.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            r = actor_rand_u8();
            esp_spawn_basic(((r & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1B58), *(s16 *)(arg0 + 0x1F4), p + 0x38, &sp10);
        } else {
            u8 *p = *(u8 **)(arg0 + 0x234);
            u32 r;
            sp10.vx = 0x7F - (actor_rand_u8() & 0xFF);
            sp10.vy = 0x39F - (actor_rand_u8() & 0xFF);
            sp10.vz = 0x7F - (actor_rand_u8() & 0xFF);
            r = actor_rand_u8();
            esp_spawn_basic(((r & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x17D0), *(s16 *)(arg0 + 0x1F4), p + 0x1B0, &sp10);
        }
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            sndmgr_queue_actor_sfx(0xC, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        *(s16 *)(arg0 + 0x1F4) = actor_atan2_xz(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo);
        *(s16 *)(arg0 + 0x1E0) = (actor_rand_u8() & 0x3F) + 0x14;
        *(s16 *)(arg0 + 0x1E4) = 0x40 - (actor_rand_u8() & 0x7F);
        actor_apply_local_vel_xz(arg0, (*(s16 *)(arg0 + 0x1F4) - *(s16 *)(arg0 + 0x66)) + 0x800);
        {
            s32 r = (actor_rand_u8() & 0x7F) - 0x40;
            *(s16 *)(arg0 + 0x66) -= r;
        }
        actor_turn_toward_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x10);
    }
    case 1:
        *(u8 *)(arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 2: {
        s32 flag;
        *(s32 *)(arg0 + 4) = 0x01010000;
        if (actor_rand_u8() & 1) {
            *(s32 *)(arg0 + 4) = 0x01020000;
        }
        flag = (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x200) == 0 &&
                *(u32 *)(arg0 + 0x28C) < 0x1388U &&
                !(g_game_state.f19CEF & 0x80) &&
                (actor_rand_u8() & 7) == 0);
        if (flag) {
            *(s32 *)(arg0 + 4) = 0x010B0000;
        }
        break;
    }
    }
}

void zombie_die_dispatch(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic(u32, s32, void *, void *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u1 *);
    extern GState g_game_state;

    if (!(arg0->f2B6 & 0x4000)) {
        g_game_state.f2149C++;
        arg0->f2B6 |= 0x4000;
    }
    arg0->f2B6 &= ~0x200;
    if (g_game_state.f19A84 == 5 && g_game_state.f19CD0 == arg0) {
        g_game_state.f19CEF &= ~0x80;
        g_game_state.f19CDC &= ~0x12;
        arg0->f00 &= ~0x1004;
        g_player_state_word = 0x01000000;
        g_game_state.f19A80 &= ~0x1004;
    }
    if (arg0->state.b.b2 == 0) {
        arg0->f234[3].f00 |= 0x8000;
        arg0->f234[4].f00 |= 0x8000;
        arg0->f234[6].f00 |= 0x8000;
        arg0->f234[7].f00 |= 0x8000;
        arg0->f234[8].f00 |= 0x8000;
    }
    if (arg0->f1AA & 1) {
        k_zombie_die_posture_tbl[arg0->state.b.b1 - 1](arg0, arg1, arg2);
        return;
    }
    if (arg0->f2B6 & 0x10) {
        zombie_down_die(arg0, arg1, arg2);
        return;
    }
    if (arg0->f2B6 & 2) {
        esp_spawn_basic(0x1F40, 0, &arg0->f234[0].f38, NULL);
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xD : 0xB, arg0);
        if (arg0->state.b.b1 == 0xA && !(arg0->f1AA & 0x80)) {
            zombie_apply_burn_fx(arg0);
        }
        if (arg0->state.b.b1 == 0xB) {
            zombie_apply_acid_fx(arg0);
        }
        if ((arg0->state.b.b1 == 9 || arg0->state.b.b1 == 0x11) && !(arg0->f1AA & 0x80)) {
            zombie_apply_char_fx(arg0);
        }
        if (arg0->state.b.b1 == 0xE) {
            zombie_spawn_spark_fx(arg0);
        }
        arg0->state.w = 0x07090000;
        return;
    }
    k_zombie_die_weapon_tbl[arg0->state.b.b1 - 1][arg0->f26E](arg0, arg1, arg2);
}
