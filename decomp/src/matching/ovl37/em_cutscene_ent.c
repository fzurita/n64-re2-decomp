/* Merged Pure-C TU: ovl37/ovl37_mod_01 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A60];
    u32 status_flags;
} CutsceneGameState;
typedef struct {
    u8 pad0[4];
    s8 routine_0;
    u8 routine_1;
    u8 pad1[0x1E8 - 6];
    s32 anim_seq_cmd;
    u8 pad2[0x2B4 - 0x1EC];
    s32 anim_slot_idx;
    s32 next_anim_bank;
} CutsceneEntWork;

extern CutsceneGameState g_game_state;
extern void (*k_cutscene_ent_main_state_tbl[])(void *, s32, s32);

extern s32 shadow_alloc_slot();
extern s32 skelanim_step_euler_keyframe();

void cutscene_ent_main(void *arg0) {
    if (!(g_game_state.status_flags & 0x20000000)) {
        k_cutscene_ent_main_state_tbl[(*(u8 *)((s8 *)(arg0) + (4)))](arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))));
    }
}

s32 cutscene_ent_init(s32 arg0) {
    s32 temp_v0;

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x02000000;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
    skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0);
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 0;
    shadow_alloc_slot(arg0 + 0x208, 0, 0, 0,  (arg0 + 0x28));
    (*(s8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (0xE))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2B4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2B8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2BC))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C0))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2CC))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2D0))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2D4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2D8))) = 0;
    temp_v0 = (*(s32 *)(arg0)) | 0xA;
    (*(s32 *)(arg0)) = temp_v0;
    (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) | 0x4000);
    return temp_v0;
}

enum CutsceneAnimStep {
    CUTSCENE_ANIM_START_BANK0_THEN_1 = 10,
    CUTSCENE_ANIM_START_BANK1_THEN_0 = 11,
    CUTSCENE_ANIM_PLAY_FIRST         = 12,
    CUTSCENE_ANIM_PLAY_FINAL         = 13
};

void cutscene_ent_play_anim(CutsceneEntWork *arg0, s32 arg1, s32 arg2) {
    switch (arg0->routine_1) {
    case CUTSCENE_ANIM_START_BANK0_THEN_1:
        arg0->next_anim_bank = 1;
        arg0->anim_seq_cmd = 0x700;
        arg0->anim_slot_idx = 0;
        arg0->routine_1 = 12;
        goto c12;
    case CUTSCENE_ANIM_START_BANK1_THEN_0:
        arg0->anim_slot_idx = 1;
        arg0->anim_seq_cmd = 0x01000700;
        arg0->next_anim_bank = 0;
        arg0->routine_1 = 12;
    case CUTSCENE_ANIM_PLAY_FIRST:
    c12:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (arg0->anim_slot_idx << 16) | 0x200) == 0) {
            break;
        }
        arg0->routine_1 = 13;
        arg0->anim_seq_cmd = (arg0->next_anim_bank << 24) + 0x700;
    case CUTSCENE_ANIM_PLAY_FINAL:
    c13:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (arg0->anim_slot_idx << 16) | 0x200) != 0) {
            arg0->routine_0 = 2;
        }
        break;
    default:
        arg0->anim_slot_idx = arg0->routine_1 % 2;
        arg0->anim_seq_cmd = ((arg0->routine_1 / 2) << 24) + 0x700;
        arg0->routine_1 = 13;
        goto c13;
    }
}

void cutscene_ent_idle_noop(void) {

}

void cutscene_ent_end_noop(void) {

}
