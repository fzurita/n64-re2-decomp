/* ovl01/game/esp_cmd_explosion.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
extern void *g_esp_cur_slot;

extern u32 actor_rand_u8(void);
extern u32 esp_spawn_deferred(u32, s16, void *, void *);
extern void wpn_check_box_hit_enemies(void *, s16, void *, u32);
extern void sndmgr_queue_sfx_3d(u32, void *);

void esp_cmd_grenade_explosion(void) {
    VECTOR pos;
    SVECTOR tbl[2] = {
        { -2000, 0, 1000, 500 },
        { -1000, 0, 500, 250 },
    };
    u16 off;

    switch (((EspGrenadeSlot *)g_esp_cur_slot)->step) {
        case ESP_GRENADE_EXPL_INIT:
            {
                s32 idx;
                idx = ((EspGrenadeSlot *)g_esp_cur_slot)->sub_id - 12;
                pos.vx = ((EspGrenadeSlot *)g_esp_cur_slot)->pos_x;
                pos.vy = ((EspGrenadeSlot *)g_esp_cur_slot)->pos_y;
                pos.vz = ((EspGrenadeSlot *)g_esp_cur_slot)->pos_z;
                ((EspGrenadeSlot *)g_esp_cur_slot)->flags = 0x8400;
                ((EspGrenadeSlot *)g_esp_cur_slot)->active = 0;
                ((EspGrenadeSlot *)g_esp_cur_slot)->cmd_id = 47;
                off = idx * 0xA00;
            }
            if (((EspGrenadeSlot *)g_esp_cur_slot)->sub_id == 12) {
                sndmgr_queue_sfx_3d(0x01110001, &pos);
                wpn_check_box_hit_enemies(&pos, ((EspGrenadeSlot *)g_esp_cur_slot)->rot_y, &tbl[((EspGrenadeSlot *)g_esp_cur_slot)->sub_id - 12], 0x10020009);
                pos.vy += 900;
                wpn_check_box_hit_enemies(&pos, ((EspGrenadeSlot *)g_esp_cur_slot)->rot_y, &tbl[((EspGrenadeSlot *)g_esp_cur_slot)->sub_id - 12], 0x10020009);
            } else {
                sndmgr_queue_sfx_3d(0x01140001, &pos);
            }
            if (((EspGrenadeSlot *)g_esp_cur_slot)->owner_flag == 0xFF) {
                ((EspGrenadeSlot *)g_esp_cur_slot)->pos_y -= 470;
            }
            esp_spawn_deferred((off + 0x1700) | 0x031F0000, 0, &k_gte_identity_mtx, &((EspGrenadeSlot *)g_esp_cur_slot)->pos_x);
            esp_spawn_deferred((off + 0x1F00) | 0x040C0000, 0, &k_gte_identity_mtx, &((EspGrenadeSlot *)g_esp_cur_slot)->pos_x);
            esp_spawn_deferred((off + 0x1700) | 0x041D0000, 0, &k_gte_identity_mtx, &((EspGrenadeSlot *)g_esp_cur_slot)->pos_x);
            ((EspGrenadeSlot *)g_esp_cur_slot)->step = 1;
            break;
        case ESP_GRENADE_EXPL_WAIT_1:
            ((EspGrenadeSlot *)g_esp_cur_slot)->step = 2;
            break;
        case ESP_GRENADE_EXPL_WAIT_2:
            ((EspGrenadeSlot *)g_esp_cur_slot)->step = 3;
            break;
        case ESP_GRENADE_EXPL_WAIT_3:
            ((EspGrenadeSlot *)g_esp_cur_slot)->step = 4;
            break;
        case ESP_GRENADE_EXPL_FINISH:
            if (((EspGrenadeSlot *)g_esp_cur_slot)->owner_flag == 0xFF) {
                ((EspGrenadeSlot *)g_esp_cur_slot)->pos_y -= 600;
            }
            esp_spawn_deferred(0x04152700, 0, &k_gte_identity_mtx, &((EspGrenadeSlot *)g_esp_cur_slot)->pos_x);
            {
                EspGrenadeSlot *p = (EspGrenadeSlot *)g_esp_cur_slot;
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
    obj = (EspFlameSlot *)g_esp_cur_slot;
    switch (obj->step) {
    case ESP_FLAME_EXPL_DETONATE:
        saved.x = obj->world_pos.x;
        saved.y = obj->world_pos.y;
        saved.z = obj->world_pos.z;
        obj->step = 1;
        obj->flags = 0x8000;
        obj->world_pos.x = obj->pos_x;
        obj->world_pos.y = obj->pos_y;
        obj->world_pos.z = obj->pos_z;
        obj->active = 0;
        ((EspFlameSlot *)g_esp_cur_slot)->cmd_id = 0x30;
        sndmgr_queue_sfx_3d(0x01120001, &((EspFlameSlot *)g_esp_cur_slot)->world_pos);
        if (!(((EspFlameSlot *)g_esp_cur_slot)->flags & 0x80)) {
            wpn_check_box_hit_enemies(&((EspFlameSlot *)g_esp_cur_slot)->world_pos, ((EspFlameSlot *)g_esp_cur_slot)->rot_y, &blk.b[0], 0x2000A);
            saved.y += 0x708;
            wpn_check_box_hit_enemies(&((EspFlameSlot *)g_esp_cur_slot)->world_pos, ((EspFlameSlot *)g_esp_cur_slot)->rot_y, &blk.b[0], 0x2000A);
            saved.y += 0x708;
            esp_spawn_deferred(0x040C2800, 0, ((EspFlameSlot *)g_esp_cur_slot)->mtx_buf, 0);
            esp_spawn_deferred(0x041D2700, 0, ((EspFlameSlot *)g_esp_cur_slot)->mtx_buf, 0);

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * 0x300) + 0x1C00) | 0x05050000,
                                    (s16)(((EspFlameSlot *)g_esp_cur_slot)->rot_y + (u8)((u8)actor_rand_u8() % 40)),
                                    ((EspFlameSlot *)g_esp_cur_slot)->mtx_buf, 0);
            if (idx < 0xFFU) {
                g_esp_slot_pool[idx].scale += (u8)((u8)actor_rand_u8() % 25);
                g_esp_slot_pool[idx].anim_timer += actor_rand_u8() & 7;
                g_esp_slot_pool[idx].mode = 1;
            }

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * 0x300) + 0x1C00) | 0x05050000,
                                    (s16)(((EspFlameSlot *)g_esp_cur_slot)->rot_y + (u8)((u8)actor_rand_u8() % 80) + 0x190),
                                    ((EspFlameSlot *)g_esp_cur_slot)->mtx_buf, 0);
            if (idx < 0xFFU) {
                g_esp_slot_pool[idx].scale += (u8)((u8)actor_rand_u8() % 25);
                g_esp_slot_pool[idx].anim_timer += actor_rand_u8() & 7;
                g_esp_slot_pool[idx].mode = 1;
            }

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * 0x300) + 0x1C00) | 0x05050000,
                                    (s16)(((EspFlameSlot *)g_esp_cur_slot)->rot_y + (u8)((u8)actor_rand_u8() % 80) - 0x190),
                                    ((EspFlameSlot *)g_esp_cur_slot)->mtx_buf, 0);
            if (idx < 0xFFU) {
                g_esp_slot_pool[idx].scale += (u8)((u8)actor_rand_u8() % 25);
                g_esp_slot_pool[idx].anim_timer += actor_rand_u8() & 7;
                g_esp_slot_pool[idx].mode = 1;
            }
        } else {
            wpn_check_box_hit_enemies(&((EspFlameSlot *)g_esp_cur_slot)->world_pos, ((EspFlameSlot *)g_esp_cur_slot)->rot_y, &blk.b[8], 0x2000A);
            saved.y -= 0x708;
            wpn_check_box_hit_enemies(&((EspFlameSlot *)g_esp_cur_slot)->world_pos, ((EspFlameSlot *)g_esp_cur_slot)->rot_y, &blk.b[8], 0x2000A);
            saved.y += 0x708;
            esp_spawn_deferred(0x040C2800, 0, ((EspFlameSlot *)g_esp_cur_slot)->mtx_buf, 0);
            esp_spawn_deferred(0x041D2700, 0, ((EspFlameSlot *)g_esp_cur_slot)->mtx_buf, 0);
        }
        ((EspFlameSlot *)g_esp_cur_slot)->world_pos.x = saved.x;
        ((EspFlameSlot *)g_esp_cur_slot)->world_pos.y = saved.y;
        ((EspFlameSlot *)g_esp_cur_slot)->world_pos.z = saved.z;
        break;
    case ESP_FLAME_EXPL_CLEANUP:
        obj->cmd_id = 0;
        obj->active = 0;
        obj->flags = 0;
        break;
    }
}
