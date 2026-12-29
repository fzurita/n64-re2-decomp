#include "common.h"
#include "re2_constants.h"

#define ZOMBIE_ARM_BASE_PART_IDX        9
#define ZOMBIE_ARM_PARTS_PER_SIDE       3
#define ZOMBIE_ARM_DISSOLVE_RATE        0x30
#define ZOMBIE_ARM_DISSOLVE_COLOR       0x00101020
#define ZOMBIE_ARM_PART0_ATTACH_FLAGS   0x9280
#define ZOMBIE_ARM_SUBPART_ATTACH_FLAGS 0x9200
#define ZOMBIE_ARM_FLAG_ATTACHED        0x80
#define ZOMBIE_PART_WORLD_MTX_OFS       0x38
#define ZOMBIE_ARM_ANCHOR_Y_OFS         0xC8
#define ZOMBIE_ARM_WRIGGLE_FRAMES       0x3C
#define ZOMBIE_ARM_ATTACH_SFX_ID        9
#define ZOMBIE_ARM_MAX_ATTACH_DIST      0x320
#define ZOMBIE_ARM_BLOOD_ESP_ID         0xC18
#define ZOMBIE_ARM_BLOOD_Y_OFS          0x1F4
#define ZOMBIE_ARM_BLOOD_Z_HALF         0xFA
#define ZOMBIE_ARM_DETACH_FLAGS         0x1062
#define ZOMBIE_ARM_FLY_PITCH_MAG        0x14
#define ZOMBIE_ARM_DETACH_FRAMES        0x1E

typedef enum ZombieSeveredArmState {
    ZOMBIE_ARM_IDLE       = 0,
    ZOMBIE_ARM_ATTACH     = 1,
    ZOMBIE_ARM_WRIGGLE    = 2,
    ZOMBIE_ARM_DETACH_FLY = 3,
    ZOMBIE_ARM_DONE       = 4
} ZombieSeveredArmState;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 flags;
    u8 pad04[0x4];
    u8 local_mtx[0x14];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    s16 fly_yaw;
    s16 fly_pitch;
    s16 fly_speed;
    s16 fly_roll;
    s16 spin_yaw;
    s16 spin_rate;
    u8 pad34[0x4];
    u8 world_mtx[0x2C];
    F5_PTR_CELL(void) parent_mtx;
    u8 pad68[0xA9];
    u8 detach_timer;
    u8 pad112[0xC];
    s16 detach_vel;
    u8 pad120[0xC];
    F5_PTR_CELL(void) parent_part;
    u32 dissolve_rate;
    u32 dissolve_color;
    u8 pad138[0x40];
} ZombieLimbPart;

typedef struct {
    u32 flags;
    u8 pad04[0x62];
    s16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(ZombieLimbPart) parts;
    u8 pad238[0x9F];
    u8 arm_timer;
    u8 arm_state;
    u8 arm_side;
    u8 pad2DA[0x2];
    s16 anchor_dx;
    s16 anchor_dy;
    s16 anchor_dz;
} ZombieLimbActor;

typedef struct {
    u8 pad0[0x19AE6];
    u16 player_rot_y;
    u8 pad1[0x19CB4 - 0x19AE8];
    F5_PTR_CELL(u8) player_root_part;
} ZombieLimbGameState;

extern u32 actor_rand_u8(void);
extern s32 esp_spawn_basic(u32, s32, void *, SVECTOR *);
extern s32 gte_sqrt_u32(s32);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void gte_mul_matrix_asm(void *, MATRIX *);
extern void mirror_calc_rel_matrix(void *, void *, void *);
extern void sndmgr_queue_actor_sfx(s32, ZombieLimbActor *);
extern ZombieLimbGameState g_game_state;

void zombie_update_severed_arm(ZombieLimbActor *actor) {
    SVECTOR sv;
    MATRIX mtx;
    ZombieLimbPart *p = &F5_PTR_GET(actor->parts, ZombieLimbPart)[(actor->arm_side >> 1) * ZOMBIE_ARM_PARTS_PER_SIDE + ZOMBIE_ARM_BASE_PART_IDX];

    switch (actor->arm_state) {
    case ZOMBIE_ARM_IDLE:
        break;
    case ZOMBIE_ARM_ATTACH:
        p->dissolve_rate = ZOMBIE_ARM_DISSOLVE_RATE;
        p->dissolve_color = ZOMBIE_ARM_DISSOLVE_COLOR;
        p[0].flags |= ZOMBIE_ARM_PART0_ATTACH_FLAGS;
        p[1].flags |= ZOMBIE_ARM_SUBPART_ATTACH_FLAGS;
        p[2].flags |= ZOMBIE_ARM_SUBPART_ATTACH_FLAGS;
        p[0].flags |= ZOMBIE_ARM_FLAG_ATTACHED;
        F5_PTR_SET(p->parent_mtx, void, F5_PTR_GET(g_game_state.player_root_part, u8) + ZOMBIE_PART_WORLD_MTX_OFS);
        F5_PTR_SET(p->parent_part, void, F5_PTR_GET(g_game_state.player_root_part, u8));
        mirror_calc_rel_matrix(F5_PTR_GET(g_game_state.player_root_part, u8) + ZOMBIE_PART_WORLD_MTX_OFS, p->world_mtx, p->local_mtx);
        mirror_calc_rel_matrix(F5_PTR_GET(g_game_state.player_root_part, u8) + ZOMBIE_PART_WORLD_MTX_OFS, p[2].world_mtx, &mtx);
        actor->anchor_dx = mtx.t[0] >> 1;
        actor->anchor_dy = mtx.t[1] + ZOMBIE_ARM_ANCHOR_Y_OFS;
        actor->anchor_dz = mtx.t[2] >> 1;
        actor->arm_state = ZOMBIE_ARM_WRIGGLE;
        actor->arm_timer = ZOMBIE_ARM_WRIGGLE_FRAMES;
        sndmgr_queue_actor_sfx(ZOMBIE_ARM_ATTACH_SFX_ID, actor);
        if (gte_sqrt_u32(actor->anchor_dx * actor->anchor_dx + actor->anchor_dz * actor->anchor_dz) > ZOMBIE_ARM_MAX_ATTACH_DIST) {
            actor->arm_state = ZOMBIE_ARM_DETACH_FLY;
            break;
        }
    case ZOMBIE_ARM_WRIGGLE:
        if (--actor->arm_timer == INVALID_IDX_U8) {
            actor->arm_state = ZOMBIE_ARM_DETACH_FLY;
        }
        mirror_calc_rel_matrix(F5_PTR_GET(g_game_state.player_root_part, u8) + ZOMBIE_PART_WORLD_MTX_OFS, p[2].world_mtx, &mtx);
        p->trans_x += actor->anchor_dx - mtx.t[0];
        p->trans_y += actor->anchor_dy - mtx.t[1];
        p->trans_z += actor->anchor_dz - mtx.t[2];
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->arm_timer & 1) << 1)) - 8;
        gte_rot_matrix_yxz(&sv, &mtx);
        gte_mul_matrix_asm(p->local_mtx, &mtx);
        if (!(actor->arm_timer & 3)) {
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | ((actor_rand_u8() & BYTE_MASK) + ZOMBIE_ARM_BLOOD_ESP_ID), actor->rot_y, p->world_mtx, NULL);
            sv.vx = 0;
            sv.vy = -ZOMBIE_ARM_BLOOD_Y_OFS;
            sv.vz = (actor->arm_side >> 1) * ZOMBIE_ARM_BLOOD_Y_OFS - ZOMBIE_ARM_BLOOD_Z_HALF;
            p = F5_PTR_GET(actor->parts, ZombieLimbPart);
            esp_spawn_basic((actor_rand_u8() & 1) | ZOMBIE_ARM_BLOOD_ESP_ID, actor->rot_y, p->world_mtx, &sv);
        }
        break;
    case ZOMBIE_ARM_DETACH_FLY:
        p->flags |= ZOMBIE_ARM_DETACH_FLAGS;
        p->fly_yaw = actor->rot_y + ANGLE_180;
        p->fly_pitch = -ZOMBIE_ARM_FLY_PITCH_MAG;
        p->detach_vel = 0;
        p->fly_speed = 0;
        p->detach_timer = ZOMBIE_ARM_DETACH_FRAMES;
        p->fly_roll = 0;
        p->spin_yaw = g_game_state.player_rot_y + ((~actor->arm_side & 1) << 11);
        p->spin_rate = -ANGLE_90;
        actor->arm_state = ZOMBIE_ARM_DONE;
        break;
    case ZOMBIE_ARM_DONE:
        break;
    }
}
