/* Merged Pure-C TU: ovl24/ovl24_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_enums.h"

typedef enum WallArmsMoveState {
    WALL_ARMS_MOVE_WAIT = 0,
    WALL_ARMS_MOVE_PLAY = 1,
    WALL_ARMS_MOVE_DONE = 2
} WallArmsMoveState;

typedef struct {
    u8 pad0[5];
    u8 sub_state;
    u8 pad6[0x1E2];
    s32 anim_frame;
    u8 pad1EC[0x84];
    s16 trigger_active;
} WallArmsMoveWork;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x234];
    u8 *parts_ptr;
} WallArmsPartsWork;

extern s32 shadow_alloc_slot();
extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
void wall_arms_init(s32 arg0, s32 arg1, s32 arg2);
void wall_arms_move(WallArmsMoveWork *arg0, s32 arg1, s32 arg2);
void wall_arms_spawn_effects(WallArmsPartsWork *arg0);

void wall_arms_update(s32 arg0) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (4)));
    switch (temp_v1) {                              
    case RE2_ROUTINE_INIT:
        wall_arms_init(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))));
        break;
    case RE2_ROUTINE_MOVE:
        wall_arms_move(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))));
        break;
    }
}

void wall_arms_init(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x44A);
    shadow_alloc_slot(arg0 + 0x208, 0, 0, 0,  (arg0 + 0x28));
    wall_arms_spawn_effects(arg0);
}

void wall_arms_move(WallArmsMoveWork *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->sub_state) {
    case WALL_ARMS_MOVE_WAIT:
        if (arg0->trigger_active == 0) {
            break;
        }
        arg0->sub_state = 1;
        arg0->anim_frame = 0;
    case WALL_ARMS_MOVE_PLAY:
        arg0->sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case WALL_ARMS_MOVE_DONE:
        break;
    }
}

void wall_arms_spawn_effects(WallArmsPartsWork *arg0) {
    SVECTOR vec;
    u8 *base = arg0->parts_ptr;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    esp_spawn_basic(0x05011600, 0, base + 0x38, &vec);
    vec.y = 500;
    vec.x = 0;
    vec.z = 0;
    vec.x = 0;
    vec.y = 200;
    vec.z = 0;
    esp_spawn_basic(0x05011600, 0, base + 0x1B0, &vec);
    vec.x = 0;
    vec.y = 0;
    vec.z = -100;
    esp_spawn_basic(0x05011200, 0, base + 0x328, &vec);
}
