/* Merged Pure-C TU: ovl14/ovl14_mod_01 (19 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x199B8];
    s32 f199B8;
} GState;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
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
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s32 vx, vy, vz;
} VECTOR;
typedef struct {
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } vx, vy, vz;
} VECTOR_u1;
typedef struct {
    u32 f00;
    u8 pad04[0x24];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } x;
    s32 y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x3C];
    s32 f70;
    u8 pad74[0x240];
    s8 f2B4;
    u8 pad2B5[0x7];
    s32 f2BC;
    u8 pad2C0[0x8];
    u16 f2C8;
    u8 pad2CA[0x6];
    u16 f2D0;
    s16 f2D2;
    u16 f2D4;
} Work_u1;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec8;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec6;
typedef struct {
    u32 f0;
    u8 pad4[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x240];
    u8 f2B4;
    u8 pad2B5[0x1B];
    s16 f2D0;
    s16 f2D2;
    s16 f2D4;
} Work_u3;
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
    s16 val;
    s16 pad;
} Val4;
typedef struct {
    s32 f00;
    u8 pad04[0x11C];
    Val4 *f120;
    u8 pad124[0x54];
} Part;
typedef struct {
    u8 pad00[0x234];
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
    u8 pad00[4];
    u8 f04;
    u8 pad05[8];
    u8 f0D;
    u8 pad0E[0x27E];
    s32 f28C;
    u8 pad290[0x25];
    s8 f2B5;
    u8 pad2B6[0x12];
    u16 f2C8;
} Work_u8;
typedef struct {
    u8 pad00[0x19A78];
    union {
        u32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } f19A78;
    u8 pad19A7C[9];
    u8 f19A85;
    u8 pad19A86[0x1EC];
    s16 f19C72;
    u8 pad19C74[0xC4];
    void *f19D38[2];
} GState_u8;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x08];
    MATRIX f08;
    u8 pad28[0x24];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part_u11;
typedef struct {
    u8 pad00[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    s16 f64[3];
    u8 pad6A[0x1CA];
    Part_u11 *f234;
} Work_u11;
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u16 h6;
} Arg1;
typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
} Entry14;
typedef struct { u8 pad[8]; u16 f8; u16 fA; } Unk12;
typedef struct {
    u8 pad00[0x19C2A];
    u16 f19C2A;
} GState_u14;
typedef struct {
    u8 pad0[0x60];
    u32 f60;
    u8 pad1[0x178 - 0x64];
} Elem178;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR_u16;
typedef struct {
    s32 x, y, z;
} VECTOR_u16;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x12E];
    u8 f1A2;
    u8 pad1A3[0x129];
    u8 f2CC;
} Work_u16;
typedef struct {
    u8 pad00[0x199B8];
    s32 f199B8;
} GState_u16;

extern s32 g_sca_query_hit_flags;
extern s16 g_sca_query_ceil_y_s16;
extern s32 g_sca_query_slope_floor_y;
extern SVECTOR k_licker_climb_probe_vec;
extern SVec8 k_licker_snap_surface_vec;
extern SVec6 k_licker_climb_rot_tbl[][4];
extern SVec6 g_licker_surface_rot_delta;
extern ScaData *g_sca_hit_list[];
extern s32 g_licker_active_tongue_id;
extern s32 g_player_actor;
extern Entry14 k_licker_damage_fx_tbl[];
extern Unk12 k_licker_spark_fx_tbl[];
extern Unk12 *g_licker_spark_fx_cursor;
extern SVECTOR_u16 k_licker_wall_avoid_vec;

extern s16 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
extern s32 sca_get_dominant_axis(s32);
extern s32 sca_get_box_hit_face(void *, s32, s32, s32);
extern void sca_clamp_pos_to_box_surface(void *, s32, s32, VECTOR_u1 *);
extern void camutil_rotate_vec_y(s16, SVECTOR *, SVECTOR *);
extern s32 em_util_move_toward_xz();
extern s32 em_util_approach_s32();
extern void em_util_turn_surface_to_yaw();
extern s32 sca_get_dominant_face(s32);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern s32 sca_get_box_side_coord(u32, ScaData *);
extern void morph_anim_eval_part_and_bones(Work_u5 *, Part *);
extern s32 actor_rand_u8(void);
extern s32 esp_spawn_basic();
extern s32 re2_memset();
extern void gte_rot_matrix_yxz(s16 *, MATRIX *);
extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);
void licker_update_spark_fx(void *arg0);
void licker_tint_body_parts(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4);

extern union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } s;
} g_sca_query_floor_y;

s32 licker_probe_surface_ahead(Work *arg0, s32 arg1) {
    extern void sca_check_actor_collision(VECTOR *, s32, s32, s32);
    extern void camutil_rotate_vec_y_mtx(s16, s32, s32, SVECTOR *);
    extern GState g_game_state;

    VECTOR pos;
    SVECTOR sv;
    s16 y;

    camutil_rotate_vec_y_mtx(arg0->f66, arg0->f70, arg1, &sv);
    pos.vx = arg0->f28 + sv.vx;
    pos.vy = arg0->f2C + sv.vy;
    pos.vz = arg0->f30 + sv.vz;
    if (sca_get_dominant_axis(arg0->f70) == 0) {
        sca_check_actor_collision(&pos, 0xA, 1 << arg0->f1A2, 0x200);
        return g_game_state.f199B8 != 0;
    }
    g_game_state.f199B8 = 0;
    y = sca_query_floor_ceil_y(&pos, 0, 0x600, 0);
    if (g_sca_query_hit_flags != 0) {
        y = g_sca_query_ceil_y_s16;
    }
    if (y < pos.vy) {
        arg0->f2D2 = y;
        return 1;
    }
    if (g_sca_query_slope_floor_y > g_sca_query_floor_y.l) {
        g_sca_query_floor_y.l = g_sca_query_slope_floor_y;
    }
    if (pos.vy < g_sca_query_floor_y.l) {
        arg0->f2D2 = g_sca_query_floor_y.s.lo;
        return 1;
    }
    return 0;
}

void licker_calc_climb_target(Work_u1 *arg0) {
    extern GState g_game_state;

    SVECTOR sv = k_licker_climb_probe_vec;
    VECTOR_u1 pos;
    s8 dir;

    if (g_game_state.f199B8 != 0) {
        arg0->f2BC = g_game_state.f199B8;
        pos.vx.l = arg0->x.l;
        pos.vy.l = arg0->y;
        pos.vz.l = arg0->z.l;
        sca_clamp_pos_to_box_surface(&arg0->x.l, arg0->f2BC, arg0->f70, &pos);
        dir = sca_get_box_hit_face(&arg0->x.l, arg0->f2BC, arg0->f70, 0);
        camutil_rotate_vec_y(dir << 10, &sv, &sv);
        arg0->f2D0 = pos.vx.s.lo + sv.vx;
        arg0->f2D4 = pos.vz.s.lo + sv.vz;
        arg0->f2C8 = (arg0->f2C8 & ~0x10) | 0x20;
    } else {
        arg0->f2D0 = arg0->x.s.lo;
        arg0->f2D4 = arg0->z.s.lo;
        switch (sca_get_dominant_axis(arg0->f70)) {
        case 1:
            if (arg0->y < arg0->f2D2) {
                dir = 1;
                arg0->f2D2 -= 2200;
            } else {
                dir = 3;
                arg0->f2D2 += 2200;
            }
            break;
        case 2:
            if (arg0->y < arg0->f2D2) {
                dir = 2;
                arg0->f2D2 -= 2200;
            } else {
                dir = 0;
                arg0->f2D2 += 2200;
            }
            break;
        }
        arg0->f2C8 = (arg0->f2C8 & ~0x20) | 0x10;
    }
    arg0->f2B4 = dir ^ 2;
    arg0->f00 |= 8;
}

void licker_step_toward_climb_anchor(void *arg0) {
    s32 sp10[3];

    sp10[0] = (s32) (*(s16 *)((s8 *)(arg0) + (0x2D0)));
    sp10[2] = (s32) (*(s16 *)((s8 *)(arg0) + (0x2D4)));
    if (!((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0x10) && (em_util_move_toward_xz((unsigned char *)(arg0) + 0x28, sp10, 0x30) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) |= 0x10;
    }
    if (!((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0x20) && (em_util_approach_s32((unsigned char *)(arg0) + 0x2C, (*(s16 *)((s8 *)(arg0) + (0x2D2))), 0x30) != 0)) {
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) |= 0x10;
    }
    em_util_turn_surface_to_yaw(arg0, (*(u8 *)((s8 *)(arg0) + (0x2B4))) << 0xA, 0x20);
}

void licker_snap_to_climb_surface(Work_u3 *arg0) {
    extern void camutil_rotate_vec_y_mtx(s32, s32, SVec8 *, SVec8 *);

    SVec8 vec = k_licker_snap_surface_vec;
    s32 idx;

    camutil_rotate_vec_y_mtx(arg0->f66, arg0->f70, &vec, &vec);
    arg0->f28 = arg0->f2D0 + vec.x;
    arg0->f2C += vec.y;
    arg0->f30 = arg0->f2D4 + vec.z;
    idx = sca_get_dominant_face(arg0->f70);
    g_licker_surface_rot_delta.x = k_licker_climb_rot_tbl[idx][arg0->f2B4].x;
    g_licker_surface_rot_delta.y = k_licker_climb_rot_tbl[idx][arg0->f2B4].y;
    g_licker_surface_rot_delta.z = k_licker_climb_rot_tbl[idx][arg0->f2B4].z;
    arg0->f0 &= ~8;
}

u32 licker_check_wall_edge(Work14 *arg0, s32 arg1) {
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

s32 licker_update_tongue_parts(Work_u5 *arg0) {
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
        p->f120[3].val += 0x800;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->f120[3].val >= 0x1000) {
            arg0->f2B6++;
        }
        break;
    case 4:
        p->f120[4].val += 0x400;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->f120[4].val >= 0x1000) {
            arg0->f2DC = 4;
            arg0->f2B6++;
        }
        break;
    case 5:
        p->f120[arg0->f2DC + 1].val += 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->f120[arg0->f2DC + 1].val >= 0x1000) {
            if (++arg0->f2DC == 0xB) {
                arg0->f2B6++;
                p->f120[3].val = 0;
                p->f120[4].val = 0;
                p->f120[5].val = 0;
                p->f120[6].val = 0;
                p->f120[7].val = 0;
                p->f120[8].val = 0;
                p->f120[9].val = 0;
                p->f120[10].val = 0;
            }
        }
        break;
    case 6:
        p->f120[11].val -= 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->f120[11].val <= 0) {
            arg0->f2B6 = 0;
            g_licker_active_tongue_id = 0;
            p->f00 = 0;
        }
        break;
    }
    return 0;
}

void licker_update_shadow_and_blood(void *arg0) {
    extern GlobalC76B0 g_game_state;

    SVECTOR_u6 sp10;
    s32 a1;
    void *s0;
    void *s2;

    s0 = *(void **)((s8 *)arg0 + 0x208);
    s2 = *(void **)((s8 *)arg0 + 0x234);
    re2_memset(&sp10, 0, 8);
    switch (*(u8 *)((s8 *)arg0 + 0x2B7)) {
    case 0:
        a1 = 0x2328 - (*(s16 *)((s8 *)arg0 + 0x25E) - *(s32 *)((s8 *)s2 + 0x50));
        if (a1 < 0) {
            a1 = 0;
        }
        *(u16 *)((s8 *)s0 + 4) = (*(u16 *)((s8 *)arg0 + 0x2B8) * a1) / 9000;
        *(u16 *)((s8 *)s0 + 6) = (*(u16 *)((s8 *)arg0 + 0x2BA) * a1) / 9000;
        break;
    case 1:
        *(void **)((s8 *)s0 + 0x14) = (s8 *)s2 + 0x33C;
        *(s16 *)((s8 *)arg0 + 0x1F6) = 0;
        *(s32 *)arg0 |= 0xA;
        *(u8 *)((s8 *)arg0 + 0x2B7) += 1;
    case 2:
        if (*(s16 *)((s8 *)arg0 + 0x1F6) < 0x70) {
            *(s16 *)((s8 *)arg0 + 0x1F6) += 1;
            if (*(s16 *)((s8 *)arg0 + 0x1F6) < 0x10) {
                *(u8 *)((s8 *)s0 + 0x18) = (u32)(g_game_state.r * (*(s16 *)((s8 *)arg0 + 0x1F6) + 1)) >> 4;
                *(u8 *)((s8 *)s0 + 0x19) = (u32)(g_game_state.g * (*(s16 *)((s8 *)arg0 + 0x1F6) + 1)) >> 4;
                *(u8 *)((s8 *)s0 + 0x1A) = (u32)(g_game_state.b * (*(s16 *)((s8 *)arg0 + 0x1F6) + 1)) >> 4;
            }
            *(u16 *)((s8 *)s0 + 4) += 4;
            *(u16 *)((s8 *)s0 + 6) += 4;
        }
        break;
    }
    if (*(s16 *)((s8 *)arg0 + 0x1F2) > 0 && !(actor_rand_u8() & 0x1F)) {
        esp_spawn_basic(0x150800, 0, (s8 *)s2 + 0xD70, &sp10);
    }
}

s32 *licker_sense_target_floor(void *arg0) {
    extern u32 em_util_classify_range_4();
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

void *licker_sense_target_alert(Work_u8 *arg0) {
    extern u32 em_util_classify_range_4(s32, s32, s32, s32);
    extern GState_u8 g_game_state;

    u32 cond;

    if (g_game_state.f19C72 >= 0) {
        if (arg0->f04 == 7) {
            arg0->f2B5 = 0;
            return NULL;
        }
        if (arg0->f2C8 & 1) {
            arg0->f2B5 = 1;
            return &g_player_actor;
        }
        if (arg0->f0D < 2) {
            arg0->f2B5 = 2;
            return g_game_state.f19D38[arg0->f0D];
        }
        switch (em_util_classify_range_4(arg0->f28C, 3000, 5000, 7000)) {
        case 0:
            cond = g_game_state.f19A85;
            break;
        case 1:
            cond = g_game_state.f19A78.w & 0x17;
            break;
        case 2:
        case 3:
            cond = g_game_state.f19A78.h.lo & 5;
            break;
        default:
            return NULL;
        }
        if (cond != 0) {
            arg0->f2B5 = 2;
            return &g_player_actor;
        }
    }
    return NULL;
}

void licker_set_floor_hitboxes(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 2;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0x2A0;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x2BC;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0x250;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x258;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x3E8;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x3E8;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0x250;
    (*(s16 *)((s8 *)(arg0) + (0x150))) = -0x60;
    (*(s16 *)((s8 *)(arg0) + (0x154))) = -0x180;
    (*(s16 *)((s8 *)(arg0) + (0x152))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x14C))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x156))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x15A))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x14E))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x158))) = 0x180;
}

void licker_set_wall_hitboxes(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 3;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0x2A0;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = -0xC8;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x1E4;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x258;
    (*(s16 *)((s8 *)(arg0) + (0x150))) = -0x60;
    (*(s16 *)((s8 *)(arg0) + (0x154))) = -0x180;
    (*(s16 *)((s8 *)(arg0) + (0x152))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x14C))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x156))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x15A))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x14E))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x158))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x170))) = 0x400;
    (*(s16 *)((s8 *)(arg0) + (0x174))) = 0x70;
    (*(s16 *)((s8 *)(arg0) + (0x172))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x16C))) = 0x380;
    (*(s16 *)((s8 *)(arg0) + (0x176))) = 0x380;
    (*(s16 *)((s8 *)(arg0) + (0x17A))) = 0x180;
    (*(s16 *)((s8 *)(arg0) + (0x16E))) = 0x380;
    (*(s16 *)((s8 *)(arg0) + (0x178))) = 0x380;
}

void licker_sync_foot_anchor(Work_u11 *arg0, s32 arg1) {
    MATRIX m;
    Part_u11 *p;

    p = arg0->f234;
    gte_rot_matrix_yxz(arg0->f64, &arg0->f14);
    gte_comp_matrix_asm(&arg0->f14, &p->f08, &m);
    p += arg1 * 4 + 16;
    gte_comp_matrix_asm(&m, &p[-2].f08, &m);
    gte_comp_matrix_asm(&m, &p[-1].f08, &m);
    gte_comp_matrix_asm(&m, &p[0].f08, &m);
    arg0->f14.t[0] -= m.t[0] - p->f4C;
    arg0->f14.t[2] -= m.t[2] - p->f54;
}

s32 licker_spawn_damage_fx(void *arg0, Arg1 *arg1, s32 arg2) {
    u8 *temp_s4;
    s32 var_s0;
    s32 var_s2;
    s32 temp_s5;
    Entry14 *temp_a3;

    var_s0 = arg1->b0;
    temp_s4 = *(u8 **)((s8 *)(arg0) + (0x234));
    temp_s5 = arg1->b3;
    if (arg2 != 0) {
        var_s2 = arg1->b2;
    } else {
        var_s2 = arg1->b1;
    }
    if (var_s0 != 0) {
        do {
            u8 idx;
            var_s0 -= 1;
            idx = actor_rand_u8() & (temp_s5 - 1);
            temp_a3 = &k_licker_damage_fx_tbl[var_s2 + idx];
            esp_spawn_basic((arg1->b4 << 0x18) | (arg1->b5 << 0x10) | arg1->h6, 0, temp_s4 + (temp_a3->h6 * 0x178) + 0x38, temp_a3);
        } while (var_s0 != 0);
    }
    (*(s8 *)((s8 *)(arg0) + (0x2CF))) = 0;
    switch (*(u8 *)((s8 *)(arg0) + (0x2CB))) {
    case 1:
        break;
    case 11:
        if (temp_s4[0x63] == 0x48) {
            break;
        }
        licker_tint_body_parts(arg0, 0x16, 0x58, 0x58, 0x58);
        break;
    case 14:
        licker_update_spark_fx(arg0);
        licker_tint_body_parts(arg0, 0x16, 0x48, 0x48, 0x48);
        break;
    case 10:
    case 16:
    case 17:
    case 19:
        licker_tint_body_parts(arg0, 0x16, 0x48, 0x48, 0x48);
        break;
    }
}

void licker_update_spark_fx(void *arg0) {
    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2CF))) == 0) {
        g_licker_spark_fx_cursor = k_licker_spark_fx_tbl;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D8))) = licker_update_spark_fx;
        (*(u8 *)((s8 *)(arg0) + (0x2CF))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CF))) + 1);
        return;
    }
    do {
        if (!(g_licker_spark_fx_cursor->fA & 2)) {
            temp_s0 = temp_s3 + (g_licker_spark_fx_cursor->f8 * 0x178) + 0x38;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1000) | 0x06000000, 0, temp_s0, g_licker_spark_fx_cursor);
        }
    } while ((g_licker_spark_fx_cursor++)->fA & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CF))) == 0x10) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D8))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CF))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CF))) + 1);
}

void licker_set_height_aim_flags(u32 *arg0, s32 arg1) {
    extern GState_u14 g_game_state;

    switch (arg1) {
    case 0:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x10000000U;
        break;
    case 1:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x18000000U;
        break;
    case 2:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x08000000U;
        break;
    case 3:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x0C000000U;
        break;
    case 4:
        if (g_game_state.f19C2A == 7 || g_game_state.f19C2A == 8) {
            *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x0C000000U;
        } else {
            *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x04000000U;
        }
        break;
    case 5:
        *arg0 &= 0xE3FFFFFFU;
        break;
    }
}

void licker_tint_body_parts(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 i;
    Elem178 *p = *(Elem178 **)((u8 *)arg0 + 0x234);
    for (i = 0; i < arg1; i++) {
        p[i].f60 = (p[i].f60 & 0xFF000000) | ((arg4 << 16) | (arg3 << 8) | arg2);
    }
}

s32 licker_avoid_wall_obstacle(Work_u16 *arg0, s16 arg1, s32 arg2) {
    extern void sca_check_actor_collision(VECTOR_u16 *, s32, s32, s32);
    extern u16 sca_get_box_edge_dir(s32 *, s32);
    extern void camutil_rotate_vec_y_mtx(s16, s32, SVECTOR_u16 *, SVECTOR_u16 *);
    extern GState_u16 g_game_state;

    SVECTOR_u16 sv = k_licker_wall_avoid_vec;
    VECTOR_u16 pos;
    s32 diff;
    s32 abs_diff;

    camutil_rotate_vec_y_mtx(arg0->f66, arg0->f70, &sv, &sv);
    pos.x = arg0->f28 + sv.x;
    pos.z = arg0->f30 + sv.z;
    sca_check_actor_collision(&pos, 0x190, 1 << arg0->f1A2, 0x400);
    if (g_game_state.f199B8 != 0) {
        if (arg0->f2CC == 0) {
            s32 ang = ((sca_get_box_edge_dir(&arg0->f28, g_game_state.f199B8) << 10) + 0x800) & 0xFFF;
            diff = (arg0->f66 & 0xFFF) - ang;
            abs_diff = diff < 0 ? -diff : diff;
            if (abs_diff > 0x800) {
                diff -= 0x1000;
            }
            if (diff != 0) {
                arg0->f2CC = arg1;
            } else {
                arg0->f2CC = -arg1;
            }
            if (arg2 != 0) {
                arg0->f2CC = -(s32)arg0->f2CC;
            }
        }
        arg0->f66 += (s8)arg0->f2CC;
        return 1;
    }
    arg0->f2CC = 0;
    return 0;
}

void licker_disable_part_hitboxes(void *arg0) {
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

void licker_unused_stub(void) {

}
