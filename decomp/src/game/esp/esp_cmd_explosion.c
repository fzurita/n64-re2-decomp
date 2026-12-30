/* game/esp/esp_cmd_explosion.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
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
    s32 x, y, z;
} Vec32;
typedef struct {
    u8 b[16];
} Blk16U;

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
extern Re2EspWork g_esp_slot_pool[];
extern RE2_PTR_CELL(void) g_esp_cur_slot;

extern u32 actor_rand_u8(void);
extern u32 esp_spawn_deferred(u32, s16, void *, void *);
extern void *wpn_check_box_hit_enemies(void *, s32, void *, u32);
extern void sndmgr_queue_sfx_3d(u32, void *);

void esp_cmd_grenade_explosion(void) {
    VECTOR pos;
    Re2SVec tbl[2] = {
        { ESP_GRENADE_HITBOX_LG_X, 0, ESP_GRENADE_HITBOX_LG_Z, ESP_GRENADE_HITBOX_LG_R },
        { ESP_GRENADE_HITBOX_SM_X, 0, ESP_GRENADE_HITBOX_SM_Z, ESP_GRENADE_HITBOX_SM_R },
    };
    u16 off;

    switch (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step) {
        case ESP_GRENADE_EXPL_INIT:
            {
                s32 idx;
                idx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags - ESP_GRENADE_SUB_BASE;
                pos.vx = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x;
                pos.vy = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y;
                pos.vz = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_z;
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg = ESP_FLAG_GRENADE_INIT;
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id = 0;
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = ESP_CMD_GRENADE_EXPL;
                off = idx * ESP_GRENADE_TYPE_STRIDE;
            }
            if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags == ESP_GRENADE_SUB_BASE) {
                sndmgr_queue_sfx_3d(ESP_SFX_GRENADE_EXPL, &pos);
                wpn_check_box_hit_enemies(&pos, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &tbl[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags - ESP_GRENADE_SUB_BASE], ESP_HIT_PARAM_GRENADE);
                pos.vy += ESP_GRENADE_HIT_Y_OFS;
                wpn_check_box_hit_enemies(&pos, RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &tbl[RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->sub_id_flags - ESP_GRENADE_SUB_BASE], ESP_HIT_PARAM_GRENADE);
            } else {
                sndmgr_queue_sfx_3d(ESP_SFX_ACID_EXPL, &pos);
            }
            if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt == INVALID_IDX_U8) {
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y -= ESP_GRENADE_FLOOR_Y_DROP_1;
            }
            esp_spawn_deferred((off + ESP_SPAWN_FLASH_BASE) | ESP_SPAWN_TYPE_FLASH, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
            esp_spawn_deferred((off + ESP_SPAWN_SMOKE_BASE) | ESP_SPAWN_TYPE_SMOKE, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
            esp_spawn_deferred((off + ESP_SPAWN_FLASH_BASE) | ESP_SPAWN_TYPE_BLAST, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = 1;
            break;
        case ESP_GRENADE_EXPL_WAIT_1:
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = 2;
            break;
        case ESP_GRENADE_EXPL_WAIT_2:
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = 3;
            break;
        case ESP_GRENADE_EXPL_WAIT_3:
            RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->phase_step = 4;
            break;
        case ESP_GRENADE_EXPL_FINISH:
            if (RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->life_cnt == INVALID_IDX_U8) {
                RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_y -= ESP_GRENADE_FLOOR_Y_DROP_2;
            }
            esp_spawn_deferred(ESP_SPAWN_AFTERSMOKE, 0, &k_gte_identity_mtx, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pos_x);
            {
                Re2EspWork *p = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
                p->cmd_id_1 = 0;
                p->cmd_id = 0;
                p->be_flg = 0;
            }
            break;
    }
}

void esp_cmd_flame_round_explosion(void) {
    Vec32 saved;
    Blk16U blk;
    Re2EspWork *obj;
    u32 idx;

    blk = k_esp_explosion_hitboxes;
    obj = RE2_PTR_GET(g_esp_cur_slot, Re2EspWork);
    switch (obj->phase_step) {
    case ESP_FLAME_EXPL_DETONATE:
        saved.x = ((Vec32 *)&obj->pad_50[0x10])->x;
        saved.y = ((Vec32 *)&obj->pad_50[0x10])->y;
        saved.z = ((Vec32 *)&obj->pad_50[0x10])->z;
        obj->phase_step = 1;
        obj->be_flg = ESP_FLAG_ACTIVE;
        ((Vec32 *)&obj->pad_50[0x10])->x = obj->pos_x;
        ((Vec32 *)&obj->pad_50[0x10])->y = obj->pos_y;
        ((Vec32 *)&obj->pad_50[0x10])->z = obj->pos_z;
        obj->cmd_id = 0;
        RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->cmd_id_1 = ESP_CMD_FLAME_EXPL;
        sndmgr_queue_sfx_3d(ESP_SFX_FLAME_EXPL, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pad_50[0x10]);
        if (!(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->be_flg & ESP_FLAG_WALL_HIT)) {
            wpn_check_box_hit_enemies(&RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pad_50[0x10], RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &blk.b[0], ESP_HIT_PARAM_FLAME);
            saved.y += ESP_FLAME_HIT_Y_STEP;
            wpn_check_box_hit_enemies(&RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pad_50[0x10], RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &blk.b[0], ESP_HIT_PARAM_FLAME);
            saved.y += ESP_FLAME_HIT_Y_STEP;
            esp_spawn_deferred(ESP_SPAWN_FLAME_SMOKE, 0, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->world_mtx_origin, 0);
            esp_spawn_deferred(ESP_SPAWN_FLAME_BLAST, 0, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->world_mtx_origin, 0);

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * ESP_SPAWN_FLAME_EMBER_STEP) + ESP_SPAWN_FLAME_EMBER_BASE) | ESP_SPAWN_FLAME_EMBER_TYPE,
                                    (s16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y + (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_ANGLE_CENTER)),
                                    &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->world_mtx_origin, 0);
            if (idx < BYTE_MASK_U) {
                g_esp_slot_pool[idx].vel_x += (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_SCALE_RANGE);
                g_esp_slot_pool[idx].acc_y += actor_rand_u8() & 7;
                g_esp_slot_pool[idx].damage_enable = 1;
            }

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * ESP_SPAWN_FLAME_EMBER_STEP) + ESP_SPAWN_FLAME_EMBER_BASE) | ESP_SPAWN_FLAME_EMBER_TYPE,
                                    (s16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y + (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_ANGLE_SIDE) + ESP_FLAME_SPREAD_ANGLE),
                                    &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->world_mtx_origin, 0);
            if (idx < BYTE_MASK_U) {
                g_esp_slot_pool[idx].vel_x += (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_SCALE_RANGE);
                g_esp_slot_pool[idx].acc_y += actor_rand_u8() & 7;
                g_esp_slot_pool[idx].damage_enable = 1;
            }

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * ESP_SPAWN_FLAME_EMBER_STEP) + ESP_SPAWN_FLAME_EMBER_BASE) | ESP_SPAWN_FLAME_EMBER_TYPE,
                                    (s16)(RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y + (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_ANGLE_SIDE) - ESP_FLAME_SPREAD_ANGLE),
                                    &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->world_mtx_origin, 0);
            if (idx < BYTE_MASK_U) {
                g_esp_slot_pool[idx].vel_x += (u8)((u8)actor_rand_u8() % ESP_FLAME_RAND_SCALE_RANGE);
                g_esp_slot_pool[idx].acc_y += actor_rand_u8() & 7;
                g_esp_slot_pool[idx].damage_enable = 1;
            }
        } else {
            wpn_check_box_hit_enemies(&RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pad_50[0x10], RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &blk.b[8], ESP_HIT_PARAM_FLAME);
            saved.y -= ESP_FLAME_HIT_Y_STEP;
            wpn_check_box_hit_enemies(&RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pad_50[0x10], RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->dir_y, &blk.b[8], ESP_HIT_PARAM_FLAME);
            saved.y += ESP_FLAME_HIT_Y_STEP;
            esp_spawn_deferred(ESP_SPAWN_FLAME_SMOKE, 0, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->world_mtx_origin, 0);
            esp_spawn_deferred(ESP_SPAWN_FLAME_BLAST, 0, &RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->world_mtx_origin, 0);
        }
        ((Vec32 *)&RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pad_50[0x10])->x = saved.x;
        ((Vec32 *)&RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pad_50[0x10])->y = saved.y;
        ((Vec32 *)&RE2_PTR_GET(g_esp_cur_slot, Re2EspWork)->pad_50[0x10])->z = saved.z;
        break;
    case ESP_FLAME_EXPL_CLEANUP:
        obj->cmd_id_1 = 0;
        obj->cmd_id = 0;
        obj->be_flg = 0;
        break;
    }
}
