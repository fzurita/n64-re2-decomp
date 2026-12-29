/* Merged Pure-C TU: ovl11/ovl11_mod_07 (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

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
    u32 routine_word;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 vel_x;
    u8 pad1E2[0x6];
    u32 anim_word;
    u8 pad1EC[0x8];
    u16 step_counter;
    u8 pad1F6[0x2E];
    u32 col_x;
    u32 col_z;
    u8 pad22C[0x24];
    ZombieGrabWork *attacker;
    u8 pad254[0x1B];
    u8 invuln_flag;
    u8 pad270[0x6];
    s16 target_idx;
};
typedef struct {
    u8 pad0[0x19D38];
    ZombieGrabWork *actor_list[1];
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
    u32 routine_word;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1B4];
    u32 anim_word;
    u8 pad1EC[0x28];
    u32 *anim_flags_ptr;
    u8 pad218[0x1C];
    u8 *parts_ptr;
    u8 pad238[0x37];
    u8 invuln_flag;
    u8 pad270[0x6];
    s16 target_idx;
};
typedef struct {
    u8 pad0[0x19D38];
    ZombieFeastWork *actor_list[1];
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
    ZombieDiePart *parts;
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
    ZombieShadowSlot *shadow_slot;
    u8 pad20C[0x28];
    ZombieCorpsePart *parts;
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
    u8 *parts;
    u8 pad_i[0x18];
    ZombieBiteActor *attacker;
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
    ZombieBiteActor *actor_list[32];
} ZombieBiteGameState;

extern Chunk8 k_zombie_feast_anim_tbl;
extern s32 k_zombie_pl_bite_state_tbl;
extern u8 g_zombie_bite_neck_slots[4];
extern u8 g_zombie_bite_neck_timer;

extern void actor_apply_local_vel_xz(ZombieGrabWork *, s32);
extern void actor_sync_grapple_origin(ZombieGrabWork *, s32, s32, s32);
extern void actor_extract_anim_root_delta(ZombieGrabWork *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void shadow_set_slot_color(ZombieShadowSlot *, u32);
extern s32 zombie_spawn_water_splash();
extern s32 actor_is_target_in_front(void *, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);

void zombie_event_grab_npc(ZombieGrabWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(ZombieGrabWork *, s32, s32, s32);
    extern void actor_apply_grapple_offset(ZombieGrabWork *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, ZombieGrabWork *);
    extern u32 skelanim_step_euler_keyframe(ZombieGrabWork *, s32, s32, s32);
    extern ZombieGrabGameState g_game_state;

    ZombieGrabWork *s1 = g_game_state.actor_list[arg0->target_idx];

    switch (*((u8 *)arg0 + 6)) {
    case ZOMBIE_GRAB_INIT:
        arg0->anim_word = 0x0A000F00;
        *((u8 *)arg0 + 6) = 1;
        actor_turn_toward_xz(arg0, s1->pos_x, s1->pos_z, 0x400);
        arg0->step_counter = 0;
        sndmgr_queue_actor_sfx(0xA, arg0);
        arg0->invuln_flag |= 0x80;
    case ZOMBIE_GRAB_LUNGE:
        if (++arg0->step_counter & 1) {
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        } else {
            arg0->vel_x >>= 2;
        }
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if (*((u8 *)arg0 + 0x1E9) == 0x11) {
            *((u8 *)arg0 + 6) = 2;
        }
        break;
    case ZOMBIE_GRAB_LOCK_TARGET:
        arg0->anim_word = 0x18000F00;
        *((u8 *)arg0 + 6) = 3;
        actor_sync_grapple_origin(s1, arg1, arg2, 0);
        s1->routine_word = 0x04200000;
        s1->attacker = arg0;
        s1->col_x = arg0->col_x;
        s1->col_z = arg0->col_z;
        arg0->flags |= 0x1000;
        s1->flags |= 0x1000;
    case ZOMBIE_GRAB_HOLD_ANIM:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case ZOMBIE_GRAB_DONE:
        arg0->routine_word = 0x08030200;
        break;
    }
}

void zombie_event_feast(ZombieFeastWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(ZombieFeastWork *, s32, s32, s32);
    extern void actor_pin_foot_ik_anchor(ZombieFeastWork *, s32, s32);
    extern void esp_spawn_basic(s32, s32, u8 *, SVec *);
    extern u32 skelanim_step_euler_keyframe(ZombieFeastWork *, s32, s32, s32);
    extern ZombieFeastGameState g_game_state;

    Chunk8 tbl = k_zombie_feast_anim_tbl;
    ZombieFeastWork *s1 = g_game_state.actor_list[arg0->target_idx];

    switch (*((u8 *)arg0 + 6)) {
    case ZOMBIE_FEAST_INIT:
        *((u8 *)arg0 + 6) = 1;
        arg0->anim_word = ((actor_rand_u8() & 7) << 16) + 0x15000F00;
        arg0->invuln_flag |= 0x80;
    case ZOMBIE_FEAST_CROUCH:
        actor_turn_toward_xz(arg0, s1->pos_x, s1->pos_z, 0x10);
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10100);
        break;
    case ZOMBIE_FEAST_CHEW_START:
        *((u8 *)arg0 + 6) = 3;
        arg0->anim_word = (tbl.b[actor_rand_u8() & 7] << 24) + 0x700;
    case ZOMBIE_FEAST_CHEW_LOOP:
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (*((u8 *)arg0 + 0x1EA) == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        if (*arg0->anim_flags_ptr & 0x10000) {
            u8 *p = arg0->parts_ptr;
            SVec sv;
            sv.x = 0xC8;
            sv.y = 0;
            sv.z = 0;
            esp_spawn_basic(0x17B8, (actor_rand_u8() & 0xFF) << 4, p + 0xBF8, &sv);
        }
        break;
    case ZOMBIE_FEAST_CYCLE_NEXT:
        arg0->anim_word = (tbl.b[actor_rand_u8() & 7] << 24) + 0x30000;
        *((u8 *)arg0 + 6) = 1;
        break;
    }
}

void zombie_event_die(ZombieDieWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_pin_foot_ik_anchor(ZombieDieWork *, s32, s32);
    extern void actor_set_defeated_flag(ZombieDieWork *);
    extern void esp_spawn_basic(u32, s16, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, ZombieDieWork *);
    extern s32 skelanim_step_euler_keyframe(ZombieDieWork *, s32, s32, s32);
    extern ZombieDieGameState g_game_state;

    u8 tbl[2] = { 1, 2 };
    SVECTOR sp18;
    ZombieDiePart *p;
    SVECTOR *sp_ptr;
    ZombieDiePart *base;
    u32 flags;

    switch (arg0->state.b.b2) {
    case ZOMBIE_EVENT_DIE_INIT:
        arg0->anim.w = 0x020A0300;
        arg0->blood_pending = 1;
        arg0->state.b.b2 = 1;
        p = &arg0->parts[8];
        arg0->ai_flags |= 4;
        arg0->invuln_flag |= 0x80;
        sp18.vx = p->pos_x;
        sp18.vy = p->pos_y + 0x12C;
        sp18.vz = p->pos_z;
        p = arg0->parts;
        sp_ptr = &sp18;
        esp_spawn_basic(0x1F40, arg0->rot_y, p->mtx_buf, sp_ptr);
        sp18.vy -= 0x190;
        esp_spawn_basic(0x08001B58, arg0->rot_y, p->mtx_buf, sp_ptr);
        esp_spawn_basic(0x21F40, arg0->rot_y, p->mtx_buf, sp_ptr);
        arg0->grapple_flags = 1;
        base = arg0->parts;
        flags = base[8].flags;
        p = &base[8];
        if (g_game_state.gore_flags & 8) {
            flags |= 0x4A;
        }
        base[8].flags = flags;
        p->phys.s.s2 = -0x64;
        p->phys.s.s0 = 0;
        p->phys.s.s8 = 0;
        p->phys.s.s4 = 0;
        p->phys.s.s6 = 0xA;
        p->phys.s.sC = 0;
        p->color_word = 0x101040;
        p = arg0->parts;
        p->phys.w.w0 = 0x40;
        p->phys.w.w1 = 0x101010;
        p->flags |= 0x80;
        sndmgr_queue_actor_sfx(2, arg0);
        actor_set_defeated_flag(arg0);
    case ZOMBIE_EVENT_DIE_FALL:
        arg0->state.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->anim.b.b2 == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        break;
    case ZOMBIE_EVENT_DIE_DONE:
        if (((u32)arg0 << 1) & 1U) {
            sp_ptr = (SVECTOR *)arg0;
            sp_ptr->vx = 0;
        }
        arg0->state.w = 0x07000000;
        break;
    }
}

void zombie_dead_corpse(ZombieCorpseWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_set_defeated_flag(ZombieCorpseWork *);
    extern u32 skelanim_step_euler_keyframe(ZombieCorpseWork *, s32, s32, s32);
    extern ZombieCorpseGameState g_game_state;

    ZombieShadowSlot *s1 = arg0->shadow_slot;

    switch (arg0->routine_sub) {
    case ZOMBIE_CORPSE_INIT:
        arg0->anim_word = 0x17000700;
        arg0->grapple_flags |= 1;
        if (arg0->ai_flags & 4) {
            arg0->anim_word = 0x16000700;
        }
        arg0->hp = -1;
        arg0->routine_sub = 1;
        arg0->flags |= 2;
        shadow_set_slot_color(s1, g_game_state.shadow_color);
        arg0->shadow_timer = 0x78;
        arg0->twitch_count = 40;
        arg0->float_phase = 0;
        arg0->vel_x = 0;
        actor_set_defeated_flag(arg0);
        arg0->parts[3].flags |= 0x8000;
        arg0->parts[4].flags |= 0x8000;
        arg0->parts[6].flags |= 0x8000;
        arg0->parts[7].flags |= 0x8000;
        arg0->parts[8].flags |= 0x8000;
        if ((u8)((actor_rand_u8() & 0xFF) % 3) != 0) {
            arg0->routine_sub = 8;
            return;
        }
        arg0->frame_timer = 0;
    case ZOMBIE_CORPSE_TWITCH_ANIM:
        if (arg0->shadow_timer != 0) {
            arg0->shadow_timer--;
            s1->size_x += 5;
            s1->size_z += 5;
        }
        arg0->routine_sub += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case ZOMBIE_CORPSE_TWITCH_NEXT:
        arg0->twitch_delay = (actor_rand_u8() & 0xF) + 1;
        arg0->routine_sub = 3;
        if (--arg0->twitch_count == -1) {
            arg0->routine_sub = 4;
            arg0->twitch_count = 30;
            break;
        }
    case ZOMBIE_CORPSE_TWITCH_WAIT:
        if (arg0->shadow_timer != 0) {
            arg0->shadow_timer--;
            s1->size_x += 5;
            s1->size_z += 5;
        }
        if (--arg0->twitch_delay == -1) {
            arg0->routine_sub = 1;
        }
        break;
    case ZOMBIE_CORPSE_SLOW_WAIT:
        if (--arg0->twitch_delay == -1) {
            arg0->routine_sub = 5;
        }
        break;
    case ZOMBIE_CORPSE_SLOW_ANIM:
        arg0->routine_sub += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case ZOMBIE_CORPSE_SLOW_NEXT:
        arg0->twitch_delay = (actor_rand_u8() & 0x3F) + 60;
        arg0->routine_sub = 4;
        if (--arg0->twitch_count == -1) {
            arg0->routine_sub = 7;
            arg0->parts[3].flags |= 0x8000;
            arg0->parts[4].flags |= 0x8000;
            arg0->parts[6].flags |= 0x8000;
            arg0->parts[7].flags |= 0x8000;
            arg0->parts[8].flags |= 0x8000;
        }
        break;
    case ZOMBIE_CORPSE_STILL:
        break;
    case ZOMBIE_CORPSE_BLOOD_POOL:
        if (arg0->shadow_timer != 0) {
            arg0->shadow_timer--;
            s1->size_x += 5;
            s1->size_z += 5;
        }
        if (arg0->shadow_timer == 0) {
            arg0->routine_sub = 7;
        }
        break;
    case ZOMBIE_CORPSE_COLLAPSE_INIT:
        arg0->anim_word = 0x07000700;
        if (arg0->ai_flags & 4) {
            arg0->anim_word = 0x16000700;
        }
        arg0->routine_sub = 10;
    case ZOMBIE_CORPSE_COLLAPSE_ANIM:
        arg0->routine_sub += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case ZOMBIE_CORPSE_COLLAPSE_DONE:
        arg0->routine_sub = 0;
        break;
    }

    arg0->frame_timer++;
    if (arg0->status_flags & 0x80) {
        ZombieCorpsePart *p = arg0->parts;
        s32 i = 15;
        if (p->color.b.b3 != 0x10 && !(arg0->frame_timer & 3)) {
            do {
                p->color.w += 0xFFFEFEFF;
                p++;
            } while (--i);
        }
    }
    if (arg0->water_y != 0) {
        if (!(arg0->float_phase & 0x80)) {
            arg0->pos_y -= 5;
            if (arg0->pos_y < arg0->water_y + 300) {
                arg0->pos_y = arg0->water_y + 300;
                arg0->float_phase = 0x80;
            }
        } else {
            if (arg0->float_phase < 0xA0) {
                arg0->pos_y -= 2;
            } else {
                arg0->pos_y += 2;
                if (arg0->float_phase == 0xBF) {
                    arg0->float_phase = 0x80;
                }
            }
        }
        arg0->float_phase++;
    }
}

void zombie_pl_bite_dispatch(void *arg0) {
    s16 temp_v1;

    (*(s32 (**)())((((s32)&k_zombie_pl_bite_state_tbl) + ((*(u8 *)((s8 *)(arg0) + (5))) * 4))))();
    temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x1A8)));
    if ((temp_v1 != 0) && (((*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x50))) - 0x1F4) < temp_v1) && (((*(u8 *)((s8 *)(arg0) + (0x1E9))) & 0xF) == 1)) {
        zombie_spawn_water_splash(arg0);
    }
}

void zombie_pl_bite_neck(ZombieBiteActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern void actor_apply_grapple_offset(void *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s16, void *, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern ZombieBiteGameState g_game_state;

    ZombieBiteSVec sv;
    u8 anim[2] = { 0, 3 };
    s16 tbl[2][3] = { { 0, 200, 100 }, { -100, 100, -200 } };
    ZombieBiteActor *p250;

    p250 = arg0->attacker;

    switch (arg0->state.bytes.phase) {
    case ZOMBIE_BITE_LATCH_INIT:
        arg0->anim.word = (anim[arg0->state.bytes.sub_state] << 24) + 0xF00;
        arg0->state.bytes.phase = 1;
        arg0->yaw_offset = 0x800;
        arg0->blood_pending = 0;
        actor_turn_toward_xz(arg0, p250->pos_x, p250->pos_z, 0x800);
        if (arg0->state.bytes.sub_state & 1) {
            arg0->yaw_offset = 0;
            arg0->yaw += 0x800;
        }
        g_zombie_bite_neck_slots[0] = 0xFF;
        g_zombie_bite_neck_slots[1] = 0xFF;
        g_zombie_bite_neck_slots[2] = 0xFF;
        g_zombie_bite_neck_slots[3] = 0xFF;
        g_zombie_bite_neck_timer = 0;
        sndmgr_queue_sfx_3d(((actor_rand_u8() & 1) << 17) | 0x04000001, &arg0->pos_x);
        arg0->hit_visited.s = 0;
        arg0->grapple_flags |= 0x12;
        /* fallthrough */
    case ZOMBIE_BITE_LATCH_ANIM:
        arg0->yaw += arg0->yaw_offset;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->yaw -= arg0->yaw_offset;
        arg0->state.bytes.phase += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case ZOMBIE_BITE_CHOMP_INIT:
        arg0->anim.word = (anim[arg0->state.bytes.sub_state] + 1) << 24;
        arg0->state.bytes.phase = 3;
        /* fallthrough */
    case ZOMBIE_BITE_CHOMP_LOOP:
        if (arg0->anim.bytes.frame == 0xF) {
            u8 *p = arg0->parts;
            sv.vx = tbl[arg0->state.bytes.sub_state & 1][0];
            sv.vy = tbl[arg0->state.bytes.sub_state & 1][1];
            sv.vz = tbl[arg0->state.bytes.sub_state & 1][2];
            {
                s32 a = arg0->yaw + ((actor_rand_u8() & 0xFF) * 2);
                s32 b = ((arg0->state.bytes.sub_state & 1) << 11) - 0x100;
                esp_spawn_basic(0x17D0, a + b, p + 0xBF8, &sv);
            }
            arg0->blood_pending = 0;
        }
        arg0->yaw += arg0->yaw_offset;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->yaw -= arg0->yaw_offset;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case ZOMBIE_BITE_SHOVE_INIT:
        arg0->anim.word = ((anim[arg0->state.bytes.sub_state] + 2) << 24) + 0x700;
        arg0->state.bytes.phase = 5;
        if (arg0->blood_pending != 0) {
            u8 *p = arg0->parts;
            sv.vx = tbl[arg0->state.bytes.sub_state & 1][0];
            sv.vy = tbl[arg0->state.bytes.sub_state & 1][1];
            sv.vz = tbl[arg0->state.bytes.sub_state & 1][2];
            {
                s32 a = arg0->yaw + ((actor_rand_u8() & 0xFF) * 2);
                s32 b = ((arg0->state.bytes.sub_state & 1) << 11) - 0x100;
                esp_spawn_basic(0x17D0, a + b, p + 0xBF8, &sv);
            }
        }
        /* fallthrough */
    case ZOMBIE_BITE_SHOVE_ANIM:
        arg0->yaw += arg0->yaw_offset;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->yaw -= arg0->yaw_offset;
        arg0->state.bytes.phase += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->anim.bytes.frame >= 9 && arg0->anim.bytes.frame < 0xE) {
            s32 i = 2;
            s16 bits = arg0->hit_mask;
            bits <<= 2;
            while (bits != 0) {
                if ((bits & 0x8000) && !((arg0->hit_visited.s >> i) & 1)) {
                    ZombieBiteActor *e = g_game_state.actor_list[i];
                    if ((e->actor_type & 0x10) && e->hp >= 0) {
                        u16 f = e->status_flags;
                        if (!(f & 1) && e->invuln_flag == 0 && !(e->ai_flags & 8) && !(f & 0x2000)) {
                            e->state.word = 0x01090000;
                            e->knock_dir = ~actor_is_target_in_front(arg0, e) & 1;
                        }
                    }
                }
                i++;
                bits <<= 1;
            }
            arg0->hit_visited.u |= arg0->hit_mask;
        }
        break;
    case ZOMBIE_BITE_RELEASE:
        arg0->state.word = 0x01000000;
        g_game_state.grapple_state &= 0x7F;
        arg0->grapple_flags &= 0xED;
        arg0->flags &= ~0x1004;
        p250->flags &= ~0x1004;
        break;
    }
}

void zombie_pl_bite_noop(void) {

}
