/* Merged Pure-C TU: ovl24/ovl24_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[0x1E2];
    s32 f1E8;
    u8 pad1EC[0x84];
    s16 f270;
} Obj_ovl24_80161db0;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x234];
    u8 *f234;
} Obj_ovl24_80161e1c;

extern s32 shadow_alloc_slot();
extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
void wall_arms_init(s32 arg0, s32 arg1, s32 arg2);
void wall_arms_move(Obj_ovl24_80161db0 *arg0, s32 arg1, s32 arg2);
void wall_arms_spawn_effects(Obj_ovl24_80161e1c *arg0);

void wall_arms_update(s32 arg0) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (4)));
    switch (temp_v1) {                              
    case 0:
        wall_arms_init(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))));
        break;
    case 1:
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

void wall_arms_move(Obj_ovl24_80161db0 *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->f5) {
    case 0:
        if (arg0->f270 == 0) {
            break;
        }
        arg0->f5 = 1;
        arg0->f1E8 = 0;
    case 1:
        arg0->f5 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case 2:
        break;
    }
}

void wall_arms_spawn_effects(Obj_ovl24_80161e1c *arg0) {
    SVECTOR vec;
    u8 *base = arg0->f234;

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
