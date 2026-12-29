/* Merged Pure-C TU: ovl01/game/ovl01_mod_106 (2 TUs, profile=gcc281_o2_asn64) */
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
    u8 f0;
    u8 f1;
    u8 pad2[9];
    u8 fB;
    u8 padC[6];
    u16 f12;
    u8 pad14[4];
    u16 f18;
    u8 pad1A[4];
    u8 f1E;
    u8 pad1F[3];
    s16 f22;
    u8 pad24[0x10];
    s16 f34;
    s16 f36;
    s16 f38;
} Ent3c61c;
typedef struct {
    s32 x, y, z;
} Vec32;
typedef struct {
    u8 b[16];
} Blk16U;
typedef struct {
    s8 f_0x0;
    s8 f_0x1;
    u8 pad_2[0x10];
    u16 f_0x12;
    u8 pad_14[4];
    u16 f_0x18;
    u8 pad_1A[8];
    s16 f_0x22;
    u8 pad_24[0x10];
    s16 f_0x34;
    s16 f_0x36;
    s16 f_0x38;
    u8 pad_3A[0x12];
    u8 f_0x4C[0x14];
    Vec32 f_0x60;
} Obj3C;
typedef struct {
    u8 pad_0[9];
    u8 f_0x9;
    u8 pad_A[2];
    u16 f_0xC;
    u8 pad_E[0x3C];
    s16 f_0x4A;
    u8 pad_4C[0x30];
} Ent3C;

extern s32 D_800e9028;
extern Blk16U D_800b8774;
extern Ent3C D_800ebda8[];

extern u32 actor_rand_u8(void);

void esp_cmd_grenade_explosion(void) {
    extern void esp_spawn_deferred(u32, s32, void *, s16 *);
    extern void wpn_check_box_hit_enemies(VECTOR *, s16, SVECTOR *, u32);
    extern void sndmgr_queue_sfx_3d(u32, VECTOR *);
    extern Ent3c61c *D_800ebb94;

    VECTOR pos;
    SVECTOR tbl[2] = {
        { -2000, 0, 1000, 500 },
        { -1000, 0, 500, 250 },
    };
    u16 off;

    switch (D_800ebb94->f12) {
        case 0:
            {
                s32 idx;
                idx = D_800ebb94->f1E - 12;
                pos.vx = D_800ebb94->f34;
                pos.vy = D_800ebb94->f36;
                pos.vz = D_800ebb94->f38;
                D_800ebb94->f18 = 0x8400;
                D_800ebb94->f0 = 0;
                D_800ebb94->f1 = 47;
                off = idx * 0xA00;
            }
            if (D_800ebb94->f1E == 12) {
                sndmgr_queue_sfx_3d(0x01110001, &pos);
                wpn_check_box_hit_enemies(&pos, D_800ebb94->f22, &tbl[D_800ebb94->f1E - 12], 0x10020009);
                pos.vy += 900;
                wpn_check_box_hit_enemies(&pos, D_800ebb94->f22, &tbl[D_800ebb94->f1E - 12], 0x10020009);
            } else {
                sndmgr_queue_sfx_3d(0x01140001, &pos);
            }
            if (D_800ebb94->fB == 0xFF) {
                D_800ebb94->f36 -= 470;
            }
            esp_spawn_deferred((off + 0x1700) | 0x031F0000, 0, &D_800e9028, &D_800ebb94->f34);
            esp_spawn_deferred((off + 0x1F00) | 0x040C0000, 0, &D_800e9028, &D_800ebb94->f34);
            esp_spawn_deferred((off + 0x1700) | 0x041D0000, 0, &D_800e9028, &D_800ebb94->f34);
            D_800ebb94->f12 = 1;
            break;
        case 1:
            D_800ebb94->f12 = 2;
            break;
        case 2:
            D_800ebb94->f12 = 3;
            break;
        case 3:
            D_800ebb94->f12 = 4;
            break;
        case 4:
            if (D_800ebb94->fB == 0xFF) {
                D_800ebb94->f36 -= 600;
            }
            esp_spawn_deferred(0x04152700, 0, &D_800e9028, &D_800ebb94->f34);
            {
                Ent3c61c *p = D_800ebb94;
                p->f1 = 0;
                p->f0 = 0;
                p->f18 = 0;
            }
            break;
    }
}

void esp_cmd_flame_round_explosion(void) {
    extern u32 esp_spawn_deferred(s32, s16, void *, s32);
    extern void wpn_check_box_hit_enemies(Vec32 *, s16, void *, s32);
    extern void sndmgr_queue_sfx_3d(s32, Vec32 *);
    extern Obj3C *D_800ebb94;

    Vec32 saved;
    Blk16U blk;
    Obj3C *obj;
    u32 idx;

    blk = D_800b8774;
    obj = D_800ebb94;
    switch (obj->f_0x12) {
    case 0:
        saved.x = obj->f_0x60.x;
        saved.y = obj->f_0x60.y;
        saved.z = obj->f_0x60.z;
        obj->f_0x12 = 1;
        obj->f_0x18 = 0x8000;
        obj->f_0x60.x = obj->f_0x34;
        obj->f_0x60.y = obj->f_0x36;
        obj->f_0x60.z = obj->f_0x38;
        obj->f_0x0 = 0;
        D_800ebb94->f_0x1 = 0x30;
        sndmgr_queue_sfx_3d(0x01120001, &D_800ebb94->f_0x60);
        if (!(D_800ebb94->f_0x18 & 0x80)) {
            wpn_check_box_hit_enemies(&D_800ebb94->f_0x60, D_800ebb94->f_0x22, &blk.b[0], 0x2000A);
            saved.y += 0x708;
            wpn_check_box_hit_enemies(&D_800ebb94->f_0x60, D_800ebb94->f_0x22, &blk.b[0], 0x2000A);
            saved.y += 0x708;
            esp_spawn_deferred(0x040C2800, 0, D_800ebb94->f_0x4C, 0);
            esp_spawn_deferred(0x041D2700, 0, D_800ebb94->f_0x4C, 0);

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * 0x300) + 0x1C00) | 0x05050000,
                                    (s16)(D_800ebb94->f_0x22 + (u8)((u8)actor_rand_u8() % 40)),
                                    D_800ebb94->f_0x4C, 0);
            if (idx < 0xFFU) {
                D_800ebda8[idx].f_0xC += (u8)((u8)actor_rand_u8() % 25);
                D_800ebda8[idx].f_0x9 += actor_rand_u8() & 7;
                D_800ebda8[idx].f_0x4A = 1;
            }

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * 0x300) + 0x1C00) | 0x05050000,
                                    (s16)(D_800ebb94->f_0x22 + (u8)((u8)actor_rand_u8() % 80) + 0x190),
                                    D_800ebb94->f_0x4C, 0);
            if (idx < 0xFFU) {
                D_800ebda8[idx].f_0xC += (u8)((u8)actor_rand_u8() % 25);
                D_800ebda8[idx].f_0x9 += actor_rand_u8() & 7;
                D_800ebda8[idx].f_0x4A = 1;
            }

            idx = (u8)esp_spawn_deferred((((actor_rand_u8() & 7) * 0x300) + 0x1C00) | 0x05050000,
                                    (s16)(D_800ebb94->f_0x22 + (u8)((u8)actor_rand_u8() % 80) - 0x190),
                                    D_800ebb94->f_0x4C, 0);
            if (idx < 0xFFU) {
                D_800ebda8[idx].f_0xC += (u8)((u8)actor_rand_u8() % 25);
                D_800ebda8[idx].f_0x9 += actor_rand_u8() & 7;
                D_800ebda8[idx].f_0x4A = 1;
            }
        } else {
            wpn_check_box_hit_enemies(&D_800ebb94->f_0x60, D_800ebb94->f_0x22, &blk.b[8], 0x2000A);
            saved.y -= 0x708;
            wpn_check_box_hit_enemies(&D_800ebb94->f_0x60, D_800ebb94->f_0x22, &blk.b[8], 0x2000A);
            saved.y += 0x708;
            esp_spawn_deferred(0x040C2800, 0, D_800ebb94->f_0x4C, 0);
            esp_spawn_deferred(0x041D2700, 0, D_800ebb94->f_0x4C, 0);
        }
        D_800ebb94->f_0x60.x = saved.x;
        D_800ebb94->f_0x60.y = saved.y;
        D_800ebb94->f_0x60.z = saved.z;
        break;
    case 1:
        obj->f_0x1 = 0;
        obj->f_0x0 = 0;
        obj->f_0x18 = 0;
        break;
    }
}
