/* enemies/em_event_ent.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef enum EventEntSubStep {
    EVENT_ENT_STEP_INIT = 0,
    EVENT_ENT_STEP_RUN  = 1
} EventEntSubStep;

typedef struct {
    u8 pad[0x19A60];
    u32 status_flags;
} GameStatePauseView;

typedef struct {
    u8 pad_00[0xE];
    s8 alpha_flag;
} EventEntShadow;

typedef struct {
    u8 pad_00[0x20];
    s32 local_pos_y;
    u8 pad_24[0x154];
} EventEntPart;

typedef struct {
    s32 flags;
    union {
        s32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 pad;
        } bytes;
    } state;
    u8 pad_08[0x20];
    s32 pos_x;
    u8 pad_2C[0x178];
    s32 anim_hdr;
    u8 pad_1A8[2];
    u16 attr_flags;
    u8 pad_1AC[0x3C];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            u8 flags;
            u8 step;
        } bytes;
    } anim;
    u8 pad_1EC[0x1C];
    EventEntShadow *shadow;
    u8 pad_20C[0xC];
    s32 anim_data;
    u8 pad_21C[0x18];
    EventEntPart *parts;
    u8 pad_238[0x25];
    s8 shadow_mode;
    u8 pad_25E[0x12];
    s16 trigger_flag;
    u8 pad_272[0x12];
    s32 col_layer_mask;
} EventEntActor;

extern GameStatePauseView g_game_state;
extern void (*k_event_ent_main_state_tbl[])();

extern s32 shadow_alloc_slot();
extern s32 skelanim_step_euler_keyframe();

void event_ent_main(EventEntActor *actor) {
    if (!(g_game_state.status_flags & 0x20000000)) {
        k_event_ent_main_state_tbl[actor->state.bytes.main](actor);
        if (actor->trigger_flag == 1) {
            actor->state.word = 0x03000000;
            actor->trigger_flag = 0;
        }
    }
}

s32 event_ent_init(EventEntActor *actor) {
    s32 flags;

    actor->state.word = 0x02000000;
    actor->anim.word = 0;
    skelanim_step_euler_keyframe(actor, actor->anim_hdr, actor->anim_data, 0);
    actor->shadow_mode = 0;
    actor->col_layer_mask = 0;
    shadow_alloc_slot(&actor->shadow, 0, 0, 0, &actor->pos_x);
    actor->shadow->alpha_flag = 0;
    flags = actor->flags | 0xA;
    actor->flags = flags;
    actor->attr_flags |= 0x4000;
    return flags;
}

void event_ent_animate_parts(EventEntActor *actor) {
    u8 sub_state;
    EventEntPart *parts;

    sub_state = actor->state.bytes.sub;
    switch (sub_state) {
    case EVENT_ENT_STEP_INIT:
        actor->anim.word = 0;
        actor->state.bytes.sub++;

    case EVENT_ENT_STEP_RUN:
        parts = actor->parts;
        if (actor->anim.bytes.frame < 0xAU) {
            parts[1].local_pos_y += 0xB;
        }
        if ((u32)(actor->anim.bytes.frame - 0xA) < 0xDU) {
            parts[1].local_pos_y += 0xC;
        }
        if ((u32)(actor->anim.bytes.frame - 0x17) < 7U) {
            parts[1].local_pos_y += 0xB;
        }
        if (actor->anim.bytes.frame == 0x28) {
            parts[2].local_pos_y -= 0xC;
        }
        if ((u32)(actor->anim.bytes.frame - 0x29) < 7U) {
            parts[2].local_pos_y -= 0xD;
        }
        if ((u32)(actor->anim.bytes.frame - 0x2F) < 7U) {
            parts[4].local_pos_y += 0xC;
            parts[6].local_pos_y += 0xC;
            parts[8].local_pos_y += 0xC;
            parts[10].local_pos_y += 0xC;
        }
        if ((u32)(actor->anim.bytes.frame - 0x36) < 6U) {
            parts[4].local_pos_y += 0xB;
            parts[6].local_pos_y += 0xB;
            parts[8].local_pos_y += 0xB;
            parts[10].local_pos_y += 0xB;
        }
        if (skelanim_step_euler_keyframe(actor, actor->anim_hdr, actor->anim_data, 0) != 0) {
            actor->state.word = 0x02000000;
        }
        return;
    }
}

void event_ent_idle_noop(void) {

}

void event_ent_reset_pose(EventEntActor *actor) {
    u8 sub_state;
    EventEntPart *parts;

    sub_state = actor->state.bytes.sub;
    switch (sub_state) {
    case EVENT_ENT_STEP_INIT:
        parts = actor->parts;
        actor->anim.word = 0x3B0000;
        parts[1].local_pos_y = 0x5E;
        parts[2].local_pos_y = -0x67;
        parts[4].local_pos_y = 0x70;
        parts[6].local_pos_y = 0x70;
        parts[8].local_pos_y = 0x70;
        parts[10].local_pos_y = 0x70;
        actor->state.bytes.sub++;

    case EVENT_ENT_STEP_RUN:
        if (skelanim_step_euler_keyframe(actor, actor->anim_hdr, actor->anim_data, 0) != 0) {
            actor->state.word = 0x02000000;
        }
        return;
    }
}
