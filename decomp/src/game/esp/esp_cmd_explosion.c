/* game/esp/esp_cmd_explosion.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"

#define ESP_FLAG_ACTIVE              0x8000
#define ESP_FLAG_GRENADE_INIT        0x8400
#define ESP_FLAG_WALL_HIT            0x80
#define ESP_CMD_GRENADE_EXPL         47
#define ESP_CMD_FLAME_EXPL           0x30
#define ESP_GRENADE_SUB_BASE         12
#define ESP_GRENADE_TYPE_STRIDE      0xA00
#define ESP_SFX_GRENADE_EXPL         0x01110001
#define ESP_SFX_FLAME_EXPL           0x01120001
#define ESP_SFX_ACID_EXPL            0x01140001
#define ESP_HIT_PARAM_GRENADE        0x10020009
#define ESP_HIT_PARAM_FLAME          0x0002000A
#define ESP_GRENADE_HIT_Y_OFS        900
#define ESP_GRENADE_FLOOR_Y_DROP_1   470
#define ESP_GRENADE_FLOOR_Y_DROP_2   600
#define ESP_SPAWN_FLASH_BASE         0x1700
#define ESP_SPAWN_SMOKE_BASE         0x1F00
#define ESP_SPAWN_TYPE_FLASH         0x031F0000
#define ESP_SPAWN_TYPE_SMOKE         0x040C0000
#define ESP_SPAWN_TYPE_BLAST         0x041D0000
#define ESP_SPAWN_AFTERSMOKE         0x04152700
#define ESP_FLAME_HIT_Y_STEP         0x708
#define ESP_SPAWN_FLAME_SMOKE        0x040C2800
#define ESP_SPAWN_FLAME_BLAST        0x041D2700
#define ESP_SPAWN_FLAME_EMBER_TYPE   0x05050000
#define ESP_SPAWN_FLAME_EMBER_BASE   0x1C00
#define ESP_SPAWN_FLAME_EMBER_STEP   0x300
#define ESP_FLAME_SPREAD_ANGLE       0x190
#define ESP_FLAME_RAND_ANGLE_CENTER  40
#define ESP_FLAME_RAND_ANGLE_SIDE    80
#define ESP_FLAME_RAND_SCALE_RANGE   25
#define ESP_GRENADE_HITBOX_LG_X      (-2000)
#define ESP_GRENADE_HITBOX_LG_Z      1000
#define ESP_GRENADE_HITBOX_LG_R      500
#define ESP_GRENADE_HITBOX_SM_X      (-1000)
#define ESP_GRENADE_HITBOX_SM_Z      500
#define ESP_GRENADE_HITBOX_SM_R      250

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 active;
    u8 cmd_id;
    u8 pad2[9];
    u8 owner_flag;
    u8 padC[6];
    u16 step;
    u8 pad14[4];
    u16 flags;
    u8 pad1A[4];
    u8 sub_id;
    u8 pad1F[3];
    s16 rot_y;
    u8 pad24[0x10];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
} EspGrenadeSlot;
typedef struct {
    s32 x, y, z;
} Vec32;
typedef struct {
    u8 b[16];
} Blk16U;
typedef struct {
    s8 active;
    s8 cmd_id;
    u8 pad_2[0x10];
    u16 step;
    u8 pad_14[4];
    u16 flags;
    u8 pad_1A[8];
    s16 rot_y;
    u8 pad_24[0x10];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 pad_3A[0x12];
    u8 mtx_buf[0x14];
    Vec32 world_pos;
} EspFlameSlot;
typedef struct {
    u8 pad_0[9];
    u8 anim_timer;
    u8 pad_A[2];
    u16 scale;
    u8 pad_E[0x3C];
    s16 mode;
    u8 pad_4C[0x30];
} EspPoolSlot;

enum EspGrenadeExplosionStep {
    ESP_GRENADE_EXPL_INIT   = 0,
    ESP_GRENADE_EXPL_WAIT_1 = 1,
    ESP_GRENADE_EXPL_WAIT_2 = 2,
    ESP_GRENADE_EXPL_WAIT_3 = 3,
    ESP_GRENADE_EXPL_FINISH = 4
};

enum EspFlameExplosionStep {
    ESP_FLAME_EXPL_DETONATE = 0,
    ESP_FLAME_EXPL_CLEANUP  = 1
};

extern s32 k_gte_identity_mtx;
extern Blk16U k_esp_explosion_hitboxes;
extern EspPoolSlot g_esp_slot_pool[];
extern F5_PTR_CELL(void) g_esp_cur_slot;

extern u32 actor_rand_u8(void);
extern u32 esp_spawn_deferred(u32, s16, void *, void *);
extern void *wpn_check_box_hit_enemies(void *, s32, void *, u32);
extern void sndmgr_queue_sfx_3d(u32, void *);

void esp_cmd_grenade_explosion(void) {
    VECTOR pos;
    SVECTOR tbl[2] = {
        { ESP_GRENADE_HITBOX_LG_X, 0, ESP_GRENADE_HITBOX_LG_Z, ESP_GRENADE_HITBOX_LG_R },
        { ESP_GRENADE_HITBOX_SM_X, 0, ESP_GRENADE_HITBOX_SM_Z, ESP_GRENADE_HITBOX_SM_R },
    };
    u16 off;

    switch (F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->step) {
        case ESP_GRENADE_EXPL_INIT:
            {
                s32 idx;
                idx = F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->sub_id - ESP_GRENADE_SUB_BASE;
                pos.vx = F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->pos_x;
                pos.vy = F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->pos_y;
                pos.vz = F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->pos_z;
                F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->flags = ESP_FLAG_GRENADE_INIT;
                F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->active = 0;
                F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->cmd_id = ESP_CMD_GRENADE_EXPL;
                off = idx * ESP_GRENADE_TYPE_STRIDE;
            }
            if (F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->sub_id == ESP_GRENADE_SUB_BASE) {
                sndmgr_queue_sfx_3d(ESP_SFX_GRENADE_EXPL, &pos);
                wpn_check_box_hit_enemies(&pos, F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->rot_y, &tbl[F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->sub_id - ESP_GRENADE_SUB_BASE], ESP_HIT_PARAM_GRENADE);
                pos.vy += ESP_GRENADE_HIT_Y_OFS;
                wpn_check_box_hit_enemies(&pos, F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->rot_y, &tbl[F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->sub_id - ESP_GRENADE_SUB_BASE], ESP_HIT_PARAM_GRENADE);
            } else {
                sndmgr_queue_sfx_3d(ESP_SFX_ACID_EXPL, &pos);
            }
            if (F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->owner_flag == INVALID_IDX_U8) {
                F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->pos_y -= ESP_GRENADE_FLOOR_Y_DROP_1;
            }
            esp_spawn_deferred((off + ESP_SPAWN_FLASH_BASE) | ESP_SPAWN_TYPE_FLASH, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->pos_x);
            esp_spawn_deferred((off + ESP_SPAWN_SMOKE_BASE) | ESP_SPAWN_TYPE_SMOKE, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->pos_x);
            esp_spawn_deferred((off + ESP_SPAWN_FLASH_BASE) | ESP_SPAWN_TYPE_BLAST, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->pos_x);
            F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->step = 1;
            break;
        case ESP_GRENADE_EXPL_WAIT_1:
            F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->step = 2;
            break;
        case ESP_GRENADE_EXPL_WAIT_2:
            F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->step = 3;
            break;
        case ESP_GRENADE_EXPL_WAIT_3:
            F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->step = 4;
            break;
        case ESP_GRENADE_EXPL_FINISH:
            if (F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->owner_flag == INVALID_IDX_U8) {
                F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->pos_y -= ESP_GRENADE_FLOOR_Y_DROP_2;
            }
            esp_spawn_deferred(ESP_SPAWN_AFTERSMOKE, 0, &k_gte_identity_mtx, &F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot)->pos_x);
            {
                EspGrenadeSlot *p = F5_PTR_GET(g_esp_cur_slot, EspGrenadeSlot);
                p->cmd_id = 0;
                p->active = 0;
                p->flags = 0;
            }
            break;
    }
}

void esp_cmd_flame_round_explosion(void) {
    Vec32 saved;
    Blk16U blk;
    EspFlameSlot *obj;
    u32 idx;

    blk = k_esp_explosion_hitboxes;
    obj = F5_PTR_GET(g_esp_cur_slot, EspFlameSlot);
    switch (obj->step) {
    case ESP_FLAME_EXPL_DETONATE:
        saved.x = obj->world_pos.x;
        saved.y = obj->world_pos.y;
        saved.z = obj->world_pos.z;
        obj->step = 1;
        obj->flags = ESP_FLAG_ACTIVE;
        obj->world_pos.x = obj->pos_x;
        obj->world_pos.y = obj->pos_y;
        obj->world_pos.z = obj->pos_z;
        obj->active = 0;
        F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->cmd_id = ESP_CMD_FLAME_EXPL;
        sndmgr_queue_sfx_3d(ESP_SFX_FLAME_EXPL, &F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->world_pos);
        if (!(F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->flags & ESP_FLAG_WALL_HIT)) {
            wpn_check_box_hit_enemies(&F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->world_pos, F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->rot_y, &blk.b[0], ESP_HIT_PARAM_FLAME);
            saved.y += ESP_FLAME_HIT_Y_STEP;
            wpn_check_box_hit_enemies(&F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->world_pos, F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->rot_y, &blk.b[0], ESP_HIT_PARAM_FLAME);
            saved.y += ESP_FLAME_HIT_Y_STEP;
            esp_spawn_deferred(ESP_SPAWN_FLAME_SMOKE, 0, F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->mtx_buf, 0);
            esp_spawn_deferred(ESP_SPAWN_FLAME_BLAST, 0, F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->mtx_buf, 0);

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * ESP_SPAWN_FLAME_EMBER_STEP) + ESP_SPAWN_FLAME_EMBER_BASE) | ESP_SPAWN_FLAME_EMBER_TYPE,
                                    (s16)(F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->rot_y + (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_ANGLE_CENTER)),
                                    F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->mtx_buf, 0);
            if (idx < BYTE_MASK_U) {
                g_esp_slot_pool[idx].scale += (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_SCALE_RANGE);
                g_esp_slot_pool[idx].anim_timer += actor_rand_u8() & 7;
                g_esp_slot_pool[idx].mode = 1;
            }

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * ESP_SPAWN_FLAME_EMBER_STEP) + ESP_SPAWN_FLAME_EMBER_BASE) | ESP_SPAWN_FLAME_EMBER_TYPE,
                                    (s16)(F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->rot_y + (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_ANGLE_SIDE) + ESP_FLAME_SPREAD_ANGLE),
                                    F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->mtx_buf, 0);
            if (idx < BYTE_MASK_U) {
                g_esp_slot_pool[idx].scale += (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_SCALE_RANGE);
                g_esp_slot_pool[idx].anim_timer += actor_rand_u8() & 7;
                g_esp_slot_pool[idx].mode = 1;
            }

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * ESP_SPAWN_FLAME_EMBER_STEP) + ESP_SPAWN_FLAME_EMBER_BASE) | ESP_SPAWN_FLAME_EMBER_TYPE,
                                    (s16)(F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->rot_y + (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_ANGLE_SIDE) - ESP_FLAME_SPREAD_ANGLE),
                                    F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->mtx_buf, 0);
            if (idx < BYTE_MASK_U) {
                g_esp_slot_pool[idx].scale += (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_SCALE_RANGE);
                g_esp_slot_pool[idx].anim_timer += actor_rand_u8() & 7;
                g_esp_slot_pool[idx].mode = 1;
            }
        } else {
            wpn_check_box_hit_enemies(&F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->world_pos, F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->rot_y, &blk.b[8], ESP_HIT_PARAM_FLAME);
            saved.y -= ESP_FLAME_HIT_Y_STEP;
            wpn_check_box_hit_enemies(&F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->world_pos, F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->rot_y, &blk.b[8], ESP_HIT_PARAM_FLAME);
            saved.y += ESP_FLAME_HIT_Y_STEP;
            esp_spawn_deferred(ESP_SPAWN_FLAME_SMOKE, 0, F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->mtx_buf, 0);
            esp_spawn_deferred(ESP_SPAWN_FLAME_BLAST, 0, F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->mtx_buf, 0);
        }
        F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->world_pos.x = saved.x;
        F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->world_pos.y = saved.y;
        F5_PTR_GET(g_esp_cur_slot, EspFlameSlot)->world_pos.z = saved.z;
        break;
    case ESP_FLAME_EXPL_CLEANUP:
        obj->cmd_id = 0;
        obj->active = 0;
        obj->flags = 0;
        break;
    }
}
