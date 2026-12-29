/* Merged Pure-C TU: ovl33/ovl33_mod_01 (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0xCC];
    u16 f124;
    u8 pad126[0x52];
} Part;
typedef struct Work Work;
struct Work {
    u32 f00;
    u8 f04;
    u8 pad05[0x23];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x2];
    u16 f1AA;
    u8 pad1AC[0x6C];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 f2B5;
    u8 pad2B6[0x6];
    u16 f2BC;
};
typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad1[0x19D38 - 0x19A64];
    Work *f19D38[2];
    Work *f19D40;
} S_c76b0;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u2;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct Work_u2 Work_u2;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
} ParentWork;
typedef struct {
    u8 pad00[0x18284];
    s32 f18284;
    u8 pad18288[0x10];
    void (*f18298[0x40])(void);
    void (*f18398[0x40])(void);
    u8 pad18498[0x18A0];
    Work_u2 *f19D38[2];
    ParentWork *f19D40;
} GameState;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x14];
    s32 world_x;
    union {
        s32 l;
        struct {
            s16 hi, lo;
        } s;
    } world_y;
    union {
        s32 l;
        struct {
            s16 hi, lo;
        } s;
    } world_z;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[0x6E];
    u32 tint_rgba;
    u8 padD0[0x54];
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x4E];
} G5TentaclePart;
struct Work_u2 {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } state;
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
    u8 pad13C[0x10];
    s16 f14C;
    s16 f14E;
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x10];
    s16 f16C;
    s16 f16E;
    s16 f170;
    s16 f172;
    s16 f174;
    s16 f176;
    s16 f178;
    s16 f17A;
    u8 pad17C[0x10];
    s16 f18C;
    s16 f18E;
    s16 f190;
    s16 f192;
    s16 f194;
    s16 f196;
    s16 f198;
    s16 f19A;
    u8 pad19C[0xE];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    G5TentaclePart *f234;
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
    s8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x18];
    void (*f2A4)(void);
    u8 pad2A8[0xC];
    s8 f2B4;
    s8 f2B5;
    u8 pad2B6[6];
    s16 f2BC;
    s8 f2BE;
    s8 f2BF;
    s16 f2C0;
};
typedef struct {
    u32 f00;
    u8 pad04[0x120];
    s16 f124;
} Part_u9;
typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
} SubObj;
typedef struct {
    u8 pad0[0x19CB4];
    SubObj *f19CB4;
} GState;
typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part_u9 *f234;
    u8 pad238[0x24];
    u8 f25C;
} Work_u9;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1CB4];
        G5TentaclePart *f1CB4;
        u8 pad1CB8[0x1CD0 - 0x1CB8];
        void *f1CD0;
        u8 pad1CD4[0x1CEF - 0x1CD4];
        u8 f1CEF;
    } s18000;
} GameState_u11;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 main, ai, sub, step;
        } b;
    } state;
    u8 pad08[0x24];
    union {
        s32 l;
        struct {
            s16 hi, lo;
        } s;
    } pos_y;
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
    u8 pad6A[0x17E];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer;
    s16 whip_vel;
    u8 pad1F8[0xE];
    s8 bend_flag;
    s8 phase_flag;
    u8 pad208[0x2C];
    G5TentaclePart *parts;
    u8 pad238[0x24];
    u8 shadow_flags;
    u8 pad25D[0x5F];
    u16 ai_flags;
} G5TentacleActionWork;
typedef struct {
    u32 f00;
    u8 pad04[0x120];
    s16 f124;
} Part33;
typedef struct Work33 Work33;
struct Work33 {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x5C];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x1C];
    u32 f224;
    u32 f228;
    u8 pad22C[8];
    Part33 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x2F];
    u32 f28C;
    u8 pad290[0x24];
    u8 f2B4;
    u8 pad2B5[7];
    u16 f2BC;
    u8 pad2BE[6];
    u8 f2C4;
};
typedef struct {
    u8 pad0[0x19AE6];
    s16 f19AE6;
    u8 pad19AE8[0x1BC];
    u32 f19CA4;
    u32 f19CA8;
    u8 pad19CAC[0x24];
    Work33 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
    u8 pad19CF0[0x50];
    Work33 *f19D40;
} GameState_u13;
typedef struct {
    u8 pad0[0x50];
    s32 f50;
    s32 f54;
} SubCB4;
typedef struct {
    u8 pad[0x19CB4];
    SubCB4 *f19CB4;
} S_800c76b0;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1E1];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
} Work_u15;
typedef struct {
    u8 pad0[0x19CB4];
    G5TentaclePart *unk_19CB4;
} GlobalC76B0;
typedef struct {
    u8 pad[0x19CB4];
    s32 *f19CB4;
} S_800c76b0_u21;

extern SVECTOR k_g5_tentacle_mount_ofs_tbl[];
extern void (*k_g5_tentacle_main_state_tbl[])(Work *, s32, s32);
extern SVECTOR_u2 k_g5_tentacle_init_ofs_tbl[];
extern s32 k_g5_tentacle_ai_mode_tbl;
extern void (*k_g5_tentacle_mode_a_think_tbl[])(void *);
extern void (*k_g5_tentacle_mode_a_exec_tbl[])(void *, s32, s32);
extern void (*k_g5_tentacle_mode_b_exec_tbl[])();
extern s32 g_player_actor;
extern s16 k_g5_tentacle_lash_pitch_tbl[];

extern void actor_trigger_anim_sfx(Work *);
extern void g5_tentacle_update_base_hitbox(Work *);
extern void g5_tentacle_update_tip_hitbox(Work *);
extern void g5_tentacle_update_rumble(Work *);
extern s32 g5_tentacle_step_morph(s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void gte_rot_matrix_yxz(s16 *, MATRIX *);
extern void g5_tentacle_player_hit_dispatch(void);
extern void g5_tentacle_player_dead_dispatch(void);
extern s32 g5_tentacle_init_morph(Work_u2 *, s32);
extern Work_u2 *g5_tentacle_spawn_tip_hitbox(s32, Work_u2 *);
extern s32 gte_ratan(s32);
extern s32 gte_sqrt_u32(s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void g5_tentacle_update_chain_mtx(void *, void *);
extern void g5_tentacle_update_part_rot(void *, void *);
extern s32 actor_same_facing_hemi(Work33 *, void *);
extern s32 pl_apply_damage(s32, s32);
extern void sndmgr_queue_actor_sfx(s32, Work33 *);

void g5_tentacle_main(Work *arg0) {
    extern void gte_apply_matrix_sv_asm(void *, SVECTOR *, SVECTOR *);
    extern S_c76b0 g_game_state;

    SVECTOR sv;
    Part *p;

    if (g_game_state.f19A60 & 0x20000000) {
        return;
    }

    if (arg0->f1AA == 8) {
        g5_tentacle_update_tip_hitbox(arg0);
        arg0->f00 &= ~1;
        return;
    }

    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }

    if (arg0->f04 != 0) {
        switch (arg0->f2B5) {
        case 0:
            p = &g_game_state.f19D40->f234[2];
            sv = k_g5_tentacle_mount_ofs_tbl[arg0->f2B4];
            gte_apply_matrix_sv_asm(p->f38, &sv, &sv);
            arg0->f28 = p->f4C + sv.vx;
            arg0->f2C = p->f50 + sv.vy;
            arg0->f30 = p->f54 + sv.vz;
            break;
        case 1:
            break;
        case 2:
            p = &g_game_state.f19D40->f234[2];
            sv = k_g5_tentacle_mount_ofs_tbl[arg0->f2B4];
            sv.vz /= 2;
            sv.vy = sv.vy / 2 - 0x514;
            if (arg0->f2B4 == 1 || arg0->f2B4 == 2) {
                sv.vy -= 0xC8;
            }
            gte_apply_matrix_sv_asm(p->f38, &sv, &sv);
            arg0->f28 = p->f4C + sv.vx;
            arg0->f2C = p->f50 + sv.vy;
            arg0->f30 = p->f54 + sv.vz;
            break;
        }
    }

    k_g5_tentacle_main_state_tbl[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    g5_tentacle_update_rumble(arg0);

    if (!(arg0->f2BC & 1)) {
        Part *p0 = arg0->f234;
        p0[1].f124 = p0[0].f124;
        p0[2].f124 = p0[0].f124;
        p0[3].f124 = p0[0].f124;
    }

    actor_trigger_anim_sfx(arg0);
    g5_tentacle_update_base_hitbox(arg0);

    g_game_state.f19D38[arg0->f2B4 + 7]->f00 |= 1;
    g_game_state.f19D38[arg0->f2B4 + 7]->f00 &= ~0x100000;
    if (arg0->f00 & 0x100000) {
        g_game_state.f19D38[arg0->f2B4 + 7]->f00 |= 0x100000;
    }
}

void g5_tentacle_morph_callback(void *arg0) {
    if (*(*(s32 **)((s8 *)(arg0) + (0x234))) & 1) {
        g5_tentacle_step_morph((s32)arg0);
    }
}

void g5_tentacle_init(Work_u2 *arg0, s32 arg1, s32 arg2) {
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR_u2 *, SVECTOR_u2 *);
    extern void skelanim_step_euler_keyframe(Work_u2 *, s32, s32, s32);
    extern GameState g_game_state;

    SVECTOR_u2 sv;
    MATRIX mat;
    s32 i;
    G5TentaclePart *parts;
    Work_u2 *child;
    GameState *gs = &g_game_state;

    arg0->state.w = 0x01000000;
    arg0->f1F2 = -1;
    arg0->f1ED = -0x7E;
    arg0->f1EE = -0x7E;
    arg0->f1EF = -0x7E;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f25C = 0;
    arg0->f25D = 3;
    arg0->f2B5 = 0;
    arg0->f2BC = 0;
    arg0->f2BE = 0;
    arg0->f2C0 = 0;
    arg0->f2BF = 0;
    arg0->f284 = 0;

    arg0->f130 = 0;
    arg0->f134 = -0x1F4;
    arg0->f132 = 0;
    arg0->f136 = 0x1F4;
    arg0->f13A = 0x1F4;
    arg0->f138 = 0x1F4;
    arg0->f12C = 0x1F4;
    arg0->f12E = 0x1F4;

    arg0->f150 = 0;
    arg0->f154 = -0x1F4;
    arg0->f152 = 0;
    arg0->f156 = 0x4B0;
    arg0->f15A = 0x1F4;
    arg0->f158 = 0x4B0;
    arg0->f00 |= 8;
    arg0->f14C = 0x4B0;
    arg0->f14E = 0x4B0;

    arg0->f176 = 0x258;
    arg0->f178 = 0x258;
    arg0->f16C = 0x258;
    arg0->f16E = 0x258;
    arg0->f196 = 0x2BC;
    arg0->f198 = 0x2BC;
    arg0->f18C = 0x2BC;
    arg0->f18E = 0x2BC;

    arg0->f170 = 0;
    arg0->f174 = -0x1F4;
    arg0->f172 = 0;
    arg0->f17A = 0x1F4;
    arg0->f190 = 0;
    arg0->f194 = -0x1F4;
    arg0->f192 = 0;
    arg0->f19A = 0x1F4;

    shadow_alloc_slot(arg0->f208, 0, 0, 0, &arg0->f234->world_x);

    for (i = 3; arg0 != gs->f19D38[i]; i++) {
    }
    arg0->f2B4 = i - 3;

    if (arg0->f1AA == 8) {
        arg0->f284 = 4;
        arg0->f136 = 0x320;
        arg0->f138 = 0x320;
        arg0->f12C = 0x320;
        arg0->f12E = 0x320;
        arg0->f156 = 0x258;
        arg0->f158 = 0x258;
        arg0->f14C = 0x258;
        arg0->f14E = 0x258;
        arg0->f176 = 0x258;
        arg0->f178 = 0x258;
        arg0->f16C = 0x258;
        arg0->f16E = 0x258;
        arg0->f196 = 0x258;
        arg0->f198 = 0x258;
        arg0->f18C = 0x258;
        arg0->f18E = 0x258;
        return;
    }

    arg0->f28A = 0x320;
    arg0->f1E8 = 0;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);

    g_game_state.f18298[arg0->f08 - 0x10] = g5_tentacle_player_hit_dispatch;
    g_game_state.f18398[arg0->f08 - 0x10] = g5_tentacle_player_dead_dispatch;
    arg0->f00 |= 0xC;
    parts = arg0->f234;
    parts[0].tint_rgba = 0x808080FF;
    parts[0].flags |= 0x4400;
    parts[0].scale_x = 0;
    parts[0].scale_y = 0x1000;
    parts[0].scale_z = 0x1000;
    parts[1].flags |= 0x4800;
    parts[1].scale_x = 0;
    parts[1].scale_y = 0x1000;
    parts[1].scale_z = 0x1000;
    parts[2].flags |= 0x4800;
    parts[2].scale_x = 0;
    parts[2].scale_y = 0x1000;
    parts[2].scale_z = 0x1000;
    parts[3].flags |= 0x4800;
    parts[3].scale_x = 0;
    parts[3].scale_y = 0x1000;
    parts[3].scale_z = 0x1000;
    if (arg0->f2C == 0) {
        g_game_state.f18284 = g5_tentacle_init_morph(arg0, g_game_state.f18284);
    }

    arg0->f2A4 = g5_tentacle_morph_callback;
    if ((arg0->f1AA & 0xFFF) == 0) {
        sv = k_g5_tentacle_init_ofs_tbl[i];
        gte_rot_matrix_yxz(&gs->f19D40->f64, &mat);
        gte_apply_matrix_sv_asm(&mat, &sv, &sv);
        arg0->f28 = gs->f19D40->f28 + sv.vx;
        arg0->f2C = gs->f19D40->f2C + sv.vy;
        arg0->f30 = gs->f19D40->f30 + sv.vz;
    }

    arg0->state.b.f05 = 8;
    child = g5_tentacle_spawn_tip_hitbox(0x34, arg0);
    child->f00 = 0;
    child->f1AA = 8;
    g5_tentacle_init(child, arg1, arg2);
    if ((arg0->f1AA & 0xFFF) == 1) {
        arg0->state.b.f05 = 0xF;
        arg0->f2B5 = 1;
    }
}

void g5_tentacle_ai_dispatch(void *arg0) {
    ((s32 (*)()) (&k_g5_tentacle_ai_mode_tbl)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void g5_tentacle_mode_a_dispatch(void *arg0, s32 arg1, s32 arg2) {
    k_g5_tentacle_mode_a_think_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_g5_tentacle_mode_a_exec_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void g5_tentacle_mode_b_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_g5_tentacle_lash_frame_tbl[])();

    ((void (*)(void *))k_g5_tentacle_lash_frame_tbl[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((void (*)(void *, s32, s32))k_g5_tentacle_mode_b_exec_tbl[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void g5_tentacle_idle_think_noop(void) {

}

void g5_tentacle_idle(void *arg0) {
    extern s32 actor_rand_u8(void);

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xFD;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((actor_rand_u8() & 0x3F) + 0x3C);
        *(*(s32 **)((s8 *)(arg0) + (0x234))) &= ~1;
    }
}

void g5_tentacle_probe_think_noop(void) {

}

void g5_tentacle_probe_thrust(Work_u9 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern s32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(Work_u9 *, s32, s32, s32);
    extern GState g_game_state;

    Part_u9 *p = arg0->f234;
    SubObj *sub;
    s32 dy, dz;

    switch (*((u8 *)&arg0->f04 + 2)) {
    case 0:
        p = arg0->f234;
        arg0->f1E8 = 0x09000000;
        *((u8 *)&arg0->f04 + 2) = 1;
        arg0->f25C &= ~2;
        p->f00 |= 1;
        sub = g_game_state.f19CB4;
        dy = sub->f50 - arg0->f2C;
        dz = sub->f54 - arg0->f30;
        arg0->f68 = gte_ratan((gte_sqrt_u32((dy * dy) + (dz * dz)) << 12) / (sub->f4C - arg0->f28));
        sub = g_game_state.f19CB4;
        arg0->f64 = actor_atan2_xz(
            *((s16 *)&arg0->f2C + 1),
            (s16)(-*((s16 *)&arg0->f30 + 1)),
            *((s16 *)&sub->f50 + 1),
            (s16)(-*((s16 *)&sub->f54 + 1))
        );
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->f124 += 0x100;
        if (p->f124 > 0x800) {
            *((u8 *)&arg0->f04 + 2) = 2;
            arg0->f1E8 = 0xF00;
        }
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        p->f124 += 0x100;
        if (p->f124 > 0x1000) {
            p->f124 = 0x1000;
            *((u8 *)&arg0->f04 + 2) = 3;
            arg0->f1F4 = (actor_rand_u8() & 0xF) + 0xA;
        }
        break;
    case 3:
        if (--arg0->f1F4 == -1) {
            *((u8 *)&arg0->f04 + 2) = 4;
            arg0->f1E8 = 0xF00;
        }
        break;
    case 4:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x7D);
        p->f124 -= 0x200;
        if (p->f124 < 0) {
            p->f124 = 0;
            arg0->f04 = 0x01000000;
        }
        break;
    }
}

void g5_tentacle_whip_think_noop(void) {

}

void g5_tentacle_whip_strike(G5TentacleActionWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void gte_apply_matrix_sv_asm(void *, SVECTOR *, SVECTOR *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState_u11 g_game_state;
    extern s32 g_player_state_word;

    SVECTOR sv;
    G5TentaclePart *p;
    G5TentaclePart *p2;

    p = arg0->parts;
    switch (arg0->state.b.sub) {
    case 0:
        arg0->anim_state = 0;
        arg0->state.b.sub = 1;
        arg0->shadow_flags &= 0xFD;
        p = arg0->parts;
        p->flags |= 1;
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1CB4->world_x, g_game_state.s18000.f1CB4->world_z.l, 0x800);
        arg0->rot_z = -0x40;
        arg0->whip_vel = 0x28;
        arg0->bend_flag = 0;
        arg0->timer = 0;
        arg0->rot_x = 0;
        arg0->phase_flag = 0;
        /* fallthrough */
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x += arg0->timer;
        arg0->timer += 2;
        if (p->scale_x > 0xDDC) {
            arg0->state.b.sub = 2;
            arg0->anim_state = 0x01003F00;
        }
        if (p->scale_x > 0x800 && arg0->phase_flag == 0) {
            arg0->anim_state = 0x09003F00;
            arg0->phase_flag = 1;
        }
        if (arg0->bend_flag == 0) {
            arg0->rot_z -= arg0->whip_vel;
            arg0->whip_vel--;
        }
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x += arg0->timer;
        if (p->scale_x > 0x1000) {
            p->scale_x = 0x1000;
            arg0->state.b.sub = 3;
            arg0->timer = (actor_rand_u8() & 0xF) + 0xA;
        }
        if (arg0->bend_flag == 0) {
            arg0->rot_z -= arg0->whip_vel;
            arg0->whip_vel -= 8;
        }
        g5_tentacle_update_chain_mtx(arg0, arg0->parts);
        p2 = arg0->parts;
        sv.vx = 0x5DC;
        sv.vy = 0;
        sv.vz = 0;
        p = &p2[3];
        gte_apply_matrix_sv_asm(p2[3].world_mtx, &sv, &sv);
        sv.vy += p->world_y.s.lo;
        sv.vz += p->world_z.s.lo;
        if (sv.vy > -0x190 && arg0->bend_flag == 0) {
            arg0->state.b.sub = 4;
            arg0->timer = (actor_rand_u8() & 0xF) + 0x1E;
            arg0->bend_flag = 1;
            arg0->whip_vel = 0x40;
        }
        if ((arg0->ai_flags & 2) && g_game_state.s18000.f1CEF == 0) {
            g_player_state_word = 0x02020000;
            g_game_state.s18000.f1CEF |= 0x80;
            g_game_state.s18000.f1CD0 = arg0;
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(0xA, 0xFA, 0);
        }
        if (sv.vz < -0x6978) {
            arg0->rot_y -= 0x20;
        }
        if (sv.vz > -0x4D58) {
            arg0->rot_y += 0x20;
        }
        break;
    case 3:
        if (arg0->bend_flag == 0) {
            arg0->rot_z -= arg0->whip_vel;
            arg0->whip_vel -= 8;
        }
        g5_tentacle_update_chain_mtx(arg0, arg0->parts);
        p2 = arg0->parts;
        sv.vx = 0x5DC;
        sv.vy = 0;
        sv.vz = 0;
        p = &p2[3];
        gte_apply_matrix_sv_asm(p2[3].world_mtx, &sv, &sv);
        sv.vy += p->world_y.s.lo;
        sv.vz += p->world_z.s.lo;
        if (sv.vz < -0x6978) {
            arg0->rot_y -= 0x20;
        }
        if (sv.vz > -0x4D58) {
            arg0->rot_y += 0x20;
        }
        if (sv.vy > -0x190 && arg0->bend_flag == 0) {
            arg0->bend_flag = 1;
            arg0->whip_vel = 0x40;
            arg0->timer = (actor_rand_u8() & 0xF) + 0x14;
            arg0->state.b.sub = 4;
        }
        if ((arg0->ai_flags & 2) && g_game_state.s18000.f1CEF == 0) {
            g_player_state_word = 0x02020000;
            g_game_state.s18000.f1CEF |= 0x80;
            g_game_state.s18000.f1CD0 = arg0;
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(0xA, 0xFA, 0);
        }
        break;
    case 4:
        if (--arg0->timer == -1) {
            arg0->state.b.sub = 5;
            arg0->anim_state = 0x3F00;
            arg0->timer = 8;
        }
        p = arg0->parts;
        p[0].rot_z += arg0->whip_vel;
        p[1].rot_z -= arg0->whip_vel;
        p[2].rot_z -= arg0->whip_vel;
        p[3].rot_z -= arg0->whip_vel >> 1;
        arg0->whip_vel -= arg0->bend_flag * 2;
        g5_tentacle_update_part_rot(arg0, arg0->parts);
        p = arg0->parts;
        if ((((arg0->rot_z + p[0].rot_z + p[1].rot_z + p[2].rot_z + p[3].rot_z) & 0xFFF) > 0x800) &&
            (((arg0->rot_z + p[0].rot_z + p[1].rot_z + p[2].rot_z + p[3].rot_z) & 0xFFF) < 0x1000)) {
            p[0].rot_z -= arg0->whip_vel;
            p[1].rot_z += arg0->whip_vel;
            p[2].rot_z += arg0->whip_vel;
            p[3].rot_z += arg0->whip_vel >> 1;
            g5_tentacle_update_part_rot(arg0, arg0->parts);
            arg0->whip_vel = 0;
            arg0->bend_flag = 0;
            arg0->timer = 5;
        }
        break;
    case 5:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x -= arg0->timer;
        arg0->timer += 8;
        arg0->rot_z += 4;
        if (p->scale_x < 0) {
            p->scale_x = 0;
            arg0->state.w = 0x01000000;
        }
        break;
    }
}

void g5_tentacle_lash_think_noop(void) {

}

void g5_tentacle_lash_attack(Work33 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern u32 skelanim_step_euler_keyframe(Work33 *, s32, s32, s32);
    extern GameState_u13 g_game_state;
    extern u32 g_player_state_word;
    extern u8 k_g5_tentacle_lash_frame_tbl[][4];

    Part33 *p = arg0->f234;

    switch (arg0->state.b.f06) {
    case 0:
        p = arg0->f234;
        arg0->f1E8 = 0;
        arg0->f25C &= ~2;
        arg0->state.b.f06 = 1;
        p->f00 |= 1;
        arg0->f68 = -0x240;
        arg0->f66 = 0;
        arg0->f64 = k_g5_tentacle_lash_pitch_tbl[arg0->f2B4];
        g_game_state.f19D40->f2C4 |= 1 << (arg0->f2B4 + 4);
        sndmgr_queue_actor_sfx(0, arg0);
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->f124 += 0x40;
        if (p->f124 > 0xC00) {
            arg0->state.b.f06 = 2;
            arg0->f207 = actor_rand_u8() & 1;
            arg0->f1E8 = ((arg0->f207 + 7) << 24) + 0x1F00;
        }
        if (p->f124 >= 0x7E9) {
            arg0->f68 += 0x20;
            if (arg0->f68 > 0x20) {
                arg0->f68 = 0x20;
            }
        }
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        p->f124 += 0x40;
        if (p->f124 > 0x1000) {
            p->f124 = 0x1000;
            arg0->state.b.f06 = 3;
            arg0->f1F4 = (actor_rand_u8() & 0xF) + 10;
        }
        if (k_g5_tentacle_lash_frame_tbl[arg0->f207][0] < *((u8 *)arg0 + 0x1E9) &&
            *((u8 *)arg0 + 0x1E9) < k_g5_tentacle_lash_frame_tbl[arg0->f207][1]) {
            arg0->f68 += 8;
        }
        break;
    case 3:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.b.f06 = 4;
            arg0->f1E8 = 0x1F00;
        }
        if (k_g5_tentacle_lash_frame_tbl[arg0->f207][0] < *((u8 *)arg0 + 0x1E9) &&
            *((u8 *)arg0 + 0x1E9) < k_g5_tentacle_lash_frame_tbl[arg0->f207][1]) {
            arg0->f68 += 8;
        }
        if (k_g5_tentacle_lash_frame_tbl[arg0->f207][2] < *((u8 *)arg0 + 0x1E9) &&
            *((u8 *)arg0 + 0x1E9) < k_g5_tentacle_lash_frame_tbl[arg0->f207][3]) {
            arg0->f68 += 4;
            if ((arg0->f2BC & 4) && g_game_state.f19CEF == 0 && g_game_state.f19D40->f1F2 >= 0) {
                if (pl_apply_damage(15, 0) == 2) {
                    g_player_state_word = 0x03000000;
                } else {
                    s32 t = actor_same_facing_hemi(arg0, &g_player_actor);
                    g_player_state_word = ((~t & 1) << 16) + 0x05000000;
                    if (arg0->f28C > 6000) {
                        g_player_state_word = 0x05020000;
                        g_game_state.f19AE6 = 0xD80;
                        if (arg0->f2B4 < 2) {
                            g_game_state.f19AE6 = 0x280;
                        }
                    }
                }
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CEF |= 0x80;
                g_game_state.f19CA4 = arg0->f224;
                g_game_state.f19CA8 = arg0->f228;
                sndmgr_queue_actor_sfx(3, arg0);
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(10, 250, 0);
            }
        }
        break;
    case 4:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        p->f124 -= 0x40;
        if (p->f124 < 0) {
            p->f124 = 0;
            arg0->state.w = 0x01000000;
            g_game_state.f19D40->f2C4 &= ~(1 << (arg0->f2B4 + 4));
        }
        break;
    }
}

void g5_tentacle_wriggle_think_noop(void) {

}

void g5_tentacle_wriggle_track(Work_u15 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern void g5_tentacle_turn_pitch(void *, s32, s32, s32);
    extern S_800c76b0 g_game_state;

    u32 r0, r1;

    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = (((actor_rand_u8() & 3) + 9) << 24) + ((((actor_rand_u8() & 0xFF) % 90) & 0xFF) << 16) + 0x3F00;
        arg0->f6 = 1;
        arg0->f1F6 = (actor_rand_u8() & 0xF) + 60;
        arg0->f206 = 3;
    case 1:
        g5_tentacle_turn_pitch(arg0, g_game_state.f19CB4->f50, g_game_state.f19CB4->f54, 8);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        if (--arg0->f1F6 == -1) {
            arg0->f1E8 = (((((actor_rand_u8() & 0xFF) % 3) & 0xFF) + 9) << 24) + ((((actor_rand_u8() & 0xFF) % 90) & 0xFF) << 16) + 0x3F00;
            arg0->f1F4 = (actor_rand_u8() & 0xF) + 60;
        }
        break;
    }
}

void g5_tentacle_extend_think_noop(void) {

}

void g5_tentacle_extend(G5TentacleActionWork *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz();
    extern s32 skelanim_step_euler_keyframe();
    extern GlobalC76B0 g_game_state;

    G5TentaclePart *s0;

    s0 = arg0->parts;
    switch (arg0->state.b.sub) {
    case 0:
        arg0->anim_state = 0;
        arg0->state.b.sub = 1;
        s0->flags |= 1;
        arg0->rot_z = -0x20;
        arg0->rot_y = 0;
        arg0->rot_x = actor_atan2_xz(
            arg0->pos_y.s.lo,
            (s16)-arg0->pos_z.s.lo,
            g_game_state.unk_19CB4->world_y.s.lo,
            (s16)-g_game_state.unk_19CB4->world_z.s.lo);
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        s0->scale_x += 0x40;
        if (s0->scale_x >= 0x801) {
            arg0->state.b.sub = 2;
            arg0->anim_state = 0x09001F00;
        }
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        s0->scale_x += 0x40;
        if (s0->scale_x >= 0x1001) {
            s0->scale_x = 0x1000;
            arg0->state.w = 0x01040000;
        }
        break;
    }
}

void g5_tentacle_retract_think_noop(void) {

}

void g5_tentacle_retract(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        temp_v0 = (*(u16 *)((s8 *)(temp_s0) + (0x124))) - 0x40;
        (*(u16 *)((s8 *)(temp_s0) + (0x124))) = temp_v0;
        if ((s16)temp_v0 < 0) {
            (*(u16 *)((s8 *)(temp_s0) + (0x124))) = 0U;
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        return;
    }
}

void g5_tentacle_swing_think_noop(void) {

}

void g5_tentacle_swing_track(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern s32 g5_tentacle_turn_pitch();
    extern S_800c76b0_u21 g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x07001F00;
    case 1:
        g5_tentacle_turn_pitch(arg0, (*(s32 *)((s8 *)(g_game_state.f19CB4) + (0x50))) - 0x1F4, (*(s32 *)((s8 *)(g_game_state.f19CB4) + (0x54))), 0x40);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
        }
        break;
    }
}

void g5_tentacle_anchor_think_noop(void) {

}
