/* enemies/em_wall_arms.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define WALL_ARMS_DRAW_VISIBLE   0x80
#define WALL_ARMS_BE_FLAGS_INIT  0x44A
#define WALL_ARMS_ESP_JOINT_A    0x05011600
#define WALL_ARMS_ESP_JOINT_B    0x05011200
#define WALL_ARMS_FX_Y_TMP       500
#define WALL_ARMS_FX_JOINT1_Y    200
#define WALL_ARMS_FX_JOINT2_Z    (-100)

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
    RE2_PTR_CELL(WallArmsParts) parts_ptr;
    u8 pad_238[0x37];
    u8 draw_flags;
    s16 trigger_active;
} WallArmsWork;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR;

extern void shadow_alloc_slot(void *, u32, u32, s32, void *);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
void wall_arms_init(WallArmsWork *work, s32 anim_ptr, s32 model_ptr);
void wall_arms_move(WallArmsWork *work, s32 anim_ptr, s32 model_ptr);
void wall_arms_spawn_effects(WallArmsWork *work);

void wall_arms_update(WallArmsWork *work) {
    u8 routine;

    routine = work->state.r.routine;
    switch (routine) {
    case RE2_ROUTINE_INIT:
        wall_arms_init(work, work->anim_ptr, work->model_ptr);
        break;
    case RE2_ROUTINE_MOVE:
        wall_arms_move(work, work->anim_ptr, work->model_ptr);
        break;
    }
}

void wall_arms_init(WallArmsWork *work, s32 anim_ptr, s32 model_ptr) {
    work->state.packed = RE2_RTN_MOVE_0;
    skelanim_step_euler_keyframe((void *)work, RE2_PTR(void, anim_ptr), RE2_PTR(void, model_ptr), FX_ONE);
    work->draw_flags = WALL_ARMS_DRAW_VISIBLE;
    work->flags |= WALL_ARMS_BE_FLAGS_INIT;
    shadow_alloc_slot(work->shadow_slot, 0, 0, 0, work->pos);
    wall_arms_spawn_effects(work);
}

void wall_arms_move(WallArmsWork *work, s32 anim_ptr, s32 model_ptr) {
    switch (work->state.r.sub_state) {
    case WALL_ARMS_MOVE_WAIT:
        if (work->trigger_active == 0) {
            break;
        }
        work->state.r.sub_state = WALL_ARMS_MOVE_PLAY;
        work->anim_frame = 0;
    case WALL_ARMS_MOVE_PLAY:
        work->state.r.sub_state += skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_ptr), RE2_PTR(void, model_ptr), FX_ONE);
        break;
    case WALL_ARMS_MOVE_DONE:
        break;
    }
}

void wall_arms_spawn_effects(WallArmsWork *work) {
    SVECTOR vec;
    WallArmsParts *base = RE2_PTR_GET(work->parts_ptr, WallArmsParts);

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    esp_spawn_basic(WALL_ARMS_ESP_JOINT_A, 0, base->joint_0, &vec);
    vec.y = WALL_ARMS_FX_Y_TMP;
    vec.x = 0;
    vec.z = 0;
    vec.x = 0;
    vec.y = WALL_ARMS_FX_JOINT1_Y;
    vec.z = 0;
    esp_spawn_basic(WALL_ARMS_ESP_JOINT_A, 0, base->joint_1, &vec);
    vec.x = 0;
    vec.y = 0;
    vec.z = WALL_ARMS_FX_JOINT2_Z;
    esp_spawn_basic(WALL_ARMS_ESP_JOINT_B, 0, base->joint_2, &vec);
}
