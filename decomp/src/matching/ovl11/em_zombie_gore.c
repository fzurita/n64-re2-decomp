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
        u8 player_status_flags;
    } s18000;
} GameState;
typedef struct {
    s16 v[2][3];
} ZombieBiteOffsetTbl;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR6;
typedef struct {
    u32 flags;
    u8 pad04[0x12C];
    u32 blood_timer;
    u32 blood_color;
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
    s32 pos_x;
    u8 pad2C[0x3A];
    u16 yaw;
    u8 pad68[0x180];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim;
    u8 pad1EC[6];
    s16 anim_speed;
    u16 yaw_offset;
    u8 pad1F6[0x11];
    s8 pause_timer;
    u8 pad208[0x2C];
    s32 part_base;
    u8 pad238[0x24];
    u8 status_flags;
} ZombieEatenActor;
typedef struct {
    s16 vx, vy, vz, pad;
} ZombieSvec;
typedef struct {
    u32 w[5];
} ROTMAT;
typedef struct {
    ROTMAT rot;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 anim_id;
    u8 frame;
    u8 flags;
    u8 step;
    s32 bone_mask;
    MATRIX root_mtx;
    u8 pad28[8];
} ZombieCrawlAnimWork;
typedef struct {
    u32 flags;
    u8 pad04[0x48];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad58[0x120];
} ZombieCrawlPart;
typedef struct {
    u32 flags;
    u8 pad04[0x10];
    MATRIX local_mtx;
    u8 pad34[0x30];
    ZombieSvec rot;
    u8 pad6C[0x138];
    s32 anim_hdr;
    u8 pad1A8[0x10];
    ROTMAT blood_rot;
    s32 blood_pos_x;
    s32 blood_pos_y;
    s32 blood_pos_z;
    u8 pad1D8[0x40];
    s32 anim_data;
    u8 pad21C[0x18];
    ZombieCrawlPart *parts;
    u8 pad238[0x26];
    s16 floor_y;
    u8 pad260[0x54];
    u8 crawl_init_anim;
    u8 crawl_state;
    u16 gore_flags;
    u8 crawl_anim_id;
    u8 crawl_anim_frame;
    u8 crawl_anim_flags;
    u8 crawl_timer;
    s16 crawl_yaw;
    u8 pad2BE[2];
    s32 shadow_slot;
    u8 pad2C4[0xA];
    s16 blood_y_offset;
} ZombieCrawlActor;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s32 m[8];
} ZombieHeadMtx;
typedef struct {
    u32 flags;
    u8 pad04[0x24];
    SVECTOR vel;
    u8 pad30[8];
    u8 world_mtx[0x14];
    VECTOR pos;
    u8 pad5C[0xB5];
    s8 bounce_count;
    u8 pad112[0x66];
} ZombieHeadPart;
typedef struct {
    u8 pad0[0x66];
    s16 yaw;
    u8 pad68[0x1CC];
    ZombieHeadPart *parts;
    u8 pad238[0x24];
    s8 status_flags;
    u8 pad25D[0x59];
    u16 gore_flags;
} ZombieHeadActor;
typedef struct {
    s16 vx, vy, vz, pad;
} ZombieSplashVec;
typedef struct {
    u8 pad0[0x8];
    u8 local_mtx[0x30];
    u8 world_mtx[0x16];
    u16 pos_x_lo;
    u8 pad50[0x6];
    u16 pos_z_lo;
} ZombieSplashPart;
typedef struct {
    u8 pad0[0x14];
    u8 actor_mtx[0x52];
    u16 yaw;
    u8 pad68[0x140];
    u16 water_y;
    u8 pad1AA[0x8A];
    ZombieSplashPart *parts;
} ZombieSplashActor;

extern ZombieBiteOffsetTbl k_zombie_leg_bite_offsets;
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
extern void gte_rot_matrix_yxz(ZombieSvec *, MATRIX *);
extern void re2_memset(void *, s32, s32);
extern s32 skelanim_unpack_masked_bones(ZombieCrawlAnimWork *, s32, s32, s32);
extern void esp_kill_by_bank_id(s32, s32, void *);
extern void gte_rot_matrix_x(s32, ZombieHeadMtx *);
extern void gte_rot_matrix_y(s32, ZombieHeadMtx *);
extern void gte_rot_matrix_z(s32, ZombieHeadMtx *);
extern s32 sca_check_actor_collision(VECTOR *, s32, s32, s32);
extern s16 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, ZombieHeadActor *);
void zombie_spawn_water_splash(ZombieSplashActor *arg0);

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

enum ZombieLegBiteStep {
    ZOMBIE_LEGBITE_START      = 0,
    ZOMBIE_LEGBITE_PULL_DOWN  = 1,
    ZOMBIE_LEGBITE_CHOMP_INIT = 2,
    ZOMBIE_LEGBITE_CHOMP_LOOP = 3,
    ZOMBIE_LEGBITE_SHAKE_INIT = 4,
    ZOMBIE_LEGBITE_SHAKE_STEP = 5,
    ZOMBIE_LEGBITE_KICK_INIT  = 6,
    ZOMBIE_LEGBITE_KICK_STEP  = 7,
    ZOMBIE_LEGBITE_FINISH     = 8
};

enum ZombieEatenStep {
    ZOMBIE_EATEN_INIT       = 0,
    ZOMBIE_EATEN_PLAY       = 1,
    ZOMBIE_EATEN_LOOP_INIT  = 2,
    ZOMBIE_EATEN_LOOP_STEP  = 3,
    ZOMBIE_EATEN_PAUSE_INIT = 4,
    ZOMBIE_EATEN_PAUSE_WAIT = 5,
    ZOMBIE_EATEN_DONE       = 6
};

enum ZombieCrawlBloodStep {
    ZOMBIE_CRAWL_INIT          = 0,
    ZOMBIE_CRAWL_STAGGER       = 1,
    ZOMBIE_CRAWL_COLLAPSE_INIT = 2,
    ZOMBIE_CRAWL_COLLAPSE_STEP = 3,
    ZOMBIE_CRAWL_TWITCH_INIT   = 4,
    ZOMBIE_CRAWL_TWITCH_STEP   = 5,
    ZOMBIE_CRAWL_REST_INIT     = 6,
    ZOMBIE_CRAWL_REST_WAIT     = 7,
    ZOMBIE_CRAWL_STILL         = 8
};

void zombie_pl_bite_leg(ZombieLegBiteActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_grapple_offset();
    extern s32 esp_spawn_basic();
    extern s32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState g_game_state;

    SVECTOR sp10;
    u8 sp18[2] = { 6, 10 };
    ZombieBiteOffsetTbl sp20 = k_zombie_leg_bite_offsets;
    ZombieLegBiteActor *target;

    arg0->flags |= 4;
    target = arg0->target;

    switch (arg0->state.parts.sub_state) {
    case ZOMBIE_LEGBITE_START:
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
    case ZOMBIE_LEGBITE_PULL_DOWN:
        arg0->yaw += arg0->yaw_offset;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->yaw -= arg0->yaw_offset;
        arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case ZOMBIE_LEGBITE_CHOMP_INIT:
        arg0->anim.word = (sp18[arg0->state.parts.mode - 2] + 1) << 24;
        arg0->state.parts.sub_state = 3;
    case ZOMBIE_LEGBITE_CHOMP_LOOP:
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
    case ZOMBIE_LEGBITE_SHAKE_INIT:
        arg0->anim.word = ((sp18[arg0->state.parts.mode - 2] + 2) << 24) + 0x700;
        arg0->state.parts.sub_state = 5;
        goto L_step;
    case ZOMBIE_LEGBITE_KICK_INIT:
        arg0->anim.word = 0x09000000;
        arg0->state.parts.sub_state = 7;
        if (arg0->state.parts.mode & 1) {
            arg0->yaw_offset = 0x800;
            arg0->yaw += 0x800;
        }
    case ZOMBIE_LEGBITE_SHAKE_STEP:
    case ZOMBIE_LEGBITE_KICK_STEP:
    L_step:
        arg0->yaw += arg0->yaw_offset;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->yaw -= arg0->yaw_offset;
        arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case ZOMBIE_LEGBITE_FINISH:
        arg0->state.word = 0x01000000;
        g_game_state.s18000.player_status_flags &= ~0x80;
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

void zombie_pl_death_eaten(ZombieEatenActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(ZombieEatenActor *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, s32, SVECTOR6 *);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern s32 skelanim_step_euler_keyframe(ZombieEatenActor *, s32, s32, s32);

    SVECTOR6 vec;
    u8 tbl[2] = { 0xD, 0xF };

    switch (arg0->rno.b.b2) {
    case ZOMBIE_EATEN_INIT:
        {
            u8 t = tbl[arg0->rno.b.b1];
            arg0->rno.b.b2 = 1;
            arg0->yaw_offset = 0x800;
            arg0->anim.w = (t << 24) + 0xF00;
        }
        if (arg0->rno.b.b1 & 1) {
            arg0->yaw_offset = 0;
        }
        arg0->status_flags |= 1;
        sndmgr_queue_sfx_3d(0x04030001, &arg0->pos_x);
        arg0->status_flags |= 0x12;
        pad_rumble_add_ramp(0x21, 0x32, 0x96, 0);
        pad_rumble_add_large(8, 0xFA, 0x21);
        pad_rumble_add_small(0x32, 0x41);
        pad_rumble_add_large(6, 0xFA, 0x4B);
        pad_rumble_add_large(6, 0xFA, 0x56);
        pad_rumble_add_large(6, 0xFA, 0x73);
        pad_rumble_add_ramp(0x5A, 0xFA, 0, 0x79);
    case ZOMBIE_EATEN_PLAY:
        arg0->yaw += arg0->yaw_offset;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->yaw -= arg0->yaw_offset;
        arg0->rno.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->anim.b.b1 >= 0x29 && arg0->anim.b.b1 < 0x63 && !(arg0->anim.b.b1 & 1)) {
            s32 p = arg0->part_base;
            s32 a0;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            a0 = ((actor_rand_u8() & 0xFF) << 3) + 0xBD0;
            esp_spawn_basic(a0, (actor_rand_u8() & 0xFF) << 4, p + 0xBF8, &vec);
        }
        if (arg0->anim.b.b1 >= 0x64 && arg0->anim.b.b1 < 0x69) {
            s32 p = arg0->part_base;
            ModelPart *mp;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(0x17D0, (actor_rand_u8() & 0xFF) << 4, p + 0xBF8, &vec);
            p = arg0->part_base;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(0x1BD0, (actor_rand_u8() & 0xFF) << 4, p + 0xBF8, &vec);
            mp = (ModelPart *)((u8 *)arg0->part_base + 0xBC0);
            mp->flags |= 0x80;
            mp->blood_timer = 0x40;
            mp->blood_color = 0x00202030;
            mp = (ModelPart *)arg0->part_base;
            mp->blood_timer = 0x80;
            mp->blood_color = 0x00101030;
            mp->flags |= 0x80;
        }
        break;
    case ZOMBIE_EATEN_LOOP_INIT:
        arg0->rno.b.b2 = 3;
        arg0->anim.b.b1 = 0;
        arg0->anim_speed = -0x8000;
        arg0->anim.b.b0++;
    case ZOMBIE_EATEN_LOOP_STEP:
        arg0->anim.b.b2 = 10;
        arg0->rno.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case ZOMBIE_EATEN_PAUSE_INIT:
        arg0->rno.b.b2 = 5;
        arg0->pause_timer = (actor_rand_u8() & 0x1F) + 3;
    case ZOMBIE_EATEN_PAUSE_WAIT:
        arg0->pause_timer--;
        if (arg0->pause_timer == -1) {
            arg0->rno.b.b2 = 3;
        }
        break;
    case ZOMBIE_EATEN_DONE:
        arg0->rno.w = 0x07000000;
        break;
    }
}

void zombie_update_crawl_blood(ZombieCrawlActor *arg0, s32 arg1, s32 arg2) {
    extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, ZombieSvec *, ZombieSvec *);
    extern s32 g_game_state;

    ZombieCrawlAnimWork sub;
    ZombieSvec sv0;
    ZombieSvec sv1;
    MATRIX mat;

    re2_memset(&sub, 0, sizeof(sub));
    sub.bone_mask = 0x7E;
    if (!(arg0->gore_flags & 1)) {
        return;
    }

    switch (arg0->crawl_state) {
    case ZOMBIE_CRAWL_INIT:
        {
            ZombieCrawlPart *p;
            arg0->crawl_anim_frame = 0;
            arg0->crawl_anim_flags = 7;
            arg0->crawl_anim_id = arg0->crawl_init_anim;
            p = &arg0->parts[1];
            arg0->blood_pos_x = p->pos_x;
            arg0->blood_pos_z = p->pos_z;
            arg0->crawl_state = 1;
            arg0->crawl_yaw = arg0->rot.vy;
            arg0->crawl_timer = (actor_rand_u8() & 0x1F) + 0xA;
            shadow_alloc_slot(&arg0->shadow_slot, 0, 0x02BC01F4, 0, &arg0->blood_pos_x);
        }
    case ZOMBIE_CRAWL_STAGGER:
        sub.anim_id = arg0->crawl_anim_id;
        sub.frame = arg0->crawl_anim_frame;
        sub.flags = arg0->crawl_anim_flags;
        skelanim_unpack_masked_bones(&sub, arg0->anim_hdr, arg0->anim_data, 0x200);
        arg0->crawl_anim_id = sub.anim_id;
        arg0->crawl_anim_frame = sub.frame;
        arg0->crawl_anim_flags = sub.flags;
        sv0.vx = 0;
        sv0.vy = arg0->crawl_yaw;
        sv0.vz = 0;
        gte_rot_matrix_yxz(&sv0, &mat);
        sv0.vx = (actor_rand_u8() & 7) + 0xA;
        sv0.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv0, &sv1);
        arg0->blood_pos_x += sv1.vx;
        arg0->blood_pos_z += sv1.vz;
        if (--arg0->crawl_timer == 0xFF) {
            arg0->crawl_state = 2;
        }
        break;
    case ZOMBIE_CRAWL_COLLAPSE_INIT:
        arg0->crawl_anim_id = 1;
        arg0->crawl_anim_flags = 7;
        arg0->crawl_anim_frame = 0;
        arg0->crawl_state = 3;
    case ZOMBIE_CRAWL_COLLAPSE_STEP:
        sub.anim_id = arg0->crawl_anim_id;
        sub.frame = arg0->crawl_anim_frame;
        sub.flags = arg0->crawl_anim_flags;
        arg0->crawl_state += skelanim_unpack_masked_bones(&sub, arg1, arg2, 0x200);
        arg0->crawl_anim_id = sub.anim_id;
        arg0->crawl_anim_frame = sub.frame;
        arg0->crawl_anim_flags = sub.flags;
        sv0.vx = 0;
        sv0.vy = arg0->crawl_yaw;
        sv0.vz = 0;
        gte_rot_matrix_yxz(&sv0, &mat);
        sv0.vx = 0x1E;
        sv0.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv0, &sv1);
        arg0->blood_pos_x += sv1.vx;
        arg0->blood_pos_z += sv1.vz;
        break;
    case ZOMBIE_CRAWL_TWITCH_INIT:
        arg0->parts[1].flags |= 0x40;
        arg0->crawl_state = 5;
        arg0->crawl_anim_id = 0x16;
        arg0->crawl_anim_frame = 0;
        arg0->crawl_anim_flags = 7;
        arg0->crawl_timer = (actor_rand_u8() & 0x1F) + 0xA;
        shadow_set_slot_color(arg0->shadow_slot, g_game_state);
        if (actor_rand_u8() & 1) {
            arg0->crawl_state = 8;
            return;
        }
    case ZOMBIE_CRAWL_TWITCH_STEP:
        sub.anim_id = arg0->crawl_anim_id;
        sub.frame = arg0->crawl_anim_frame;
        sub.flags = arg0->crawl_anim_flags;
        arg0->crawl_state += skelanim_unpack_masked_bones(&sub, arg1, arg2, 0x200);
        arg0->crawl_anim_id = sub.anim_id;
        arg0->crawl_anim_frame = sub.frame;
        arg0->crawl_anim_flags = sub.flags;
        break;
    case ZOMBIE_CRAWL_REST_INIT:
        arg0->crawl_timer = (actor_rand_u8() & 0x1F) + 0x3C;
        arg0->crawl_state = 7;
        if (!(actor_rand_u8() & 0xF)) {
            arg0->crawl_state = 8;
            return;
        }
    case ZOMBIE_CRAWL_REST_WAIT:
        sub.anim_id = arg0->crawl_anim_id;
        sub.frame = 0;
        sub.flags = 0;
        skelanim_unpack_masked_bones(&sub, arg1, arg2, 0x200);
        if (--arg0->crawl_timer == 0xFF) {
            arg0->crawl_state = 5;
        }
        break;
    case ZOMBIE_CRAWL_STILL:
        sub.anim_id = arg0->crawl_anim_id;
        sub.frame = 0;
        sub.flags = 0;
        skelanim_unpack_masked_bones(&sub, arg1, arg2, 0x200);
        break;
    }

    if (arg0->crawl_state < 4) {
        s16 old_vy = arg0->rot.vy;
        arg0->rot.vy = arg0->crawl_yaw;
        gte_rot_matrix_yxz(&arg0->rot, &arg0->local_mtx);
        arg0->rot.vy = old_vy;
        gte_comp_matrix_asm(&arg0->local_mtx, &sub.root_mtx, &mat);
        arg0->blood_rot.w[0] = mat.rot.w[0];
        arg0->blood_rot.w[1] = mat.rot.w[1];
        arg0->blood_rot.w[2] = mat.rot.w[2];
        arg0->blood_rot.w[3] = mat.rot.w[3];
        arg0->blood_rot.w[4] = mat.rot.w[4];
        arg0->blood_pos_y = sub.root_mtx.t[1] + arg0->blood_y_offset;
    }

    shadow_update_slot_pos(arg0->shadow_slot, arg0->floor_y, arg0->crawl_yaw, (arg0->flags & 0x400) >> 9);
}

void zombie_update_severed_head(ZombieHeadActor *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void gte_comp_matrix_asm(void *, ZombieHeadMtx *, void *);
    extern void gte_apply_matrix_sv_asm(ZombieHeadMtx *, SVECTOR *, SVECTOR *);
    extern ZombieHeadMtx k_gte_identity_mtx;

    ZombieHeadMtx mat;
    SVECTOR sv = k_zombie_severed_head_vel;
    VECTOR old_pos;
    ZombieHeadPart *base;
    ZombieHeadPart *p;
    s16 floor_y;

    if (arg0->gore_flags & 0x180) {
        base = arg0->parts;
        p = &base[8];
        if (arg0->gore_flags & 0x80) {
            arg0->status_flags = 1;
            base[8].flags |= 0x8040;
            arg0->gore_flags = (arg0->gore_flags & ~0x80) | 0x100;
            mat = k_gte_identity_mtx;
            gte_rot_matrix_y(arg0->yaw + 0x800, &mat);
            gte_apply_matrix_sv_asm(&mat, &sv, &base[8].vel);
            p->bounce_count = 2;
        }
        mat = k_gte_identity_mtx;
        gte_rot_matrix_z(0x80, &mat);
        gte_rot_matrix_x(0x40, &mat);
        gte_comp_matrix_asm(&base[8].world_mtx, &mat, &base[8].world_mtx);
        old_pos = base[8].pos;
        p->pos.vx += p->vel.vx;
        p->pos.vy += p->vel.vy;
        p->pos.vz += p->vel.vz;
        floor_y = sca_query_floor_ceil_y(&old_pos, 100, 0x2000, 1);
        if (sca_check_actor_collision(&base[8].pos, 100, 1 << (p->pos.vy / -1800), 0x2000) != 0) {
            base[8].pos = old_pos;
            floor_y = sca_query_floor_ceil_y(&base[8].pos, 100, 0x2000, 1);
            p->vel.vx *= -1;
            p->vel.vz *= -1;
            esp_spawn_basic(0x3E8, (actor_rand_u8() & 0xFF) << 4, &base[8].world_mtx, NULL);
            if (--p->bounce_count == -1) {
                arg0->gore_flags &= ~0x100;
                base[8].flags = 0;
                esp_kill_by_bank_id(5, 3, &base[8].world_mtx);
                return;
            }
            if (sca_check_actor_collision(&base[8].pos, 100, 1 << (p->pos.vy / -1800), 0x2000) != 0) {
                arg0->gore_flags &= ~0x100;
                base[8].flags = 0;
                esp_kill_by_bank_id(5, 3, &base[8].world_mtx);
                return;
            }
        }
        p->vel.vy += 50;
        if (floor_y - 200 < p->pos.vy) {
            p->pos.vy = floor_y - 200;
            p->vel.vx >>= 1;
            p->vel.vz >>= 1;
            p->vel.vy = -(p->vel.vy >> 2);
            old_pos.vz = 0;
            old_pos.vy = 0;
            old_pos.vx = 0;
            esp_spawn_basic(0x3E8, (actor_rand_u8() & 0xFF) << 4, &p->world_mtx, NULL);
            sndmgr_queue_actor_sfx(7, arg0);
            if (--p->bounce_count == -1) {
                arg0->gore_flags &= ~0x100;
                p->flags = 0;
                esp_kill_by_bank_id(5, 3, &p->world_mtx);
            }
        }
    }
}

void zombie_spawn_water_splash(ZombieSplashActor *arg0) {
    extern void esp_spawn_basic(u32, s16, void *, ZombieSplashVec *);
    extern void gte_comp_matrix_asm(void *, void *, void *);
    extern void gte_apply_matrix_sv_asm(void *, ZombieSplashVec *, ZombieSplashVec *);
    extern s32 k_gte_identity_mtx;

    ZombieSplashVec sp10;
    ZombieSplashVec sp18;
    ZombieSplashPart *p;
    void *m;

    m = arg0->actor_mtx;
    p = arg0->parts;
    gte_comp_matrix_asm(m, p->local_mtx, p->world_mtx);
    sp10.vx = p->pos_x_lo;
    sp10.vy = arg0->water_y;
    sp10.vz = p->pos_z_lo;
    sp18.vx = 0x12C;
    sp18.vy = 0;
    sp18.vz = 0;
    gte_apply_matrix_sv_asm(m, &sp18, &sp18);
    sp18.vx += sp10.vx;
    sp18.vy += sp10.vy;
    sp18.vz += sp10.vz;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->yaw - ((actor_rand_u8() & 0xFF) * 4), &k_gte_identity_mtx, &sp18);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->yaw - (((actor_rand_u8() & 0xFF) * 4) - 0x400), &k_gte_identity_mtx, &sp18);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->yaw - (((actor_rand_u8() & 0xFF) * 4) - 0x800), &k_gte_identity_mtx, &sp10);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  arg0->yaw - (((actor_rand_u8() & 0xFF) * 4) - 0xC00), &k_gte_identity_mtx, &sp10);
}
