#include "common.h"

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
    u32 f00;
    u8 pad04[0x4];
    u8 f08[0x14];
    s32 f1C;
    s32 f20;
    s32 f24;
    s16 f28;
    s16 f2A;
    s16 f2C;
    s16 f2E;
    s16 f30;
    s16 f32;
    u8 pad34[0x4];
    u8 f38[0x2C];
    void *f64;
    u8 pad68[0xA9];
    u8 f111;
    u8 pad112[0xC];
    s16 f11E;
    u8 pad120[0xC];
    void *f12C;
    u32 f130;
    u32 f134;
    u8 pad138[0x40];
} Part;

typedef struct {
    u32 f00;
    u8 pad04[0x62];
    s16 f66;
    u8 pad68[0x1CC];
    Part *f234;
    u8 pad238[0x9F];
    u8 f2D7;
    u8 f2D8;
    u8 f2D9;
    u8 pad2DA[0x2];
    s16 f2DC;
    s16 f2DE;
    s16 f2E0;
} Work;

typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
    u8 pad1[0x19CB4 - 0x19AE8];
    u8 *f19CB4;
} S_c76b0;

extern u32 actor_rand_u8(void);
extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);
extern s32 gte_sqrt_u32(s32);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void gte_mul_matrix_asm(void *, MATRIX *);
extern void mirror_calc_rel_matrix(void *, void *, void *);
extern void sndmgr_queue_actor_sfx(s32, Work *);
extern S_c76b0 g_game_state;

void zombie_update_severed_arm(Work *arg0) {
    SVECTOR sv;
    MATRIX mtx;
    Part *p = &arg0->f234[(arg0->f2D9 >> 1) * 3 + 9];

    switch (arg0->f2D8) {
    case 0:
        break;
    case 1:
        p->f130 = 0x30;
        p->f134 = 0x00101020;
        p[0].f00 |= 0x9280;
        p[1].f00 |= 0x9200;
        p[2].f00 |= 0x9200;
        p[0].f00 |= 0x80;
        p->f64 = g_game_state.f19CB4 + 0x38;
        p->f12C = g_game_state.f19CB4;
        mirror_calc_rel_matrix(g_game_state.f19CB4 + 0x38, p->f38, p->f08);
        mirror_calc_rel_matrix(g_game_state.f19CB4 + 0x38, p[2].f38, &mtx);
        arg0->f2DC = mtx.t[0] >> 1;
        arg0->f2DE = mtx.t[1] + 0xC8;
        arg0->f2E0 = mtx.t[2] >> 1;
        arg0->f2D8 = 2;
        arg0->f2D7 = 0x3C;
        sndmgr_queue_actor_sfx(9, arg0);
        if (gte_sqrt_u32(arg0->f2DC * arg0->f2DC + arg0->f2E0 * arg0->f2E0) > 0x320) {
            arg0->f2D8 = 3;
            break;
        }
    case 2:
        if (--arg0->f2D7 == 0xFF) {
            arg0->f2D8 = 3;
        }
        mirror_calc_rel_matrix(g_game_state.f19CB4 + 0x38, p[2].f38, &mtx);
        p->f1C += arg0->f2DC - mtx.t[0];
        p->f20 += arg0->f2DE - mtx.t[1];
        p->f24 += arg0->f2E0 - mtx.t[2];
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = (actor_rand_u8() & 0xF) * (1 - ((arg0->f2D7 & 1) << 1)) - 8;
        gte_rot_matrix_yxz(&sv, &mtx);
        gte_mul_matrix_asm(p->f08, &mtx);
        if (!(arg0->f2D7 & 3)) {
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | ((actor_rand_u8() & 0xFF) + 0xC18), arg0->f66, p->f38, NULL);
            sv.vx = 0;
            sv.vy = -0x1F4;
            sv.vz = (arg0->f2D9 >> 1) * 0x1F4 - 0xFA;
            p = arg0->f234;
            esp_spawn_basic((actor_rand_u8() & 1) | 0xC18, arg0->f66, p->f38, &sv);
        }
        break;
    case 3:
        p->f00 |= 0x1062;
        p->f28 = arg0->f66 + 0x800;
        p->f2A = -0x14;
        p->f11E = 0;
        p->f2C = 0;
        p->f111 = 0x1E;
        p->f2E = 0;
        p->f30 = g_game_state.f19AE6 + ((~arg0->f2D9 & 1) << 11);
        p->f32 = -0x400;
        arg0->f2D8 = 4;
        break;
    case 4:
        break;
    }
}
