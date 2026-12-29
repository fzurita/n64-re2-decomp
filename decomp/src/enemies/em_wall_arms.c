/* enemies/em_wall_arms.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_enums.h"

typedef enum WallArmsMoveState {
    WALL_ARMS_MOVE_WAIT = 0,
    WALL_ARMS_MOVE_PLAY = 1,
    WALL_ARMS_MOVE_DONE = 2
} WallArmsMoveState;

typedef struct {
    u8 pad_00[0x38];
    u8 joint_0[0x178];
    u8 joint_1[0x178];
    u8 joint_2[0x178];
} WallArmsParts;

typedef struct {
    s32 flags;
    union {
        s32 packed;
        struct {
            u8 routine;
            u8 sub_state;
            u8 routine_2;
            u8 routine_3;
        } r;
    } state;
    u8 pad_08[0x20];
    s32 pos[3];
    u8 pad_34[0x170];
    s32 anim_ptr;
    u8 pad_1A8[0x40];
    s32 anim_frame;
    u8 pad_1EC[0x1C];
    u8 shadow_slot[0x10];
    s32 model_ptr;
    u8 pad_21C[0x18];
    WallArmsParts *parts_ptr;
    u8 pad_238[0x37];
    u8 draw_flags;
    s16 trigger_active;
} WallArmsWork;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR;

extern s32 shadow_alloc_slot();
extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
void wall_arms_init(WallArmsWork *arg0, s32 arg1, s32 arg2);
void wall_arms_move(WallArmsWork *arg0, s32 arg1, s32 arg2);
void wall_arms_spawn_effects(WallArmsWork *arg0);

void wall_arms_update(WallArmsWork *arg0) {
    u8 temp_v1;

    temp_v1 = arg0->state.r.routine;
    switch (temp_v1) {
    case RE2_ROUTINE_INIT:
        wall_arms_init(arg0, arg0->anim_ptr, arg0->model_ptr);
        break;
    case RE2_ROUTINE_MOVE:
        wall_arms_move(arg0, arg0->anim_ptr, arg0->model_ptr);
        break;
    }
}

void wall_arms_init(WallArmsWork *arg0, s32 arg1, s32 arg2) {
    arg0->state.packed = 0x01000000;
    skelanim_step_euler_keyframe((void *)arg0, arg1, arg2, 0x1000);
    arg0->draw_flags = 0x80;
    arg0->flags |= 0x44A;
    shadow_alloc_slot(arg0->shadow_slot, 0, 0, 0, arg0->pos);
    wall_arms_spawn_effects(arg0);
}

void wall_arms_move(WallArmsWork *arg0, s32 arg1, s32 arg2) {
    switch (arg0->state.r.sub_state) {
    case WALL_ARMS_MOVE_WAIT:
        if (arg0->trigger_active == 0) {
            break;
        }
        arg0->state.r.sub_state = 1;
        arg0->anim_frame = 0;
    case WALL_ARMS_MOVE_PLAY:
        arg0->state.r.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case WALL_ARMS_MOVE_DONE:
        break;
    }
}

void wall_arms_spawn_effects(WallArmsWork *arg0) {
    SVECTOR vec;
    WallArmsParts *base = arg0->parts_ptr;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    esp_spawn_basic(0x05011600, 0, base->joint_0, &vec);
    vec.y = 500;
    vec.x = 0;
    vec.z = 0;
    vec.x = 0;
    vec.y = 200;
    vec.z = 0;
    esp_spawn_basic(0x05011600, 0, base->joint_1, &vec);
    vec.x = 0;
    vec.y = 0;
    vec.z = -100;
    esp_spawn_basic(0x05011200, 0, base->joint_2, &vec);
}
