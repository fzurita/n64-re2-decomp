/* enemies/em_cutscene_ent.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A60];
    u32 status_flags;
} CutsceneGameState;
typedef struct {
    u8 pad0[0xE];
    s8 active;
} CutsceneShadowSlot;
typedef struct {
    u32 be_flg;
    union {
        s32 word;
        struct {
            u8 routine_0;
            u8 routine_1;
            u8 step;
            u8 flag;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x178];
    s32 anim_data_ptr;
    u8 pad1A8[2];
    u16 status_flags;
    u8 pad1AC[0x3C];
    s32 anim_seq_cmd;
    u8 pad1EC[0x1C];
    CutsceneShadowSlot *shadow_slot;
    u8 pad20C[0xC];
    s32 skel_data_ptr;
    u8 pad21C[0x41];
    s8 invuln_flag;
    u8 pad25E[0x26];
    s32 hit_state;
    u8 pad288[0x2C];
    s32 anim_slot_idx;
    s32 next_anim_bank;
    s32 work_ext[8];
} CutsceneEntWork;

extern CutsceneGameState g_game_state;
extern void (*k_cutscene_ent_main_state_tbl[])(void *, s32, s32);

extern s32 shadow_alloc_slot();
extern s32 skelanim_step_euler_keyframe();

void cutscene_ent_main(CutsceneEntWork *arg0) {
    if (!(g_game_state.status_flags & 0x20000000)) {
        k_cutscene_ent_main_state_tbl[arg0->state.b.routine_0](arg0, arg0->anim_data_ptr, arg0->skel_data_ptr);
    }
}

s32 cutscene_ent_init(CutsceneEntWork *arg0) {
    s32 temp_v0;

    arg0->state.word = 0x02000000;
    arg0->anim_seq_cmd = 0;
    skelanim_step_euler_keyframe(arg0, arg0->anim_data_ptr, arg0->skel_data_ptr, 0);
    arg0->invuln_flag = 0;
    arg0->hit_state = 0;
    shadow_alloc_slot(&arg0->shadow_slot, 0, 0, 0, &arg0->pos_x);
    arg0->shadow_slot->active = 0;
    arg0->anim_slot_idx = 0;
    arg0->next_anim_bank = 0;
    arg0->work_ext[0] = 0;
    arg0->work_ext[1] = 0;
    arg0->work_ext[2] = 0;
    arg0->work_ext[3] = 0;
    arg0->work_ext[4] = 0;
    arg0->work_ext[5] = 0;
    arg0->work_ext[6] = 0;
    arg0->work_ext[7] = 0;
    temp_v0 = arg0->be_flg | 0xA;
    arg0->be_flg = temp_v0;
    arg0->status_flags |= 0x4000;
    return temp_v0;
}

enum CutsceneAnimStep {
    CUTSCENE_ANIM_START_BANK0_THEN_1 = 10,
    CUTSCENE_ANIM_START_BANK1_THEN_0 = 11,
    CUTSCENE_ANIM_PLAY_FIRST         = 12,
    CUTSCENE_ANIM_PLAY_FINAL         = 13
};

void cutscene_ent_play_anim(CutsceneEntWork *arg0, s32 arg1, s32 arg2) {
    switch (arg0->state.b.routine_1) {
    case CUTSCENE_ANIM_START_BANK0_THEN_1:
        arg0->next_anim_bank = 1;
        arg0->anim_seq_cmd = 0x700;
        arg0->anim_slot_idx = 0;
        arg0->state.b.routine_1 = 12;
        goto c12;
    case CUTSCENE_ANIM_START_BANK1_THEN_0:
        arg0->anim_slot_idx = 1;
        arg0->anim_seq_cmd = 0x01000700;
        arg0->next_anim_bank = 0;
        arg0->state.b.routine_1 = 12;
    case CUTSCENE_ANIM_PLAY_FIRST:
    c12:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (arg0->anim_slot_idx << 16) | 0x200) == 0) {
            break;
        }
        arg0->state.b.routine_1 = 13;
        arg0->anim_seq_cmd = (arg0->next_anim_bank << 24) + 0x700;
    case CUTSCENE_ANIM_PLAY_FINAL:
    c13:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (arg0->anim_slot_idx << 16) | 0x200) != 0) {
            arg0->state.b.routine_0 = 2;
        }
        break;
    default:
        arg0->anim_slot_idx = arg0->state.b.routine_1 % 2;
        arg0->anim_seq_cmd = ((arg0->state.b.routine_1 / 2) << 24) + 0x700;
        arg0->state.b.routine_1 = 13;
        goto c13;
    }
}

void cutscene_ent_idle_noop(void) {

}

void cutscene_ent_end_noop(void) {

}
