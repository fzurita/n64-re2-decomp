/* Merged Pure-C TU: ovl19/ovl19_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 pad05[0x23];
    u8 f28[0x3E];
    u16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u16 f2B6;
    u16 f2B8;
    u16 f2BA;
    u16 f2BC;
    u16 f2BE;
    u16 f2C0;
    u16 f2C2;
} Work;
typedef struct { u8 pad[0x19A60]; u32 f19A60; } GState;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad0[0xE];
    u8 f0E;
} Sub208;
typedef struct {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 f04;
            s8 f05;
            s8 f06;
            u8 f07;
        } b;
    } f04;
    u8 f08;
    u8 pad09[0x1F];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0xF8];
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
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    Sub208 *f208;
    u8 pad20C[6];
    s16 f212;
    u8 pad214[0x10];
    u32 f224;
    u32 f228;
    u8 pad22C[8];
    Part *f234;
    u8 pad238[0x24];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[1];
    u8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x3C];
    s16 f2C8;
} EnemyWork;
typedef struct {
    u8 pad0[0x18298];
    void *f18298[0x40];
    void *f18398[0x40];
    u8 pad18498[0x18A8];
    EnemyWork *f19D40;
} GState_u1;
typedef struct { u8 pad[5]; u8 unk5; } Work19;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad2;
    s32 f19AB0;
} S_c76b0;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A7A];
        u16 f1A7A;
        u8 pad1A7C[0x2C];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
    } s18000;
} GameState;
typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 flag;
        } state;
    } routine;
    u8 pad08[0xC];
    u8 f14[0x14];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x58];
    s16 f260;
    s16 f262;
    u8 pad264[0xA];
    s8 f26E;
    u8 pad26F[0x1D];
    u32 f28C;
    u8 pad290[0x24];
    s16 f2B4;
} Work_u1;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
    u8 pad1[0x19CEF - 0x19AB4];
    u8 f_19CEF;
} GlobalC76B0;
typedef struct {
    u8 raw[8];
} Table8;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    MATRIX f38;
    u8 pad58[0x120];
} Part_u1;
typedef struct {
    u8 pad00[4];
    s8 f04;
    s8 f05;
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part_u1 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x10];
    u16 f270;
    s16 f272;
    u8 pad274[0x40];
    s16 f2B4;
} Work_u8;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        s32 f1AA8;
        u8 pad1AAC[4];
        s32 f1AB0;
        u8 pad1AB4[0x28C];
        Work_u8 *f1D40;
    } s18000;
} GameState_u8;

extern s32 g_player_pos;
extern void (*k_g_embryo_main_state_tbl[])(Work *, s32, s32);
extern s32 k_g_embryo_ai_think_tbl;
extern s32 k_g_embryo_ai_action_tbl;
extern Table8 k_g_embryo_burst_out_tbl;

extern void actor_trigger_anim_sfx(Work *);
extern void col_update_actor_cylinders(Work *, void *);
extern void col_check_actor_bg(Work *, s32);
extern void blk_path_update_enemy_route(Work *, void *, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void g_embryo_pl_latched_dispatch(void);
extern void g_embryo_pl_death_dispatch(void);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void actor_extract_anim_root_delta(Work_u8 *, s32, s32, s32);
void g_embryo_ai_dispatch(Work19 *arg0, s32 arg1, s32 arg2);

void g_embryo_update(Work *arg0) {
    extern GState g_game_state;

    s32 pad[2];
    u16 t3, t0, t1, t2, t4, t5, t6;
    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (!(g_game_state.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        { u32 i = arg0->f04; (*(void (**)(Work *, s32, s32))((u32)(i << 2) + (u32)k_g_embryo_main_state_tbl))(arg0, arg0->f1A4, arg0->f218); }
        t0 = arg0->f2B6;
        arg0->f2B4 = t0;
        t1 = arg0->f2B8;
        arg0->f2B6 = t1;
        t2 = arg0->f2BA;
        arg0->f2B8 = t2;
        t3 = arg0->f2BC;
        arg0->f2BA = t3;
        t4 = arg0->f2C0;
        arg0->f2BA = t4;
        t5 = arg0->f2C2;
        arg0->f2C0 = t5;
        t6 = arg0->f66;
        arg0->f2C2 = t6;
        actor_trigger_anim_sfx(arg0);
        col_update_actor_cylinders(arg0, arg0->f28);
        col_check_actor_bg(arg0, 0x400);
        if (((u32)arg0 << 1) & 1U) {
            t3 = arg0->f2BC;
            t0 = arg0->f2B6;
            t1 = arg0->f2B8;
            t2 = arg0->f2BA;
            t4 = arg0->f2C0;
            t5 = arg0->f2C2;
            t6 = arg0->f66;
            arg0->f2BE = t3;
            arg0->f2B4 = t3 + t0;
            arg0->f2B6 = t3 + t0 + t1;
            arg0->f2B8 = t3 + t0 + t1 + t2;
            arg0->f2BA = t3 + t0 + t1 + t2 + t4;
            arg0->f2C0 = t3 + t0 + t1 + t2 + t4 + t5;
            arg0->f2C2 = t3 + t0 + t1 + t2 + t4 + t5 + t6;
        }
    }
}

void g_embryo_init(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void gte_apply_matrix_sv_asm(void *, SVec *, SVec *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    extern GState_u1 g_game_state;

    SVec sp18;
    s32 pad[10];
    Part *part;
    s32 i;
    s32 r;
    s16 c200;

    arg0->f04.word = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f1E0 = 0x96;
    r = actor_rand_u8() & 1;
    arg0->f1F2 = r + 1;
    arg0->f1E0 = 0x50;
    arg0->f134 = -0xC8;
    c200 = 0xC8 | (((u32)arg0 << 1) & 1U);
    arg0->f136 = c200;
    arg0->f284 = 1;
    arg0->f13A = c200 | (((u32)c200 << 1) & 1U);
    arg0->f138 = c200;
    arg0->f12C = c200;
    arg0->f12E = c200;
    arg0->f28A = 0x12C;
    arg0->f00 |= 0x400000;
    arg0->f25C = 0;
    arg0->f25D = 0;
    arg0->f2C8 = 0;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f1AA |= 0x2000;
    arg0->f00 |= 2;
    arg0->f1E8 = 0;
    arg0->f00 |= 0x04000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    shadow_alloc_slot(&arg0->f208, 0, 0x012C0190, 0, (u8 *)arg0->f234 + 0x4C);
    if ((arg0->f1AA & 0xFFF) == 0) {
        arg0->f284 = 0;
        arg0->f00 &= 0xFBFFFFFF;
        arg0->f1AA |= 0x4000;
        arg0->f208->f0E |= 8;
        part = arg0->f234;
        for (i = 10; i != 0; i--, part++) {
            part->f00 |= 0x4000;
        }
    }
    if ((arg0->f1AA & 0xFFF) == 1) {
        arg0->f04.b.f05 = 3;
        arg0->f04.b.f06 = 0;
        g_game_state.f19D40->f224 = arg0->f224;
        g_game_state.f19D40->f228 = arg0->f228;
        arg0->f00 &= 0xFBFFFFFF;
        arg0->f284 = 0;
        arg0->f1AA |= 0x4000;
        arg0->f208->f0E |= 8;
        part = arg0->f234;
        for (i = 10; i != 0; i--, part++) {
            part->f00 |= 0x4000;
        }
    }
    if ((arg0->f1AA & 0xFFF) == 2) {
        arg0->f04.b.f05 = 6;
        arg0->f00 &= 0xFBFFFFFF;
        arg0->f234[4].f00 |= 0x4000;
        arg0->f234[5].f00 |= 0x4000;
        arg0->f234[6].f00 |= 0x4000;
        arg0->f234[7].f00 |= 0x4000;
        arg0->f234[8].f00 |= 0x4000;
        arg0->f234[9].f00 |= 0x4000;
        arg0->f234[1].f00 |= 0x4000;
        part = &g_game_state.f19D40->f234[4];
        sp18.x = 0;
        sp18.y = 0x32;
        sp18.z = 0;
        gte_apply_matrix_sv_asm(part->f38, &sp18, &sp18);
        arg0->f28 = sp18.x + part->f4C;
        arg0->f2C = sp18.y + part->f50;
        arg0->f30 = sp18.z + part->f54;
        arg0->f00 |= 0x800;
        arg0->f212 = 0x800;
        arg0->f26F = 0x80;
    }
    if ((arg0->f1AA & 0xFFF) == 3) {
        arg0->f04.b.f05 = 1;
        r = actor_rand_u8() & 1;
        arg0->f1F2 = r + 2;
    }
    g_game_state.f18298[arg0->f08 - 0x10] = &g_embryo_pl_latched_dispatch;
    g_game_state.f18398[arg0->f08 - 0x10] = &g_embryo_pl_death_dispatch;
}

void g_embryo_ai_entry(void *arg0, s32 arg1, s32 arg2) {
    g_embryo_ai_dispatch(arg0, arg1, arg2);
}

void g_embryo_ai_dispatch(Work19 *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(Work19 *)) (&k_g_embryo_ai_think_tbl)[arg0->unk5])(arg0);
    ((s32 (*)(Work19 *, s32, s32)) (&k_g_embryo_ai_action_tbl)[arg0->unk5])(arg0, arg1, arg2);
}

void g_embryo_idle_check(void) {

}

void g_embryo_idle_update(void) {

}

void g_embryo_slither_check(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern S_c76b0 g_game_state;

    u32 temp_s0 = (*(u32 *)((u8 *)arg0 + 0x28C));
    s16 r = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x80);
    if ((temp_s0 < 0xBB8U) && (r == 0)) {
        (*(s32 *)((u8 *)arg0 + 4)) = 0x01020000;
    }
}

void g_embryo_slither_update(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    extern void actor_turn_toward_xz(Work_u1 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work_u1 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, s32);
    extern void skelanim_step_euler_keyframe(Work_u1 *, s32, s32, s32);
    extern GameState g_game_state;

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    s16 dir;

    if (arg0->f28C < 0x190U && (g_game_state.s18000.f1A7A & 6)) {
        arg0->routine.word = 0x03010100;
        arg0->f26E = 0;
        arg0->f1E0 = 0;
        esp_spawn_basic(0x81FA0, (actor_rand_u8() & 0xFF) * 0x10, arg0->f14, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) * 0x10, arg0->f14, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) * 0x10, arg0->f14, 0);
        arg0->f1E8 = ((actor_rand_u8() & 7) << 0x10) + 0x09000000;
        arg0->f1F4 = 0;
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, 0x50, 0);
        return;
    }

    switch (arg0->routine.state.step) {
    case 0:
        arg0->f1E8 = 0xF00;
        arg0->routine.state.step = 1;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1F6 = 0;
        arg0->f206 = 0;
        arg0->f1F4 = (actor_rand_u8() & 0x1F) + 0x14;
    case 1:
        arg0->f1E0 -= 0xA;
        if (arg0->f1E0 < 0x1E) {
            arg0->f1E0 = 0x1E;
        }
        if (arg0->f1E0 >= 0x79) {
            arg0->f1E0 -= 0x1E;
        }
        if (--arg0->f206 == -1) {
            arg0->f206 = (actor_rand_u8() & 0xF) + 0xA;
            arg0->f207 = (u8)arg0->f206 >> 1;
        }
        if (arg0->f206 > arg0->f207) {
            arg0->f1E0 += arg0->f206 * 3;
        } else {
            arg0->f1E0 -= 0x14;
        }
        dir = actor_calc_turn_step_xz(arg0, arg0->f260, arg0->f262, 0x10);
        if (!(actor_rand_u8() & 3)) {
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, (s16)((actor_rand_u8() & 1) * -0x20));
        }
        if (dir > 0) {
            arg0->f1F6 += 4;
            if (arg0->f1F6 < -0x40) {
                arg0->f1F6 += 8;
            }
            if (arg0->f1F6 < -0x80) {
                arg0->f1F6 += 0x10;
            }
            if (arg0->f1F6 < -0x100) {
                arg0->f1F6 += 0x10;
            }
        }
        if (dir < 0) {
            arg0->f1F6 -= 4;
            if (arg0->f1F6 >= -0x3F) {
                arg0->f1F6 -= 8;
            }
            if (arg0->f1F6 >= 0x81) {
                arg0->f1F6 -= 0x10;
            }
            if (arg0->f1F6 >= 0x101) {
                arg0->f1F6 -= 0x10;
            }
        }
        arg0->f66 += arg0->f1F6;
        sv1.vx = 0;
        sv1.vy = arg0->f2B4;
        sv1.vz = 0;
        gte_rot_matrix_yxz(&sv1, &mat);
        sv1.vx = arg0->f1E0;
        sv1.vy = 0;
        sv1.vz = 0;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->f28 += sv2.vx;
        arg0->f30 += sv2.vz;
        if (arg0->f1F4 == 0 || --arg0->f1F4 == 0) {
            if (actor_rand_u8() & 1) {
                arg0->routine.word = 0x01050000;
                if (actor_rand_u8() & 1) {
                    arg0->routine.word = 0x01070000;
                }
            }
            arg0->f1F4 = (actor_rand_u8() & 0x1F) + 0x14;
        }
        break;
    }
}

void g_embryo_leap_check(void) {

}

void g_embryo_leap_update(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_yz();
    extern void actor_turn_toward_xz();
    extern s32 actor_rand_u8();
    extern void skelanim_step_euler_keyframe();
    extern GlobalC76B0 g_game_state;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x02000300;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E2) = -0xB4;
        *(s16 *)((u8 *)arg0 + 0x1E0) += 0xC8;
        if (*(s16 *)((u8 *)arg0 + 0x1E0) > 0x12C) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0x12C;
        }
        *(s16 *)((u8 *)arg0 + 0x1F4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1F6) = 0;
    case 1:
        actor_turn_toward_xz(arg0, g_game_state.f_19AA8, g_game_state.f_19AB0, 0x28);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        actor_apply_local_vel_yz(arg0, 0, 0);
        *(s16 *)((u8 *)arg0 + 0x1E2) += *(s16 *)((u8 *)arg0 + 0x1F4) * 0xF;
        if (*(s16 *)((u8 *)arg0 + 0x1E2) > 0 && *(s16 *)((u8 *)arg0 + 0x1F6) == 0) {
            *(s16 *)((u8 *)arg0 + 0x1F6) = 1;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000700;
        }
        *(s16 *)((u8 *)arg0 + 0x1F4) += 1;
        if (*(s16 *)((u8 *)arg0 + 0x25E) < *(s32 *)((u8 *)arg0 + 0x2C)) {
            *(s32 *)((u8 *)arg0 + 0x2C) = *(s16 *)((u8 *)arg0 + 0x25E);
            *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            *(s16 *)((u8 *)arg0 + 0x1E0) -= 0x96;
            if (actor_rand_u8() & 1) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01070000;
            }
        }
        if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x2BCU && g_game_state.f_19CEF == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01040000;
        }
        break;
    }
}

void g_embryo_burst_out_check(void) {

}

void g_embryo_burst_out_update(Work_u8 *arg0, s32 arg1, s32 arg2) {
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    extern void actor_apply_local_vel_yz(Work_u8 *, s32, s32);
    extern void actor_turn_toward_xz(Work_u8 *, s32, s32, s32);
    extern void actor_calc_turn_step_xz(Work_u8 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, s32);
    extern s32 skelanim_step_euler_keyframe(Work_u8 *, s32, s32, s32);
    extern GameState_u8 g_game_state;

    SVECTOR sv0;
    SVECTOR sv1;
    SVECTOR sv2;
    Table8 tbl;
    MATRIX mat;
    s32 i;
    Part_u1 *p;

    tbl = k_g_embryo_burst_out_tbl;
    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = 0x04000700;
        arg0->f06 = 1;
        arg0->f1F4 = 5;
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->f270 & 1) {
            g_game_state.s18000.f1D40->f04 = 8;
            g_game_state.s18000.f1D40->f05 = 0;
            g_game_state.s18000.f1D40->f06 = 0;
            arg0->f06 = 2;
            arg0->f234[5].f00 &= ~0x4000;
            arg0->f234[6].f00 &= ~0x4000;
            arg0->f234[7].f00 &= ~0x4000;
            arg0->f234[8].f00 &= ~0x4000;
            arg0->f234[9].f00 &= ~0x4000;
        }
        break;
    case 2:
        if (--arg0->f1F4 == -1) {
            u8 b = tbl.raw[actor_rand_u8() & 7];
            arg0->f1E8.b.b2 = 7;
            arg0->f1E8.b.b0 = b;
            arg0->f1F4 = (actor_rand_u8() & 7) | 8;
            esp_spawn_basic(0x107D0, arg0->f66, &arg0->f234[4].f38, 0);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        sv0.vx = 0;
        sv0.vy = -0x190;
        sv0.vz = -0xC8;
        gte_apply_matrix_sv_asm(&g_game_state.s18000.f1D40->f234[0].f38, &sv0, &sv0);
        arg0->f28 = sv0.vx + g_game_state.s18000.f1D40->f234[0].f38.t[0];
        arg0->f2C = sv0.vy + g_game_state.s18000.f1D40->f234[0].f38.t[1];
        arg0->f30 = sv0.vz + g_game_state.s18000.f1D40->f234[0].f38.t[2];
        arg0->f66 = g_game_state.s18000.f1D40->f66;
        break;
    case 3:
        arg0->f234[5].f00 |= 0x4000;
        arg0->f234[6].f00 |= 0x4000;
        arg0->f234[7].f00 |= 0x4000;
        arg0->f234[8].f00 |= 0x4000;
        arg0->f234[9].f00 |= 0x4000;
        arg0->f06 = 4;
        arg0->f1E8.w = 0;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 5:
        p = arg0->f234;
        arg0->f06 = 6;
        arg0->f1E8.w = 0x06000700;
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        for (i = 10; i != 0; i--) {
            p->f00 &= ~0x4000;
            p++;
        }
        p = arg0->f234; esp_spawn_basic(0x20FA0, arg0->f66, &p->f38, 0);
    case 6:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f1E8.w = 0x0E000700;
            arg0->f06 = 8;
        }
        arg0->f1F4 += arg0->f1E0;
        arg0->f1F6 += arg0->f1E2;
        sv0.vx = arg0->f1F4 + 0x64;
        sv0.vy = arg0->f1F6;
        sv0.vz = -0x64;
        gte_apply_matrix_sv_asm(&g_game_state.s18000.f1D40->f234[0].f38, &sv0, &sv0);
        arg0->f28 = sv0.vx + g_game_state.s18000.f1D40->f234[0].f38.t[0];
        arg0->f2C = sv0.vy + g_game_state.s18000.f1D40->f234[0].f38.t[1];
        arg0->f30 = sv0.vz + g_game_state.s18000.f1D40->f234[0].f38.t[2];
        arg0->f66 = g_game_state.s18000.f1D40->f66;
        break;
    case 7:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        sv0.vx = arg0->f1F4 + 0x64;
        sv0.vy = arg0->f1F6;
        sv0.vz = -0x64;
        gte_apply_matrix_sv_asm(&g_game_state.s18000.f1D40->f234[0].f38, &sv0, &sv0);
        arg0->f28 = sv0.vx + g_game_state.s18000.f1D40->f234[0].f38.t[0];
        arg0->f2C = sv0.vy + g_game_state.s18000.f1D40->f234[0].f38.t[1];
        arg0->f30 = sv0.vz + g_game_state.s18000.f1D40->f234[0].f38.t[2];
        arg0->f66 = g_game_state.s18000.f1D40->f66;
        break;
    case 8:
        arg0->f1E2 = 0x64;
        arg0->f1E0 = 0x12C;
        arg0->f1E4 = 0;
        arg0->f1F4 = 0;
        arg0->f06 = 9;
        arg0->f1E8.w = 0x03000700;
        p = arg0->f234;
        esp_spawn_basic(0x10FA0, arg0->f66, &p->f38, 0);
        esp_spawn_basic(0x1388, arg0->f66, &p->f38, 0);
    case 9:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        actor_apply_local_vel_yz(arg0, 0, 0);
        arg0->f1E2 += arg0->f1F4 * 0xF;
        arg0->f1F4++;
        if (arg0->f25E < arg0->f2C) {
            arg0->f2C = arg0->f25E;
            arg0->f06 = 0xA;
        }
        break;
    case 10:
        arg0->f1E8.w = 0xF00;
        arg0->f06 = 0xB;
        arg0->f1E0 = 0x50;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1F6 = 0;
        arg0->f206 = 0;
        arg0->f1F4 = (actor_rand_u8() & 0x1F) + 0x14;
    case 11:
        actor_turn_toward_xz(arg0, (s16)arg0->f270, arg0->f272, 0x10);
        if (arg0->f1E0 < 0x3C) {
            arg0->f1E0 = 0x3C;
        }
        if (arg0->f1E0 >= 0x97) {
            arg0->f1E0 -= 0x1E;
        }
        if (--arg0->f206 == -1) {
            arg0->f206 = 0xA;
            arg0->f207 = 5;
        }
        if (arg0->f206 > arg0->f207) {
            arg0->f1E0 += arg0->f206 * 4;
        } else {
            arg0->f1E0 -= 0x28;
        }
        actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x10);
        sv1.vx = 0;
        sv1.vy = arg0->f2B4;
        sv1.vz = 0;
        gte_rot_matrix_yxz(&sv1, &mat);
        sv1.vx = arg0->f1E0;
        sv1.vy = 0;
        sv1.vz = 0;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->f28 += sv2.vx;
        arg0->f30 += sv2.vz;
        break;
    }
}

void g_embryo_latch_check(void) {

}
