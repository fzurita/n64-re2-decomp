/* enemies/zombie/em_zombie_event.c (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"

#define ZOMBIE_ANIM_GRAB_LUNGE      0x0A000F00
#define ZOMBIE_ANIM_GRAB_HOLD       0x18000F00
#define ZOMBIE_ANIM_FEAST_BASE      0x15000F00
#define ZOMBIE_ANIM_EVENT_DIE       0x020A0300
#define ZOMBIE_ANIM_CORPSE_SUPINE   0x17000700
#define ZOMBIE_ANIM_CORPSE_PRONE    0x16000700
#define ZOMBIE_ANIM_CORPSE_COLLAPSE 0x07000700
#define ZOMBIE_ANIM_BLEND_FAST      0x700
#define ZOMBIE_ANIM_BLEND_SLOW      0xF00
#define ZOMBIE_ANIM_START_FRAME_3   0x30000
#define ZOMBIE_ANIM_STEP_HALF       0x100
#define ZOMBIE_ANIM_STEP_NORMAL     0x200
#define ZOMBIE_ANIM_STEP_LOOP_HALF  0x10100
#define ZOMBIE_ANIM_FLAG_BLOOD_EVT  0x10000
#define ZOMBIE_SFX_GRAB_LUNGE       0xA
#define ZOMBIE_SFX_BITE_NECK_BASE   0x04000001
#define ZOMBIE_INVULN_EVENT         0x80
#define ZOMBIE_GRAB_CONNECT_FRAME   0x11
#define ZOMBIE_TARGET_RTN_GRABBED   0x04200000
#define ZOMBIE_RTN_POST_GRAB        0x08030200
#define ZOMBIE_RTN_CORPSE           0x07000000
#define ZOMBIE_RTN_KNOCKED_BACK     0x01090000
#define ZOMBIE_BE_FLAG_GRAPPLE_LOCK 0x1000
#define ZOMBIE_BE_FLAG_GRAPPLE_COL  0x1004
#define ZOMBIE_FEAST_TURN_RATE      0x10
#define ZOMBIE_FEAST_BLOOD_OFS_X    0xC8
#define ZOMBIE_ESP_FEAST_BLOOD      0x17B8
#define ZOMBIE_ESP_HEAD_BURST_A     0x1F40
#define ZOMBIE_ESP_HEAD_BURST_B     0x08001B58
#define ZOMBIE_ESP_HEAD_BURST_C     0x21F40
#define ZOMBIE_ESP_BITE_BLOOD       0x17D0
#define ZOMBIE_HEAD_PART_OFFSET     0xBF8
#define ZOMBIE_DIE_BLOOD_Y_OFS      0x12C
#define ZOMBIE_DIE_BLOOD_Y_STEP     0x190
#define ZOMBIE_GORE_PART_FLAGS      0x4A
#define ZOMBIE_HEAD_GIB_VEL_Y       (-0x64)
#define ZOMBIE_HEAD_GIB_GRAVITY     0xA
#define ZOMBIE_HEAD_GIB_COLOR       0x101040
#define ZOMBIE_ROOT_GIB_PARAM       0x40
#define ZOMBIE_ROOT_GIB_COLOR       0x101010
#define ZOMBIE_PART_FLAG_DETACHED   0x80
#define ZOMBIE_PART_FLAG_HIDDEN     0x8000
#define ZOMBIE_SHADOW_GROW_FRAMES   0x78
#define ZOMBIE_CORPSE_TWITCH_INIT   40
#define ZOMBIE_CORPSE_TWITCH_SLOW   30
#define ZOMBIE_CORPSE_SLOW_BASE     60
#define ZOMBIE_STATUS_BURNT         0x80
#define ZOMBIE_STATUS_NO_KNOCKBACK  0x2000
#define ZOMBIE_BURNT_COLOR_MIN      0x10
#define ZOMBIE_BURNT_COLOR_DEC      0xFFFEFEFF
#define ZOMBIE_FLOAT_SUBMERGED      0x80
#define ZOMBIE_FLOAT_PEAK_PHASE     0xA0
#define ZOMBIE_FLOAT_CYCLE_END      0xBF
#define ZOMBIE_WATER_FLOAT_OFS      300
#define ZOMBIE_WATER_SPLASH_Y_OFS   0x1F4
#define ZOMBIE_GRAPPLE_BITE_FLAGS   0x12
#define ZOMBIE_GRAPPLE_CLR_BITE     0xED
#define ZOMBIE_BITE_CHOMP_FRAME     0xF
#define ZOMBIE_SHOVE_HIT_FRAME_END  0xE
#define ZOMBIE_ACTOR_TYPE_ZOMBIE    0x10
#define ZOMBIE_BODY_PART_COUNT      15
#define ZOMBIE_BITE_BLOOD_OFS_SHORT 100
#define ZOMBIE_BITE_BLOOD_OFS_LONG  200

typedef enum ZombieGrabStep {
    ZOMBIE_GRAB_INIT        = 0,
    ZOMBIE_GRAB_LUNGE       = 1,
    ZOMBIE_GRAB_LOCK_TARGET = 2,
    ZOMBIE_GRAB_HOLD_ANIM   = 3,
    ZOMBIE_GRAB_DONE        = 4
} ZombieGrabStep;

typedef enum ZombieFeastStep {
    ZOMBIE_FEAST_INIT       = 0,
    ZOMBIE_FEAST_CROUCH     = 1,
    ZOMBIE_FEAST_CHEW_START = 2,
    ZOMBIE_FEAST_CHEW_LOOP  = 3,
    ZOMBIE_FEAST_CYCLE_NEXT = 4
} ZombieFeastStep;

typedef enum ZombieEventDieStep {
    ZOMBIE_EVENT_DIE_INIT = 0,
    ZOMBIE_EVENT_DIE_FALL = 1,
    ZOMBIE_EVENT_DIE_DONE = 2
} ZombieEventDieStep;

typedef enum ZombieCorpseSubState {
    ZOMBIE_CORPSE_INIT          = 0,
    ZOMBIE_CORPSE_TWITCH_ANIM   = 1,
    ZOMBIE_CORPSE_TWITCH_NEXT   = 2,
    ZOMBIE_CORPSE_TWITCH_WAIT   = 3,
    ZOMBIE_CORPSE_SLOW_WAIT     = 4,
    ZOMBIE_CORPSE_SLOW_ANIM     = 5,
    ZOMBIE_CORPSE_SLOW_NEXT     = 6,
    ZOMBIE_CORPSE_STILL         = 7,
    ZOMBIE_CORPSE_BLOOD_POOL    = 8,
    ZOMBIE_CORPSE_COLLAPSE_INIT = 9,
    ZOMBIE_CORPSE_COLLAPSE_ANIM = 10,
    ZOMBIE_CORPSE_COLLAPSE_DONE = 11
} ZombieCorpseSubState;

typedef enum ZombieBiteNeckPhase {
    ZOMBIE_BITE_LATCH_INIT = 0,
    ZOMBIE_BITE_LATCH_ANIM = 1,
    ZOMBIE_BITE_CHOMP_INIT = 2,
    ZOMBIE_BITE_CHOMP_LOOP = 3,
    ZOMBIE_BITE_SHOVE_INIT = 4,
    ZOMBIE_BITE_SHOVE_ANIM = 5,
    ZOMBIE_BITE_RELEASE    = 6
} ZombieBiteNeckPhase;

typedef struct ZombieGrabWork ZombieGrabWork;
struct ZombieGrabWork {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 step;
            u8 sub_step;
        } bytes;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 vel_x;
    u8 pad1E2[0x6];
    union {
        u32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 blend;
            u8 mode;
        } bytes;
    } anim;
    u8 pad1EC[0x8];
    u16 step_counter;
    u8 pad1F6[0x2E];
    u32 col_x;
    u32 col_z;
    u8 pad22C[0x24];
    F5_PTR_CELL(ZombieGrabWork) attacker;
    u8 pad254[0x1B];
    u8 invuln_flag;
    u8 pad270[0x6];
    s16 target_idx;
};
typedef struct {
    u8 pad0[0x19D38];
    F5_PTR_CELL(ZombieGrabWork) actor_list[1];
} ZombieGrabGameState;
typedef struct {
    u8 b[8];
} Chunk8;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct ZombieFeastWork ZombieFeastWork;
struct ZombieFeastWork {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 step;
            u8 sub_step;
        } bytes;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1B4];
    union {
        u32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 blend;
            u8 mode;
        } bytes;
    } anim;
    u8 pad1EC[0x28];
    F5_PTR_CELL(u32) anim_flags_ptr;
    u8 pad218[0x1C];
    F5_PTR_CELL(u8) parts_ptr;
    u8 pad238[0x37];
    u8 invuln_flag;
    u8 pad270[0x6];
    s16 target_idx;
};
typedef struct {
    u8 pad0[0x19D38];
    F5_PTR_CELL(ZombieFeastWork) actor_list[1];
} ZombieFeastGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x21962];
    u8 gore_flags;
} ZombieDieGameState;
typedef struct {
    u32 flags;
    u8 pad04[0x1A];
    u16 pos_x;
    u8 pad20[0x2];
    u16 pos_y;
    u8 pad24[0x2];
    u16 pos_z;
    u8 pad28[0x10];
    u8 mtx_buf[0x28];
    u32 color_word;
    u8 pad64[0xCC];
    union {
        struct { s32 w0, w1; } w;
        struct { s16 s0, s2, s4, s6, s8, sA, sC; } s;
    } phys;
    u8 pad140[0x38];
} ZombieDiePart;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x5E];
    s16 rot_y;
    u8 pad68[0x180];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim;
    u8 pad1EC[0x1A];
    s8 blood_pending;
    u8 pad207[0x2D];
    F5_PTR_CELL(ZombieDiePart) parts;
    u8 pad238[0x24];
    s8 grapple_flags;
    u8 pad25D[0x12];
    u8 invuln_flag;
    u8 pad270[0x46];
    u16 ai_flags;
} ZombieDieWork;
typedef struct {
    u32 flags;
    u8 pad04[0x5C];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } color;
    u8 pad64[0x114];
} ZombieCorpsePart;
typedef struct {
    u8 pad0[4];
    u16 size_x;
    u16 size_z;
} ZombieShadowSlot;
typedef struct {
    u32 flags;
    u8 routine_main;
    u8 routine_sub;
    u8 routine_step;
    u8 routine_flag;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x178];
    s16 water_y;
    u16 status_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    u8 pad1E2[6];
    u32 anim_word;
    u8 pad1EC[6];
    s16 hp;
    s16 twitch_count;
    u16 frame_timer;
    u8 pad1F8[0xE];
    s8 shadow_timer;
    s8 twitch_delay;
    F5_PTR_CELL(ZombieShadowSlot) shadow_slot;
    u8 pad20C[0x28];
    F5_PTR_CELL(ZombieCorpsePart) parts;
    u8 pad238[0x24];
    u8 grapple_flags;
    u8 pad25D[0x59];
    u16 ai_flags;
    u8 pad2B8[0x1C];
    u8 float_phase;
} ZombieCorpseWork;
typedef struct {
    u32 shadow_color;
} ZombieCorpseGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} ZombieBiteSVec;
typedef struct ZombieBiteActor ZombieBiteActor;
struct ZombieBiteActor {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 phase;
            u8 step;
        } bytes;
    } state;
    u8 actor_type;
    u8 pad_a[5];
    u16 hit_mask;
    u8 pad_b[0x18];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_c[0x32];
    u16 yaw;
    u8 pad_d[0x142];
    u16 status_flags;
    u8 pad_e[0x3C];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 blend;
            u8 mode;
        } bytes;
    } anim;
    u8 pad_f[6];
    s16 hp;
    u16 yaw_offset;
    union {
        s16 s;
        u16 u;
    } hit_visited;
    u8 pad_g[0xE];
    s8 blood_pending;
    s8 knock_dir;
    u8 pad_h[0x2C];
    F5_PTR_CELL(u8) parts;
    u8 pad_i[0x18];
    F5_PTR_CELL(ZombieBiteActor) attacker;
    u8 pad_j[8];
    u8 grapple_flags;
    u8 pad_k[0x12];
    u8 invuln_flag;
    u8 pad_l[0x46];
    u16 ai_flags;
};
typedef struct {
    u8 pad0[0x19CEF];
    u8 grapple_state;
    u8 pad19CF0[0x19D38 - 0x19CF0];
    F5_PTR_CELL(ZombieBiteActor) actor_list[32];
} ZombieBiteGameState;

typedef struct {
    u8 pad_00[0x50];
    s32 world_y;
} ZombieBiteRootPart;
typedef struct {
    u8 pad_00[5];
    u8 sub_state;
    u8 pad_06[0x1A2];
    s16 water_y;
    u8 pad_1AA[0x3F];
    u8 anim_frame;
    u8 pad_1EA[0x4A];
    F5_PTR_CELL(ZombieBiteRootPart) parts;
} ZombieBiteDispatchWork;
typedef s32 (*ZombieBiteStateFn)();

extern u8 g_game_state[];
extern Chunk8 k_zombie_feast_anim_tbl;
extern F5_FPTR_CELL(ZombieBiteStateFn) k_zombie_pl_bite_state_tbl[];
extern u8 g_zombie_bite_neck_slots[4];
extern u8 g_zombie_bite_neck_timer;

extern void actor_apply_local_vel_xz(ZombieGrabWork *, s32);
extern void actor_sync_grapple_origin(ZombieGrabWork *, s32, s32, s32);
extern void actor_extract_anim_root_delta(ZombieGrabWork *, void *, void *, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern void actor_set_defeated_flag(void *);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern u32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern void shadow_set_slot_color(ZombieShadowSlot *, u32);
extern void zombie_spawn_water_splash(void *);
extern s32 actor_is_target_in_front(void *, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);

void zombie_event_grab_npc(ZombieGrabWork *actor, s32 anim_seq, s32 skel_data) {
    ZombieGrabWork *s1 = F5_PTR_GET(((ZombieGrabGameState *)g_game_state)->actor_list[actor->target_idx], ZombieGrabWork);

    switch (actor->routine.bytes.step) {
    case ZOMBIE_GRAB_INIT:
        actor->anim.word = ZOMBIE_ANIM_GRAB_LUNGE;
        actor->routine.bytes.step = 1;
        actor_turn_toward_xz(actor, s1->pos_x, s1->pos_z, ANGLE_90);
        actor->step_counter = 0;
        sndmgr_queue_actor_sfx(ZOMBIE_SFX_GRAB_LUNGE, actor);
        actor->invuln_flag |= ZOMBIE_INVULN_EVENT;
    case ZOMBIE_GRAB_LUNGE:
        if (++actor->step_counter & 1) {
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), 0);
        } else {
            actor->vel_x >>= 2;
        }
        actor->routine.bytes.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), ZOMBIE_ANIM_STEP_HALF);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim.bytes.frame == ZOMBIE_GRAB_CONNECT_FRAME) {
            actor->routine.bytes.step = 2;
        }
        break;
    case ZOMBIE_GRAB_LOCK_TARGET:
        actor->anim.word = ZOMBIE_ANIM_GRAB_HOLD;
        actor->routine.bytes.step = 3;
        actor_sync_grapple_origin(s1, anim_seq, skel_data, 0);
        s1->routine.word = ZOMBIE_TARGET_RTN_GRABBED;
        F5_PTR_SET(s1->attacker, ZombieGrabWork, actor);
        s1->col_x = actor->col_x;
        s1->col_z = actor->col_z;
        actor->flags |= ZOMBIE_BE_FLAG_GRAPPLE_LOCK;
        s1->flags |= ZOMBIE_BE_FLAG_GRAPPLE_LOCK;
    case ZOMBIE_GRAB_HOLD_ANIM:
        actor_apply_grapple_offset(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), 0);
        actor->routine.bytes.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), ZOMBIE_ANIM_STEP_HALF);
        break;
    case ZOMBIE_GRAB_DONE:
        actor->routine.word = ZOMBIE_RTN_POST_GRAB;
        break;
    }
}

void zombie_event_feast(ZombieFeastWork *actor, s32 anim_seq, s32 skel_data) {
    Chunk8 tbl = k_zombie_feast_anim_tbl;
    ZombieFeastWork *s1 = F5_PTR_GET(((ZombieFeastGameState *)g_game_state)->actor_list[actor->target_idx], ZombieFeastWork);

    switch (actor->routine.bytes.step) {
    case ZOMBIE_FEAST_INIT:
        actor->routine.bytes.step = 1;
        actor->anim.word = ((actor_rand_u8() & 7) << 16) + ZOMBIE_ANIM_FEAST_BASE;
        actor->invuln_flag |= ZOMBIE_INVULN_EVENT;
    case ZOMBIE_FEAST_CROUCH:
        actor_turn_toward_xz(actor, s1->pos_x, s1->pos_z, ZOMBIE_FEAST_TURN_RATE);
        actor->routine.bytes.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), ZOMBIE_ANIM_STEP_LOOP_HALF);
        break;
    case ZOMBIE_FEAST_CHEW_START:
        actor->routine.bytes.step = 3;
        actor->anim.word = (tbl.b[actor_rand_u8() & 7] << 24) + ZOMBIE_ANIM_BLEND_FAST;
    case ZOMBIE_FEAST_CHEW_LOOP:
        actor->routine.bytes.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), ZOMBIE_ANIM_STEP_NORMAL);
        if (actor->anim.bytes.blend == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        if (*F5_PTR_GET(actor->anim_flags_ptr, u32) & ZOMBIE_ANIM_FLAG_BLOOD_EVT) {
            u8 *p = F5_PTR_GET(actor->parts_ptr, u8);
            SVec sv;
            sv.x = ZOMBIE_FEAST_BLOOD_OFS_X;
            sv.y = 0;
            sv.z = 0;
            esp_spawn_basic(ZOMBIE_ESP_FEAST_BLOOD, (actor_rand_u8() & BYTE_MASK) << 4, p + ZOMBIE_HEAD_PART_OFFSET, &sv);
        }
        break;
    case ZOMBIE_FEAST_CYCLE_NEXT:
        actor->anim.word = (tbl.b[actor_rand_u8() & 7] << 24) + ZOMBIE_ANIM_START_FRAME_3;
        actor->routine.bytes.step = 1;
        break;
    }
}

void zombie_event_die(ZombieDieWork *actor, s32 anim_seq, s32 skel_data) {
    u8 tbl[2] = { 1, 2 };
    SVECTOR blood_pos;
    ZombieDiePart *p;
    SVECTOR *blood_pos_ptr;
    ZombieDiePart *base;
    u32 flags;

    switch (actor->state.b.b2) {
    case ZOMBIE_EVENT_DIE_INIT:
        actor->anim.w = ZOMBIE_ANIM_EVENT_DIE;
        actor->blood_pending = 1;
        actor->state.b.b2 = 1;
        p = &F5_PTR_GET(actor->parts, ZombieDiePart)[8];
        actor->ai_flags |= 4;
        actor->invuln_flag |= ZOMBIE_INVULN_EVENT;
        blood_pos.vx = p->pos_x;
        blood_pos.vy = p->pos_y + ZOMBIE_DIE_BLOOD_Y_OFS;
        blood_pos.vz = p->pos_z;
        p = F5_PTR_GET(actor->parts, ZombieDiePart);
        blood_pos_ptr = &blood_pos;
        esp_spawn_basic(ZOMBIE_ESP_HEAD_BURST_A, actor->rot_y, p->mtx_buf, blood_pos_ptr);
        blood_pos.vy -= ZOMBIE_DIE_BLOOD_Y_STEP;
        esp_spawn_basic(ZOMBIE_ESP_HEAD_BURST_B, actor->rot_y, p->mtx_buf, blood_pos_ptr);
        esp_spawn_basic(ZOMBIE_ESP_HEAD_BURST_C, actor->rot_y, p->mtx_buf, blood_pos_ptr);
        actor->grapple_flags = 1;
        base = F5_PTR_GET(actor->parts, ZombieDiePart);
        flags = base[8].flags;
        p = &base[8];
        if (((ZombieDieGameState *)g_game_state)->gore_flags & 8) {
            flags |= ZOMBIE_GORE_PART_FLAGS;
        }
        base[8].flags = flags;
        p->phys.s.s2 = ZOMBIE_HEAD_GIB_VEL_Y;
        p->phys.s.s0 = 0;
        p->phys.s.s8 = 0;
        p->phys.s.s4 = 0;
        p->phys.s.s6 = ZOMBIE_HEAD_GIB_GRAVITY;
        p->phys.s.sC = 0;
        p->color_word = ZOMBIE_HEAD_GIB_COLOR;
        p = F5_PTR_GET(actor->parts, ZombieDiePart);
        p->phys.w.w0 = ZOMBIE_ROOT_GIB_PARAM;
        p->phys.w.w1 = ZOMBIE_ROOT_GIB_COLOR;
        p->flags |= ZOMBIE_PART_FLAG_DETACHED;
        sndmgr_queue_actor_sfx(2, actor);
        actor_set_defeated_flag(actor);
    case ZOMBIE_EVENT_DIE_FALL:
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), ZOMBIE_ANIM_STEP_HALF);
        if (actor->anim.b.b2 == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_EVENT_DIE_DONE:
        if ((F5_PTR_ADDR(actor) << 1) & 1U) {
            blood_pos_ptr = (SVECTOR *)actor;
            blood_pos_ptr->vx = 0;
        }
        actor->state.w = ZOMBIE_RTN_CORPSE;
        break;
    }
}

void zombie_dead_corpse(ZombieCorpseWork *actor, s32 anim_seq, s32 skel_data) {
    ZombieShadowSlot *s1 = F5_PTR_GET(actor->shadow_slot, ZombieShadowSlot);

    switch (actor->routine_sub) {
    case ZOMBIE_CORPSE_INIT:
        actor->anim_word = ZOMBIE_ANIM_CORPSE_SUPINE;
        actor->grapple_flags |= 1;
        if (actor->ai_flags & 4) {
            actor->anim_word = ZOMBIE_ANIM_CORPSE_PRONE;
        }
        actor->hp = -1;
        actor->routine_sub = 1;
        actor->flags |= 2;
        shadow_set_slot_color(s1, ((ZombieCorpseGameState *)g_game_state)->shadow_color);
        actor->shadow_timer = ZOMBIE_SHADOW_GROW_FRAMES;
        actor->twitch_count = ZOMBIE_CORPSE_TWITCH_INIT;
        actor->float_phase = 0;
        actor->vel_x = 0;
        actor_set_defeated_flag(actor);
        F5_PTR_GET(actor->parts, ZombieCorpsePart)[3].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, ZombieCorpsePart)[4].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, ZombieCorpsePart)[6].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, ZombieCorpsePart)[7].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        F5_PTR_GET(actor->parts, ZombieCorpsePart)[8].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        if ((u8)((actor_rand_u8() & BYTE_MASK) % 3) != 0) {
            actor->routine_sub = 8;
            return;
        }
        actor->frame_timer = 0;
    case ZOMBIE_CORPSE_TWITCH_ANIM:
        if (actor->shadow_timer != 0) {
            actor->shadow_timer--;
            s1->size_x += 5;
            s1->size_z += 5;
        }
        actor->routine_sub += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), ZOMBIE_ANIM_STEP_NORMAL);
        break;
    case ZOMBIE_CORPSE_TWITCH_NEXT:
        actor->twitch_delay = (actor_rand_u8() & BIT_MASK_4) + 1;
        actor->routine_sub = 3;
        if (--actor->twitch_count == -1) {
            actor->routine_sub = 4;
            actor->twitch_count = ZOMBIE_CORPSE_TWITCH_SLOW;
            break;
        }
    case ZOMBIE_CORPSE_TWITCH_WAIT:
        if (actor->shadow_timer != 0) {
            actor->shadow_timer--;
            s1->size_x += 5;
            s1->size_z += 5;
        }
        if (--actor->twitch_delay == -1) {
            actor->routine_sub = 1;
        }
        break;
    case ZOMBIE_CORPSE_SLOW_WAIT:
        if (--actor->twitch_delay == -1) {
            actor->routine_sub = 5;
        }
        break;
    case ZOMBIE_CORPSE_SLOW_ANIM:
        actor->routine_sub += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), ZOMBIE_ANIM_STEP_NORMAL);
        break;
    case ZOMBIE_CORPSE_SLOW_NEXT:
        actor->twitch_delay = (actor_rand_u8() & BIT_MASK_6) + ZOMBIE_CORPSE_SLOW_BASE;
        actor->routine_sub = 4;
        if (--actor->twitch_count == -1) {
            actor->routine_sub = 7;
            F5_PTR_GET(actor->parts, ZombieCorpsePart)[3].flags |= ZOMBIE_PART_FLAG_HIDDEN;
            F5_PTR_GET(actor->parts, ZombieCorpsePart)[4].flags |= ZOMBIE_PART_FLAG_HIDDEN;
            F5_PTR_GET(actor->parts, ZombieCorpsePart)[6].flags |= ZOMBIE_PART_FLAG_HIDDEN;
            F5_PTR_GET(actor->parts, ZombieCorpsePart)[7].flags |= ZOMBIE_PART_FLAG_HIDDEN;
            F5_PTR_GET(actor->parts, ZombieCorpsePart)[8].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        }
        break;
    case ZOMBIE_CORPSE_STILL:
        break;
    case ZOMBIE_CORPSE_BLOOD_POOL:
        if (actor->shadow_timer != 0) {
            actor->shadow_timer--;
            s1->size_x += 5;
            s1->size_z += 5;
        }
        if (actor->shadow_timer == 0) {
            actor->routine_sub = 7;
        }
        break;
    case ZOMBIE_CORPSE_COLLAPSE_INIT:
        actor->anim_word = ZOMBIE_ANIM_CORPSE_COLLAPSE;
        if (actor->ai_flags & 4) {
            actor->anim_word = ZOMBIE_ANIM_CORPSE_PRONE;
        }
        actor->routine_sub = ZOMBIE_CORPSE_COLLAPSE_ANIM;
    case ZOMBIE_CORPSE_COLLAPSE_ANIM:
        actor->routine_sub += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), ZOMBIE_ANIM_STEP_NORMAL);
        break;
    case ZOMBIE_CORPSE_COLLAPSE_DONE:
        actor->routine_sub = 0;
        break;
    }

    actor->frame_timer++;
    if (actor->status_flags & ZOMBIE_STATUS_BURNT) {
        ZombieCorpsePart *p = F5_PTR_GET(actor->parts, ZombieCorpsePart);
        s32 i = ZOMBIE_BODY_PART_COUNT;
        if (p->color.b.b3 != ZOMBIE_BURNT_COLOR_MIN && !(actor->frame_timer & 3)) {
            do {
                p->color.w += ZOMBIE_BURNT_COLOR_DEC;
                p++;
            } while (--i);
        }
    }
    if (actor->water_y != 0) {
        if (!(actor->float_phase & ZOMBIE_FLOAT_SUBMERGED)) {
            actor->pos_y -= 5;
            if (actor->pos_y < actor->water_y + ZOMBIE_WATER_FLOAT_OFS) {
                actor->pos_y = actor->water_y + ZOMBIE_WATER_FLOAT_OFS;
                actor->float_phase = ZOMBIE_FLOAT_SUBMERGED;
            }
        } else {
            if (actor->float_phase < ZOMBIE_FLOAT_PEAK_PHASE) {
                actor->pos_y -= 2;
            } else {
                actor->pos_y += 2;
                if (actor->float_phase == ZOMBIE_FLOAT_CYCLE_END) {
                    actor->float_phase = ZOMBIE_FLOAT_SUBMERGED;
                }
            }
        }
        actor->float_phase++;
    }
}

void zombie_pl_bite_dispatch(ZombieBiteDispatchWork *actor) {
    s16 water_y;

    F5_FPTR_GET(k_zombie_pl_bite_state_tbl[actor->sub_state], ZombieBiteStateFn)();
    water_y = actor->water_y;
    if ((water_y != 0) && ((F5_PTR_GET(actor->parts, ZombieBiteRootPart)->world_y - ZOMBIE_WATER_SPLASH_Y_OFS) < water_y) && ((actor->anim_frame & BIT_MASK_4) == 1)) {
        zombie_spawn_water_splash(actor);
    }
}

void zombie_pl_bite_neck(ZombieBiteActor *actor, s32 anim_seq, s32 skel_data) {
    ZombieBiteSVec sv;
    u8 anim[2] = { 0, 3 };
    s16 tbl[2][3] = {
        { 0, ZOMBIE_BITE_BLOOD_OFS_LONG, ZOMBIE_BITE_BLOOD_OFS_SHORT },
        { -ZOMBIE_BITE_BLOOD_OFS_SHORT, ZOMBIE_BITE_BLOOD_OFS_SHORT, -ZOMBIE_BITE_BLOOD_OFS_LONG }
    };
    ZombieBiteActor *p250;

    p250 = F5_PTR_GET(actor->attacker, ZombieBiteActor);

    switch (actor->state.bytes.phase) {
    case ZOMBIE_BITE_LATCH_INIT:
        actor->anim.word = (anim[actor->state.bytes.sub_state] << 24) + ZOMBIE_ANIM_BLEND_SLOW;
        actor->state.bytes.phase = 1;
        actor->yaw_offset = ANGLE_180;
        actor->blood_pending = 0;
        actor_turn_toward_xz(actor, p250->pos_x, p250->pos_z, ANGLE_180);
        if (actor->state.bytes.sub_state & 1) {
            actor->yaw_offset = 0;
            actor->yaw += ANGLE_180;
        }
        g_zombie_bite_neck_slots[0] = INVALID_IDX_U8;
        g_zombie_bite_neck_slots[1] = INVALID_IDX_U8;
        g_zombie_bite_neck_slots[2] = INVALID_IDX_U8;
        g_zombie_bite_neck_slots[3] = INVALID_IDX_U8;
        g_zombie_bite_neck_timer = 0;
        sndmgr_queue_sfx_3d(((actor_rand_u8() & 1) << 17) | ZOMBIE_SFX_BITE_NECK_BASE, &actor->pos_x);
        actor->hit_visited.s = 0;
        actor->grapple_flags |= ZOMBIE_GRAPPLE_BITE_FLAGS;
        /* fallthrough */
    case ZOMBIE_BITE_LATCH_ANIM:
        actor->yaw += actor->yaw_offset;
        actor_apply_grapple_offset(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), 0);
        actor->yaw -= actor->yaw_offset;
        actor->state.bytes.phase += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), ZOMBIE_ANIM_STEP_HALF);
        break;
    case ZOMBIE_BITE_CHOMP_INIT:
        actor->anim.word = (anim[actor->state.bytes.sub_state] + 1) << 24;
        actor->state.bytes.phase = 3;
        /* fallthrough */
    case ZOMBIE_BITE_CHOMP_LOOP:
        if (actor->anim.bytes.frame == ZOMBIE_BITE_CHOMP_FRAME) {
            u8 *p = F5_PTR_GET(actor->parts, u8);
            sv.vx = tbl[actor->state.bytes.sub_state & 1][0];
            sv.vy = tbl[actor->state.bytes.sub_state & 1][1];
            sv.vz = tbl[actor->state.bytes.sub_state & 1][2];
            {
                s32 a = actor->yaw + ((actor_rand_u8() & BYTE_MASK) * 2);
                s32 b = ((actor->state.bytes.sub_state & 1) << 11) - ANGLE_22_5;
                esp_spawn_basic(ZOMBIE_ESP_BITE_BLOOD, (s16)(a + b), p + ZOMBIE_HEAD_PART_OFFSET, &sv);
            }
            actor->blood_pending = 0;
        }
        actor->yaw += actor->yaw_offset;
        actor_apply_grapple_offset(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), 0);
        actor->yaw -= actor->yaw_offset;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), ZOMBIE_ANIM_STEP_HALF);
        break;
    case ZOMBIE_BITE_SHOVE_INIT:
        actor->anim.word = ((anim[actor->state.bytes.sub_state] + 2) << 24) + ZOMBIE_ANIM_BLEND_FAST;
        actor->state.bytes.phase = 5;
        if (actor->blood_pending != 0) {
            u8 *p = F5_PTR_GET(actor->parts, u8);
            sv.vx = tbl[actor->state.bytes.sub_state & 1][0];
            sv.vy = tbl[actor->state.bytes.sub_state & 1][1];
            sv.vz = tbl[actor->state.bytes.sub_state & 1][2];
            {
                s32 a = actor->yaw + ((actor_rand_u8() & BYTE_MASK) * 2);
                s32 b = ((actor->state.bytes.sub_state & 1) << 11) - ANGLE_22_5;
                esp_spawn_basic(ZOMBIE_ESP_BITE_BLOOD, (s16)(a + b), p + ZOMBIE_HEAD_PART_OFFSET, &sv);
            }
        }
        /* fallthrough */
    case ZOMBIE_BITE_SHOVE_ANIM:
        actor->yaw += actor->yaw_offset;
        actor_apply_grapple_offset(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), 0);
        actor->yaw -= actor->yaw_offset;
        actor->state.bytes.phase += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), ZOMBIE_ANIM_STEP_NORMAL);
        if (actor->anim.bytes.frame >= 9 && actor->anim.bytes.frame < ZOMBIE_SHOVE_HIT_FRAME_END) {
            s32 i = 2;
            s16 bits = actor->hit_mask;
            bits <<= 2;
            while (bits != 0) {
                if ((bits & S16_SIGN_BIT) && !((actor->hit_visited.s >> i) & 1)) {
                    ZombieBiteActor *e = F5_PTR_GET(((ZombieBiteGameState *)g_game_state)->actor_list[i], ZombieBiteActor);
                    if ((e->actor_type & ZOMBIE_ACTOR_TYPE_ZOMBIE) && e->hp >= 0) {
                        u16 f = e->status_flags;
                        if (!(f & 1) && e->invuln_flag == 0 && !(e->ai_flags & 8) && !(f & ZOMBIE_STATUS_NO_KNOCKBACK)) {
                            e->state.word = ZOMBIE_RTN_KNOCKED_BACK;
                            e->knock_dir = ~actor_is_target_in_front(actor, e) & 1;
                        }
                    }
                }
                i++;
                bits <<= 1;
            }
            actor->hit_visited.u |= actor->hit_mask;
        }
        break;
    case ZOMBIE_BITE_RELEASE:
        actor->state.word = RE2_RTN_MOVE_0;
        ((ZombieBiteGameState *)g_game_state)->grapple_state &= BIT_MASK_7;
        actor->grapple_flags &= ZOMBIE_GRAPPLE_CLR_BITE;
        actor->flags &= ~ZOMBIE_BE_FLAG_GRAPPLE_COL;
        p250->flags &= ~ZOMBIE_BE_FLAG_GRAPPLE_COL;
        break;
    }
}

void zombie_pl_bite_noop(void) {

}
