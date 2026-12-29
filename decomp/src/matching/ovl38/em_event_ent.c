/* Merged Pure-C TU: ovl38/ovl38_mod_01 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef enum EventEntSubStep {
    EVENT_ENT_STEP_INIT = 0,
    EVENT_ENT_STEP_RUN  = 1
} EventEntSubStep;

typedef struct {
    u8 pad[0x19A60];
    u32 status_flags;
} GameStatePauseView;

extern GameStatePauseView g_game_state;
extern void (*k_event_ent_main_state_tbl[])();

extern s32 shadow_alloc_slot();
extern s32 skelanim_step_euler_keyframe();

void event_ent_main(void *arg0) {
    if (!(g_game_state.status_flags & 0x20000000)) {
        k_event_ent_main_state_tbl[(*(u8 *)((s8 *)(arg0) + (4)))](arg0);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x03000000;
            (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        }
    }
}

s32 event_ent_init(s32 arg0) {
    s32 temp_v0;

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x02000000;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
    skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0);
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 0;
    shadow_alloc_slot(arg0 + 0x208, 0, 0, 0,  (arg0 + 0x28));
    (*(s8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (0xE))) = 0;
    temp_v0 = (*(s32 *)(arg0)) | 0xA;
    (*(s32 *)(arg0)) = temp_v0;
    (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) | 0x4000);
    return temp_v0;
}

void event_ent_animate_parts(void *arg0) {
    u8 temp_v1;
    void *temp_a0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    switch (temp_v1) {                              
    case EVENT_ENT_STEP_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
        (*(u8 *)((s8 *)(arg0) + (5))) = (u8) ((*(u8 *)((s8 *)(arg0) + (5))) + 1);
        
    case EVENT_ENT_STEP_RUN:
        temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) < 0xAU) {
            (*(s32 *)((s8 *)(temp_a0) + (0x198))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x198))) + 0xB);
        }
        if ((u32) ((*(u8 *)((s8 *)(arg0) + (0x1E9))) - 0xA) < 0xDU) {
            (*(s32 *)((s8 *)(temp_a0) + (0x198))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x198))) + 0xC);
        }
        if ((u32) ((*(u8 *)((s8 *)(arg0) + (0x1E9))) - 0x17) < 7U) {
            (*(s32 *)((s8 *)(temp_a0) + (0x198))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x198))) + 0xB);
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0x28) {
            (*(s32 *)((s8 *)(temp_a0) + (0x310))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x310))) - 0xC);
        }
        if ((u32) ((*(u8 *)((s8 *)(arg0) + (0x1E9))) - 0x29) < 7U) {
            (*(s32 *)((s8 *)(temp_a0) + (0x310))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x310))) - 0xD);
        }
        if ((u32) ((*(u8 *)((s8 *)(arg0) + (0x1E9))) - 0x2F) < 7U) {
            (*(s32 *)((s8 *)(temp_a0) + (0x600))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x600))) + 0xC);
            (*(s32 *)((s8 *)(temp_a0) + (0x8F0))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x8F0))) + 0xC);
            (*(s32 *)((s8 *)(temp_a0) + (0xBE0))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0xBE0))) + 0xC);
            (*(s32 *)((s8 *)(temp_a0) + (0xED0))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0xED0))) + 0xC);
        }
        if ((u32) ((*(u8 *)((s8 *)(arg0) + (0x1E9))) - 0x36) < 6U) {
            (*(s32 *)((s8 *)(temp_a0) + (0x600))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x600))) + 0xB);
            (*(s32 *)((s8 *)(temp_a0) + (0x8F0))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0x8F0))) + 0xB);
            (*(s32 *)((s8 *)(temp_a0) + (0xBE0))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0xBE0))) + 0xB);
            (*(s32 *)((s8 *)(temp_a0) + (0xED0))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0xED0))) + 0xB);
        }
        if (skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x02000000;
        }
        return;
    }
}

void event_ent_idle_noop(void) {

}

void event_ent_reset_pose(void *arg0) {
    u8 temp_v1;
    void *temp_v1_2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    switch (temp_v1) {                              
    case EVENT_ENT_STEP_INIT:
        temp_v1_2 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3B0000;
        (*(s32 *)((s8 *)(temp_v1_2) + (0x198))) = 0x5E;
        (*(s32 *)((s8 *)(temp_v1_2) + (0x310))) = -0x67;
        (*(s32 *)((s8 *)(temp_v1_2) + (0x600))) = 0x70;
        (*(s32 *)((s8 *)(temp_v1_2) + (0x8F0))) = 0x70;
        (*(s32 *)((s8 *)(temp_v1_2) + (0xBE0))) = 0x70;
        (*(s32 *)((s8 *)(temp_v1_2) + (0xED0))) = 0x70;
        (*(u8 *)((s8 *)(arg0) + (5))) = (u8) ((*(u8 *)((s8 *)(arg0) + (5))) + 1);
        
    case EVENT_ENT_STEP_RUN:
        if (skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x02000000;
        }
        return;
    }
}
