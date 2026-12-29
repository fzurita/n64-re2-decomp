/* Merged Pure-C TU: ovl11/ovl11_mod_08 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1CEF];
        u8 f1CEF;
    } s18000;
} GameState;
typedef struct {
    s16 v[2][3];
} Sp20;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR6;
typedef struct {
    u32 f00;
    u8 pad04[0x12C];
    u32 f130;
    u32 f134;
} ModelPart;
typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } rno;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x180];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x2C];
    s32 f234;
    u8 pad238[0x24];
    u8 f25C;
} Work11b;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u3;
typedef struct {
    u32 w[5];
} ROTMAT;
typedef struct {
    ROTMAT rot;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    s32 f04;
    MATRIX f08;
    u8 pad28[8];
} SubWork;
typedef struct {
    u32 f00;
    u8 pad04[0x48];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;
typedef struct {
    u32 f00;
    u8 pad04[0x10];
    MATRIX f14;
    u8 pad34[0x30];
    SVECTOR_u3 f64;
    u8 pad6C[0x138];
    s32 f1A4;
    u8 pad1A8[0x10];
    ROTMAT f1B8;
    s32 f1CC;
    s32 f1D0;
    s32 f1D4;
    u8 pad1D8[0x40];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x54];
    u8 f2B4;
    u8 f2B5;
    u16 f2B6;
    u8 f2B8;
    u8 f2B9;
    u8 f2BA;
    u8 f2BB;
    s16 f2BC;
    u8 pad2BE[2];
    s32 f2C0;
    u8 pad2C4[0xA];
    s16 f2CE;
} Work;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s32 m[8];
} MATRIX_u4;
typedef struct {
    u32 f00;
    u8 pad04[0x24];
    SVECTOR f28;
    u8 pad30[8];
    u8 f38[0x14];
    VECTOR pos;
    u8 pad5C[0xB5];
    s8 f111;
    u8 pad112[0x66];
} Part11;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Part11 *f234;
    u8 pad238[0x24];
    s8 f25C;
    u8 pad25D[0x59];
    u16 f2B6;
} Work11;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u5;
typedef struct {
    u8 pad0[0x8];
    u8 f08[0x30];
    u8 f38[0x16];
    u16 f4E;
    u8 pad50[0x6];
    u16 f56;
} Part_u5;
typedef struct {
    u8 pad0[0x14];
    u8 f14[0x52];
    u16 f66;
    u8 pad68[0x140];
    u16 f1A8;
    u8 pad1AA[0x8A];
    Part_u5 *f234;
} Work_u5;

extern Sp20 k_zombie_leg_bite_offsets;
extern s32 k_zombie_pl_death_state_tbl;
extern SVECTOR k_zombie_severed_head_vel;

extern s32 actor_turn_toward_xz();
extern u32 actor_rand_u8(void);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void shadow_update_slot_pos(s32, s32, s32, s32);
extern void shadow_set_slot_color(s32, s32);
extern void gte_rot_matrix_yxz(SVECTOR_u3 *, MATRIX *);
extern void re2_memset(void *, s32, s32);
extern s32 skelanim_unpack_masked_bones(SubWork *, s32, s32, s32);
extern void esp_kill_by_bank_id(s32, s32, void *);
extern void gte_rot_matrix_x(s32, MATRIX_u4 *);
extern void gte_rot_matrix_y(s32, MATRIX_u4 *);
extern void gte_rot_matrix_z(s32, MATRIX_u4 *);
extern s32 sca_check_actor_collision(VECTOR *, s32, s32, s32);
extern s16 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, Work11 *);
void zombie_spawn_water_splash(Work_u5 *arg0);

typedef struct ZombieLegBiteActor ZombieLegBiteActor;
struct ZombieLegBiteActor {
    u32 flags;
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 mode;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    u16 yaw;
    u8 pad68[0x180];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 flags;
            u8 step;
        } parts;
    } anim;
    u8 pad1EC[8];
    u16 yaw_offset;
    u8 pad1F6[0x3E];
    u8 *part_base;
    u8 pad238[0x18];
    ZombieLegBiteActor *target;
    u8 pad254[8];
    u8 status_flags;
};

void zombie_pl_bite_leg(ZombieLegBiteActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_grapple_offset();
    extern s32 esp_spawn_basic();
    extern s32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState g_game_state;

    SVECTOR sp10;
    u8 sp18[2] = { 6, 10 };
    Sp20 sp20 = k_zombie_leg_bite_offsets;
    ZombieLegBiteActor *target;

    arg0->flags |= 4;
    target = arg0->target;

    switch (arg0->state.parts.sub_state) {
    case 0:
        arg0->anim.word = (sp18[arg0->state.parts.mode - 2] << 24) + 0xF00;
        arg0->state.parts.sub_state = 1;
        arg0->yaw_offset = 0x800;
        actor_turn_toward_xz(arg0, target->pos_x, target->pos_z, 0x800);
        if (arg0->state.parts.mode & 1) {
            arg0->yaw_offset = 0;
            arg0->yaw += 0x800;
        }
        sndmgr_queue_sfx_3d(0x04000001, &arg0->pos_x);
        arg0->status_flags |= 0x12;
    case 1:
        arg0->yaw += arg0->yaw_offset;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->yaw -= arg0->yaw_offset;
        arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        arg0->anim.word = (sp18[arg0->state.parts.mode - 2] + 1) << 24;
        arg0->state.parts.sub_state = 3;
    case 3:
        if (arg0->anim.parts.frame == 0) {
            u8 *p = arg0->part_base;
            s32 ang, off;
            sp10.vx = sp20.v[arg0->state.parts.mode & 1][0];
            sp10.vy = sp20.v[arg0->state.parts.mode & 1][1];
            sp10.vz = sp20.v[arg0->state.parts.mode & 1][2];
            ang = arg0->yaw + ((actor_rand_u8() & 0xFF) * 2);
            off = ((arg0->state.parts.mode & 1) * 0x800) - 0x100;
            esp_spawn_basic(0xFD0, (s16)(ang + off), p + 0x4A0, &sp10);
        }
        if (arg0->anim.parts.frame == 3) {
            u8 *p = arg0->part_base;
            s32 ang, off;
            sp10.vx = sp20.v[arg0->state.parts.mode & 1][0];
            sp10.vy = sp20.v[arg0->state.parts.mode & 1][1];
            sp10.vz = sp20.v[arg0->state.parts.mode & 1][2];
            ang = arg0->yaw + ((actor_rand_u8() & 0xFF) * 2);
            off = ((arg0->state.parts.mode & 1) * 0x800) - 0x100;
            esp_spawn_basic(0x17D0, (s16)(ang + off), p + 0x4A0, &sp10);
        }
        arg0->yaw += arg0->yaw_offset;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->yaw -= arg0->yaw_offset;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 4:
        arg0->anim.word = ((sp18[arg0->state.parts.mode - 2] + 2) << 24) + 0x700;
        arg0->state.parts.sub_state = 5;
        goto L_step;
    case 6:
        arg0->anim.word = 0x09000000;
        arg0->state.parts.sub_state = 7;
        if (arg0->state.parts.mode & 1) {
            arg0->yaw_offset = 0x800;
            arg0->yaw += 0x800;
        }
    case 5:
    case 7:
    L_step:
        arg0->yaw += arg0->yaw_offset;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->yaw -= arg0->yaw_offset;
        arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 8:
        arg0->state.word = 0x01000000;
        g_game_state.s18000.f1CEF &= ~0x80;
        arg0->status_flags &= ~0x12;
        arg0->flags &= ~0x1004;
        target->flags &= ~0x1004;
        break;
    }
}

void zombie_pl_death_dispatch(void *arg0) {
    extern s32 sndmgr_queue_sfx_3d();

    s16 temp_v1;

    (*(s32 (**)())((((s32)&k_zombie_pl_death_state_tbl) + ((*(u8 *)((s8 *)(arg0) + (5))) * 4))))();
    temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x1A8)));
    if ((temp_v1 != 0) && (((*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x50))) - 0x1F4) < temp_v1) && (((*(u8 *)((s8 *)(arg0) + (0x1E9))) & 0xF) == 1)) {
        zombie_spawn_water_splash(arg0);
        sndmgr_queue_sfx_3d(0x02020001, (unsigned char *)(arg0) + 0x28);
    }
}

void zombie_pl_death_eaten(Work11b *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(Work11b *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, s32, SVECTOR6 *);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern s32 skelanim_step_euler_keyframe(Work11b *, s32, s32, s32);

    SVECTOR6 vec;
    u8 tbl[2] = { 0xD, 0xF };

    switch (arg0->rno.b.b2) {
    case 0:
        {
            u8 t = tbl[arg0->rno.b.b1];
            arg0->rno.b.b2 = 1;
            arg0->f1F4 = 0x800;
            arg0->f1E8.w = (t << 24) + 0xF00;
        }
        if (arg0->rno.b.b1 & 1) {
            arg0->f1F4 = 0;
        }
        arg0->f25C |= 1;
        sndmgr_queue_sfx_3d(0x04030001, &arg0->f28);
        arg0->f25C |= 0x12;
        pad_rumble_add_ramp(0x21, 0x32, 0x96, 0);
        pad_rumble_add_large(8, 0xFA, 0x21);
        pad_rumble_add_small(0x32, 0x41);
        pad_rumble_add_large(6, 0xFA, 0x4B);
        pad_rumble_add_large(6, 0xFA, 0x56);
        pad_rumble_add_large(6, 0xFA, 0x73);
        pad_rumble_add_ramp(0x5A, 0xFA, 0, 0x79);
    case 1:
        arg0->f66 += arg0->f1F4;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->f66 -= arg0->f1F4;
        arg0->rno.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->f1E8.b.b1 >= 0x29 && arg0->f1E8.b.b1 < 0x63 && !(arg0->f1E8.b.b1 & 1)) {
            s32 p = arg0->f234;
            s32 a0;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            a0 = ((actor_rand_u8() & 0xFF) << 3) + 0xBD0;
            esp_spawn_basic(a0, (actor_rand_u8() & 0xFF) << 4, p + 0xBF8, &vec);
        }
        if (arg0->f1E8.b.b1 >= 0x64 && arg0->f1E8.b.b1 < 0x69) {
            s32 p = arg0->f234;
            ModelPart *mp;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(0x17D0, (actor_rand_u8() & 0xFF) << 4, p + 0xBF8, &vec);
            p = arg0->f234;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(0x1BD0, (actor_rand_u8() & 0xFF) << 4, p + 0xBF8, &vec);
            mp = (ModelPart *)((u8 *)arg0->f234 + 0xBC0);
            mp->f00 |= 0x80;
            mp->f130 = 0x40;
            mp->f134 = 0x00202030;
            mp = (ModelPart *)arg0->f234;
            mp->f130 = 0x80;
            mp->f134 = 0x00101030;
            mp->f00 |= 0x80;
        }
        break;
    case 2:
        arg0->rno.b.b2 = 3;
        arg0->f1E8.b.b1 = 0;
        arg0->f1F2 = -0x8000;
        arg0->f1E8.b.b0++;
    case 3:
        arg0->f1E8.b.b2 = 10;
        arg0->rno.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 4:
        arg0->rno.b.b2 = 5;
        arg0->f207 = (actor_rand_u8() & 0x1F) + 3;
    case 5:
        arg0->f207--;
        if (arg0->f207 == -1) {
            arg0->rno.b.b2 = 3;
        }
        break;
    case 6:
        arg0->rno.w = 0x07000000;
        break;
    }
}

void zombie_update_crawl_blood(Work *arg0, s32 arg1, s32 arg2) {
    extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR_u3 *, SVECTOR_u3 *);
    extern s32 g_game_state;

    SubWork sub;
    SVECTOR_u3 sv0;
    SVECTOR_u3 sv1;
    MATRIX mat;

    re2_memset(&sub, 0, sizeof(sub));
    sub.f04 = 0x7E;
    if (!(arg0->f2B6 & 1)) {
        return;
    }

    switch (arg0->f2B5) {
    case 0:
        {
            Part *p;
            arg0->f2B9 = 0;
            arg0->f2BA = 7;
            arg0->f2B8 = arg0->f2B4;
            p = &arg0->f234[1];
            arg0->f1CC = p->f4C;
            arg0->f1D4 = p->f54;
            arg0->f2B5 = 1;
            arg0->f2BC = arg0->f64.vy;
            arg0->f2BB = (actor_rand_u8() & 0x1F) + 0xA;
            shadow_alloc_slot(&arg0->f2C0, 0, 0x02BC01F4, 0, &arg0->f1CC);
        }
    case 1:
        sub.f00 = arg0->f2B8;
        sub.f01 = arg0->f2B9;
        sub.f02 = arg0->f2BA;
        skelanim_unpack_masked_bones(&sub, arg0->f1A4, arg0->f218, 0x200);
        arg0->f2B8 = sub.f00;
        arg0->f2B9 = sub.f01;
        arg0->f2BA = sub.f02;
        sv0.vx = 0;
        sv0.vy = arg0->f2BC;
        sv0.vz = 0;
        gte_rot_matrix_yxz(&sv0, &mat);
        sv0.vx = (actor_rand_u8() & 7) + 0xA;
        sv0.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv0, &sv1);
        arg0->f1CC += sv1.vx;
        arg0->f1D4 += sv1.vz;
        if (--arg0->f2BB == 0xFF) {
            arg0->f2B5 = 2;
        }
        break;
    case 2:
        arg0->f2B8 = 1;
        arg0->f2BA = 7;
        arg0->f2B9 = 0;
        arg0->f2B5 = 3;
    case 3:
        sub.f00 = arg0->f2B8;
        sub.f01 = arg0->f2B9;
        sub.f02 = arg0->f2BA;
        arg0->f2B5 += skelanim_unpack_masked_bones(&sub, arg1, arg2, 0x200);
        arg0->f2B8 = sub.f00;
        arg0->f2B9 = sub.f01;
        arg0->f2BA = sub.f02;
        sv0.vx = 0;
        sv0.vy = arg0->f2BC;
        sv0.vz = 0;
        gte_rot_matrix_yxz(&sv0, &mat);
        sv0.vx = 0x1E;
        sv0.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv0, &sv1);
        arg0->f1CC += sv1.vx;
        arg0->f1D4 += sv1.vz;
        break;
    case 4:
        arg0->f234[1].f00 |= 0x40;
        arg0->f2B5 = 5;
        arg0->f2B8 = 0x16;
        arg0->f2B9 = 0;
        arg0->f2BA = 7;
        arg0->f2BB = (actor_rand_u8() & 0x1F) + 0xA;
        shadow_set_slot_color(arg0->f2C0, g_game_state);
        if (actor_rand_u8() & 1) {
            arg0->f2B5 = 8;
            return;
        }
    case 5:
        sub.f00 = arg0->f2B8;
        sub.f01 = arg0->f2B9;
        sub.f02 = arg0->f2BA;
        arg0->f2B5 += skelanim_unpack_masked_bones(&sub, arg1, arg2, 0x200);
        arg0->f2B8 = sub.f00;
        arg0->f2B9 = sub.f01;
        arg0->f2BA = sub.f02;
        break;
    case 6:
        arg0->f2BB = (actor_rand_u8() & 0x1F) + 0x3C;
        arg0->f2B5 = 7;
        if (!(actor_rand_u8() & 0xF)) {
            arg0->f2B5 = 8;
            return;
        }
    case 7:
        sub.f00 = arg0->f2B8;
        sub.f01 = 0;
        sub.f02 = 0;
        skelanim_unpack_masked_bones(&sub, arg1, arg2, 0x200);
        if (--arg0->f2BB == 0xFF) {
            arg0->f2B5 = 5;
        }
        break;
    case 8:
        sub.f00 = arg0->f2B8;
        sub.f01 = 0;
        sub.f02 = 0;
        skelanim_unpack_masked_bones(&sub, arg1, arg2, 0x200);
        break;
    }

    if (arg0->f2B5 < 4) {
        s16 old_vy = arg0->f64.vy;
        arg0->f64.vy = arg0->f2BC;
        gte_rot_matrix_yxz(&arg0->f64, &arg0->f14);
        arg0->f64.vy = old_vy;
        gte_comp_matrix_asm(&arg0->f14, &sub.f08, &mat);
        arg0->f1B8.w[0] = mat.rot.w[0];
        arg0->f1B8.w[1] = mat.rot.w[1];
        arg0->f1B8.w[2] = mat.rot.w[2];
        arg0->f1B8.w[3] = mat.rot.w[3];
        arg0->f1B8.w[4] = mat.rot.w[4];
        arg0->f1D0 = sub.f08.t[1] + arg0->f2CE;
    }

    shadow_update_slot_pos(arg0->f2C0, arg0->f25E, arg0->f2BC, (arg0->f00 & 0x400) >> 9);
}

void zombie_update_severed_head(Work11 *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void gte_comp_matrix_asm(void *, MATRIX_u4 *, void *);
    extern void gte_apply_matrix_sv_asm(MATRIX_u4 *, SVECTOR *, SVECTOR *);
    extern MATRIX_u4 k_gte_identity_mtx;

    MATRIX_u4 mat;
    SVECTOR sv = k_zombie_severed_head_vel;
    VECTOR old_pos;
    Part11 *base;
    Part11 *p;
    s16 floor_y;

    if (arg0->f2B6 & 0x180) {
        base = arg0->f234;
        p = &base[8];
        if (arg0->f2B6 & 0x80) {
            arg0->f25C = 1;
            base[8].f00 |= 0x8040;
            arg0->f2B6 = (arg0->f2B6 & ~0x80) | 0x100;
            mat = k_gte_identity_mtx;
            gte_rot_matrix_y(arg0->f66 + 0x800, &mat);
            gte_apply_matrix_sv_asm(&mat, &sv, &base[8].f28);
            p->f111 = 2;
        }
        mat = k_gte_identity_mtx;
        gte_rot_matrix_z(0x80, &mat);
        gte_rot_matrix_x(0x40, &mat);
        gte_comp_matrix_asm(&base[8].f38, &mat, &base[8].f38);
        old_pos = base[8].pos;
        p->pos.vx += p->f28.vx;
        p->pos.vy += p->f28.vy;
        p->pos.vz += p->f28.vz;
        floor_y = sca_query_floor_ceil_y(&old_pos, 100, 0x2000, 1);
        if (sca_check_actor_collision(&base[8].pos, 100, 1 << (p->pos.vy / -1800), 0x2000) != 0) {
            base[8].pos = old_pos;
            floor_y = sca_query_floor_ceil_y(&base[8].pos, 100, 0x2000, 1);
            p->f28.vx *= -1;
            p->f28.vz *= -1;
            esp_spawn_basic(0x3E8, (actor_rand_u8() & 0xFF) << 4, &base[8].f38, NULL);
            if (--p->f111 == -1) {
                arg0->f2B6 &= ~0x100;
                base[8].f00 = 0;
                esp_kill_by_bank_id(5, 3, &base[8].f38);
                return;
            }
            if (sca_check_actor_collision(&base[8].pos, 100, 1 << (p->pos.vy / -1800), 0x2000) != 0) {
                arg0->f2B6 &= ~0x100;
                base[8].f00 = 0;
                esp_kill_by_bank_id(5, 3, &base[8].f38);
                return;
            }
        }
        p->f28.vy += 50;
        if (floor_y - 200 < p->pos.vy) {
            p->pos.vy = floor_y - 200;
            p->f28.vx >>= 1;
            p->f28.vz >>= 1;
            p->f28.vy = -(p->f28.vy >> 2);
            old_pos.vz = 0;
            old_pos.vy = 0;
            old_pos.vx = 0;
            esp_spawn_basic(0x3E8, (actor_rand_u8() & 0xFF) << 4, &p->f38, NULL);
            sndmgr_queue_actor_sfx(7, arg0);
            if (--p->f111 == -1) {
                arg0->f2B6 &= ~0x100;
                p->f00 = 0;
                esp_kill_by_bank_id(5, 3, &p->f38);
            }
        }
    }
}

void zombie_spawn_water_splash(Work_u5 *arg0) {
    extern void esp_spawn_basic(u32, s16, void *, SVECTOR_u5 *);
    extern void gte_comp_matrix_asm(void *, void *, void *);
    extern void gte_apply_matrix_sv_asm(void *, SVECTOR_u5 *, SVECTOR_u5 *);
    extern s32 k_gte_identity_mtx;

    SVECTOR_u5 sp10;
    SVECTOR_u5 sp18;
    Part_u5 *p;
    void *m;

    m = arg0->f14;
    p = arg0->f234;
    gte_comp_matrix_asm(m, p->f08, p->f38);
    sp10.vx = p->f4E;
    sp10.vy = arg0->f1A8;
    sp10.vz = p->f56;
    sp18.vx = 0x12C;
    sp18.vy = 0;
    sp18.vz = 0;
    gte_apply_matrix_sv_asm(m, &sp18, &sp18);
    sp18.vx += sp10.vx;
    sp18.vy += sp10.vy;
    sp18.vz += sp10.vz;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->f66 - ((actor_rand_u8() & 0xFF) * 4), &k_gte_identity_mtx, &sp18);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->f66 - (((actor_rand_u8() & 0xFF) * 4) - 0x400), &k_gte_identity_mtx, &sp18);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->f66 - (((actor_rand_u8() & 0xFF) * 4) - 0x800), &k_gte_identity_mtx, &sp10);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->f66 - (((actor_rand_u8() & 0xFF) * 4) - 0xC00), &k_gte_identity_mtx, &sp10);
}
