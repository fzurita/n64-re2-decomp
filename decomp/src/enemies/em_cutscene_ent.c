/* enemies/em_cutscene_ent.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define CUTSCENE_SYS_FLAG_PAUSED    0x20000000
#define CUTSCENE_BE_FLAG_INIT       (BE_FLAG_VISIBLE | BE_FLAG_DAMAGEABLE)
#define CUTSCENE_STATUS_READY       0x4000
#define CUTSCENE_ANIM_CMD_BASE      0x700
#define CUTSCENE_ANIM_CMD_BANK1     0x01000700
#define CUTSCENE_ANIM_STEP_FLAG     0x200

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
    F5_PTR_CELL(CutsceneShadowSlot) shadow_slot;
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
typedef void (*k_cutscene_ent_main_state_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_cutscene_ent_main_state_tbl_PcFn) k_cutscene_ent_main_state_tbl[];

extern void shadow_alloc_slot(void *, u32, u32, s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);

void cutscene_ent_main(CutsceneEntWork *ent) {
    if (!(g_game_state.status_flags & CUTSCENE_SYS_FLAG_PAUSED)) {
        F5_FPTR_GET(k_cutscene_ent_main_state_tbl[ent->state.b.routine_0], k_cutscene_ent_main_state_tbl_PcFn)(ent, ent->anim_data_ptr, ent->skel_data_ptr);
    }
}

s32 cutscene_ent_init(CutsceneEntWork *ent) {
    s32 be_flg;

    ent->state.word = RE2_RTN_DAMAGE_0;
    ent->anim_seq_cmd = 0;
    skelanim_step_euler_keyframe(ent, F5_PTR(void, ent->anim_data_ptr), F5_PTR(void, ent->skel_data_ptr), 0);
    ent->invuln_flag = 0;
    ent->hit_state = 0;
    shadow_alloc_slot(&ent->shadow_slot, 0, 0, 0, &ent->pos_x);
    F5_PTR_GET(ent->shadow_slot, CutsceneShadowSlot)->active = 0;
    ent->anim_slot_idx = 0;
    ent->next_anim_bank = 0;
    ent->work_ext[0] = 0;
    ent->work_ext[1] = 0;
    ent->work_ext[2] = 0;
    ent->work_ext[3] = 0;
    ent->work_ext[4] = 0;
    ent->work_ext[5] = 0;
    ent->work_ext[6] = 0;
    ent->work_ext[7] = 0;
    be_flg = ent->be_flg | CUTSCENE_BE_FLAG_INIT;
    ent->be_flg = be_flg;
    ent->status_flags |= CUTSCENE_STATUS_READY;
    return be_flg;
}

enum CutsceneAnimStep {
    CUTSCENE_ANIM_START_BANK0_THEN_1 = 10,
    CUTSCENE_ANIM_START_BANK1_THEN_0 = 11,
    CUTSCENE_ANIM_PLAY_FIRST         = 12,
    CUTSCENE_ANIM_PLAY_FINAL         = 13
};

void cutscene_ent_play_anim(CutsceneEntWork *ent, s32 anim_data, s32 skel_data) {
    switch (ent->state.b.routine_1) {
    case CUTSCENE_ANIM_START_BANK0_THEN_1:
        ent->next_anim_bank = 1;
        ent->anim_seq_cmd = CUTSCENE_ANIM_CMD_BASE;
        ent->anim_slot_idx = 0;
        ent->state.b.routine_1 = CUTSCENE_ANIM_PLAY_FIRST;
        goto c12;
    case CUTSCENE_ANIM_START_BANK1_THEN_0:
        ent->anim_slot_idx = 1;
        ent->anim_seq_cmd = CUTSCENE_ANIM_CMD_BANK1;
        ent->next_anim_bank = 0;
        ent->state.b.routine_1 = CUTSCENE_ANIM_PLAY_FIRST;
    case CUTSCENE_ANIM_PLAY_FIRST:
    c12:
        if (skelanim_step_euler_keyframe(ent, F5_PTR(void, anim_data), F5_PTR(void, skel_data), (ent->anim_slot_idx << 16) | CUTSCENE_ANIM_STEP_FLAG) == 0) {
            break;
        }
        ent->state.b.routine_1 = CUTSCENE_ANIM_PLAY_FINAL;
        ent->anim_seq_cmd = (ent->next_anim_bank << 24) + CUTSCENE_ANIM_CMD_BASE;
    case CUTSCENE_ANIM_PLAY_FINAL:
    c13:
        if (skelanim_step_euler_keyframe(ent, F5_PTR(void, anim_data), F5_PTR(void, skel_data), (ent->anim_slot_idx << 16) | CUTSCENE_ANIM_STEP_FLAG) != 0) {
            ent->state.b.routine_0 = RE2_ROUTINE_DAMAGE;
        }
        break;
    default:
        ent->anim_slot_idx = ent->state.b.routine_1 % 2;
        ent->anim_seq_cmd = ((ent->state.b.routine_1 / 2) << 24) + CUTSCENE_ANIM_CMD_BASE;
        ent->state.b.routine_1 = CUTSCENE_ANIM_PLAY_FINAL;
        goto c13;
    }
}

void cutscene_ent_idle_noop(void) {

}

void cutscene_ent_end_noop(void) {

}
