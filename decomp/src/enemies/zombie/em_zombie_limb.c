#include "re2_types.h"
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

extern u32 actor_rand_u8(void);
extern s32 esp_spawn_basic(u32, s32, void *, Re2SVec *);
extern s32 gte_sqrt_u32(s32);
extern void gte_rot_matrix_yxz(Re2SVec *, Re2Matrix *);
extern void gte_mul_matrix_asm(void *, Re2Matrix *);
extern void mirror_calc_rel_matrix(void *, void *, void *);
extern void sndmgr_queue_actor_sfx(s32, Re2Actor *);
extern Re2GameState g_game_state;

void zombie_update_severed_arm(Re2Actor *actor) {
    Re2SVec sv;
    Re2Matrix mtx;
    Re2PartsWork *p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[(actor->knockback_flag >> 1) * ZOMBIE_ARM_PARTS_PER_SIDE + ZOMBIE_ARM_BASE_PART_IDX];

    switch (actor->roar_cooldown) {
    case ZOMBIE_ARM_IDLE:
        break;
    case ZOMBIE_ARM_ATTACH:
        *(u32 *)&p->col_ofs_x = ZOMBIE_ARM_DISSOLVE_RATE;
        *(u32 *)&p->cur_rot_z = ZOMBIE_ARM_DISSOLVE_COLOR;
        p[0].flags |= ZOMBIE_ARM_PART0_ATTACH_FLAGS;
        p[1].flags |= ZOMBIE_ARM_SUBPART_ATTACH_FLAGS;
        p[2].flags |= ZOMBIE_ARM_SUBPART_ATTACH_FLAGS;
        p[0].flags |= ZOMBIE_ARM_FLAG_ATTACHED;
        RE2_PTR_SET(p->parent_mtx, void, RE2_PTR_GET(g_game_state.player_parts, u8) + ZOMBIE_PART_WORLD_MTX_OFS);
        RE2_PTR_SET(p->parent_part, void, RE2_PTR_GET(g_game_state.player_parts, u8));
        mirror_calc_rel_matrix(RE2_PTR_GET(g_game_state.player_parts, u8) + ZOMBIE_PART_WORLD_MTX_OFS, p->world_mtx, p->local_mtx);
        mirror_calc_rel_matrix(RE2_PTR_GET(g_game_state.player_parts, u8) + ZOMBIE_PART_WORLD_MTX_OFS, p[2].world_mtx, &mtx);
        *(s16 *)&actor->tongue_step = mtx.t[0] >> 1;
        actor->anchor_dy = mtx.t[1] + ZOMBIE_ARM_ANCHOR_Y_OFS;
        actor->anchor_dz = mtx.t[2] >> 1;
        actor->roar_cooldown = ZOMBIE_ARM_WRIGGLE;
        actor->leap_target_idx = ZOMBIE_ARM_WRIGGLE_FRAMES;
        sndmgr_queue_actor_sfx(ZOMBIE_ARM_ATTACH_SFX_ID, actor);
        if (gte_sqrt_u32(*(s16 *)&actor->tongue_step * *(s16 *)&actor->tongue_step + actor->anchor_dz * actor->anchor_dz) > ZOMBIE_ARM_MAX_ATTACH_DIST) {
            actor->roar_cooldown = ZOMBIE_ARM_DETACH_FLY;
            break;
        }
    case ZOMBIE_ARM_WRIGGLE:
        if (--actor->leap_target_idx == INVALID_IDX_U8) {
            actor->roar_cooldown = ZOMBIE_ARM_DETACH_FLY;
        }
        mirror_calc_rel_matrix(RE2_PTR_GET(g_game_state.player_parts, u8) + ZOMBIE_PART_WORLD_MTX_OFS, p[2].world_mtx, &mtx);
        p->local_tx += *(s16 *)&actor->tongue_step - mtx.t[0];
        p->local_ty += actor->anchor_dy - mtx.t[1];
        p->local_tz += actor->anchor_dz - mtx.t[2];
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->leap_target_idx & 1) << 1)) - 8;
        gte_rot_matrix_yxz(&sv, &mtx);
        gte_mul_matrix_asm(p->local_mtx, &mtx);
        if (!(actor->leap_target_idx & 3)) {
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | ((actor_rand_u8() & BYTE_MASK) + ZOMBIE_ARM_BLOOD_ESP_ID), actor->rot_y.s, p->world_mtx, NULL);
            sv.vx = 0;
            sv.vy = -ZOMBIE_ARM_BLOOD_Y_OFS;
            sv.vz = (actor->knockback_flag >> 1) * ZOMBIE_ARM_BLOOD_Y_OFS - ZOMBIE_ARM_BLOOD_Z_HALF;
            p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            esp_spawn_basic((actor_rand_u8() & 1) | ZOMBIE_ARM_BLOOD_ESP_ID, actor->rot_y.s, p->world_mtx, &sv);
        }
        break;
    case ZOMBIE_ARM_DETACH_FLY:
        p->flags |= ZOMBIE_ARM_DETACH_FLAGS;
        p->scatter_yaw = actor->rot_y.s + ANGLE_180;
        p->scatter_pitch = -ZOMBIE_ARM_FLY_PITCH_MAG;
        p->detach_state = 0;
        p->scatter_vel_y = 0;
        p->detach_timer = ZOMBIE_ARM_DETACH_FRAMES;
        p->scatter_vel_z = 0;
        p->rot_y = g_game_state.pl_rot_y + ((~actor->knockback_flag & 1) << 11);
        p->scatter_roll = -ANGLE_90;
        actor->roar_cooldown = ZOMBIE_ARM_DONE;
        break;
    case ZOMBIE_ARM_DONE:
        break;
    }
}
