/* enemies/em_event_ent.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define GS_STATUS_EVENT_PAUSED      0x20000000
#define EVENT_ENT_RTN_IDLE          RE2_RTN_DAMAGE_0
#define EVENT_ENT_RTN_RESET         RE2_RTN_DEAD_0
#define EVENT_ENT_INIT_FLAGS        (BE_FLAG_VISIBLE | BE_FLAG_DAMAGEABLE)
#define EVENT_ENT_ATTR_ACTIVE       0x4000
#define EVENT_ENT_FRAME_P1_A_END    0x0AU
#define EVENT_ENT_FRAME_P1_B_START  0x0A
#define EVENT_ENT_FRAME_P1_B_LEN    0x0DU
#define EVENT_ENT_FRAME_P1_C_START  0x17
#define EVENT_ENT_FRAME_P1_C_LEN    7U
#define EVENT_ENT_FRAME_P2_START    0x28
#define EVENT_ENT_FRAME_P2_B_START  0x29
#define EVENT_ENT_FRAME_P2_B_LEN    7U
#define EVENT_ENT_FRAME_P4_A_START  0x2F
#define EVENT_ENT_FRAME_P4_A_LEN    7U
#define EVENT_ENT_FRAME_P4_B_START  0x36
#define EVENT_ENT_FRAME_P4_B_LEN    6U
#define EVENT_ENT_PART_DY_SLOW      11
#define EVENT_ENT_PART_DY_MED       12
#define EVENT_ENT_PART_DY_FAST      13
#define EVENT_ENT_RESET_ANIM_WORD   0x003B0000
#define EVENT_ENT_RESET_P1_Y        0x5E
#define EVENT_ENT_RESET_P2_Y        (-0x67)
#define EVENT_ENT_RESET_P4_Y        0x70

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
    F5_PTR_CELL(EventEntShadow) shadow;
    u8 pad_20C[0xC];
    s32 anim_data;
    u8 pad_21C[0x18];
    F5_PTR_CELL(EventEntPart) parts;
    u8 pad_238[0x25];
    s8 shadow_mode;
    u8 pad_25E[0x12];
    s16 trigger_flag;
    u8 pad_272[0x12];
    s32 col_layer_mask;
} EventEntActor;

extern GameStatePauseView g_game_state;
typedef void (*k_event_ent_main_state_tbl_PcFn)();
extern F5_FPTR_CELL(k_event_ent_main_state_tbl_PcFn) k_event_ent_main_state_tbl[];

extern void shadow_alloc_slot(void *, u32, u32, s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);

void event_ent_main(EventEntActor *actor) {
    if (!(g_game_state.status_flags & GS_STATUS_EVENT_PAUSED)) {
        F5_FPTR_GET(k_event_ent_main_state_tbl[actor->state.bytes.main], k_event_ent_main_state_tbl_PcFn)(actor);
        if (actor->trigger_flag == 1) {
            actor->state.word = EVENT_ENT_RTN_RESET;
            actor->trigger_flag = 0;
        }
    }
}

s32 event_ent_init(EventEntActor *actor) {
    s32 flags;

    actor->state.word = EVENT_ENT_RTN_IDLE;
    actor->anim.word = 0;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->anim_hdr), F5_PTR(void, actor->anim_data), 0);
    actor->shadow_mode = 0;
    actor->col_layer_mask = 0;
    shadow_alloc_slot(&actor->shadow, 0, 0, 0, &actor->pos_x);
    F5_PTR_GET(actor->shadow, EventEntShadow)->alpha_flag = 0;
    flags = actor->flags | EVENT_ENT_INIT_FLAGS;
    actor->flags = flags;
    actor->attr_flags |= EVENT_ENT_ATTR_ACTIVE;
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
        parts = F5_PTR_GET(actor->parts, EventEntPart);
        if (actor->anim.bytes.frame < EVENT_ENT_FRAME_P1_A_END) {
            parts[1].local_pos_y += EVENT_ENT_PART_DY_SLOW;
        }
        if ((u32)(actor->anim.bytes.frame - EVENT_ENT_FRAME_P1_B_START) < EVENT_ENT_FRAME_P1_B_LEN) {
            parts[1].local_pos_y += EVENT_ENT_PART_DY_MED;
        }
        if ((u32)(actor->anim.bytes.frame - EVENT_ENT_FRAME_P1_C_START) < EVENT_ENT_FRAME_P1_C_LEN) {
            parts[1].local_pos_y += EVENT_ENT_PART_DY_SLOW;
        }
        if (actor->anim.bytes.frame == EVENT_ENT_FRAME_P2_START) {
            parts[2].local_pos_y -= EVENT_ENT_PART_DY_MED;
        }
        if ((u32)(actor->anim.bytes.frame - EVENT_ENT_FRAME_P2_B_START) < EVENT_ENT_FRAME_P2_B_LEN) {
            parts[2].local_pos_y -= EVENT_ENT_PART_DY_FAST;
        }
        if ((u32)(actor->anim.bytes.frame - EVENT_ENT_FRAME_P4_A_START) < EVENT_ENT_FRAME_P4_A_LEN) {
            parts[4].local_pos_y += EVENT_ENT_PART_DY_MED;
            parts[6].local_pos_y += EVENT_ENT_PART_DY_MED;
            parts[8].local_pos_y += EVENT_ENT_PART_DY_MED;
            parts[10].local_pos_y += EVENT_ENT_PART_DY_MED;
        }
        if ((u32)(actor->anim.bytes.frame - EVENT_ENT_FRAME_P4_B_START) < EVENT_ENT_FRAME_P4_B_LEN) {
            parts[4].local_pos_y += EVENT_ENT_PART_DY_SLOW;
            parts[6].local_pos_y += EVENT_ENT_PART_DY_SLOW;
            parts[8].local_pos_y += EVENT_ENT_PART_DY_SLOW;
            parts[10].local_pos_y += EVENT_ENT_PART_DY_SLOW;
        }
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->anim_hdr), F5_PTR(void, actor->anim_data), 0) != 0) {
            actor->state.word = EVENT_ENT_RTN_IDLE;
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
        parts = F5_PTR_GET(actor->parts, EventEntPart);
        actor->anim.word = EVENT_ENT_RESET_ANIM_WORD;
        parts[1].local_pos_y = EVENT_ENT_RESET_P1_Y;
        parts[2].local_pos_y = EVENT_ENT_RESET_P2_Y;
        parts[4].local_pos_y = EVENT_ENT_RESET_P4_Y;
        parts[6].local_pos_y = EVENT_ENT_RESET_P4_Y;
        parts[8].local_pos_y = EVENT_ENT_RESET_P4_Y;
        parts[10].local_pos_y = EVENT_ENT_RESET_P4_Y;
        actor->state.bytes.sub++;

    case EVENT_ENT_STEP_RUN:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->anim_hdr), F5_PTR(void, actor->anim_data), 0) != 0) {
            actor->state.word = EVENT_ENT_RTN_IDLE;
        }
        return;
    }
}
