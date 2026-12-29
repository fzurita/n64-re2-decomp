/* Merged Pure-C TU: ovl01/game/ovl01_mod_104 (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x34];
    s16 f34;
    s16 f36;
    s16 f38;
} S39b5c_a;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    s8 f03;
    s8 f04;
    s8 f05;
    u8 pad06[0x2a];
    s32 f30;
    s32 f34;
    s32 f38;
} S39b5c_b;
typedef struct {
    u8 f0[2];
    u8 f2;
    u8 f3[5];
} Sub8;
typedef struct {
    u8 f0[0x18];
} Sub18;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad1[8];
    u8 fB;
    u8 pad2[6];
    u16 f12;
    u16 f14;
    u8 pad3[2];
    u16 f18;
    u8 pad4[5];
    u8 f1F;
    u8 f20;
    u8 f21;
    u8 pad5[8];
    u16 f2A;
    u8 pad6[0x44];
    Sub8 *f70;
    u8 pad7[4];
    Sub18 *f78;
} S39ba8;
typedef struct {
    u8 pad0[2]; u8 f2; u8 pad3[8]; u8 fB; u8 padC[6];
    u16 f12; u16 f14; u16 f16; u16 f18; u8 pad1A[5];
    u8 f1F; u8 f20; u8 f21; u8 pad22[8]; u16 f2A; u8 pad2C[0x44];
    Sub8 *f70; u8 pad74[4]; Sub18 *f78;
} S_ebb94;
typedef struct {
    s8 unk0;
    s8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0x10];
    s32 unk14;
    s16 unk18;
    u8 pad1A[2];
    u8 unk1C;
    u8 pad1D[0x17];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u16 unk3A;
} S_800ebb94;
typedef struct {
    s8 unk0;
    s8 unk1;
    u8 unk2;
    u8 pad3[0x15];
    s16 unk18;
} S_800ebb94_u8;
typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0x12];
    u16 unk16;
    u8 pad18[3];
    s8 unk1B;
    u8 pad1C[2];
    u8 unk1E;
    u8 pad1F[0x15];
    s16 unk34;
    s16 unk36;
    s16 unk38;
} S_800ebb94_u9;
typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 pad3[5];
} Sub8_u10;
typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 f03;
    u16 f04;
    u8 pad06[5];
    u8 f0B;
    u8 pad0C[6];
    u16 f12;
    u16 f14;
    u8 pad16[10];
    u8 f20;
    u8 f21;
    u8 pad22[10];
    u16 f2C;
    u16 f2E;
    u16 f30;
    u8 pad32[0x12];
    s16 f44;
    s16 f46;
    u8 pad48[0x28];
    Sub8_u10 *f70;
} Struct7C;
typedef struct {
    u8 pad0[0xE];
    u16 fe;
    s16 f10;
    u8 pad1[1];
    u8 f13;
    u8 pad2[4];
    u16 f18;
    u8 pad3[4];
    u8 f1e;
    u8 pad4[1];
    u8 f20;
    u8 f21;
    u8 pad5[0x70 - 0x22];
    u8 *f70;
} S3a154;
typedef struct {
    u8 pad0[8];
    s8 f08;
    s8 f09;
    s8 f0a;
    u8 pad1[1];
    s16 f0c;
    s16 f0e;
    s16 f10;
    u8 pad2[0x3A - 0x12];
    u16 f3a;
} S3a21c;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[6];
    s8 f9;
    u8 padA;
    u8 fB;
    s16 fC;
    s16 fE;
    u8 pad10[0xB];
    s8 f1B;
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 pad1F[2];
    u8 f21;
    s16 f22;
    u8 pad24[8];
    s16 f2C[3];
    u8 pad32[8];
    u16 f3A;
    u8 pad3C[0x30];
    s32 f6C;
    u8 pad70[0xC];
} S_800ebb94_u14;
typedef struct {
    u8 pad0[0x120];
    s32 x, y, z;
} Target3A;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[0xE];
    u16 f12;
    u8 pad14[4];
    u16 f18;
    u8 pad1A[8];
    s16 f22;
    u8 pad24[8];
    u16 f2C;
    u16 f2E;
    u16 f30;
    u8 pad32[2];
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x12];
    u8 f4C[0x30];
} Work3A;
typedef struct {
    u8 pad0[0x44];
    s16 f44;
    s16 f46;
    s16 f48;
    u8 pad4A[0x32];
} Eff7C;
typedef struct {
    s16 v[4];
} Pair8;

extern S39b5c_b D_80131780;
extern s32 D_800e9028;
extern void (*D_800eb9b0[])(s32);
extern s32 D_8011270c;
extern Pair8 D_800b8710;
extern Target3A *D_800e13a4;

extern s32 camutil_bswap16();
extern u32 actor_rand_u8(void);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s32 aot_get_water_height_at(s32, s32);
extern s32 esp_cmd_kill_on_wall_hit();
extern void fade_start_channel(s32, s32, s32, s32);
extern void fade_set_channel_rect(s32, s32, s32, s32);
extern void fade_stop_channel(s32);
extern u32 gte_sqrt_u32(s32);
extern void wpn_check_box_hit_enemies(s32 *, s32, Pair8 *, s32);
extern s16 sndmgr_atan2_angle(s32, s32, s32, s32);

void esp_unpack_script_frame(void *arg0, void *arg1) {
    (*(s32 *)(arg0)) = (s32) (*(s32 *)(arg1));
    (*(s16 *)((s8 *)(arg0) + (4))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (4))));
    (*(s16 *)((s8 *)(arg0) + (6))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (6))));
    (*(s32 *)((s8 *)(arg0) + (8))) = (s32) (*(s32 *)((s8 *)(arg1) + (8)));
    (*(s16 *)((s8 *)(arg0) + (0xC))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0xC))));
    (*(s16 *)((s8 *)(arg0) + (0xE))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0xE))));
    (*(s16 *)((s8 *)(arg0) + (0x10))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0x10))));
    (*(s16 *)((s8 *)(arg0) + (0x12))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0x12))));
    (*(s16 *)((s8 *)(arg0) + (0x14))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0x14))));
    (*(s16 *)((s8 *)(arg0) + (0x16))) = camutil_bswap16((*(s16 *)((s8 *)(arg1) + (0x16))));
}

void esp_emit_dynamic_light(u8 arg0, u8 arg1, u8 arg2) {
    extern S39b5c_a *D_800ebb94;

    D_80131780.f30 = D_800ebb94->f34;
    D_80131780.f34 = D_800ebb94->f36;
    D_80131780.f38 = D_800ebb94->f38;
    D_80131780.f03 = arg0;
    D_80131780.f04 = arg1;
    D_80131780.f05 = arg2;
    D_80131780.f02 = 0;
    D_80131780.f01 = 0x11;
}

void esp_cmd_nop(void) {

}

void esp_cmd_next_keyframe(void) {
    extern S39ba8 *D_800ebb94;

    u32 off;
    Sub8 *base;

    D_800ebb94->f18 = D_800ebb94->f12;
    D_800ebb94->f2A |= D_800ebb94->f14;
    D_800ebb94->f21 = D_800ebb94->f2;
    off = D_800ebb94->f21 * 8;
    base = D_800ebb94->f70;
    D_800ebb94->f20 = ((Sub8 *)((u8 *)base + off))->f2;
    D_800ebb94->f1F += D_800ebb94->fB;
    esp_unpack_script_frame(D_800ebb94, &D_800ebb94->f78[D_800ebb94->f1F]);
}

void esp_cmd_next_keyframe_rand(void) {
    extern S_ebb94 *D_800ebb94;

    u32 off;
    Sub8 *base;
    D_800ebb94->f18 = D_800ebb94->f12;
    D_800ebb94->f2A |= D_800ebb94->f14;
    D_800ebb94->f21 = D_800ebb94->f2 + ((s32)(actor_rand_u8() & 0xFF) % (s32)(D_800ebb94->f16 + 1));
    off = D_800ebb94->f21 * 8;
    base = D_800ebb94->f70;
    D_800ebb94->f20 = ((Sub8 *)((u8 *)base + off))->f2;
    D_800ebb94->f1F += D_800ebb94->fB;
    esp_unpack_script_frame(D_800ebb94, &D_800ebb94->f78[D_800ebb94->f1F]);
}

void esp_cmd_wait_then_advance(void) {
    extern s32 D_800ebb94;

    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(D_800ebb94) + (3)));
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(D_800ebb94) + (3))) = (u8) (temp_v0 - 1);
        return;
    }
    (*(u8 *)((s8 *)(D_800ebb94) + (0x1F))) = (u8) ((*(u8 *)((s8 *)(D_800ebb94) + (0x1F))) + (*(u8 *)((s8 *)(D_800ebb94) + (0xB))));
    esp_unpack_script_frame(D_800ebb94, (*(s32 *)((s8 *)(D_800ebb94) + (0x78))) + ((*(u8 *)((s8 *)(D_800ebb94) + (0x1F))) * 0x18));
}

void esp_cmd_wait_then_keyframe(void) {
    extern s32 D_800ebb94;

    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(D_800ebb94) + (3)));
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(D_800ebb94) + (3))) = (u8) (temp_v0 - 1);
        return;
    }
    esp_cmd_next_keyframe();
}

void esp_cmd_check_floor_water_hit(void) {
    extern void esp_spawn_deferred(u32, s32, void *, s16 *);
    extern S_800ebb94 *D_800ebb94;

    s32 sp10[3];
    s32 temp_v0;
    s32 res;
    S_800ebb94 *p;

    temp_v0 = aot_get_water_height_at(D_800ebb94->unk34, D_800ebb94->unk38);
    if ((temp_v0 != 0) && (temp_v0 < D_800ebb94->unk36)) {
        esp_spawn_deferred(D_800ebb94->unk3A | 0x1A010000, 0, &D_800e9028, &D_800ebb94->unk34);
        p = D_800ebb94;
        p->unk1 = 0;
        p->unk0 = 0;
        p->unk18 = 0;
        if (D_800ebb94->unk1C == 0x1D) {
            D_800eb9b0[D_800ebb94->unk2]((s32)D_800ebb94);
        }
    } else {
        sp10[0] = D_800ebb94->unk34;
        sp10[1] = D_800ebb94->unk36;
        sp10[2] = D_800ebb94->unk38;
        res = sca_query_floor_ceil_y(sp10, 2, 0x2000, 0);
        if (res < sp10[1]) {
            D_800eb9b0[D_800ebb94->unk2](res);
            return;
        }
        if (D_8011270c != 0) {
            if (res != D_800ebb94->unk14) {
                D_800eb9b0[D_800ebb94->unk2](res);
            } else {
                D_800eb9b0[D_800ebb94->unk3](res);
            }
            return;
        }
        D_800ebb94->unk14 = res;
    }
}

void esp_cmd_countdown_kill(void) {
    extern S_800ebb94_u8 *D_800ebb94;

    S_800ebb94_u8 *p = D_800ebb94;
    if (p->unk2 != 0) {
        p->unk2 -= 1;
        return;
    }
    p->unk1 = 0;
    p->unk0 = 0;
    p->unk18 = 0;
}

void esp_cmd_play_sfx_advance(void) {
    extern void sndmgr_queue_sfx_3d(u32, s32 *);
    extern S_800ebb94_u9 *D_800ebb94;
    extern u8 D_80131781;

    s32 sp10[3];
    u32 id;
    S_800ebb94_u9 *p;

    D_800ebb94->unk1E += D_800ebb94->unk3;
    p = D_800ebb94;
    id = p->unk16;
    sp10[0] = p->unk34;
    sp10[1] = p->unk36;
    sp10[2] = p->unk38;
    id = (id << 16) + 1;
    if (p->unk1B != 0) {
        sndmgr_queue_sfx_3d(0x031F0001, sp10);
    } else {
        sndmgr_queue_sfx_3d(id, sp10);
        D_80131781 = 1;
    }
    esp_cmd_next_keyframe();
}

void esp_cmd_jitter_scale_and_pos(void) {
    extern Struct7C *D_800ebb94;

    esp_cmd_next_keyframe();
    D_800ebb94->f04 += (u8)((u8)actor_rand_u8() % 5U) << 9;
    D_800ebb94->f21 += actor_rand_u8() & 1;
    {
        u8 *q = (u8 *)D_800ebb94->f70;
        q += D_800ebb94->f21 * 8;
        D_800ebb94->f20 = q[2];
    }
    D_800ebb94->f2C += (s8)D_800ebb94->f02;
    D_800ebb94->f2E += (s8)D_800ebb94->f03;
    D_800ebb94->f30 += (s8)D_800ebb94->f0B;
    D_800ebb94->f44 = D_800ebb94->f12 + (u8)((u8)actor_rand_u8() % 5U) * 3;
    D_800ebb94->f46 = D_800ebb94->f14 + (u8)((u8)actor_rand_u8() % 5U) * 3;
}

void esp_cmd_grow_width_wall_kill(void) {
    extern s32 D_800ebb94;

    (*(u16 *)((s8 *)(D_800ebb94) + (4))) = (u16) ((*(u16 *)((s8 *)(D_800ebb94) + (4))) + 0x100);
    esp_cmd_kill_on_wall_hit();
}

void esp_cmd_set_anim_rand_vel(void) {
    extern S3a154 *D_800ebb94;

    S3a154 *p = D_800ebb94;
    u8 *q;
    p->f21 = p->f13;
    p->f18 = 0x8003;
    q = D_800ebb94->f70;
    q += D_800ebb94->f21 * 8;
    D_800ebb94->f20 = q[2];
    if (D_800ebb94->f1e != 6) {
        D_800ebb94->f10 = (actor_rand_u8() & 3) * 5;
        D_800ebb94->fe -= ((u8)(actor_rand_u8() & 0xFF) % 3U) * 10;
    }
}

void esp_cmd_scale_vel_by_size(void) {
    extern S3a21c *D_800ebb94;

    esp_cmd_next_keyframe();
    D_800ebb94->f08 = (D_800ebb94->f08 * D_800ebb94->f3a) / 3000;
    D_800ebb94->f09 = (D_800ebb94->f09 * D_800ebb94->f3a) / 3000;
    D_800ebb94->f0a = (D_800ebb94->f0a * D_800ebb94->f3a) / 3000;
    D_800ebb94->f0c = (D_800ebb94->f0c * D_800ebb94->f3a) / 3000;
    D_800ebb94->f0e = (D_800ebb94->f0e * D_800ebb94->f3a) / 3000;
    D_800ebb94->f10 = (D_800ebb94->f10 * D_800ebb94->f3a) / 3000;
}

void esp_cmd_trail_chain_spawn(void) {
    extern u8 esp_spawn_deferred(u32, s32, s32, s16 *);
    extern S_800ebb94_u14 *D_800ebb94;
    extern S_800ebb94_u14 D_800ebda8[];

    if (D_800ebb94->fB != 0) {
        if (D_800ebb94->f1B < 10 && D_800ebb94->f21 == D_800ebb94->f2) {
            S_800ebb94_u14 *e;
            D_800ebb94->f1B++;
            e = D_800ebb94;
            if (e->f1B >= 6) {
                u8 id = esp_spawn_deferred((e->f1C << 24) | (e->f1E << 16) | ((e->f3A * 800) / 1000), e->f22, e->f6C, e->f2C);
                if (id < 255) {
                    do {
                        u32 off = id * sizeof(S_800ebb94_u14);
                        u8 *base = (u8 *)D_800ebda8;
                        S_800ebb94_u14 *dst = (S_800ebb94_u14 *)(base + off);
                        dst->f1D = D_800ebb94->f1D;
                        dst->f1B = D_800ebb94->f1B;
                    } while (0);
                }
            } else {
                u8 id = esp_spawn_deferred((e->f1C << 24) | (e->f1E << 16) | e->f3A, e->f22, e->f6C, e->f2C);
                if (id < 255) {
                    do {
                        u32 off = id * sizeof(S_800ebb94_u14);
                        u8 *base = (u8 *)D_800ebda8;
                        S_800ebb94_u14 *dst = (S_800ebb94_u14 *)(base + off);
                        dst->f1D = D_800ebb94->f1D;
                        dst->f1B = D_800ebb94->f1B;
                    } while (0);
                }
            }
        }
        if (D_800ebb94->f21 >= 19) {
            D_800ebb94->f3A = (D_800ebb94->f3A * 980) / 1000;
            D_800ebb94->f9 = 0;
        }
        if (D_800ebb94->f21 >= 21) {
            D_800ebb94->fE = 0;
        }
    } else if (D_800ebb94->f21 == D_800ebb94->f2) {
        u8 id = esp_spawn_deferred((D_800ebb94->f1C << 24) | (D_800ebb94->f1E << 16) | D_800ebb94->f3A, D_800ebb94->f22, D_800ebb94->f6C, D_800ebb94->f2C);
        if (id < 255) {
            do {
                u32 off = id * sizeof(S_800ebb94_u14);
                u8 *base = (u8 *)D_800ebda8;
                S_800ebb94_u14 *dst = (S_800ebb94_u14 *)(base + off);
                dst->f1D = D_800ebb94->f1D;
                dst->f1B = D_800ebb94->f1B;
            } while (0);
        }
    }
}

void esp_cmd_activate_sprite_only(void) {
    extern s32 D_800ebb94;

    (*(u16 *)((s8 *)(D_800ebb94) + (0x18))) = 0xA003;
    (*(s8 *)(D_800ebb94)) = 0;
}

void esp_cmd_spark_shot_beam(void) {
    extern u8 esp_spawn_deferred(u32, s16, void *, u16 *);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern Work3A *D_800ebb94;
    extern Eff7C D_800ebda8[];
    extern u8 D_80131781[];

    u16 sp10[3];
    s32 sp18[3];
    Pair8 sp28 = D_800b8710;
    Target3A *tgt;
    s32 dy, dx, dz, step_y;
    u32 dist, steps;
    s32 ang;

    switch (D_800ebb94->f2) {
        case 0: {
            s32 ty, dy2;
            s16 tmp_ang;
            D_800ebb94->f18 = D_800ebb94->f12;
            D_80131781[0] = 1;
            sp18[0] = D_800ebb94->f34;
            sp18[1] = D_800ebb94->f36;
            sp18[2] = D_800ebb94->f38;
            sndmgr_queue_sfx_3d(0x01100001, sp18);
            tgt = D_800e13a4;
            wpn_check_box_hit_enemies(&tgt->x, D_800ebb94->f22, &sp28, 0x3000E);
            ty = tgt->y;
            dy = 0;
            if (sp18[1] < ty) {
                dy = (ty - sp18[1]) / 5;
            } else if (ty < sp18[1]) {
                dy = (sp18[1] - ty) / 5;
            }
            dx = tgt->x - D_800ebb94->f34;
            if (dx < 0) dx = -dx;
            sp18[0] = dx;
            dy2 = tgt->y - D_800ebb94->f36;
            if (dy2 < 0) dy2 = -dy2;
            sp18[1] = dy2;
            dz = tgt->z - D_800ebb94->f38;
            if (dz < 0) dz = -dz;
            sp18[2] = dz;
            {
                u32 d1 = gte_sqrt_u32(dx * dx + dz * dz);
                dist = gte_sqrt_u32(sp18[1] * sp18[1] + d1 * gte_sqrt_u32(sp18[0] * sp18[0] + sp18[2] * sp18[2]));
            }
            tmp_ang = sndmgr_atan2_angle(D_800ebb94->f34, D_800ebb94->f38, tgt->x, tgt->z);
            steps = dist / 432U;
            ang = tmp_ang - D_800ebb94->f22;
            sp10[0] = D_800ebb94->f2C;
            sp10[1] = D_800ebb94->f2E;
            sp10[2] = D_800ebb94->f30;
            if (steps == 0) {
                steps = 1;
            }
            step_y = (u32)(tgt->y - D_800ebb94->f36) / steps;
            do {
                u32 idx;
                steps--;
                idx = esp_spawn_deferred(0x06012600, (s16)ang, D_800ebb94->f4C, sp10);
                if (idx < 0xFFU) {
                    Eff7C *e = &D_800ebda8[idx];
                    s32 r, v;
                    e->f44 = ((u8)((actor_rand_u8() & 0xFFU) % 30U)) * 0xA - 0x96;
                    e->f46 = ((u8)((actor_rand_u8() & 0xFFU) % 50U)) * 0x28 - 0x3E8;
                    r = ((u8)((actor_rand_u8() & 0xFFU) % 20U)) * 0x1E + 0x338;
                    if (actor_rand_u8() & 2) {
                        s32 d = dy + 0x800;
                        v = r + d;
                    } else {
                        v = r + dy;
                    }
                    e->f48 = v;
                } else {
                    steps = 0;
                }
                sp10[1] += 0x1B0;
                sp10[0] -= step_y;
            } while (steps != 0);
            fade_start_channel(0x100, 0, 7, 1);
            fade_set_channel_rect(0, 0x2000, 0x8421, 0);
            break;
        }
        case 1:
            fade_set_channel_rect(0, 0x1800, 0x8421, 0);
            break;
        case 2:
            fade_set_channel_rect(0, 0x1600, 0x8421, 0);
            break;
        case 3:
            fade_stop_channel(0);
            break;
        case 4:
            fade_start_channel(0x100, 0, 7, 1);
            fade_set_channel_rect(0, 0x1400, 0x8421, 0);
            break;
        case 5:
            fade_set_channel_rect(0, 0x1200, 0x8421, 0);
            break;
        case 6: {
            Work3A *w;
            fade_stop_channel(0);
            w = D_800ebb94;
            w->f1 = 0;
            w->f0 = 0;
            w->f18 = 0;
            break;
        }
        case 7:
            break;
    }
    D_800ebb94->f2++;
}
