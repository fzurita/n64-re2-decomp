/* enemies/zombie/em_zombie_gore.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"

#define ZOMBIE_ANIM_FLAG_BITE_START   0x0F00
#define ZOMBIE_ANIM_FLAG_SHAKE        0x0700
#define ZOMBIE_ANIM_KICK_OFF          RE2_BE4(0x09000000)
#define ZOMBIE_ANIM_STEP_NORMAL       0x0100
#define ZOMBIE_ANIM_STEP_FAST         0x0200
#define ZOMBIE_SFX_LEG_BITE           0x04000001
#define ZOMBIE_SFX_WATER_SPLASH       0x02020001
#define ZOMBIE_SFX_DEATH_EATEN        0x04030001
#define ZOMBIE_STATUS_GRAPPLE_LOCK    0x12
#define ZOMBIE_PL_STATUS_BITTEN       0x80
#define ZOMBIE_FLAG_GRAPPLE_MASK      0x1004
#define ZOMBIE_ESP_BITE_BLOOD_SM      0x0FD0
#define ZOMBIE_ESP_BITE_BLOOD_LG      0x17D0
#define ZOMBIE_ESP_EATEN_BLOOD_BASE   0x0BD0
#define ZOMBIE_ESP_EATEN_GUSH_LG      0x1BD0
#define ZOMBIE_PART_HEAD_MTX_OFS      0x04A0
#define ZOMBIE_WATER_SPLASH_THRESH    500
#define ZOMBIE_ANIM_EATEN_FRONT       13
#define ZOMBIE_ANIM_EATEN_BACK        15
#define ZOMBIE_ANIM_LEGBITE_FRONT     6
#define ZOMBIE_ANIM_LEGBITE_BACK      10
#define ZOMBIE_EATEN_LOOP_BLEND_STEPS 10
#define ZOMBIE_RUMBLE_EATEN_RAMP1_DUR 0x21
#define ZOMBIE_RUMBLE_EATEN_RAMP1_LO  0x32
#define ZOMBIE_RUMBLE_EATEN_RAMP1_HI  0x96
#define ZOMBIE_RUMBLE_EATEN_PEAK      0xFA
#define ZOMBIE_RUMBLE_EATEN_SM_DUR    0x32
#define ZOMBIE_RUMBLE_EATEN_SM_DELAY  0x41
#define ZOMBIE_RUMBLE_EATEN_PULSE2    0x4B
#define ZOMBIE_RUMBLE_EATEN_PULSE3    0x56
#define ZOMBIE_RUMBLE_EATEN_PULSE4    0x73
#define ZOMBIE_RUMBLE_EATEN_FADE_DUR  0x5A
#define ZOMBIE_RUMBLE_EATEN_FADE_DLY  0x79
#define ZOMBIE_EATEN_BLOOD_FRAME_MIN  41
#define ZOMBIE_EATEN_BLOOD_FRAME_MAX  99
#define ZOMBIE_EATEN_GUSH_FRAME_MIN   100
#define ZOMBIE_EATEN_GUSH_FRAME_MAX   105
#define ZOMBIE_PART_FLAG_DETACHED     0x40
#define ZOMBIE_PART_FLAG_BLOOD_STAIN  0x80
#define ZOMBIE_BLOOD_TIMER_HEAD       0x40
#define ZOMBIE_BLOOD_COLOR_HEAD       0x00202030
#define ZOMBIE_BLOOD_TIMER_BODY       0x80
#define ZOMBIE_BLOOD_COLOR_BODY       0x00101030
#define ZOMBIE_ANIM_SPEED_LOOP_FLAG   (-0x8000)
#define ZOMBIE_RTN_DEATH_DONE         RE2_BE4(0x07000000)
#define ZOMBIE_CRAWL_BONE_MASK        0x7E
#define ZOMBIE_CRAWL_TIMER_MIN        10
#define ZOMBIE_CRAWL_SHADOW_SIZE      0x02BC01F4
#define ZOMBIE_CRAWL_COLLAPSE_STEP_X  30
#define ZOMBIE_ANIM_CRAWL_TWITCH      22
#define ZOMBIE_CRAWL_REST_MIN_FRAMES  60
#define ZOMBIE_FLAG_SHADOW_HIGH       0x0400
#define ZOMBIE_GORE_FLAG_HEAD_START   0x0080
#define ZOMBIE_GORE_FLAG_HEAD_FLYING  0x0100
#define ZOMBIE_PART_FLAG_SEVERED_HEAD 0x8040
#define ZOMBIE_HEAD_SPIN_Z            0x80
#define ZOMBIE_HEAD_SPIN_X            0x40
#define ZOMBIE_HEAD_COL_RADIUS        100
#define ZOMBIE_HEAD_COL_MASK          0x2000
#define ZOMBIE_FLOOR_HEIGHT           1800
#define ZOMBIE_HEAD_GRAVITY           50
#define ZOMBIE_HEAD_FLOOR_RADIUS      200
#define ZOMBIE_ESP_HEAD_BOUNCE_BLOOD  0x03E8
#define ZOMBIE_SPLASH_FWD_OFS_X       300
#define ZOMBIE_ESP_SPLASH_BASE_SCALE  0x0C00
#define ZOMBIE_ESP_SPLASH_BANK_ID     0x1A000000

typedef struct {
    s16 v[2][3];
} ZombieBiteOffsetTbl;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR6;
typedef struct {
    u32 w[5];
} ROTMAT;
typedef struct {
    u8 anim_id;
    u8 frame;
    u8 flags;
    u8 step;
    s32 bone_mask;
    Re2Matrix root_mtx;
    s32 reserved[2];
} ZombieCrawlAnimWork;
typedef struct {
    s32 m[8];
} ZombieHeadMtx;
typedef struct ZombieGoreActor ZombieGoreActor;
struct ZombieGoreActor {
    u32 flags;
    Re2RoutineState state;
    u8 pad08[0x0C];
    union {
        Re2Matrix local_mtx;
        struct {
            u8 mtx_rot[0x14];
            s32 pos_x;
            s32 pos_y;
            s32 pos_z;
        } pos;
    } xform;
    u8 pad34[0x30];
    union {
        Re2SVec rot;
        struct {
            s16 rot_x;
            u16 yaw;
            s16 rot_z;
            s16 rot_pad;
        } urot;
    } dir;
    u8 pad6C[0x138];
    s32 anim_hdr;
    s16 water_level;
    u8 pad1AA[0x0E];
    ROTMAT blood_rot;
    s32 blood_pos_x;
    s32 blood_pos_y;
    s32 blood_pos_z;
    u8 pad1D8[0x10];
    Re2RoutineState anim;
    u8 pad1EC[6];
    s16 anim_speed;
    u16 yaw_offset;
    u8 pad1F6[0x11];
    s8 pause_timer;
    u8 pad208[0x10];
    s32 anim_data;
    u8 pad21C[0x18];
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad238[0x18];
    RE2_PTR_CELL(ZombieGoreActor) target;
    u8 pad254[8];
    u8 status_flags;
    u8 pad25D[1];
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
    RE2_PTR_CELL(void) shadow_slot;
    u8 pad2C4[0xA];
    s16 blood_y_offset;
};

extern ZombieBiteOffsetTbl k_zombie_leg_bite_offsets;
typedef void (*k_zombie_pl_death_state_tbl_PcFn)(ZombieGoreActor *, s32, s32);
extern RE2_FPTR_CELL(k_zombie_pl_death_state_tbl_PcFn) k_zombie_pl_death_state_tbl[];
extern Re2SVec k_zombie_severed_head_vel;
extern Re2GameState g_game_state;
extern ZombieHeadMtx k_gte_identity_mtx;

extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void shadow_update_slot_pos(void *, s32, s32, s32);
extern void shadow_set_slot_color(void *, s32);
extern void gte_rot_matrix_yxz(Re2SVec *, Re2Matrix *);
extern void re2_memset(void *, s32, s32);
extern s32 skelanim_unpack_masked_bones(ZombieCrawlAnimWork *, void *, void *, s32);
extern s32 esp_kill_by_bank_id(s32, s32, void *);
extern void gte_rot_matrix_x(s32, ZombieHeadMtx *);
extern void gte_rot_matrix_y(s32, ZombieHeadMtx *);
extern void gte_rot_matrix_z(s32, ZombieHeadMtx *);
extern s32 sca_check_actor_collision(void *, s32, s32, s32);
extern s16 sca_query_floor_ceil_y(void *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, Re2Actor *);
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
void zombie_spawn_water_splash(Re2Actor *actor);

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

void zombie_pl_bite_leg(ZombieGoreActor *actor, s32 anim_hdr, s32 anim_data) {
    Re2SVec fx_ofs;
    u8 bite_anim_ids[2] = { ZOMBIE_ANIM_LEGBITE_FRONT, ZOMBIE_ANIM_LEGBITE_BACK };
    ZombieBiteOffsetTbl bite_offsets = k_zombie_leg_bite_offsets;
    ZombieGoreActor *target;

    actor->flags |= 4;
    target = RE2_PTR_GET(actor->target, ZombieGoreActor);

    switch (actor->state.bytes.routine_2) {
    case ZOMBIE_LEGBITE_START:
        actor->anim.s_word = RE2_BE4((bite_anim_ids[actor->state.bytes.routine_1 - 2] << 24) + ZOMBIE_ANIM_FLAG_BITE_START);
        actor->state.bytes.routine_2 = ZOMBIE_LEGBITE_PULL_DOWN;
        actor->yaw_offset = ANGLE_180;
        actor_turn_toward_xz(actor, target->xform.pos.pos_x, target->xform.pos.pos_z, ANGLE_180);
        if (actor->state.bytes.routine_1 & 1) {
            actor->yaw_offset = 0;
            actor->dir.urot.yaw += ANGLE_180;
        }
        sndmgr_queue_sfx_3d(ZOMBIE_SFX_LEG_BITE, &actor->xform.pos.pos_x);
        actor->status_flags |= ZOMBIE_STATUS_GRAPPLE_LOCK;
    case ZOMBIE_LEGBITE_PULL_DOWN:
        actor->dir.urot.yaw += actor->yaw_offset;
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        actor->dir.urot.yaw -= actor->yaw_offset;
        actor->state.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORMAL);
        break;
    case ZOMBIE_LEGBITE_CHOMP_INIT:
        actor->anim.s_word = RE2_BE4((bite_anim_ids[actor->state.bytes.routine_1 - 2] + 1) << 24);
        actor->state.bytes.routine_2 = ZOMBIE_LEGBITE_CHOMP_LOOP;
    case ZOMBIE_LEGBITE_CHOMP_LOOP:
        if (actor->anim.bytes.routine_1 == 0) {
            u8 *p = (u8 *)RE2_PTR_GET(actor->parts, Re2PartsWork);
            s32 ang, off;
            fx_ofs.vx = bite_offsets.v[actor->state.bytes.routine_1 & 1][0];
            fx_ofs.vy = bite_offsets.v[actor->state.bytes.routine_1 & 1][1];
            fx_ofs.vz = bite_offsets.v[actor->state.bytes.routine_1 & 1][2];
            ang = actor->dir.urot.yaw + ((actor_rand_u8() & BYTE_MASK) * 2);
            off = ((actor->state.bytes.routine_1 & 1) * ANGLE_180) - ANGLE_22_5;
            esp_spawn_basic(ZOMBIE_ESP_BITE_BLOOD_SM, (s16)(ang + off), p + ZOMBIE_PART_HEAD_MTX_OFS, &fx_ofs);
        }
        if (actor->anim.bytes.routine_1 == 3) {
            u8 *p = (u8 *)RE2_PTR_GET(actor->parts, Re2PartsWork);
            s32 ang, off;
            fx_ofs.vx = bite_offsets.v[actor->state.bytes.routine_1 & 1][0];
            fx_ofs.vy = bite_offsets.v[actor->state.bytes.routine_1 & 1][1];
            fx_ofs.vz = bite_offsets.v[actor->state.bytes.routine_1 & 1][2];
            ang = actor->dir.urot.yaw + ((actor_rand_u8() & BYTE_MASK) * 2);
            off = ((actor->state.bytes.routine_1 & 1) * ANGLE_180) - ANGLE_22_5;
            esp_spawn_basic(ZOMBIE_ESP_BITE_BLOOD_LG, (s16)(ang + off), p + ZOMBIE_PART_HEAD_MTX_OFS, &fx_ofs);
        }
        actor->dir.urot.yaw += actor->yaw_offset;
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        actor->dir.urot.yaw -= actor->yaw_offset;
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORMAL);
        break;
    case ZOMBIE_LEGBITE_SHAKE_INIT:
        actor->anim.s_word = RE2_BE4(((bite_anim_ids[actor->state.bytes.routine_1 - 2] + 2) << 24) + ZOMBIE_ANIM_FLAG_SHAKE);
        actor->state.bytes.routine_2 = ZOMBIE_LEGBITE_SHAKE_STEP;
        goto L_step;
    case ZOMBIE_LEGBITE_KICK_INIT:
        actor->anim.s_word = ZOMBIE_ANIM_KICK_OFF;
        actor->state.bytes.routine_2 = ZOMBIE_LEGBITE_KICK_STEP;
        if (actor->state.bytes.routine_1 & 1) {
            actor->yaw_offset = ANGLE_180;
            actor->dir.urot.yaw += ANGLE_180;
        }
    case ZOMBIE_LEGBITE_SHAKE_STEP:
    case ZOMBIE_LEGBITE_KICK_STEP:
    L_step:
        actor->dir.urot.yaw += actor->yaw_offset;
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        actor->dir.urot.yaw -= actor->yaw_offset;
        actor->state.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_FAST);
        break;
    case ZOMBIE_LEGBITE_FINISH:
        actor->state.s_word = RE2_RTN_MOVE_0;
        g_game_state.player_invuln_flg &= ~ZOMBIE_PL_STATUS_BITTEN;
        actor->status_flags &= ~ZOMBIE_STATUS_GRAPPLE_LOCK;
        actor->flags &= ~ZOMBIE_FLAG_GRAPPLE_MASK;
        target->flags &= ~ZOMBIE_FLAG_GRAPPLE_MASK;
        break;
    }
}

void zombie_pl_death_dispatch(ZombieGoreActor *actor, s32 anim_hdr, s32 anim_data) {
    s16 water_level;

    RE2_FPTR_GET(k_zombie_pl_death_state_tbl[actor->state.bytes.routine_1], k_zombie_pl_death_state_tbl_PcFn)(actor, anim_hdr, anim_data);
    water_level = actor->water_level;
    if ((water_level != 0) && ((RE2_PTR_GET(actor->parts, Re2PartsWork)[0].world_y.w - ZOMBIE_WATER_SPLASH_THRESH) < water_level) && ((actor->anim.bytes.routine_1 & BIT_MASK_4) == 1)) {
        zombie_spawn_water_splash((Re2Actor *)actor);
        sndmgr_queue_sfx_3d(ZOMBIE_SFX_WATER_SPLASH, &actor->xform.pos.pos_x);
    }
}

void zombie_pl_death_eaten(ZombieGoreActor *actor, s32 anim_hdr, s32 anim_data) {
    SVECTOR6 vec;
    u8 tbl[2] = { ZOMBIE_ANIM_EATEN_FRONT, ZOMBIE_ANIM_EATEN_BACK };

    switch (actor->state.bytes.routine_2) {
    case ZOMBIE_EATEN_INIT:
        {
            u8 t = tbl[actor->state.bytes.routine_1];
            actor->state.bytes.routine_2 = ZOMBIE_EATEN_PLAY;
            actor->yaw_offset = ANGLE_180;
            actor->anim.word = RE2_BE4((t << 24) + ZOMBIE_ANIM_FLAG_BITE_START);
        }
        if (actor->state.bytes.routine_1 & 1) {
            actor->yaw_offset = 0;
        }
        actor->status_flags |= 1;
        sndmgr_queue_sfx_3d(ZOMBIE_SFX_DEATH_EATEN, &actor->xform.pos.pos_x);
        actor->status_flags |= ZOMBIE_STATUS_GRAPPLE_LOCK;
        pad_rumble_add_ramp(ZOMBIE_RUMBLE_EATEN_RAMP1_DUR, ZOMBIE_RUMBLE_EATEN_RAMP1_LO, ZOMBIE_RUMBLE_EATEN_RAMP1_HI, 0);
        pad_rumble_add_large(8, ZOMBIE_RUMBLE_EATEN_PEAK, ZOMBIE_RUMBLE_EATEN_RAMP1_DUR);
        pad_rumble_add_small(ZOMBIE_RUMBLE_EATEN_SM_DUR, ZOMBIE_RUMBLE_EATEN_SM_DELAY);
        pad_rumble_add_large(6, ZOMBIE_RUMBLE_EATEN_PEAK, ZOMBIE_RUMBLE_EATEN_PULSE2);
        pad_rumble_add_large(6, ZOMBIE_RUMBLE_EATEN_PEAK, ZOMBIE_RUMBLE_EATEN_PULSE3);
        pad_rumble_add_large(6, ZOMBIE_RUMBLE_EATEN_PEAK, ZOMBIE_RUMBLE_EATEN_PULSE4);
        pad_rumble_add_ramp(ZOMBIE_RUMBLE_EATEN_FADE_DUR, ZOMBIE_RUMBLE_EATEN_PEAK, 0, ZOMBIE_RUMBLE_EATEN_FADE_DLY);
    case ZOMBIE_EATEN_PLAY:
        actor->dir.urot.yaw += actor->yaw_offset;
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        actor->dir.urot.yaw -= actor->yaw_offset;
        actor->state.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORMAL);
        if (actor->anim.bytes.routine_1 >= ZOMBIE_EATEN_BLOOD_FRAME_MIN && actor->anim.bytes.routine_1 < ZOMBIE_EATEN_BLOOD_FRAME_MAX && !(actor->anim.bytes.routine_1 & 1)) {
            Re2PartsWork *parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
            s32 a0;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            a0 = ((actor_rand_u8() & BYTE_MASK) << 3) + ZOMBIE_ESP_EATEN_BLOOD_BASE;
            esp_spawn_basic(a0, (actor_rand_u8() & BYTE_MASK) << 4, parts[8].world_mtx, &vec);
        }
        if (actor->anim.bytes.routine_1 >= ZOMBIE_EATEN_GUSH_FRAME_MIN && actor->anim.bytes.routine_1 < ZOMBIE_EATEN_GUSH_FRAME_MAX) {
            Re2PartsWork *parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
            Re2PartsWork *mp;
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(ZOMBIE_ESP_BITE_BLOOD_LG, (actor_rand_u8() & BYTE_MASK) << 4, parts[8].world_mtx, &vec);
            parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
            vec.vx = 0;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(ZOMBIE_ESP_EATEN_GUSH_LG, (actor_rand_u8() & BYTE_MASK) << 4, parts[8].world_mtx, &vec);
            mp = &RE2_PTR_GET(actor->parts, Re2PartsWork)[8];
            mp->flags |= ZOMBIE_PART_FLAG_BLOOD_STAIN;
            *(u32 *)&mp->col_ofs_x = ZOMBIE_BLOOD_TIMER_HEAD;
            *(u32 *)&mp->cur_rot_z = ZOMBIE_BLOOD_COLOR_HEAD;
            mp = RE2_PTR_GET(actor->parts, Re2PartsWork);
            *(u32 *)&mp->col_ofs_x = ZOMBIE_BLOOD_TIMER_BODY;
            *(u32 *)&mp->cur_rot_z = ZOMBIE_BLOOD_COLOR_BODY;
            mp->flags |= ZOMBIE_PART_FLAG_BLOOD_STAIN;
        }
        break;
    case ZOMBIE_EATEN_LOOP_INIT:
        actor->state.bytes.routine_2 = ZOMBIE_EATEN_LOOP_STEP;
        actor->anim.bytes.routine_1 = 0;
        actor->anim_speed = ZOMBIE_ANIM_SPEED_LOOP_FLAG;
        actor->anim.bytes.routine_0++;
    case ZOMBIE_EATEN_LOOP_STEP:
        actor->anim.bytes.routine_2 = ZOMBIE_EATEN_LOOP_BLEND_STEPS;
        actor->state.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORMAL);
        break;
    case ZOMBIE_EATEN_PAUSE_INIT:
        actor->state.bytes.routine_2 = ZOMBIE_EATEN_PAUSE_WAIT;
        actor->pause_timer = (actor_rand_u8() & BIT_MASK_5) + 3;
    case ZOMBIE_EATEN_PAUSE_WAIT:
        actor->pause_timer--;
        if (actor->pause_timer == -1) {
            actor->state.bytes.routine_2 = ZOMBIE_EATEN_LOOP_STEP;
        }
        break;
    case ZOMBIE_EATEN_DONE:
        actor->state.word = ZOMBIE_RTN_DEATH_DONE;
        break;
    }
}

void zombie_update_crawl_blood(ZombieGoreActor *actor, s32 anim_hdr, s32 anim_data) {
    ZombieCrawlAnimWork sub;
    Re2SVec sv0;
    Re2SVec sv1;
    Re2Matrix mat;

    re2_memset(&sub, 0, sizeof(sub));
    sub.bone_mask = ZOMBIE_CRAWL_BONE_MASK;
    if (!(actor->gore_flags & 1)) {
        return;
    }

    switch (actor->crawl_state) {
    case ZOMBIE_CRAWL_INIT:
        {
            Re2PartsWork *p;
            actor->crawl_anim_frame = 0;
            actor->crawl_anim_flags = 7;
            actor->crawl_anim_id = actor->crawl_init_anim;
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[1];
            actor->blood_pos_x = p->world_x.w;
            actor->blood_pos_z = p->world_z.w;
            actor->crawl_state = ZOMBIE_CRAWL_STAGGER;
            actor->crawl_yaw = actor->dir.rot.vy;
            actor->crawl_timer = (actor_rand_u8() & BIT_MASK_5) + ZOMBIE_CRAWL_TIMER_MIN;
            shadow_alloc_slot(&actor->shadow_slot, 0, ZOMBIE_CRAWL_SHADOW_SIZE, 0, &actor->blood_pos_x);
        }
    case ZOMBIE_CRAWL_STAGGER:
        sub.anim_id = actor->crawl_anim_id;
        sub.frame = actor->crawl_anim_frame;
        sub.flags = actor->crawl_anim_flags;
        skelanim_unpack_masked_bones(&sub, RE2_PTR(void, actor->anim_hdr), RE2_PTR(void, actor->anim_data), ZOMBIE_ANIM_STEP_FAST);
        actor->crawl_anim_id = sub.anim_id;
        actor->crawl_anim_frame = sub.frame;
        actor->crawl_anim_flags = sub.flags;
        sv0.vx = 0;
        sv0.vy = actor->crawl_yaw;
        sv0.vz = 0;
        gte_rot_matrix_yxz(&sv0, &mat);
        sv0.vx = (actor_rand_u8() & 7) + ZOMBIE_CRAWL_TIMER_MIN;
        sv0.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv0, &sv1);
        actor->blood_pos_x += sv1.vx;
        actor->blood_pos_z += sv1.vz;
        if (--actor->crawl_timer == BYTE_MASK) {
            actor->crawl_state = ZOMBIE_CRAWL_COLLAPSE_INIT;
        }
        break;
    case ZOMBIE_CRAWL_COLLAPSE_INIT:
        actor->crawl_anim_id = 1;
        actor->crawl_anim_flags = 7;
        actor->crawl_anim_frame = 0;
        actor->crawl_state = ZOMBIE_CRAWL_COLLAPSE_STEP;
    case ZOMBIE_CRAWL_COLLAPSE_STEP:
        sub.anim_id = actor->crawl_anim_id;
        sub.frame = actor->crawl_anim_frame;
        sub.flags = actor->crawl_anim_flags;
        actor->crawl_state += skelanim_unpack_masked_bones(&sub, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_FAST);
        actor->crawl_anim_id = sub.anim_id;
        actor->crawl_anim_frame = sub.frame;
        actor->crawl_anim_flags = sub.flags;
        sv0.vx = 0;
        sv0.vy = actor->crawl_yaw;
        sv0.vz = 0;
        gte_rot_matrix_yxz(&sv0, &mat);
        sv0.vx = ZOMBIE_CRAWL_COLLAPSE_STEP_X;
        sv0.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv0, &sv1);
        actor->blood_pos_x += sv1.vx;
        actor->blood_pos_z += sv1.vz;
        break;
    case ZOMBIE_CRAWL_TWITCH_INIT:
        RE2_PTR_GET(actor->parts, Re2PartsWork)[1].flags |= ZOMBIE_PART_FLAG_DETACHED;
        actor->crawl_state = ZOMBIE_CRAWL_TWITCH_STEP;
        actor->crawl_anim_id = ZOMBIE_ANIM_CRAWL_TWITCH;
        actor->crawl_anim_frame = 0;
        actor->crawl_anim_flags = 7;
        actor->crawl_timer = (actor_rand_u8() & BIT_MASK_5) + ZOMBIE_CRAWL_TIMER_MIN;
        shadow_set_slot_color(RE2_PTR_GET(actor->shadow_slot, void), g_game_state.blood_mode_hi);
        if (actor_rand_u8() & 1) {
            actor->crawl_state = ZOMBIE_CRAWL_STILL;
            return;
        }
    case ZOMBIE_CRAWL_TWITCH_STEP:
        sub.anim_id = actor->crawl_anim_id;
        sub.frame = actor->crawl_anim_frame;
        sub.flags = actor->crawl_anim_flags;
        actor->crawl_state += skelanim_unpack_masked_bones(&sub, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_FAST);
        actor->crawl_anim_id = sub.anim_id;
        actor->crawl_anim_frame = sub.frame;
        actor->crawl_anim_flags = sub.flags;
        break;
    case ZOMBIE_CRAWL_REST_INIT:
        actor->crawl_timer = (actor_rand_u8() & BIT_MASK_5) + ZOMBIE_CRAWL_REST_MIN_FRAMES;
        actor->crawl_state = ZOMBIE_CRAWL_REST_WAIT;
        if (!(actor_rand_u8() & BIT_MASK_4)) {
            actor->crawl_state = ZOMBIE_CRAWL_STILL;
            return;
        }
    case ZOMBIE_CRAWL_REST_WAIT:
        sub.anim_id = actor->crawl_anim_id;
        sub.frame = 0;
        sub.flags = 0;
        skelanim_unpack_masked_bones(&sub, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_FAST);
        if (--actor->crawl_timer == BYTE_MASK) {
            actor->crawl_state = ZOMBIE_CRAWL_TWITCH_STEP;
        }
        break;
    case ZOMBIE_CRAWL_STILL:
        sub.anim_id = actor->crawl_anim_id;
        sub.frame = 0;
        sub.flags = 0;
        skelanim_unpack_masked_bones(&sub, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_FAST);
        break;
    }

    if (actor->crawl_state < ZOMBIE_CRAWL_TWITCH_INIT) {
        s16 old_vy = actor->dir.rot.vy;
        actor->dir.rot.vy = actor->crawl_yaw;
        gte_rot_matrix_yxz(&actor->dir.rot, &actor->xform.local_mtx);
        actor->dir.rot.vy = old_vy;
        gte_comp_matrix_asm(&actor->xform.local_mtx, &sub.root_mtx, &mat);
        actor->blood_rot.w[0] = ((ROTMAT *)&mat)->w[0];
        actor->blood_rot.w[1] = ((ROTMAT *)&mat)->w[1];
        actor->blood_rot.w[2] = ((ROTMAT *)&mat)->w[2];
        actor->blood_rot.w[3] = ((ROTMAT *)&mat)->w[3];
        actor->blood_rot.w[4] = ((ROTMAT *)&mat)->w[4];
        actor->blood_pos_y = sub.root_mtx.t[1] + actor->blood_y_offset;
    }

    shadow_update_slot_pos(RE2_PTR_GET(actor->shadow_slot, void), actor->floor_y, actor->crawl_yaw, (actor->flags & ZOMBIE_FLAG_SHADOW_HIGH) >> 9);
}

void zombie_update_severed_head(Re2Actor *actor) {
    ZombieHeadMtx mat;
    Re2SVec sv = k_zombie_severed_head_vel;
    Re2Vec old_pos;
    Re2PartsWork *base;
    Re2PartsWork *p;
    s16 floor_y;

    if (actor->ai_flags & (ZOMBIE_GORE_FLAG_HEAD_START | ZOMBIE_GORE_FLAG_HEAD_FLYING)) {
        base = RE2_PTR_GET(actor->parts, Re2PartsWork);
        p = &base[8];
        if (actor->ai_flags & ZOMBIE_GORE_FLAG_HEAD_START) {
            actor->ik_flg = 1;
            base[8].flags |= ZOMBIE_PART_FLAG_SEVERED_HEAD;
            actor->ai_flags = (actor->ai_flags & ~ZOMBIE_GORE_FLAG_HEAD_START) | ZOMBIE_GORE_FLAG_HEAD_FLYING;
            mat = k_gte_identity_mtx;
            gte_rot_matrix_y(actor->rot_y.s + ANGLE_180, &mat);
            gte_apply_matrix_sv_asm(&mat, &sv, &base[8].scatter_yaw);
            p->detach_timer = 2;
        }
        mat = k_gte_identity_mtx;
        gte_rot_matrix_z(ZOMBIE_HEAD_SPIN_Z, &mat);
        gte_rot_matrix_x(ZOMBIE_HEAD_SPIN_X, &mat);
        gte_comp_matrix_asm(&base[8].world_mtx, &mat, &base[8].world_mtx);
        old_pos = *(Re2Vec *)&base[8].world_x;
        p->world_x.w += p->scatter_yaw;
        p->world_y.w += p->scatter_pitch;
        p->world_z.w += p->scatter_vel_y;
        floor_y = sca_query_floor_ceil_y(&old_pos, ZOMBIE_HEAD_COL_RADIUS, ZOMBIE_HEAD_COL_MASK, 1);
        if (sca_check_actor_collision(&base[8].world_x, ZOMBIE_HEAD_COL_RADIUS, 1 << (p->world_y.w / -ZOMBIE_FLOOR_HEIGHT), ZOMBIE_HEAD_COL_MASK) != 0) {
            *(Re2Vec *)&base[8].world_x = old_pos;
            floor_y = sca_query_floor_ceil_y(&base[8].world_x, ZOMBIE_HEAD_COL_RADIUS, ZOMBIE_HEAD_COL_MASK, 1);
            p->scatter_yaw *= -1;
            p->scatter_vel_y *= -1;
            esp_spawn_basic(ZOMBIE_ESP_HEAD_BOUNCE_BLOOD, (actor_rand_u8() & BYTE_MASK) << 4, &base[8].world_mtx, NULL);
            if (--p->detach_timer == -1) {
                actor->ai_flags &= ~ZOMBIE_GORE_FLAG_HEAD_FLYING;
                base[8].flags = 0;
                esp_kill_by_bank_id(5, 3, &base[8].world_mtx);
                return;
            }
            if (sca_check_actor_collision(&base[8].world_x, ZOMBIE_HEAD_COL_RADIUS, 1 << (p->world_y.w / -ZOMBIE_FLOOR_HEIGHT), ZOMBIE_HEAD_COL_MASK) != 0) {
                actor->ai_flags &= ~ZOMBIE_GORE_FLAG_HEAD_FLYING;
                base[8].flags = 0;
                esp_kill_by_bank_id(5, 3, &base[8].world_mtx);
                return;
            }
        }
        p->scatter_pitch += ZOMBIE_HEAD_GRAVITY;
        if (floor_y - ZOMBIE_HEAD_FLOOR_RADIUS < p->world_y.w) {
            p->world_y.w = floor_y - ZOMBIE_HEAD_FLOOR_RADIUS;
            p->scatter_yaw >>= 1;
            p->scatter_vel_y >>= 1;
            p->scatter_pitch = -(p->scatter_pitch >> 2);
            old_pos.vz = 0;
            old_pos.vy = 0;
            old_pos.vx = 0;
            esp_spawn_basic(ZOMBIE_ESP_HEAD_BOUNCE_BLOOD, (actor_rand_u8() & BYTE_MASK) << 4, &p->world_mtx, NULL);
            sndmgr_queue_actor_sfx(7, actor);
            if (--p->detach_timer == -1) {
                actor->ai_flags &= ~ZOMBIE_GORE_FLAG_HEAD_FLYING;
                p->flags = 0;
                esp_kill_by_bank_id(5, 3, &p->world_mtx);
            }
        }
    }
}

void zombie_spawn_water_splash(Re2Actor *actor) {
    Re2SVec base_pos;
    Re2SVec fwd_pos;
    Re2PartsWork *p;
    void *m;

    m = actor->root_mtx;
    p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    gte_comp_matrix_asm(m, p->local_mtx, p->world_mtx);
    base_pos.vx = p->world_x.u.lo;
    base_pos.vy = actor->water_y;
    base_pos.vz = p->world_z.u.lo;
    fwd_pos.vx = ZOMBIE_SPLASH_FWD_OFS_X;
    fwd_pos.vy = 0;
    fwd_pos.vz = 0;
    gte_apply_matrix_sv_asm(m, &fwd_pos, &fwd_pos);
    fwd_pos.vx += base_pos.vx;
    fwd_pos.vy += base_pos.vy;
    fwd_pos.vz += base_pos.vz;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + ZOMBIE_ESP_SPLASH_BASE_SCALE) | ZOMBIE_ESP_SPLASH_BANK_ID,
                  (s16)(actor->rot_y.u - ((actor_rand_u8() & BYTE_MASK) * 4)), &k_gte_identity_mtx, &fwd_pos);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + ZOMBIE_ESP_SPLASH_BASE_SCALE) | ZOMBIE_ESP_SPLASH_BANK_ID,
                  (s16)(actor->rot_y.u - (((actor_rand_u8() & BYTE_MASK) * 4) - ANGLE_90)), &k_gte_identity_mtx, &fwd_pos);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + ZOMBIE_ESP_SPLASH_BASE_SCALE) | ZOMBIE_ESP_SPLASH_BANK_ID,
                  (s16)(actor->rot_y.u - (((actor_rand_u8() & BYTE_MASK) * 4) - ANGLE_180)), &k_gte_identity_mtx, &base_pos);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + ZOMBIE_ESP_SPLASH_BASE_SCALE) | ZOMBIE_ESP_SPLASH_BANK_ID,
                  (s16)(actor->rot_y.u - (((actor_rand_u8() & BYTE_MASK) * 4) - ANGLE_270)), &k_gte_identity_mtx, &base_pos);
}
