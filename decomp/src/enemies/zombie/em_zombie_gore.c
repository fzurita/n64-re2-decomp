/* enemies/zombie/em_zombie_gore.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s32 sys_word0;
    u8 pad4[0x17FFC];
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
    u8 pad04[0x34];
    u8 world_mtx[0x18];
    s32 pos_y;
    u8 pad54[0xDC];
    u32 blood_timer;
    u32 blood_color;
    u8 pad138[0x40];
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
    u8 pad68[0x140];
    s16 water_level;
    u8 pad1AA[0x3E];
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
    ModelPart *parts;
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
extern void (*k_zombie_pl_death_state_tbl[])(void);
extern SVECTOR k_zombie_severed_head_vel;
extern GameState g_game_state;
extern ZombieHeadMtx k_gte_identity_mtx;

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
extern void actor_apply_grapple_offset(void *, s32, s32, s32);
extern void esp_spawn_basic(s32, s32, void *, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
void zombie_spawn_water_splash(ZombieSplashActor *actor);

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

void zombie_pl_bite_leg(ZombieLegBiteActor *actor, s32 anim_hdr, s32 anim_data) {
    SVECTOR fx_ofs;
    u8 bite_anim_ids[2] = { 6, 10 };
    ZombieBiteOffsetTbl bite_offsets = k_zombie_leg_bite_offsets;
    ZombieLegBiteActor *target;

    actor->flags |= 4;
    target = actor->target;

    switch (actor->state.parts.sub_state) {
    case ZOMBIE_LEGBITE_START:
        actor->anim.word = (bite_anim_ids[actor->state.parts.mode - 2] << 24) + 0xF00;
        actor->state.parts.sub_state = 1;
        actor->yaw_offset = 0x800;
        actor_turn_toward_xz(actor, target->pos_x, target->pos_z, 0x800);
        if (actor->state.parts.mode & 1) {
            actor->yaw_offset = 0;
            actor->yaw += 0x800;
        }
        sndmgr_queue_sfx_3d(0x04000001, &actor->pos_x);
        actor->status_flags |= 0x12;
    case ZOMBIE_LEGBITE_PULL_DOWN:
        actor->yaw += actor->yaw_offset;
        actor_apply_grapple_offset(actor, anim_hdr, anim_data, 0);
        actor->yaw -= actor->yaw_offset;
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        break;
    case ZOMBIE_LEGBITE_CHOMP_INIT:
        actor->anim.word = (bite_anim_ids[actor->state.parts.mode - 2] + 1) << 24;
        actor->state.parts.sub_state = 3;
    case ZOMBIE_LEGBITE_CHOMP_LOOP:
        if (actor->anim.parts.frame == 0) {
            u8 *p = actor->part_base;
            s32 ang, off;
            fx_ofs.vx = bite_offsets.v[actor->state.parts.mode & 1][0];
            fx_ofs.vy = bite_offsets.v[actor->state.parts.mode & 1][1];
            fx_ofs.vz = bite_offsets.v[actor->state.parts.mode & 1][2];
            ang = actor->yaw + ((actor_rand_u8() & 0xFF) * 2);
            off = ((actor->state.parts.mode & 1) * 0x800) - 0x100;
            esp_spawn_basic(0xFD0, (s16)(ang + off), p + 0x4A0, &fx_ofs);
        }
        if (actor->anim.parts.frame == 3) {
            u8 *p = actor->part_base;
            s32 ang, off;
            fx_ofs.vx = bite_offsets.v[actor->state.parts.mode & 1][0];
            fx_ofs.vy = bite_offsets.v[actor->state.parts.mode & 1][1];
            fx_ofs.vz = bite_offsets.v[actor->state.parts.mode & 1][2];
            ang = actor->yaw + ((actor_rand_u8() & 0xFF) * 2);
            off = ((actor->state.parts.mode & 1) * 0x800) - 0x100;
            esp_spawn_basic(0x17D0, (s16)(ang + off), p + 0x4A0, &fx_ofs);
        }
        actor->yaw += actor->yaw_offset;
        actor_apply_grapple_offset(actor, anim_hdr, anim_data, 0);
        actor->yaw -= actor->yaw_offset;
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        break;
    case ZOMBIE_LEGBITE_SHAKE_INIT:
        actor->anim.word = ((bite_anim_ids[actor->state.parts.mode - 2] + 2) << 24) + 0x700;
        actor->state.parts.sub_state = 5;
        goto L_step;
    case ZOMBIE_LEGBITE_KICK_INIT:
        actor->anim.word = 0x09000000;
        actor->state.parts.sub_state = 7;
        if (actor->state.parts.mode & 1) {
            actor->yaw_offset = 0x800;
            actor->yaw += 0x800;
        }
    case ZOMBIE_LEGBITE_SHAKE_STEP:
    case ZOMBIE_LEGBITE_KICK_STEP:
    L_step:
        actor->yaw += actor->yaw_offset;
        actor_apply_grapple_offset(actor, anim_hdr, anim_data, 0);
        actor->yaw -= actor->yaw_offset;
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x200);
        break;
    case ZOMBIE_LEGBITE_FINISH:
        actor->state.word = 0x01000000;
        g_game_state.s18000.player_status_flags &= ~0x80;
        actor->status_flags &= ~0x12;
        actor->flags &= ~0x1004;
        target->flags &= ~0x1004;
        break;
    }
}

void zombie_pl_death_dispatch(ZombieEatenActor *actor) {
    s16 water_level;

    k_zombie_pl_death_state_tbl[actor->rno.b.b1]();
    water_level = actor->water_level;
    if ((water_level != 0) && ((actor->parts[0].pos_y - 0x1F4) < water_level) && ((actor->anim.b.b1 & 0xF) == 1)) {
        zombie_spawn_water_splash((ZombieSplashActor *)actor);
        sndmgr_queue_sfx_3d(0x02020001, &actor->pos_x);
    }
}

void zombie_pl_death_eaten(ZombieEatenActor *actor, s32 anim_hdr, s32 anim_data) {
    SVECTOR6 vec;
    u8 tbl[2] = { 0xD, 0xF };

    switch (actor->rno.b.b2) {
    case ZOMBIE_EATEN_INIT:
        {
            u8 t = tbl[actor->rno.b.b1];
            actor->rno.b.b2 = 1;
            actor->yaw_offset = 0x800;
            actor->anim.w = (t << 24) + 0xF00;
        }
        if (actor->rno.b.b1 & 1) {
            actor->yaw_offset = 0;
        }
        actor->status_flags |= 1;
        sndmgr_queue_sfx_3d(0x04030001, &actor->pos_x);
        actor->status_flags |= 0x12;
        pad_rumble_add_ramp(0x21, 0x32, 0x96, 0);
        pad_rumble_add_large(8, 0xFA, 0x21);
        pad_rumble_add_small(0x32, 0x41);
        pad_rumble_add_large(6, 0xFA, 0x4B);
        pad_rumble_add_large(6, 0xFA, 0x56);
        pad_rumble_add_large(6, 0xFA, 0x73);
        pad_rumble_add_ramp(0x5A, 0xFA, 0, 0x79);
    case ZOMBIE_EATEN_PLAY:
        actor->yaw += actor->yaw_offset;
        actor_apply_grapple_offset(actor, anim_hdr, anim_data, 0);
        actor->yaw -= actor->yaw_offset;
        actor->rno.b.b2 += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        if (actor->anim.b.b1 >= 0x29 && actor->anim.b.b1 < 0x63 && !(actor->anim.b.b1 & 1)) {
            ModelPart *parts = actor->parts;
            s32 a0;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            a0 = ((actor_rand_u8() & 0xFF) << 3) + 0xBD0;
            esp_spawn_basic(a0, (actor_rand_u8() & 0xFF) << 4, parts[8].world_mtx, &vec);
        }
        if (actor->anim.b.b1 >= 0x64 && actor->anim.b.b1 < 0x69) {
            ModelPart *parts = actor->parts;
            ModelPart *mp;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(0x17D0, (actor_rand_u8() & 0xFF) << 4, parts[8].world_mtx, &vec);
            parts = actor->parts;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(0x1BD0, (actor_rand_u8() & 0xFF) << 4, parts[8].world_mtx, &vec);
            mp = &actor->parts[8];
            mp->flags |= 0x80;
            mp->blood_timer = 0x40;
            mp->blood_color = 0x00202030;
            mp = actor->parts;
            mp->blood_timer = 0x80;
            mp->blood_color = 0x00101030;
            mp->flags |= 0x80;
        }
        break;
    case ZOMBIE_EATEN_LOOP_INIT:
        actor->rno.b.b2 = 3;
        actor->anim.b.b1 = 0;
        actor->anim_speed = -0x8000;
        actor->anim.b.b0++;
    case ZOMBIE_EATEN_LOOP_STEP:
        actor->anim.b.b2 = 10;
        actor->rno.b.b2 += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        break;
    case ZOMBIE_EATEN_PAUSE_INIT:
        actor->rno.b.b2 = 5;
        actor->pause_timer = (actor_rand_u8() & 0x1F) + 3;
    case ZOMBIE_EATEN_PAUSE_WAIT:
        actor->pause_timer--;
        if (actor->pause_timer == -1) {
            actor->rno.b.b2 = 3;
        }
        break;
    case ZOMBIE_EATEN_DONE:
        actor->rno.w = 0x07000000;
        break;
    }
}

void zombie_update_crawl_blood(ZombieCrawlActor *actor, s32 anim_hdr, s32 anim_data) {
    ZombieCrawlAnimWork sub;
    ZombieSvec sv0;
    ZombieSvec sv1;
    MATRIX mat;

    re2_memset(&sub, 0, sizeof(sub));
    sub.bone_mask = 0x7E;
    if (!(actor->gore_flags & 1)) {
        return;
    }

    switch (actor->crawl_state) {
    case ZOMBIE_CRAWL_INIT:
        {
            ZombieCrawlPart *p;
            actor->crawl_anim_frame = 0;
            actor->crawl_anim_flags = 7;
            actor->crawl_anim_id = actor->crawl_init_anim;
            p = &actor->parts[1];
            actor->blood_pos_x = p->pos_x;
            actor->blood_pos_z = p->pos_z;
            actor->crawl_state = 1;
            actor->crawl_yaw = actor->rot.vy;
            actor->crawl_timer = (actor_rand_u8() & 0x1F) + 0xA;
            shadow_alloc_slot(&actor->shadow_slot, 0, 0x02BC01F4, 0, &actor->blood_pos_x);
        }
    case ZOMBIE_CRAWL_STAGGER:
        sub.anim_id = actor->crawl_anim_id;
        sub.frame = actor->crawl_anim_frame;
        sub.flags = actor->crawl_anim_flags;
        skelanim_unpack_masked_bones(&sub, actor->anim_hdr, actor->anim_data, 0x200);
        actor->crawl_anim_id = sub.anim_id;
        actor->crawl_anim_frame = sub.frame;
        actor->crawl_anim_flags = sub.flags;
        sv0.vx = 0;
        sv0.vy = actor->crawl_yaw;
        sv0.vz = 0;
        gte_rot_matrix_yxz(&sv0, &mat);
        sv0.vx = (actor_rand_u8() & 7) + 0xA;
        sv0.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv0, &sv1);
        actor->blood_pos_x += sv1.vx;
        actor->blood_pos_z += sv1.vz;
        if (--actor->crawl_timer == 0xFF) {
            actor->crawl_state = 2;
        }
        break;
    case ZOMBIE_CRAWL_COLLAPSE_INIT:
        actor->crawl_anim_id = 1;
        actor->crawl_anim_flags = 7;
        actor->crawl_anim_frame = 0;
        actor->crawl_state = 3;
    case ZOMBIE_CRAWL_COLLAPSE_STEP:
        sub.anim_id = actor->crawl_anim_id;
        sub.frame = actor->crawl_anim_frame;
        sub.flags = actor->crawl_anim_flags;
        actor->crawl_state += skelanim_unpack_masked_bones(&sub, anim_hdr, anim_data, 0x200);
        actor->crawl_anim_id = sub.anim_id;
        actor->crawl_anim_frame = sub.frame;
        actor->crawl_anim_flags = sub.flags;
        sv0.vx = 0;
        sv0.vy = actor->crawl_yaw;
        sv0.vz = 0;
        gte_rot_matrix_yxz(&sv0, &mat);
        sv0.vx = 0x1E;
        sv0.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv0, &sv1);
        actor->blood_pos_x += sv1.vx;
        actor->blood_pos_z += sv1.vz;
        break;
    case ZOMBIE_CRAWL_TWITCH_INIT:
        actor->parts[1].flags |= 0x40;
        actor->crawl_state = 5;
        actor->crawl_anim_id = 0x16;
        actor->crawl_anim_frame = 0;
        actor->crawl_anim_flags = 7;
        actor->crawl_timer = (actor_rand_u8() & 0x1F) + 0xA;
        shadow_set_slot_color(actor->shadow_slot, g_game_state.sys_word0);
        if (actor_rand_u8() & 1) {
            actor->crawl_state = 8;
            return;
        }
    case ZOMBIE_CRAWL_TWITCH_STEP:
        sub.anim_id = actor->crawl_anim_id;
        sub.frame = actor->crawl_anim_frame;
        sub.flags = actor->crawl_anim_flags;
        actor->crawl_state += skelanim_unpack_masked_bones(&sub, anim_hdr, anim_data, 0x200);
        actor->crawl_anim_id = sub.anim_id;
        actor->crawl_anim_frame = sub.frame;
        actor->crawl_anim_flags = sub.flags;
        break;
    case ZOMBIE_CRAWL_REST_INIT:
        actor->crawl_timer = (actor_rand_u8() & 0x1F) + 0x3C;
        actor->crawl_state = 7;
        if (!(actor_rand_u8() & 0xF)) {
            actor->crawl_state = 8;
            return;
        }
    case ZOMBIE_CRAWL_REST_WAIT:
        sub.anim_id = actor->crawl_anim_id;
        sub.frame = 0;
        sub.flags = 0;
        skelanim_unpack_masked_bones(&sub, anim_hdr, anim_data, 0x200);
        if (--actor->crawl_timer == 0xFF) {
            actor->crawl_state = 5;
        }
        break;
    case ZOMBIE_CRAWL_STILL:
        sub.anim_id = actor->crawl_anim_id;
        sub.frame = 0;
        sub.flags = 0;
        skelanim_unpack_masked_bones(&sub, anim_hdr, anim_data, 0x200);
        break;
    }

    if (actor->crawl_state < 4) {
        s16 old_vy = actor->rot.vy;
        actor->rot.vy = actor->crawl_yaw;
        gte_rot_matrix_yxz(&actor->rot, &actor->local_mtx);
        actor->rot.vy = old_vy;
        gte_comp_matrix_asm(&actor->local_mtx, &sub.root_mtx, &mat);
        actor->blood_rot.w[0] = mat.rot.w[0];
        actor->blood_rot.w[1] = mat.rot.w[1];
        actor->blood_rot.w[2] = mat.rot.w[2];
        actor->blood_rot.w[3] = mat.rot.w[3];
        actor->blood_rot.w[4] = mat.rot.w[4];
        actor->blood_pos_y = sub.root_mtx.t[1] + actor->blood_y_offset;
    }

    shadow_update_slot_pos(actor->shadow_slot, actor->floor_y, actor->crawl_yaw, (actor->flags & 0x400) >> 9);
}

void zombie_update_severed_head(ZombieHeadActor *actor) {
    ZombieHeadMtx mat;
    SVECTOR sv = k_zombie_severed_head_vel;
    VECTOR old_pos;
    ZombieHeadPart *base;
    ZombieHeadPart *p;
    s16 floor_y;

    if (actor->gore_flags & 0x180) {
        base = actor->parts;
        p = &base[8];
        if (actor->gore_flags & 0x80) {
            actor->status_flags = 1;
            base[8].flags |= 0x8040;
            actor->gore_flags = (actor->gore_flags & ~0x80) | 0x100;
            mat = k_gte_identity_mtx;
            gte_rot_matrix_y(actor->yaw + 0x800, &mat);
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
                actor->gore_flags &= ~0x100;
                base[8].flags = 0;
                esp_kill_by_bank_id(5, 3, &base[8].world_mtx);
                return;
            }
            if (sca_check_actor_collision(&base[8].pos, 100, 1 << (p->pos.vy / -1800), 0x2000) != 0) {
                actor->gore_flags &= ~0x100;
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
            sndmgr_queue_actor_sfx(7, actor);
            if (--p->bounce_count == -1) {
                actor->gore_flags &= ~0x100;
                p->flags = 0;
                esp_kill_by_bank_id(5, 3, &p->world_mtx);
            }
        }
    }
}

void zombie_spawn_water_splash(ZombieSplashActor *actor) {
    ZombieSplashVec base_pos;
    ZombieSplashVec fwd_pos;
    ZombieSplashPart *p;
    void *m;

    m = actor->actor_mtx;
    p = actor->parts;
    gte_comp_matrix_asm(m, p->local_mtx, p->world_mtx);
    base_pos.vx = p->pos_x_lo;
    base_pos.vy = actor->water_y;
    base_pos.vz = p->pos_z_lo;
    fwd_pos.vx = 0x12C;
    fwd_pos.vy = 0;
    fwd_pos.vz = 0;
    gte_apply_matrix_sv_asm(m, &fwd_pos, &fwd_pos);
    fwd_pos.vx += base_pos.vx;
    fwd_pos.vy += base_pos.vy;
    fwd_pos.vz += base_pos.vz;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  (s16)(actor->yaw - ((actor_rand_u8() & 0xFF) * 4)), &k_gte_identity_mtx, &fwd_pos);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  (s16)(actor->yaw - (((actor_rand_u8() & 0xFF) * 4) - 0x400)), &k_gte_identity_mtx, &fwd_pos);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  (s16)(actor->yaw - (((actor_rand_u8() & 0xFF) * 4) - 0x800)), &k_gte_identity_mtx, &base_pos);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC00) | 0x1A000000,
                  (s16)(actor->yaw - (((actor_rand_u8() & 0xFF) * 4) - 0xC00)), &k_gte_identity_mtx, &base_pos);
}
