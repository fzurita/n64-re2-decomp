/* Merged Pure-C TU: ovl01/game/ovl01_mod_108 (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s8 f00;
    s8 f01;
    u8 f02;
    u8 pad03[0xF];
    u16 f12;
    u8 pad14[4];
    u16 f18;
    u8 pad1A[4];
    u8 f1E;
    u8 pad1F[3];
    u16 f22;
    u8 pad24[8];
    s16 f2C;
    u16 f2E;
    u8 pad30[0xA];
    u16 f3A;
    u8 pad3C[0x30];
    s32 f6C;
} Slot3FAA0;
typedef struct {
    s8 unk0;
    s8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0x14];
    s16 unk18;
    u8 pad1A[8];
    s16 unk22;
    u8 pad24[0x10];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u16 unk3A;
} S_800ebb94;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0x16];
    s16 f18;
    u8 pad1a[0x1a];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3a;
} S404d8;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[0x15];
    s16 f18;
    u8 pad1A[8];
    u16 f22;
    u8 pad24[8];
    u8 f2C[0xE];
    u16 f3A;
    u8 pad3C[0x30];
    s32 f6C;
} S_800ebb94_u4;
typedef struct { u8 pad_0[2]; u8 f_0x2; u8 pad_end[5]; } Elem40794;
typedef struct {
    u8 f_0x0; u8 f_0x1; u8 pad2[7]; s8 f_0x9; u8 padA[4]; s16 f_0xE;
    u8 pad10[0x10]; u8 f_0x20; u8 f_0x21; u8 pad22[0x12];
    s16 f_0x34; s16 f_0x36; s16 f_0x38; u8 pad3A[0x36]; Elem40794 *f_0x70;
} S_800ebb94_u5;

extern s32 D_800e9028;

extern u8 actor_rand_u8(void);
extern s32 aot_get_water_height_at(s32, s32);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);

void esp_cmd_water_geyser_sequence(void) {
    extern void esp_spawn_deferred(u32, s16, s32, s16 *);
    extern Slot3FAA0 *D_800ebb94;

    u8 st;
    u8 flags;

    st = D_800ebb94->f02;
    flags = D_800ebb94->f1E & 0xF8;
    switch (st) {
    case 0:
        {
            Slot3FAA0 *p = D_800ebb94;
            p->f02 = 1;
            p->f18 = 0x8002;
        }
        D_800ebb94->f12 = D_800ebb94->f2E;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 180) / 100), D_800ebb94->f22 + (actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E -= (D_800ebb94->f3A * 300) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 150) / 100), D_800ebb94->f22 + (actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E -= (D_800ebb94->f3A * 290) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 120) / 100), D_800ebb94->f22 + (actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 1:
        D_800ebb94->f02 = 2;
        D_800ebb94->f2E -= (D_800ebb94->f3A * 260) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 115) / 100), D_800ebb94->f22 + (actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E -= (D_800ebb94->f3A * 230) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | D_800ebb94->f3A, D_800ebb94->f22 + (actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 2:
        D_800ebb94->f02 = 3;
        D_800ebb94->f2E -= (D_800ebb94->f3A * 190) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 90) / 100), D_800ebb94->f22 + (actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 3:
        D_800ebb94->f02 = 4;
        D_800ebb94->f2E += (D_800ebb94->f3A * 190) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 90) / 100), D_800ebb94->f22 + (actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E += (D_800ebb94->f3A * 230) / 4096;
        esp_spawn_deferred(((flags | 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 105) / 100), D_800ebb94->f22 + (actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 4:
        D_800ebb94->f2E += (D_800ebb94->f3A * 260) / 4096;
        esp_spawn_deferred(((flags + 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 110) / 100), D_800ebb94->f22 + (actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E += (D_800ebb94->f3A * 290) / 4096;
        esp_spawn_deferred(((flags + 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 140) / 100), D_800ebb94->f22 + (actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        D_800ebb94->f2E += (D_800ebb94->f3A * 300) / 4096;
        esp_spawn_deferred(((flags + 1) << 16) | 0x1A000000 | ((D_800ebb94->f3A * 170) / 100), D_800ebb94->f22 + (actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        esp_spawn_deferred(((flags + 4) << 16) | 0x1A000000 | D_800ebb94->f3A, D_800ebb94->f22, D_800ebb94->f6C, &D_800ebb94->f2C);
        {
            Slot3FAA0 *p = D_800ebb94;
            p->f01 = 0;
            p->f00 = 0;
            p->f18 = 0;
        }
        break;
    }
}

void esp_cmd_water_hit_ring_kill(void) {
    extern void esp_spawn_deferred(u32, s32, void *, s16 *);
    extern S_800ebb94 *D_800ebb94;

    s32 temp_v0;
    S_800ebb94 *p;

    temp_v0 = aot_get_water_height_at(D_800ebb94->unk34, D_800ebb94->unk38);
    if ((temp_v0 != 0) && (temp_v0 < D_800ebb94->unk36)) {
        esp_spawn_deferred(D_800ebb94->unk3A | 0x1A050000, D_800ebb94->unk22, &D_800e9028, &D_800ebb94->unk34);
    }
    p = D_800ebb94;
    p->unk1 = 0;
    p->unk0 = 0;
    p->unk18 = 0;
}

void esp_cmd_spawn_ripple_and_kill(void) {
    extern s32 esp_spawn_deferred();
    extern S404d8 *D_800ebb94;

    S404d8 *p = D_800ebb94;
    p->f01 = 0;
    p->f00 = 0;
    p->f18 = 0;
    esp_spawn_deferred(D_800ebb94->f3a | 0x14000000, 0, &D_800e9028, &D_800ebb94->f34);
}

void esp_cmd_periodic_droplet_emit(void) {
    extern s32 esp_spawn_deferred();
    extern s32 D_800ebb94;

    if (!((*(u16 *)((s8 *)(D_800ebb94) + (0x12))) & 3)) {
        esp_spawn_deferred((*(u16 *)((s8 *)(D_800ebb94) + (0x3A))) | 0x1C020000, (*(s16 *)((s8 *)(D_800ebb94) + (0x22))), &D_800e9028, D_800ebb94 + 0x2C);
    }
    (*(u16 *)((s8 *)(D_800ebb94) + (0x12))) = (u16) ((*(u16 *)((s8 *)(D_800ebb94) + (0x12))) + 1);
}

void esp_cmd_spark_burst_sequence(void) {
    extern void esp_spawn_deferred(s32, s16, s32, void *);
    extern S_800ebb94_u4 *D_800ebb94;

    S_800ebb94_u4 *p;
    switch (D_800ebb94->f2) {
    case 0:
        esp_spawn_deferred(D_800ebb94->f3A | 0x02060000, D_800ebb94->f22 + (u8)(actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 1:
    case 3:
        esp_spawn_deferred(D_800ebb94->f3A | 0x02060000, D_800ebb94->f22 + (u8)(actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        esp_spawn_deferred(D_800ebb94->f3A | 0x02060000, D_800ebb94->f22 + (u8)(actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        break;
    case 2:
    case 4:
    case 5:
        break;
    case 6:
        esp_spawn_deferred(D_800ebb94->f3A | 0x02060000, D_800ebb94->f22 + (u8)(actor_rand_u8() % 30) * 400, D_800ebb94->f6C, &D_800ebb94->f2C);
        p = D_800ebb94;
        p->f1 = 0;
        p->f0 = 0;
        p->f18 = 0;
        break;
    }
    D_800ebb94->f2++;
}

void esp_cmd_droplet_floor_splash(void) {
    extern S_800ebb94_u5 *D_800ebb94;

    s32 sp10[3];
    s32 var_a1;
    u8 *tab;
    var_a1 = aot_get_water_height_at(D_800ebb94->f_0x34, D_800ebb94->f_0x38);
    if (var_a1 != 0 && var_a1 < D_800ebb94->f_0x36) {
        S_800ebb94_u5 *p1, *p2;
        u32 off;
        D_800ebb94->f_0x21 = 8;
        off = D_800ebb94->f_0x21 * 8;
        tab = (u8 *)D_800ebb94->f_0x70;
        tab += off;
        D_800ebb94->f_0x20 = tab[2];
        p1 = D_800ebb94; p1->f_0x1 = 0; p1->f_0x0 = 0;
        p2 = D_800ebb94; p2->f_0x9 = 0; p2->f_0xE = 0;
        D_800ebb94->f_0x36 = var_a1;
        return;
    }
    sp10[0] = D_800ebb94->f_0x34;
    sp10[1] = D_800ebb94->f_0x36;
    sp10[2] = D_800ebb94->f_0x38;
    var_a1 = sca_query_floor_ceil_y(sp10, 2, 0x2000, 1);
    if (var_a1 < D_800ebb94->f_0x36) {
        S_800ebb94_u5 *p1, *p2;
        u32 off;
        D_800ebb94->f_0x21 = 8;
        off = D_800ebb94->f_0x21 * 8;
        tab = (u8 *)D_800ebb94->f_0x70;
        tab += off;
        D_800ebb94->f_0x20 = tab[2];
        p1 = D_800ebb94; p1->f_0x1 = 0; p1->f_0x0 = 0;
        p2 = D_800ebb94; p2->f_0x9 = 0; p2->f_0xE = 0;
        D_800ebb94->f_0x36 = var_a1;
    }
}

void esp_cmd_unused_slot_a(void) {

}

void esp_cmd_unused_slot_b(void) {

}

void esp_cmd_unused_slot_c(void) {

}

void esp_cmd_unused_slot_d(void) {

}

void esp_cmd_unused_slot_e(void) {

}

void esp_cmd_unused_slot_f(void) {

}

void esp_cmd_unused_slot_g(void) {

}

void esp_cmd_unused_slot_h(void) {

}
