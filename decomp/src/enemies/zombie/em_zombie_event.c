/* enemies/zombie/em_zombie_event.c (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"

#define ZOMBIE_ANIM_GRAB_LUNGE      RE2_BE4(0x0A000F00)
#define ZOMBIE_ANIM_GRAB_HOLD       RE2_BE4(0x18000F00)
#define ZOMBIE_ANIM_FEAST_BASE      RE2_BE4(0x15000F00)
#define ZOMBIE_ANIM_EVENT_DIE       RE2_BE4(0x020A0300)
#define ZOMBIE_ANIM_CORPSE_SUPINE   RE2_BE4(0x17000700)
#define ZOMBIE_ANIM_CORPSE_PRONE    RE2_BE4(0x16000700)
#define ZOMBIE_ANIM_CORPSE_COLLAPSE RE2_BE4(0x07000700)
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
#define ZOMBIE_TARGET_RTN_GRABBED   RE2_BE4(0x04200000)
#define ZOMBIE_RTN_POST_GRAB        RE2_BE4(0x08030200)
#define ZOMBIE_RTN_CORPSE           RE2_BE4(0x07000000)
#define ZOMBIE_RTN_KNOCKED_BACK     RE2_BE4(0x01090000)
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

typedef struct {
    u8 b[8];
} Chunk8;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct ZombieEventActor ZombieEventActor;
struct ZombieEventActor {
    u32 flags;
    Re2RoutineState routine;
    u8 actor_type;
    u8 pad09[5];
    u16 hit_mask;
    u8 pad10[0x18];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    Re2I16 yaw;
    u8 pad68[0x140];
    s16 water_y;
    u16 status_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    u8 pad1E2[0x6];
    Re2RoutineState anim;
    u8 pad1EC[0x6];
    s16 hp;
    Re2I16 step_counter;
    Re2I16 frame_timer;
    u8 pad1F8[0xE];
    s8 shadow_timer;
    s8 twitch_delay;
    RE2_PTR_CELL(Re2ShadowSlot) shadow_slot;
    u8 pad20C[0x8];
    RE2_PTR_CELL(u32) anim_flags_ptr;
    u8 pad218[0xC];
    u32 col_x;
    u32 col_z;
    u8 pad22C[0x8];
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad238[0x18];
    RE2_PTR_CELL(ZombieEventActor) attacker;
    u8 pad254[0x8];
    Re2I8 grapple_flags;
    u8 pad25D[0x12];
    u8 invuln_flag;
    u8 pad270[0x6];
    s16 target_idx;
    u8 pad278[0x3E];
    u16 ai_flags;
    u8 pad2B8[0x1C];
    u8 float_phase;
};

typedef void (*ZombieBiteStateFn)(Re2Actor *, s32, s32);

extern u8 g_game_state[];
extern Chunk8 k_zombie_feast_anim_tbl;
extern RE2_FPTR_CELL(ZombieBiteStateFn) k_zombie_pl_bite_state_tbl[];
extern u8 g_zombie_bite_neck_slots[4];
extern u8 g_zombie_bite_neck_timer;

extern void actor_apply_local_vel_xz(ZombieEventActor *, s32);
extern void actor_sync_grapple_origin(ZombieEventActor *, s32, s32, s32);
extern void actor_extract_anim_root_delta(ZombieEventActor *, void *, void *, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern void actor_set_defeated_flag(void *);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern u32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern void shadow_set_slot_color(Re2ShadowSlot *, u32);
extern void zombie_spawn_water_splash(void *);
extern s32 actor_is_target_in_front(void *, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);

void zombie_event_grab_npc(ZombieEventActor *actor, s32 anim_seq, s32 skel_data) {
    ZombieEventActor *s1 = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[actor->target_idx], ZombieEventActor);

    switch (actor->routine.bytes.routine_2) {
    case ZOMBIE_GRAB_INIT:
        actor->anim.word = ZOMBIE_ANIM_GRAB_LUNGE;
        actor->routine.bytes.routine_2 = 1;
        actor_turn_toward_xz(actor, s1->pos_x, s1->pos_z, ANGLE_90);
        actor->step_counter.u = 0;
        sndmgr_queue_actor_sfx(ZOMBIE_SFX_GRAB_LUNGE, actor);
        actor->invuln_flag |= ZOMBIE_INVULN_EVENT;
    case ZOMBIE_GRAB_LUNGE:
        if (++actor->step_counter.u & 1) {
            actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        } else {
            actor->vel_x >>= 2;
        }
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZOMBIE_ANIM_STEP_HALF);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim.bytes.routine_1 == ZOMBIE_GRAB_CONNECT_FRAME) {
            actor->routine.bytes.routine_2 = 2;
        }
        break;
    case ZOMBIE_GRAB_LOCK_TARGET:
        actor->anim.word = ZOMBIE_ANIM_GRAB_HOLD;
        actor->routine.bytes.routine_2 = 3;
        actor_sync_grapple_origin(s1, anim_seq, skel_data, 0);
        s1->routine.word = ZOMBIE_TARGET_RTN_GRABBED;
        RE2_PTR_SET(s1->attacker, ZombieEventActor, actor);
        s1->col_x = actor->col_x;
        s1->col_z = actor->col_z;
        actor->flags |= ZOMBIE_BE_FLAG_GRAPPLE_LOCK;
        s1->flags |= ZOMBIE_BE_FLAG_GRAPPLE_LOCK;
    case ZOMBIE_GRAB_HOLD_ANIM:
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZOMBIE_ANIM_STEP_HALF);
        break;
    case ZOMBIE_GRAB_DONE:
        actor->routine.word = ZOMBIE_RTN_POST_GRAB;
        break;
    }
}

void zombie_event_feast(ZombieEventActor *actor, s32 anim_seq, s32 skel_data) {
    Chunk8 tbl = k_zombie_feast_anim_tbl;
    ZombieEventActor *s1 = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[actor->target_idx], ZombieEventActor);

    switch (actor->routine.bytes.routine_2) {
    case ZOMBIE_FEAST_INIT:
        actor->routine.bytes.routine_2 = 1;
        actor->anim.word = RE2_BE4((actor_rand_u8() & 7) << 16) + ZOMBIE_ANIM_FEAST_BASE;
        actor->invuln_flag |= ZOMBIE_INVULN_EVENT;
    case ZOMBIE_FEAST_CROUCH:
        actor_turn_toward_xz(actor, s1->pos_x, s1->pos_z, ZOMBIE_FEAST_TURN_RATE);
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZOMBIE_ANIM_STEP_LOOP_HALF);
        break;
    case ZOMBIE_FEAST_CHEW_START:
        actor->routine.bytes.routine_2 = 3;
        actor->anim.word = RE2_BE4((tbl.b[actor_rand_u8() & 7] << 24) + ZOMBIE_ANIM_BLEND_FAST);
    case ZOMBIE_FEAST_CHEW_LOOP:
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZOMBIE_ANIM_STEP_NORMAL);
        if (actor->anim.bytes.routine_2 == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        if (*RE2_PTR_GET(actor->anim_flags_ptr, u32) & ZOMBIE_ANIM_FLAG_BLOOD_EVT) {
            u8 *p = (u8 *)RE2_PTR_GET(actor->parts, Re2PartsWork);
            SVec sv;
            sv.x = ZOMBIE_FEAST_BLOOD_OFS_X;
            sv.y = 0;
            sv.z = 0;
            esp_spawn_basic(ZOMBIE_ESP_FEAST_BLOOD, (actor_rand_u8() & BYTE_MASK) << 4, p + ZOMBIE_HEAD_PART_OFFSET, &sv);
        }
        break;
    case ZOMBIE_FEAST_CYCLE_NEXT:
        actor->anim.word = RE2_BE4((tbl.b[actor_rand_u8() & 7] << 24) + ZOMBIE_ANIM_START_FRAME_3);
        actor->routine.bytes.routine_2 = 1;
        break;
    }
}

void zombie_event_die(ZombieEventActor *actor, s32 anim_seq, s32 skel_data) {
    u8 tbl[2] = { 1, 2 };
    Re2SVec blood_pos;
    Re2PartsWork *p;
    Re2SVec *blood_pos_ptr;
    Re2PartsWork *base;
    u32 flags;

    switch (actor->routine.bytes.routine_2) {
    case ZOMBIE_EVENT_DIE_INIT:
        actor->anim.word = ZOMBIE_ANIM_EVENT_DIE;
        actor->shadow_timer = 1;
        actor->routine.bytes.routine_2 = 1;
        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[8];
        actor->ai_flags |= 4;
        actor->invuln_flag |= ZOMBIE_INVULN_EVENT;
        blood_pos.vx = ((Re2Split32 *)&p->local_tx)->u.lo;
        blood_pos.vy = ((Re2Split32 *)&p->local_ty)->u.lo + ZOMBIE_DIE_BLOOD_Y_OFS;
        blood_pos.vz = ((Re2Split32 *)&p->local_tz)->u.lo;
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        blood_pos_ptr = &blood_pos;
        esp_spawn_basic(ZOMBIE_ESP_HEAD_BURST_A, actor->yaw.s, p->world_mtx, blood_pos_ptr);
        blood_pos.vy -= ZOMBIE_DIE_BLOOD_Y_STEP;
        esp_spawn_basic(ZOMBIE_ESP_HEAD_BURST_B, actor->yaw.s, p->world_mtx, blood_pos_ptr);
        esp_spawn_basic(ZOMBIE_ESP_HEAD_BURST_C, actor->yaw.s, p->world_mtx, blood_pos_ptr);
        actor->grapple_flags.s = 1;
        base = RE2_PTR_GET(actor->parts, Re2PartsWork);
        flags = base[8].flags;
        p = &base[8];
        if (((Re2GameState *)g_game_state)->opt_flags & 8) {
            flags |= ZOMBIE_GORE_PART_FLAGS;
        }
        base[8].flags = flags;
        p->vel_y = ZOMBIE_HEAD_GIB_VEL_Y;
        p->col_ofs_x = 0;
        p->ik_limit_c = 0;
        p->cur_rot_z = 0;
        p->ang_vel_x = ZOMBIE_HEAD_GIB_GRAVITY;
        p->gravity_y = 0;
        p->tint_color = ZOMBIE_HEAD_GIB_COLOR;
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        *(s32 *)&p->col_ofs_x = ZOMBIE_ROOT_GIB_PARAM;
        *(s32 *)&p->cur_rot_z = ZOMBIE_ROOT_GIB_COLOR;
        p->flags |= ZOMBIE_PART_FLAG_DETACHED;
        sndmgr_queue_actor_sfx(2, actor);
        actor_set_defeated_flag(actor);
    case ZOMBIE_EVENT_DIE_FALL:
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZOMBIE_ANIM_STEP_HALF);
        if (actor->anim.bytes.routine_2 == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_EVENT_DIE_DONE:
        if ((RE2_PTR_ADDR(actor) << 1) & 1U) {
            blood_pos_ptr = (Re2SVec *)actor;
            blood_pos_ptr->vx = 0;
        }
        actor->routine.word = ZOMBIE_RTN_CORPSE;
        break;
    }
}

void zombie_dead_corpse(ZombieEventActor *actor, s32 anim_seq, s32 skel_data) {
    Re2ShadowSlot *s1 = RE2_PTR_GET(actor->shadow_slot, Re2ShadowSlot);

    switch (actor->routine.bytes.routine_1) {
    case ZOMBIE_CORPSE_INIT:
        actor->anim.word = ZOMBIE_ANIM_CORPSE_SUPINE;
        actor->grapple_flags.u |= 1;
        if (actor->ai_flags & 4) {
            actor->anim.word = ZOMBIE_ANIM_CORPSE_PRONE;
        }
        actor->hp = -1;
        actor->routine.bytes.routine_1 = 1;
        actor->flags |= 2;
        shadow_set_slot_color(s1, (u32)((Re2GameState *)g_game_state)->blood_mode_hi);
        actor->shadow_timer = ZOMBIE_SHADOW_GROW_FRAMES;
        actor->step_counter.s = ZOMBIE_CORPSE_TWITCH_INIT;
        actor->float_phase = 0;
        actor->vel_x = 0;
        actor_set_defeated_flag(actor);
        RE2_PTR_GET(actor->parts, Re2PartsWork)[3].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        RE2_PTR_GET(actor->parts, Re2PartsWork)[4].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        RE2_PTR_GET(actor->parts, Re2PartsWork)[6].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        RE2_PTR_GET(actor->parts, Re2PartsWork)[7].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        RE2_PTR_GET(actor->parts, Re2PartsWork)[8].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        if ((u8)((actor_rand_u8() & BYTE_MASK) % 3) != 0) {
            actor->routine.bytes.routine_1 = 8;
            return;
        }
        actor->frame_timer.u = 0;
    case ZOMBIE_CORPSE_TWITCH_ANIM:
        if (actor->shadow_timer != 0) {
            actor->shadow_timer--;
            s1->radius_x += 5;
            s1->radius_z += 5;
        }
        actor->routine.bytes.routine_1 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZOMBIE_ANIM_STEP_NORMAL);
        break;
    case ZOMBIE_CORPSE_TWITCH_NEXT:
        actor->twitch_delay = (actor_rand_u8() & BIT_MASK_4) + 1;
        actor->routine.bytes.routine_1 = 3;
        if (--actor->step_counter.s == -1) {
            actor->routine.bytes.routine_1 = 4;
            actor->step_counter.s = ZOMBIE_CORPSE_TWITCH_SLOW;
            break;
        }
    case ZOMBIE_CORPSE_TWITCH_WAIT:
        if (actor->shadow_timer != 0) {
            actor->shadow_timer--;
            s1->radius_x += 5;
            s1->radius_z += 5;
        }
        if (--actor->twitch_delay == -1) {
            actor->routine.bytes.routine_1 = 1;
        }
        break;
    case ZOMBIE_CORPSE_SLOW_WAIT:
        if (--actor->twitch_delay == -1) {
            actor->routine.bytes.routine_1 = 5;
        }
        break;
    case ZOMBIE_CORPSE_SLOW_ANIM:
        actor->routine.bytes.routine_1 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZOMBIE_ANIM_STEP_NORMAL);
        break;
    case ZOMBIE_CORPSE_SLOW_NEXT:
        actor->twitch_delay = (actor_rand_u8() & BIT_MASK_6) + ZOMBIE_CORPSE_SLOW_BASE;
        actor->routine.bytes.routine_1 = 4;
        if (--actor->step_counter.s == -1) {
            actor->routine.bytes.routine_1 = 7;
            RE2_PTR_GET(actor->parts, Re2PartsWork)[3].flags |= ZOMBIE_PART_FLAG_HIDDEN;
            RE2_PTR_GET(actor->parts, Re2PartsWork)[4].flags |= ZOMBIE_PART_FLAG_HIDDEN;
            RE2_PTR_GET(actor->parts, Re2PartsWork)[6].flags |= ZOMBIE_PART_FLAG_HIDDEN;
            RE2_PTR_GET(actor->parts, Re2PartsWork)[7].flags |= ZOMBIE_PART_FLAG_HIDDEN;
            RE2_PTR_GET(actor->parts, Re2PartsWork)[8].flags |= ZOMBIE_PART_FLAG_HIDDEN;
        }
        break;
    case ZOMBIE_CORPSE_STILL:
        break;
    case ZOMBIE_CORPSE_BLOOD_POOL:
        if (actor->shadow_timer != 0) {
            actor->shadow_timer--;
            s1->radius_x += 5;
            s1->radius_z += 5;
        }
        if (actor->shadow_timer == 0) {
            actor->routine.bytes.routine_1 = 7;
        }
        break;
    case ZOMBIE_CORPSE_COLLAPSE_INIT:
        actor->anim.word = ZOMBIE_ANIM_CORPSE_COLLAPSE;
        if (actor->ai_flags & 4) {
            actor->anim.word = ZOMBIE_ANIM_CORPSE_PRONE;
        }
        actor->routine.bytes.routine_1 = ZOMBIE_CORPSE_COLLAPSE_ANIM;
    case ZOMBIE_CORPSE_COLLAPSE_ANIM:
        actor->routine.bytes.routine_1 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZOMBIE_ANIM_STEP_NORMAL);
        break;
    case ZOMBIE_CORPSE_COLLAPSE_DONE:
        actor->routine.bytes.routine_1 = 0;
        break;
    }

    actor->frame_timer.u++;
    if (actor->status_flags & ZOMBIE_STATUS_BURNT) {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        s32 i = ZOMBIE_BODY_PART_COUNT;
        if (RE2_U32_B3(&p->tint_color) != ZOMBIE_BURNT_COLOR_MIN && !(actor->frame_timer.u & 3)) {
            do {
                p->tint_color += ZOMBIE_BURNT_COLOR_DEC;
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

void zombie_pl_bite_dispatch(Re2Actor *actor, s32 anim_seq, s32 skel_data) {
    s16 water_y;

    RE2_FPTR_GET(k_zombie_pl_bite_state_tbl[actor->routine.bytes.routine_1], ZombieBiteStateFn)(actor, anim_seq, skel_data);
    water_y = actor->water_y;
    if ((water_y != 0) && ((RE2_PTR_GET(actor->parts, Re2PartsWork)->world_y.w - ZOMBIE_WATER_SPLASH_Y_OFS) < water_y) && ((actor->anim_state.bytes.routine_1 & BIT_MASK_4) == 1)) {
        zombie_spawn_water_splash(actor);
    }
}

void zombie_pl_bite_neck(ZombieEventActor *actor, s32 anim_seq, s32 skel_data) {
    Re2SVec sv;
    u8 anim[2] = { 0, 3 };
    s16 tbl[2][3] = {
        { 0, ZOMBIE_BITE_BLOOD_OFS_LONG, ZOMBIE_BITE_BLOOD_OFS_SHORT },
        { -ZOMBIE_BITE_BLOOD_OFS_SHORT, ZOMBIE_BITE_BLOOD_OFS_SHORT, -ZOMBIE_BITE_BLOOD_OFS_LONG }
    };
    ZombieEventActor *p250;

    p250 = RE2_PTR_GET(actor->attacker, ZombieEventActor);

    switch (actor->routine.bytes.routine_2) {
    case ZOMBIE_BITE_LATCH_INIT:
        actor->anim.s_word = RE2_BE4((anim[actor->routine.bytes.routine_1] << 24) + ZOMBIE_ANIM_BLEND_SLOW);
        actor->routine.bytes.routine_2 = 1;
        actor->step_counter.u = ANGLE_180;
        actor->shadow_timer = 0;
        actor_turn_toward_xz(actor, p250->pos_x, p250->pos_z, ANGLE_180);
        if (actor->routine.bytes.routine_1 & 1) {
            actor->step_counter.u = 0;
            actor->yaw.u += ANGLE_180;
        }
        g_zombie_bite_neck_slots[0] = INVALID_IDX_U8;
        g_zombie_bite_neck_slots[1] = INVALID_IDX_U8;
        g_zombie_bite_neck_slots[2] = INVALID_IDX_U8;
        g_zombie_bite_neck_slots[3] = INVALID_IDX_U8;
        g_zombie_bite_neck_timer = 0;
        sndmgr_queue_sfx_3d(((actor_rand_u8() & 1) << 17) | ZOMBIE_SFX_BITE_NECK_BASE, &actor->pos_x);
        actor->frame_timer.s = 0;
        actor->grapple_flags.u |= ZOMBIE_GRAPPLE_BITE_FLAGS;
        /* fallthrough */
    case ZOMBIE_BITE_LATCH_ANIM:
        actor->yaw.u += actor->step_counter.u;
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        actor->yaw.u -= actor->step_counter.u;
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZOMBIE_ANIM_STEP_HALF);
        break;
    case ZOMBIE_BITE_CHOMP_INIT:
        actor->anim.s_word = RE2_BE4((anim[actor->routine.bytes.routine_1] + 1) << 24);
        actor->routine.bytes.routine_2 = 3;
        /* fallthrough */
    case ZOMBIE_BITE_CHOMP_LOOP:
        if (actor->anim.bytes.routine_1 == ZOMBIE_BITE_CHOMP_FRAME) {
            u8 *p = (u8 *)RE2_PTR_GET(actor->parts, Re2PartsWork);
            sv.vx = tbl[actor->routine.bytes.routine_1 & 1][0];
            sv.vy = tbl[actor->routine.bytes.routine_1 & 1][1];
            sv.vz = tbl[actor->routine.bytes.routine_1 & 1][2];
            {
                s32 a = actor->yaw.u + ((actor_rand_u8() & BYTE_MASK) * 2);
                s32 b = ((actor->routine.bytes.routine_1 & 1) << 11) - ANGLE_22_5;
                esp_spawn_basic(ZOMBIE_ESP_BITE_BLOOD, (s16)(a + b), p + ZOMBIE_HEAD_PART_OFFSET, &sv);
            }
            actor->shadow_timer = 0;
        }
        actor->yaw.u += actor->step_counter.u;
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        actor->yaw.u -= actor->step_counter.u;
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZOMBIE_ANIM_STEP_HALF);
        break;
    case ZOMBIE_BITE_SHOVE_INIT:
        actor->anim.s_word = RE2_BE4(((anim[actor->routine.bytes.routine_1] + 2) << 24) + ZOMBIE_ANIM_BLEND_FAST);
        actor->routine.bytes.routine_2 = 5;
        if (actor->shadow_timer != 0) {
            u8 *p = (u8 *)RE2_PTR_GET(actor->parts, Re2PartsWork);
            sv.vx = tbl[actor->routine.bytes.routine_1 & 1][0];
            sv.vy = tbl[actor->routine.bytes.routine_1 & 1][1];
            sv.vz = tbl[actor->routine.bytes.routine_1 & 1][2];
            {
                s32 a = actor->yaw.u + ((actor_rand_u8() & BYTE_MASK) * 2);
                s32 b = ((actor->routine.bytes.routine_1 & 1) << 11) - ANGLE_22_5;
                esp_spawn_basic(ZOMBIE_ESP_BITE_BLOOD, (s16)(a + b), p + ZOMBIE_HEAD_PART_OFFSET, &sv);
            }
        }
        /* fallthrough */
    case ZOMBIE_BITE_SHOVE_ANIM:
        actor->yaw.u += actor->step_counter.u;
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        actor->yaw.u -= actor->step_counter.u;
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZOMBIE_ANIM_STEP_NORMAL);
        if (actor->anim.bytes.routine_1 >= 9 && actor->anim.bytes.routine_1 < ZOMBIE_SHOVE_HIT_FRAME_END) {
            s32 i = 2;
            s16 bits = actor->hit_mask;
            bits <<= 2;
            while (bits != 0) {
                if ((bits & S16_SIGN_BIT) && !((actor->frame_timer.s >> i) & 1)) {
                    ZombieEventActor *e = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[i], ZombieEventActor);
                    if ((e->actor_type & ZOMBIE_ACTOR_TYPE_ZOMBIE) && e->hp >= 0) {
                        u16 f = e->status_flags;
                        if (!(f & 1) && e->invuln_flag == 0 && !(e->ai_flags & 8) && !(f & ZOMBIE_STATUS_NO_KNOCKBACK)) {
                            e->routine.word = ZOMBIE_RTN_KNOCKED_BACK;
                            e->twitch_delay = ~actor_is_target_in_front(actor, e) & 1;
                        }
                    }
                }
                i++;
                bits <<= 1;
            }
            actor->frame_timer.u |= actor->hit_mask;
        }
        break;
    case ZOMBIE_BITE_RELEASE:
        actor->routine.word = RE2_RTN_MOVE_0;
        ((Re2GameState *)g_game_state)->player_invuln_flg &= BIT_MASK_7;
        actor->grapple_flags.u &= ZOMBIE_GRAPPLE_CLR_BITE;
        actor->flags &= ~ZOMBIE_BE_FLAG_GRAPPLE_COL;
        p250->flags &= ~ZOMBIE_BE_FLAG_GRAPPLE_COL;
        break;
    }
}

void zombie_pl_bite_noop(void) {

}
