/* Merged Pure-C TU: ovl16/ovl16_mod_01 (19 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    u8 pad0[0x28];
    VECTOR pos;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x8];
    s32 f70;
    u8 pad74[0x12E];
    u8 f1A2;
    u8 pad1A3[0x12F];
    s16 f2D2;
} Work;
typedef struct {
    u8 pad0[0x199B8];
    s32 f199B8;
} GState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u1;
typedef struct {
    u32 f00;
    u8 pad04[0x24];
    VECTOR pos;
    u8 pad34[0x3C];
    s32 f70;
    u8 pad74[0x240];
    s8 f2B4;
    u8 pad2B5[7];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA[6];
    u16 f2D0;
    s16 f2D2;
    u16 f2D4;
} Work_u1;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u3;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVEC;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VEC;
typedef struct {
    u8 pad0[8];
    u16 attr;
} ScaData;
typedef struct {
    u8 pad_0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad_1[0x32];
    s16 cdir_y;
    u8 pad_2[0x8];
    s32 f_0x70;
    u8 pad_3[0x192];
    s8 f_0x206;
    u8 f_0x207;
    u8 pad_4[0xB4];
    ScaData *f_0x2BC;
} Work14;
typedef struct {
    u8 pad0[0x4];
    struct {
        s16 f00;
        s16 f02;
    } arr[11];
} SubObj;
typedef struct {
    s32 f00;
    u8 pad04[0x11C];
    SubObj *f120;
    u8 pad124[0x54];
} Part;
typedef struct {
    u8 pad0[0x234];
    Part *f234;
    u8 pad238[0x7E];
    u8 f2B6;
    u8 pad2B7[0x25];
    u8 f2DC;
} Work_u5;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u6;
typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
    u8 pad8[0xC];
    void *f14;
    u8 f18;
    u8 f19;
    u8 f1A;
} Sub208;
typedef struct {
    u8 pad0[0x50];
    s32 f50;
} Sub234;
typedef struct {
    u32 f0;
    u8 pad4[0x1EE];
    s16 f1F2;
    u8 pad1F4[2];
    s16 f1F6;
    u8 pad1F8[0x10];
    Sub208 *f208;
    u8 pad20C[0x28];
    Sub234 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x57];
    u8 f2B7;
    u16 f2B8;
    u16 f2BA;
} Work_u6;
typedef struct {
    u32 r : 8;
    u32 g : 8;
    u32 b : 8;
    u32 a : 8;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x19A78];
    s32 f_19A78;
    u8 pad1[0x19C72 - 0x19A7C];
    s16 f_19C72;
    u8 pad2[0x19D38 - 0x19C74];
    s32 *f_19D38[2];
} GlobalC76B0_u7;
typedef struct {
    u8 pad0[0x19A7A];
    u16 f_19A7A;
} GlobalC76B0_H;
typedef struct {
    u8 pad0[0x19A78];
    s32 f_19A78;
    u8 pad1[0x19A85 - 0x19A7C];
    u8 f_19A85;
    u8 pad2[0x19C72 - 0x19A86];
    s16 f_19C72;
    u8 pad3[0x19D38 - 0x19C74];
    s32 *f_19D38[2];
} GlobalC76B0_u8;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x8];
    MATRIX f08;
    u8 pad28[0x24];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part_u11;
typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    s16 f64[3];
    u8 pad6A[0x1CA];
    Part_u11 *f234;
} Work_u11;
typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    s16 f64[3];
    u8 pad6A[0x1CA];
    Part_u11 *f234;
} Work2;
typedef struct {
    u8 pad0[0x14];
    MATRIX mtx;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    Part_u11 *parts;
} EnemyWork;
typedef struct {
    u8 pad0[0x14];
    s16 m[3][3];
    s16 pad26;
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    Part_u11 *parts;
} EWork;
typedef struct { u8 f0, f1, f2, f3, f4, f5; u16 f6; } Arg1;
typedef struct { s16 x, y, z, part; } TblEntry;
typedef struct {
    u8 pad0[0x19C2A];
    u16 f_19C2A;
} GlobalC76B0_u14;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec8;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;
typedef struct {
    u8 pad[0x199B8];
    void *f199B8;
} S_800c76b0;
typedef struct {
    u8 pad0[0x28];
    Vec3 pos;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x12E];
    u8 f1A2;
    u8 pad1A3[0x129];
    u8 f2CC;
} Work_u16;

extern s32 g_sca_query_floor_y;
extern s32 g_sca_query_hit_flags;
extern s16 g_sca_query_ceil_y_s16;
extern s32 g_sca_query_slope_floor_y;
extern SVECTOR_u1 k_licker_lab_climb_probe_vec;
extern SVECTOR_u3 k_licker_lab_snap_surface_vec;
extern Vec3s k_licker_lab_climb_rot_tbl[][4];
extern Vec3s g_licker_lab_surface_rot_delta;
extern ScaData *g_sca_hit_list[];
extern s32 g_licker_lab_active_tongue_id;
extern s32 g_player_actor;
extern TblEntry k_licker_lab_damage_fx_tbl[];
extern s32 k_licker_lab_spark_fx_tbl;
extern s32 g_licker_lab_spark_fx_cursor;
extern SVec8 k_licker_lab_wall_avoid_vec;

extern s32 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
extern s32 sca_get_dominant_axis(s32);
extern s32 sca_get_box_hit_face(VECTOR *, s32, s32, s32);
extern void sca_clamp_pos_to_box_surface(VECTOR *, s32, s32, VECTOR *);
extern void camutil_rotate_vec_y(s32, SVECTOR_u1 *, SVECTOR_u1 *);
extern s32 em_util_move_toward_xz();
extern s32 em_util_approach_s32();
extern s32 em_util_turn_surface_to_yaw();
extern s32 sca_get_dominant_face();
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern s32 sca_get_box_side_coord(u32, ScaData *);
extern void morph_anim_eval_part_and_bones(Work_u5 *, Part *);
extern void re2_memset(void *, s32, s32);
extern u32 em_util_classify_range_4();
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
void licker_lab_update_spark_fx(void *arg0);
void licker_lab_tint_body_parts(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 licker_lab_probe_surface_ahead(Work *arg0, s32 arg1) {
    extern void sca_check_actor_collision(VECTOR *, s32, s32, s32);
    extern void camutil_rotate_vec_y_mtx(s16, s32, s32, SVECTOR *);
    extern GState g_game_state;

    VECTOR sp10;
    SVECTOR sp20;
    s16 y;

    camutil_rotate_vec_y_mtx(arg0->f66, arg0->f70, arg1, &sp20);
    sp10.vx = arg0->pos.vx + sp20.vx;
    sp10.vy = arg0->pos.vy + sp20.vy;
    sp10.vz = arg0->pos.vz + sp20.vz;
    if (sca_get_dominant_axis(arg0->f70) == 0) {
        sca_check_actor_collision(&sp10, 0xA, 1 << arg0->f1A2, 0x200);
        return g_game_state.f199B8 != 0;
    }
    g_game_state.f199B8 = 0;
    y = sca_query_floor_ceil_y(&sp10, 0, 0x600, 0);
    if (g_sca_query_hit_flags != 0) {
        y = g_sca_query_ceil_y_s16;
    }
    if (y < sp10.vy) {
        arg0->f2D2 = y;
        return 1;
    }
    if (g_sca_query_slope_floor_y > g_sca_query_floor_y) {
        g_sca_query_floor_y = g_sca_query_slope_floor_y;
    }
    if (sp10.vy < g_sca_query_floor_y) {
        arg0->f2D2 = g_sca_query_floor_y;
        return 1;
    }
    return 0;
}

void licker_lab_calc_climb_target(Work_u1 *arg0) {
    extern GState g_game_state;

    SVECTOR_u1 sp10 = k_licker_lab_climb_probe_vec;
    VECTOR sp18;
    s8 dir;

    if (g_game_state.f199B8 != 0) {
        arg0->f2BC = g_game_state.f199B8;
        sp18.vx = arg0->pos.vx;
        sp18.vy = arg0->pos.vy;
        sp18.vz = arg0->pos.vz;
        sca_clamp_pos_to_box_surface(&arg0->pos, arg0->f2BC, arg0->f70, &sp18);
        dir = sca_get_box_hit_face(&arg0->pos, arg0->f2BC, arg0->f70, 0);
        camutil_rotate_vec_y((s16)(dir << 10), &sp10, &sp10);
        arg0->f2D0 = (u16)sp18.vx + sp10.vx;
        arg0->f2D4 = (u16)sp18.vz + sp10.vz;
        arg0->f2C8 = (arg0->f2C8 & ~0x10) | 0x20;
    } else {
        arg0->f2D0 = arg0->pos.vx;
        arg0->f2D4 = arg0->pos.vz;
        switch (sca_get_dominant_axis(arg0->f70)) {
        case 1:
            if (arg0->pos.vy < arg0->f2D2) {
                dir = 1;
                arg0->f2D2 -= 0x898;
            } else {
                dir = 3;
                arg0->f2D2 += 0x898;
            }
            break;
        case 2:
            if (arg0->pos.vy < arg0->f2D2) {
                dir = 2;
                arg0->f2D2 -= 0x898;
            } else {
                dir = 0;
                arg0->f2D2 += 0x898;
            }
            break;
        }
        arg0->f2C8 = (arg0->f2C8 & ~0x20) | 0x10;
    }
    arg0->f2B4 = dir ^ 2;
    arg0->f00 |= 8;
}

void licker_lab_step_toward_climb_anchor(void *arg0) {
    VECTOR v;

    v.vx = (s32) (*(s16 *)((s8 *)(arg0) + (0x2D0)));
    v.vz = (s32) (*(s16 *)((s8 *)(arg0) + (0x2D4)));
    if (!((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0x10) && (em_util_move_toward_xz((unsigned char *)(arg0) + 0x28, &v, 0x30) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 0x10);
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0x20) && (em_util_approach_s32((unsigned char *)(arg0) + 0x2C, (*(s16 *)((s8 *)(arg0) + (0x2D2))), 0x30) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 0x10);
    }
    em_util_turn_surface_to_yaw(arg0, (*(u8 *)((s8 *)(arg0) + (0x2B4))) << 0xA, 0x20);
}

void licker_lab_snap_to_climb_surface(void *arg0) {
    extern void camutil_rotate_vec_y_mtx();

    SVECTOR_u3 sv;
    s32 row;

    sv = k_licker_lab_snap_surface_vec;
    camutil_rotate_vec_y_mtx(*(s16 *)((s8 *)arg0 + 0x66), *(s32 *)((s8 *)arg0 + 0x70), &sv, &sv);
    *(s32 *)((s8 *)arg0 + 0x28) = *(s16 *)((s8 *)arg0 + 0x2D0) + sv.vx;
    *(s32 *)((s8 *)arg0 + 0x2C) += sv.vy;
    *(s32 *)((s8 *)arg0 + 0x30) = *(s16 *)((s8 *)arg0 + 0x2D4) + sv.vz;
    row = sca_get_dominant_face(*(s32 *)((s8 *)arg0 + 0x70));
    g_licker_lab_surface_rot_delta.x = k_licker_lab_climb_rot_tbl[row][*(u8 *)((s8 *)arg0 + 0x2B4)].x;
    g_licker_lab_surface_rot_delta.y = k_licker_lab_climb_rot_tbl[row][*(u8 *)((s8 *)arg0 + 0x2B4)].y;
    g_licker_lab_surface_rot_delta.z = k_licker_lab_climb_rot_tbl[row][*(u8 *)((s8 *)arg0 + 0x2B4)].z;
    *(s32 *)arg0 &= ~8;
}

u32 licker_lab_check_wall_edge(Work14 *arg0, s32 arg1) {
    extern void sca_check_actor_collision(VEC *, s32, s32, s32);
    extern s32 sca_get_box_edge_dir(VEC *, ScaData *);
    extern void camutil_rotate_vec_y_mtx(s32, s32, s32, SVEC *);

    SVEC sv;
    VEC v;
    ScaData **p;
    u32 ret;
    s32 floor;
    s32 dir;

    camutil_rotate_vec_y_mtx(arg0->cdir_y, arg0->f_0x70, arg1, &sv);
    arg0->f_0x206 = ((actor_atan2_xz(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00) >> 10;
    v.vx = sv.vx + arg0->x;
    v.vy = sv.vy;
    v.vz = sv.vz + arg0->z;
    ret = 0x80000000;
    floor = 1 << (arg0->y / -1800);
    sca_check_actor_collision(&v, 10, floor, 0x200);
    p = g_sca_hit_list;
    if (*p == 0) {
        return 0x40000000;
    }
    sca_check_actor_collision(&v, 10, floor, 0x600);
    do {
        if ((*p)->attr & 0x200) {
            dir = sca_get_box_edge_dir(&v, *p);
            if (*p != arg0->f_0x2BC) {
                arg0->f_0x2BC = *p;
                if ((dir ^ arg0->f_0x207) & 1) {
                    arg0->f_0x2BC = *p;
                    return dir & 0xFF;
                }
            } else {
                if (arg0->f_0x207 & 1) {
                    arg0->z = sca_get_box_side_coord(arg0->f_0x207, *p++);
                } else {
                    arg0->x = sca_get_box_side_coord(arg0->f_0x207, *p++);
                }
                continue;
            }
        } else {
            ret |= 0x20000000;
        }
        p++;
    } while (*p != 0);
    return ret;
}

s32 licker_lab_update_tongue_parts(Work_u5 *arg0) {
    Part *p = &arg0->f234[22];

    switch (arg0->f2B6) {
    case 0:
        break;
    case 1:
        arg0->f2DC = 0;
        arg0->f2B6++;
    case 2:
        if (++arg0->f2DC == 0x11) {
            arg0->f2B6++;
        }
        break;
    case 3:
        p->f00 = 1;
        p->f120->arr[2].f00 += 0x800;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->f120->arr[2].f00 >= 0x1000) {
            arg0->f2B6++;
        }
        break;
    case 4:
        p->f120->arr[3].f00 += 0x400;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->f120->arr[3].f00 >= 0x1000) {
            arg0->f2DC = 4;
            arg0->f2B6++;
        }
        break;
    case 5:
        ((SubObj *)((u32)(arg0->f2DC * 4) + (u32)(p->f120)))->arr[0].f00 += 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        if (((SubObj *)((u32)(arg0->f2DC * 4) + (u32)(p->f120)))->arr[0].f00 >= 0x1000) {
            if (++arg0->f2DC == 0xB) {
                arg0->f2B6++;
                p->f120->arr[2].f00 = 0;
                p->f120->arr[3].f00 = 0;
                p->f120->arr[4].f00 = 0;
                p->f120->arr[5].f00 = 0;
                p->f120->arr[6].f00 = 0;
                p->f120->arr[7].f00 = 0;
                p->f120->arr[8].f00 = 0;
                p->f120->arr[9].f00 = 0;
            }
        }
        break;
    case 6:
        p->f120->arr[10].f00 -= 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->f120->arr[10].f00 <= 0) {
            arg0->f2B6 = 0;
            g_licker_lab_active_tongue_id = 0;
            p->f00 = 0;
        }
        break;
    }
    return 0;
}

void licker_lab_update_shadow_and_blood(Work_u6 *arg0) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u6 *);
    extern GlobalC76B0 g_game_state;

    SVECTOR_u6 sv;
    Sub208 *s0 = arg0->f208;
    Sub234 *s2 = arg0->f234;
    s32 d;

    re2_memset(&sv, 0, sizeof(SVECTOR_u6));
    switch (arg0->f2B7) {
    case 0:
        d = 9000 - (arg0->f25E - s2->f50);
        if (d < 0) {
            d = 0;
        }
        s0->f4 = (arg0->f2B8 * d) / 9000;
        s0->f6 = (arg0->f2BA * d) / 9000;
        break;
    case 1:
        s0->f14 = (u8 *)s2 + 0x33C;
        arg0->f1F6 = 0;
        arg0->f0 |= 0xA;
        arg0->f2B7++;
    case 2:
        if (arg0->f1F6 < 0x70) {
            arg0->f1F6++;
            if (arg0->f1F6 < 0x10) {
                s0->f18 = (u32)(g_game_state.r * (arg0->f1F6 + 1)) >> 4;
                s0->f19 = (u32)(g_game_state.g * (arg0->f1F6 + 1)) >> 4;
                s0->f1A = (u32)(g_game_state.b * (arg0->f1F6 + 1)) >> 4;
            }
            s0->f4 += 4;
            s0->f6 += 4;
        }
        break;
    }
    if (arg0->f1F2 > 0 && !(actor_rand_u8() & 0x1F)) {
        esp_spawn_basic(0x150800, 0, (u8 *)s2 + 0xD70, &sv);
    }
}

s32 *licker_lab_sense_target_floor(void *arg0) {
    extern GlobalC76B0_u7 g_game_state;

    if (g_game_state.f_19C72 < 0) {
        return NULL;
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 7) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0;
        return NULL;
    }
    if (*(u16 *)((u8 *)arg0 + 0x2C8) & 1) {
        return &g_player_actor;
    }
    if (*(u8 *)((u8 *)arg0 + 0xD) < 2) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
        return g_game_state.f_19D38[*(u8 *)((u8 *)arg0 + 0xD)];
    }
    switch (em_util_classify_range_4(*(s32 *)((u8 *)arg0 + 0x28C), 0xBB8, 0x2328, 0x238C)) {
    case 0:
        if (g_game_state.f_19A78 & 0x17) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
            return &g_player_actor;
        }
        break;
    case 1:
        if (((GlobalC76B0_H *)&g_game_state)->f_19A7A & 5) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
            return &g_player_actor;
        }
        break;
    case 2:
    case 3:
        if (((GlobalC76B0_H *)&g_game_state)->f_19A7A & 5) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
            return &g_player_actor;
        }
        break;
    }
    return NULL;
}

s32 *licker_lab_sense_target_alert(void *arg0) {
    extern GlobalC76B0_u8 g_game_state;

    if (g_game_state.f_19C72 < 0) {
        return NULL;
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 7) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0;
        return NULL;
    }
    if (*(u16 *)((u8 *)arg0 + 0x2C8) & 1) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
        return &g_player_actor;
    }
    if (*(u8 *)((u8 *)arg0 + 0xD) < 2) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
        return g_game_state.f_19D38[*(u8 *)((u8 *)arg0 + 0xD)];
    }
    switch (em_util_classify_range_4(*(s32 *)((u8 *)arg0 + 0x28C), 0xBB8, 0x1388, 0x1B58)) {
    case 0:
        if (g_game_state.f_19A85 != 0) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
            return &g_player_actor;
        }
        break;
    case 1:
        if (g_game_state.f_19A78 & 0x17) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
            return &g_player_actor;
        }
        break;
    case 2:
    case 3:
        if (((GlobalC76B0_H *)&g_game_state)->f_19A7A & 5) {
            *(s8 *)((u8 *)arg0 + 0x2B5) = 2;
            return &g_player_actor;
        }
        break;
    }
    return NULL;
}

void licker_lab_set_floor_hitboxes(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 2;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0x2A0;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x2BC;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0x250;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x258;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0x250;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x3E8;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x3E8;
    (*(s16 *)((s8 *)(arg0) + (0x150))) = -0x60;
    (*(s16 *)((s8 *)(arg0) + (0x154))) = -0x180;
    (*(s16 *)((s8 *)(arg0) + (0x152))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x14C))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x156))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x15A))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x14E))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x158))) = 0x180;
}

void licker_lab_set_wall_hitboxes(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 3;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0x2A0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = -0xC8;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x1E4;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x258;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x150))) = -0x60;
    (*(s16 *)((s8 *)(arg0) + (0x152))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x154))) = -0x180;
    (*(s16 *)((s8 *)(arg0) + (0x14C))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x156))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x15A))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x14E))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x158))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x170))) = 0x400;
    (*(s16 *)((s8 *)(arg0) + (0x172))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x174))) = 0x70;
    (*(s16 *)((s8 *)(arg0) + (0x16C))) = 0x380;
    (*(s16 *)((s8 *)(arg0) + (0x176))) = 0x380;
    (*(s16 *)((s8 *)(arg0) + (0x17A))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x16E))) = 0x380;
    (*(s16 *)((s8 *)(arg0) + (0x178))) = 0x380;
}

void licker_lab_sync_foot_anchor(EWork *arg0, s32 arg1) {
    MATRIX sp10;
    Part_u11 *p;
    void *m;

    m = &arg0->m;
    p = arg0->parts;
    gte_rot_matrix_yxz(arg0->rot, m);
    gte_comp_matrix_asm(m, &p->f08, &sp10);
    p = &p[arg1 * 4 + 16];
    gte_comp_matrix_asm(&sp10, &p[-2].f08, &sp10);
    gte_comp_matrix_asm(&sp10, &p[-1].f08, &sp10);
    gte_comp_matrix_asm(&sp10, &p[0].f08, &sp10);
    arg0->x -= sp10.t[0] - p->f4C;
    arg0->z -= sp10.t[2] - p->f54;
}

typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x28];
    union {
        s32 rgb_word;
        struct {
            u8 flags;
            u8 b;
            u8 g;
            u8 r;
        } ch;
    } tint;
    u8 pad64[0x114];
} LickerBodyPart;

s32 licker_lab_spawn_damage_fx(void *arg0, Arg1 *arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();

    s32 var_s0;
    s32 var_s2;
    LickerBodyPart *parts;
    s32 temp_s5;
    TblEntry *temp_a3;
    u32 n3;

    var_s0 = arg1->f0;
    parts = *(LickerBodyPart **)((s8 *)arg0 + 0x234);
    n3 = arg1->f3;
    if (arg2 != 0) {
        var_s2 = arg1->f2;
    } else {
        var_s2 = arg1->f1;
    }
    if (var_s0 != 0) {
        temp_s5 = n3 - 1;
        do {
            u8 idx;
            var_s0 -= 1;
            idx = actor_rand_u8() & temp_s5;
            temp_a3 = &k_licker_lab_damage_fx_tbl[var_s2 + idx];
            esp_spawn_basic((arg1->f4 << 0x18) | (arg1->f5 << 0x10) | arg1->f6, 0, parts[temp_a3->part].world_mtx, temp_a3);
        } while (var_s0 != 0);
    }
    *(s8 *)((s8 *)arg0 + 0x2CF) = 0;
    switch (*(u8 *)((s8 *)arg0 + 0x2CB)) {
    case 1:
        break;
    case 11:
        if (parts->tint.ch.r != 0x48) {
            licker_lab_tint_body_parts(arg0, 0x16, 0x58, 0x58, 0x58);
        }
        break;
    case 14:
        licker_lab_update_spark_fx(arg0);
    case 10:
    case 16:
    case 17:
    case 19:
        licker_lab_tint_body_parts(arg0, 0x16, 0x48, 0x48, 0x48);
        break;
    }
    if (((u32)arg0 << 1) & 1U) {
        *(s8 *)((s8 *)arg0 + 0x2CF) = *(s8 *)((s8 *)arg0 + 1) + *(s8 *)((s8 *)arg0 + 2) + *(s8 *)((s8 *)arg0 + 3);
    }
}

void licker_lab_update_spark_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s0;
    s32 temp_s3;
    u16 flags;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2CF))) == 0) {
        g_licker_lab_spark_fx_cursor = (s32) &k_licker_lab_spark_fx_tbl;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D8))) = licker_lab_update_spark_fx;
        (*(u8 *)((s8 *)(arg0) + (0x2CF))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CF))) + 1);
        return;
    }
    do {
        if (!((*(u16 *)((s8 *)(g_licker_lab_spark_fx_cursor) + (0xA))) & 2)) {
            temp_s0 = temp_s3 + ((*(u16 *)((s8 *)(g_licker_lab_spark_fx_cursor) + (8))) * 0x178) + 0x38;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1000) | 0x06000000, 0, temp_s0, g_licker_lab_spark_fx_cursor);
        }
        flags = (*(u16 *)((s8 *)(g_licker_lab_spark_fx_cursor) + (0xA)));
        g_licker_lab_spark_fx_cursor += 0xC;
    } while (flags & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CF))) == 0x10) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D8))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CF))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CF))) + 1);
}

void licker_lab_set_height_aim_flags(s32 *arg0, u32 arg1) {
    extern GlobalC76B0_u14 g_game_state;

    switch (arg1) {
    case 0:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x10000000;
        break;
    case 1:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x18000000;
        break;
    case 2:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x08000000;
        break;
    case 3:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x0C000000;
        break;
    case 4:
        if ((u16)(g_game_state.f_19C2A - 7) < 2U) {
            *arg0 = (*arg0 & 0xE3FFFFFF) | 0x0C000000;
        } else {
            *arg0 = (*arg0 & 0xE3FFFFFF) | 0x04000000;
        }
        break;
    case 5:
        *arg0 &= 0xE3FFFFFF;
        break;
    }
}

void licker_lab_tint_body_parts(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 i;
    LickerBodyPart *base = *(LickerBodyPart **)((s8 *)(arg0) + (0x234));

    for (i = 0; i < arg1; i++) {
        LickerBodyPart *part = &base[i];
        part->tint.rgb_word = (part->tint.rgb_word & 0xFF000000) | ((arg4 << 0x10) | (arg3 << 8) | arg2);
    }
}

s32 licker_lab_avoid_wall_obstacle(Work_u16 *arg0, s16 arg1, s32 arg2) {
    extern void sca_check_actor_collision(void *, s32, s32, s32);
    extern u16 sca_get_box_edge_dir(void *, void *);
    extern void camutil_rotate_vec_y_mtx(s32, s32, SVec8 *, SVec8 *);
    extern S_800c76b0 g_game_state;

    SVec8 vec = k_licker_lab_wall_avoid_vec;
    Vec3 pos;
    void *hit;

    camutil_rotate_vec_y_mtx(arg0->f66, arg0->f70, &vec, &vec);
    pos.x = arg0->pos.x + vec.x;
    pos.z = arg0->pos.z + vec.z;
    sca_check_actor_collision(&pos, 400, 1 << arg0->f1A2, 0x400);
    hit = g_game_state.f199B8;
    if (hit != NULL) {
        if (arg0->f2CC == 0) {
            s32 ang = ((sca_get_box_edge_dir(&arg0->pos, hit) << 10) + 0x800) & 0xFFF;
            s32 diff = (arg0->f66 & 0xFFF) - ang;
            s32 adiff = diff;
            if (diff < 0) {
                adiff = -diff;
            }
            if (adiff > 0x800) {
                diff -= 0x1000;
            }
            if (diff != 0) {
                arg0->f2CC = arg1;
            } else {
                arg0->f2CC = -arg1;
            }
            if (arg2 != 0) {
                arg0->f2CC = -arg0->f2CC;
            }
        }
        arg0->f66 += (s8)arg0->f2CC;
        return 1;
    }
    arg0->f2CC = 0;
    return 0;
}

void licker_lab_disable_part_hitboxes(void *arg0) {
    s32 *var_v1;
    u32 var_a1;

    var_a1 = 0;
    var_v1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    do {
        var_a1 += 1;
        *var_v1 |= 0x8000;
        var_v1 += 0x5E;
    } while (var_a1 < 0x16U);
}

void licker_lab_unused_stub(void) {

}
