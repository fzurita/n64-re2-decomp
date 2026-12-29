/* Merged Pure-C TU: ovl37/ovl37_mod_01 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A60];
    u32 unk19A60;
} S_800c76b0;
typedef struct {
    u8 pad0[4];
    s8 f4;
    u8 f5;
    u8 pad1[0x1E8 - 6];
    s32 f1E8;
    u8 pad2[0x2B4 - 0x1EC];
    s32 f2B4;
    s32 f2B8;
} Work37;

extern S_800c76b0 g_game_state;
extern void (*k_cutscene_ent_main_state_tbl[])(void *, s32, s32);

extern s32 shadow_alloc_slot();
extern s32 skelanim_step_euler_keyframe();

void cutscene_ent_main(void *arg0) {
    if (!(g_game_state.unk19A60 & 0x20000000)) {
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

void cutscene_ent_play_anim(Work37 *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f5) {
    case 10:
        arg0->f2B8 = 1;
        arg0->f1E8 = 0x700;
        arg0->f2B4 = 0;
        arg0->f5 = 12;
        goto c12;
    case 11:
        arg0->f2B4 = 1;
        arg0->f1E8 = 0x01000700;
        arg0->f2B8 = 0;
        arg0->f5 = 12;
    case 12:
    c12:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (arg0->f2B4 << 16) | 0x200) == 0) {
            break;
        }
        arg0->f5 = 13;
        arg0->f1E8 = (arg0->f2B8 << 24) + 0x700;
    case 13:
    c13:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (arg0->f2B4 << 16) | 0x200) != 0) {
            arg0->f4 = 2;
        }
        break;
    default:
        arg0->f2B4 = arg0->f5 % 2;
        arg0->f1E8 = ((arg0->f5 / 2) << 24) + 0x700;
        arg0->f5 = 13;
        goto c13;
    }
}

void cutscene_ent_idle_noop(void) {

}

void cutscene_ent_end_noop(void) {

}
