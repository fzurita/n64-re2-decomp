#include "common.h"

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
    s16 pad;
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
    void *parent_mtx;
    u8 pad68[0xA9];
    u8 detach_timer;
    u8 pad112[0xC];
    s16 detach_vel;
    u8 pad120[0xC];
    void *parent_part;
    u32 dissolve_rate;
    u32 dissolve_color;
    u8 pad138[0x40];
} ZombieLimbPart;

typedef struct {
    u32 flags;
    u8 pad04[0x62];
    s16 rot_y;
    u8 pad68[0x1CC];
    ZombieLimbPart *parts;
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
    u8 *player_root_part;
} ZombieLimbGameState;

extern u32 actor_rand_u8(void);
extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);
extern s32 gte_sqrt_u32(s32);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void gte_mul_matrix_asm(void *, MATRIX *);
extern void mirror_calc_rel_matrix(void *, void *, void *);
extern void sndmgr_queue_actor_sfx(s32, ZombieLimbActor *);
extern ZombieLimbGameState g_game_state;

void zombie_update_severed_arm(ZombieLimbActor *actor) {
    SVECTOR sv;
    MATRIX mtx;
    ZombieLimbPart *p = &actor->parts[(actor->arm_side >> 1) * 3 + 9];

    switch (actor->arm_state) {
    case ZOMBIE_ARM_IDLE:
        break;
    case ZOMBIE_ARM_ATTACH:
        p->dissolve_rate = 0x30;
        p->dissolve_color = 0x00101020;
        p[0].flags |= 0x9280;
        p[1].flags |= 0x9200;
        p[2].flags |= 0x9200;
        p[0].flags |= 0x80;
        p->parent_mtx = g_game_state.player_root_part + 0x38;
        p->parent_part = g_game_state.player_root_part;
        mirror_calc_rel_matrix(g_game_state.player_root_part + 0x38, p->world_mtx, p->local_mtx);
        mirror_calc_rel_matrix(g_game_state.player_root_part + 0x38, p[2].world_mtx, &mtx);
        actor->anchor_dx = mtx.t[0] >> 1;
        actor->anchor_dy = mtx.t[1] + 0xC8;
        actor->anchor_dz = mtx.t[2] >> 1;
        actor->arm_state = 2;
        actor->arm_timer = 0x3C;
        sndmgr_queue_actor_sfx(9, actor);
        if (gte_sqrt_u32(actor->anchor_dx * actor->anchor_dx + actor->anchor_dz * actor->anchor_dz) > 0x320) {
            actor->arm_state = 3;
            break;
        }
    case ZOMBIE_ARM_WRIGGLE:
        if (--actor->arm_timer == 0xFF) {
            actor->arm_state = 3;
        }
        mirror_calc_rel_matrix(g_game_state.player_root_part + 0x38, p[2].world_mtx, &mtx);
        p->trans_x += actor->anchor_dx - mtx.t[0];
        p->trans_y += actor->anchor_dy - mtx.t[1];
        p->trans_z += actor->anchor_dz - mtx.t[2];
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = (actor_rand_u8() & 0xF) * (1 - ((actor->arm_timer & 1) << 1)) - 8;
        gte_rot_matrix_yxz(&sv, &mtx);
        gte_mul_matrix_asm(p->local_mtx, &mtx);
        if (!(actor->arm_timer & 3)) {
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | ((actor_rand_u8() & 0xFF) + 0xC18), actor->rot_y, p->world_mtx, NULL);
            sv.vx = 0;
            sv.vy = -0x1F4;
            sv.vz = (actor->arm_side >> 1) * 0x1F4 - 0xFA;
            p = actor->parts;
            esp_spawn_basic((actor_rand_u8() & 1) | 0xC18, actor->rot_y, p->world_mtx, &sv);
        }
        break;
    case ZOMBIE_ARM_DETACH_FLY:
        p->flags |= 0x1062;
        p->fly_yaw = actor->rot_y + 0x800;
        p->fly_pitch = -0x14;
        p->detach_vel = 0;
        p->fly_speed = 0;
        p->detach_timer = 0x1E;
        p->fly_roll = 0;
        p->spin_yaw = g_game_state.player_rot_y + ((~actor->arm_side & 1) << 11);
        p->spin_rate = -0x400;
        actor->arm_state = 4;
        break;
    case ZOMBIE_ARM_DONE:
        break;
    }
}
