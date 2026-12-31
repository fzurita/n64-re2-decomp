/* game/world/omodel_col.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#define COL_FLAG_NO_ACTOR_COL       0x1000
#define COL_FLAG_CLAMP_PUSH         0x100000
#define COL_PUSH_CLAMP_MAX          100
#define COL_FLAG_HAS_PARENT_MTX     0x02000000
#define COL_FLAG_BG_HIT_CLEAR       0x4000
#define SCA_COL_FLAG_ACTOR_BG       0x01000000
#define COL_FLAG_NO_OMODEL_COL      0x40
#define COL_FLAG_NO_OMODEL_PAIR     0x200000
#define COL_PUSH_REACH_PCT          120
#define COL_CLIMB_REACH_PCT         135
#define COL_PCT_DENOM               100
#define COL_CONTACT_MARGIN          128
#define ANGLE_QUADRANT_MASK         0x3FF
#define ANGLE_CARDINAL_MASK         0xFC00
#define COL_MAX_FLOOR_NO            0x1F
#define FLOOR_HEIGHT_STEP           0x708
#define FLOOR_HEIGHT_NEG            (-1800)
#define SCA_COL_MASK_CLIMB_PL       0x8000
#define SCA_COL_MASK_PARTNER        0x800
#define SCA_COL_MASK_ENEMY          0x1000
#define SCA_COL_MASK_OMODEL         0x4000
#define COL_PLAYER_CHAR_ID_LIMIT    0x10
#define COL_NPC_CHAR_ID_BASE        0x40
#define COL_CHAR_ID_PARTNER_A       0xF
#define COL_CHAR_ID_ADA             0x45
#define COL_CHAR_ID_SHERRY          0x4F
#define SYS_FLAG_PARTNER_ACTIVE     0x10000000
#define EM_SUB_CLIMB_WALK           0x16
#define EM_SUB_DROP_WALK            0x17
#define EM_SUB_CLIMB_RUN            0x18
#define EM_SUB_DROP_RUN             0x19
#define OMODEL_FLAG_CLIMBABLE_ACT   0x101
#define OMODEL_ADJ_GAP_MARGIN       0xC8
#define OMODEL_TINT_NEUTRAL         0x808080
#define OMODEL_TEX_ANIM_ACTIVE      0x80
#define OMODEL_TEX_ANIM_ALT         0x40
#define OMODEL_TEX_ANIM_MODE_FWD    0x83
#define OMODEL_TEX_ANIM_MODE_REV    0x84
#define SYS_FLAG_B_PAUSE_OMODEL     0x08000000
#define SYS_FLAG_A_PUSHING_OMODEL   0x2000
#define PL_SUB_STATE_PUSH_ALT       0xA
#define OMODEL_FLAG_ALWAYS_DRAW     0x10
#define OMODEL_FLAG_PUSHABLE        0x80
#define OMODEL_FLAG_AUTO_PUSH       0x200
#define OMODEL_FLAG_HIDDEN          0x80000
#define OMODEL_DRAW_FLAG_SPECIAL    0x10
#define SCA_OBJ_CHECK_TIP_EDGE      0x100
#define PL_ANIM_FLAG_OMODEL_CLIMB   0x600
#define ROOM_CUT_FLICKER_5076       0x5076
#define ROOM_CUT_PAL_LERP_615C      0x615C
#define ROOM_CUT_MASK_ROOM          0xFFF0
#define ROOM_CUT_SKIP_BASE_40A0     0x40A0
#define ROOM_CUT_FORCE_4080         0x4080
#define ROOM_CUT_FORCE_4052         0x4052
#define ROOM_CUT_FORCE_4000         0x4000
#define ROOM_CUT_FORCE_400A         0x400A
#define ROOM_CUT_FORCE_4091         0x4091
#define ROOM_CUT_FORCE_40AC         0x40AC
#define OMODEL_PAL_BACKUP_OFFSET    0xF8
#define OMODEL_PAL_LERP_LIMIT_U     0x1001U
#define OMODEL_TIP_MODEL_Y_OFS      0x384
#define OMODEL_UV_WRAP_STEP         0x4000
#define OMODEL_SHATTER_MAX_FRAMES   0x1E
#define T64RQ_DRAW_FLAG_CLR_MASK    0xC
#define OMODEL_TIP_INIT_SPEED       0xD
#define OMODEL_TIP_FALL_PHASE_CNT   0xD
#define OMODEL_TIP_GRAVITY_Y        0xA0
#define OMODEL_TIP_FLOOR_RADIUS     0x1C2
#define OMODEL_TIP_BOUNCE_Y         0x1E
#define OMODEL_TIP_BOUNCE_XZ        0x14
#define OMODEL_TIP_BOUNCE_ROT       0x1E
#define OMODEL_TIP_SPLASH_OUTER     900
#define OMODEL_TIP_SPLASH_INNER     225
#define OMODEL_TIP_DIR_AXIS_THRESH  900
#define OMODEL_SHATTER_PART_FLAGS   0x4A
#define OMODEL_SHATTER_TINT_COLOR   0x404040
#define OMODEL_SHATTER_INIT_FLAGS   0x8000
#define OMODEL_LCG_MUL              0x41C64E6D
#define OMODEL_LCG_ADD              0x3039
#define OMODEL_SHATTER_NORM_LIMIT   0x80
#define OMODEL_CUTS_PER_ROOM        16
#define OMODEL_VTX_STRIDE_BYTES     16
#define OMODEL_TRI_VTX_S16_STRIDE   24
#define OMODEL_SHATTER_INIT_VEL_Y   (-10)

typedef union {
    s32 w;
    struct {
        RE2_BE_PAIR(s16 hi, s16 lo);
    } s;
    struct {
        RE2_BE_PAIR(s16 hi, u16 lo);
    } u;
} OmodelSplit32;
typedef struct {
    OmodelSplit32 x;
    OmodelSplit32 y;
    OmodelSplit32 z;
    u16 half_x;
    u16 half_z;
    s16 ofs_x;
    s16 ofs_z;
    s16 ofs_y;
    u16 radius;
    u16 depth_z;
    u16 half_h;
    s16 rot_ofs_x;
    s16 rot_ofs_z;
} OmodelColBox;
typedef struct {
    u32 flags;
    u8 pad04[8];
    u8 actor_slot_id;
    u8 last_hit_actor;
    u16 hit_actor_mask;
    u8 pad10[0x18];
    s32 x;
    s32 y;
    s32 z;
    s16 old_x;
    s16 old_y;
    s16 old_z;
    u8 pad3A[0x2C];
    s16 yaw;
    u8 pad68[8];
    s32 parent_mtx;
    u8 pad74[0xAC];
    union {
        OmodelColBox col[11];
        struct {
            OmodelColBox primary;
            u8 pad140[0x62];
            u8 floor_no;
            u8 pad1A3[9];
            s32 bg_hit_flags;
            s32 bg_hit_type;
            u16 prev_col_x;
            u16 prev_col_z;
        } bg;
    } u;
    RE2_PTR_CELL(void) standing_omodel;
    s32 count;
} OmodelActorWork;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;
typedef struct {
    s32 x;
    union {
        s32 l;
        struct {
            RE2_BE_PAIR(s16 h, s16 l);
        } w;
    } y;
    s32 z;
} VEC;
typedef struct {
    u16 a[4];
} OmodelClampVec4;
typedef struct {
    u8 data[8];
} OmodelDebugPad8;
typedef struct {
    u8 pad0[16];
    OmodelDebugPad8 s;
    u8 pad1[16];
} OmodelDebugFrame;
typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} OmodelScrollVtx;
typedef struct {
    struct {
        s16 ob[3];
        u16 flag;
        s16 tc[2];
        s8 nx;
        s8 ny;
        s8 nz;
        u8 a;
    } v[3];
} OmodelShatterVtx;
typedef struct {
    RE2_PTR_CELL(void) verts;
    u8 pad04[10];
    s16 vtx_count;
} OmodelMeshPrim;
typedef struct {
    u32 flags;
    RE2_PTR_CELL(OmodelMeshPrim) active_prim;
    RE2_PTR_CELL(OmodelMeshPrim) base_prim;
} OmodelMeshHdr;
typedef struct OmodelModelHdr {
    s32 count;
    u32 pad4;
    RE2_PTR_CELL(void) meshes;
} OmodelModelHdr;
typedef struct {
    u8 pad0[0x40];
    s32 tex_handle_a;
    s32 tex_handle_b;
    s32 vtx_buf;
    RE2_PTR_CELL(OmodelModelHdr) model_hdr;
    u8 pad50[0xC];
    u16 mesh_id_a;
    u16 mesh_id_b;
    RE2_PTR_CELL(void) mesh_ptr;
    s32 mesh_flags;
} OmodelInitDesc;
typedef struct {
    u8 data[8];
} OmodelTexAnimSlot;
typedef struct {
    u8 flags;
    u8 pad[7];
    OmodelTexAnimSlot slots[2];
    u8 pad18[4];
} OmodelTexAnimEntry;
typedef struct {
    OmodelTexAnimEntry entries[0x1E];
    u8 pad_348[2];
    u8 count;
} OmodelTexAnimTable;
typedef struct {
    u8 mode;
    u8 frame;
    u8 frame_div;
    u8 num_frames;
} OmodelTexAnimCtrl;
typedef struct {
    s16 scroll_speed;
    s16 scroll_flags;
} OmodelUvScrollCfg;
typedef struct {
    u32 part_flags;
    u8 pad_04[0x5C];
    s32 tint_color;
    u8 pad_64[0x34];
    RE2_PTR_CELL(void) standing_omodel;
    u8 pad_9C[0xC];
    s32 part_tex_a;
    s32 part_tex_b;
    s32 part_vtx_buf;
    RE2_PTR_CELL(OmodelModelHdr) part_model_hdr;
    u8 pad_B8[0xC];
    u16 part_mesh_id_a;
    u16 part_mesh_id_b;
    union {
        RE2_PTR_CELL(void) ptr;
        u16 climb_yaw;
    } part_mesh_ptr;
    s32 part_mesh_flags;
    s32 n64_mtx;
    u8 pad_D4[0x5C];
    s16 shatter_yaw;
    s16 shatter_vel_y;
    s16 shatter_param_a;
    s16 shatter_param_b;
    u16 shatter_flags;
    u8 pad_13A[2];
    s16 shatter_timer;
    u8 pad_13E[2];
} OmodelPart;
typedef struct OmodelWork {
    u32 flags;
    Re2RoutineState render_flags;
    u8 char_id;
    u8 col_mask_hi;
    u8 pad_0A[6];
    s32 draw_flags;
    u8 local_mtx[0x14];
    OmodelSplit32 pos_x;
    OmodelSplit32 pos_y;
    OmodelSplit32 pos_z;
    s16 prev_pos_x;
    s16 prev_pos_y;
    s16 prev_pos_z;
    s16 prev_col_x;
    s16 prev_col_y;
    s16 prev_col_z;
    u8 pad_40[4];
    u8 world_mtx[0x14];
    s32 world_pos_x;
    s32 world_pos_y;
    s32 world_pos_z;
    u16 rot_x;
    Re2I16 yaw;
    u16 rot_z;
    u8 pad_6A[2];
    u32 tint_color;
    s32 parent_mtx;
    u8 pad_74[4];
    u8 part_work[0x40];
    union {
        s32 tex_handle_a;
        RE2_PTR_CELL(RE2_PTR_CELL(u16)) tex_palette_ptr;
    } tex_a;
    s32 tex_handle_b;
    s32 vtx_buf;
    RE2_PTR_CELL(OmodelModelHdr) model_hdr;
    u8 pad_C8[0xC];
    u16 mesh_id_a;
    u16 mesh_id_b;
    RE2_PTR_CELL(void) mesh_ptr;
    s32 mesh_flags;
    u8 pad_E0[0x40];
    OmodelColBox box;
    u8 pad_140[0x62];
    u8 floor_no;
    u8 pad_1A3[5];
    s16 water_y;
    u8 pad_1AA[0xA];
    u16 col_prev_x;
    u16 col_prev_z;
    u8 pad_1B8[0x28];
    u8 push_timer;
    u8 pad_1E1[7];
    OmodelPart part;
    u8 pad_328[0x38];
    s32 uv_scroll_enabled;
    RE2_PTR_CELL(OmodelUvScrollCfg) uv_scroll_cfg;
} OmodelWork;
typedef struct {
    u8 pad_0[0x1828C];
    RE2_PTR_CELL(RE2_PTR_CELL(OmodelWork)) actor_list_end;
    u8 pad_18290[0x19A5C - 0x18290];
    s32 sys_flags_a;
    s32 sys_flags_b;
    u8 pad_19A64[0x1C];
    u8 player_actor_buf[5];
    u8 player_sub_state;
    u8 pad_19A86[0x19C22 - 0x19A86];
    u8 player_floor_no;
    u8 pad_19C23[0x19C70 - 0x19C23];
    u16 player_anim_flags;
    u8 pad_19C72[0x19D00 - 0x19C72];
    RE2_PTR_CELL(OmodelWork) player_standing_omodel;
    u8 pad_19D04[0x38];
    RE2_PTR_CELL(OmodelWork) enemy_ptr_list[32];
    u8 pad_19DBC[0x1A248 - 0x19DBC];
    OmodelWork omodel_array[32];
    RE2_PTR_CELL(OmodelWork) omodel_end;
} OmodelUpdateGameState;

extern s32 g_omodel_actor_hit_flag;
extern s32 g_omodel_actor0_part_rem;
extern s32 g_omodel_actor1_part_rem;
extern s32 g_omodel_point_part_rem;
extern s32 g_omodel_y_overlap_flag;
extern s16 k_omodel_pl_climb_dist_table[];
extern s16 k_omodel_pl_drop_dist_table[];
extern s32 g_sca_query_ceil_y;
extern u16 k_omodel_em_climb_dist_table[];
extern u16 k_omodel_em_drop_dist_table[];
extern s16 k_omodel_slot_preset_table[];
extern OmodelTexAnimTable g_omodel_tex_anim_table;
extern Re2GameStateHi g_game_state_hi;
extern s32 g_gte_light_dir_mtx;
extern s32 g_omodel_flicker_phase;
extern s32 g_omodel_slot2_render_count;
extern s32 g_scd_col_chg_anim_timer;
extern s32 g_t64rq_cur_draw_flags;
extern s16 g_omodel_tip_dir_x;
extern s16 g_omodel_tip_dir_z;
extern s16 g_omodel_tip_horiz_speed;
extern s16 g_omodel_tip_horiz_accel;
extern s16 g_omodel_tip_ang_vel;
extern s16 g_omodel_tip_ang_accel;
extern s16 g_omodel_tip_fall_vel_y;
extern s16 g_omodel_tip_angle_total;
extern s16 g_omodel_tip_floor_y;
extern Vec3s g_omodel_tip_rot_delta;
extern u8 g_omodel_tip_landed_flag;
extern u16 g_omodel_tip_init_rot_x;
extern u16 g_omodel_tip_init_rot_z;
extern s32 g_lcg_rng_seed;
extern s32 g_omodel_queue_count;
extern s32 g_omodel_queue_entries;

extern s32 gte_sqrt_u32(s32);
extern Re2Matrix *gte_mtx_mul_inplace(void *, Re2Matrix *);
extern void gte_apply_matrix_asm(Re2Matrix *, Re2SVec *, Re2Vec *);
extern void *memcpy(void *, const void *, unsigned long);
extern void *em_mgr_alloc_mesh_vtx_buf(void *, void *);
extern s32 sca_check_object_collision(OmodelWork *, s32, s32);
extern void gte_mtx_to_n64_mtx(void *, void *);
extern void gte_mul_matrix0_asm(void *, void *, void *);
extern void gte_comp_matrix_asm(s32, void *, void *);
extern void mirror_displace_mesh_normals(void *, void *);
extern void camutil_calc_actor_lights(void *, void *);
extern s32 geom2d_point_in_quad(void *, void *);
extern void t64rq_enqueue_skinned_part(void *, void *, void *);
extern void t64rq_bind_primary_tex_variant(void *, void *, s32);
extern void camutil_extract_euler_angles(s32 *, void *, void *, Vec3s *);
extern u8 g_game_state[];
extern u8 g_omodel_array[];
extern RE2_PTR_CELL(void) g_actor_ptr_list[];
extern u8 g_player_actor[];
extern u32 g_sca_query_hit_flags;
extern OmodelClampVec4 k_omodel_clamp_default_vec;
extern void camutil_rotate_vec_y(s16, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 sca_check_actor_collision(void *, s32, s32, s32);
extern s32 sca_query_floor_ceil_y(void *, s32, s32, s32);
Re2OmodelWork *col_find_climb_omodel(Re2OmodelWork *actor);
void col_clamp_omodel_x(OmodelWork *actor, OmodelColBox *box_obj, s32 dx, s32 limit_x);
void col_clamp_omodel_z(OmodelWork *actor, OmodelColBox *box_obj, s32 dz, s32 limit_z);
Re2OmodelWork *col_find_standing_omodel(Re2Actor *actor, OmodelColBox *bounds);
s32 col_point_vs_omodel(Vec3i *pos, Re2OmodelWork *omodel, s32 margin_xz, s32 check_y);
s32 col_pos_vs_all_actors(void *pos_ptr, s32 *self_actor);
void omodel_tex_anim_step(OmodelTexAnimCtrl *ctrl, s16 *out_uv_ofs, s32 mode);
void omodel_tex_anim_alt_noop(void *ctrl, void *out_slot, s32 mode);
void omodel_tip_fall_update(OmodelWork *omodel);
void omodel_init_tip_dir(OmodelWork *omodel);
void omodel_update_bounds(Re2OmodelWork *omodel);

s32 col_actor_vs_actor(OmodelActorWork *a0, OmodelActorWork *a1) {
    OmodelColBox *c0;
    OmodelColBox *c1;
    s32 dist;
    s32 rsum;
    s32 dx;
    s32 dz;
    s32 dy;
    s32 hsum;
    s32 push_x;
    s32 push_z;
    s32 r0;

    if ((a0->flags | a1->flags) & 2) {
        return 0;
    }
    if ((a0->flags & a1->flags) & COL_FLAG_NO_ACTOR_COL) {
        return 0;
    }
    if (a1->flags & 4) {
        return 0;
    }
    c0 = a0->u.col;
    g_omodel_actor_hit_flag = 0;
    g_omodel_actor0_part_rem = a0->count;
outer_loop:
    if (--g_omodel_actor0_part_rem < 0) {
        goto exit_outer;
    }
    c1 = a1->u.col;
    r0 = c0->radius;
    g_omodel_actor1_part_rem = a1->count;
inner_loop:
    if (--g_omodel_actor1_part_rem < 0) {
        goto next_outer;
    }
    rsum = r0 + c1->radius;
    dx = c1->x.w - c0->x.w;
    if ((u32)(dx + rsum) <= (u32)(rsum * 2)) {
        dz = c1->z.w - c0->z.w;
        if ((u32)(dz + rsum) <= (u32)(rsum * 2)) {
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            rsum -= dist;
            if (rsum > 0) {
                hsum = c1->half_h + c0->half_h;
                dy = c1->y.w - c0->y.w;
                if (-hsum < dy && dy < hsum) {
                    dist++;
                    push_x = (dx * rsum) / dist;
                    push_z = (dz * rsum) / dist;
                    dy = (a1->old_y + c1->ofs_y) - c0->y.w;
                    if (-hsum >= dy || dy >= hsum) {
                        if ((a1->old_x < a0->x && a0->x < a1->x) || (a0->x < a1->old_x && a1->x < a0->x)) {
                            s32 s;
                            push_x = -(dx * rsum) / dist;
                            do { do { s = r0 * 2; } while (0); } while (0);
                            if (push_x <= 0) {
                                s = -s;
                            }
                            push_x = s - push_x;
                        }
                        if ((a1->old_z < a0->z && a0->z < a1->z) || (a0->z < a1->old_z && a1->z < a0->z)) {
                            s32 s;
                            push_z = -(dz * rsum) / dist;
                            s = r0 * 2;
                            if (push_z <= 0) {
                                s = -s;
                            }
                            do { do { push_z = s - push_z; } while (0); } while (0);
                        }
                    }
                    if (a0->flags & COL_FLAG_CLAMP_PUSH) {
                        s32 ax = push_x < 0 ? -push_x : push_x;
                        s32 az;
                        if (ax > COL_PUSH_CLAMP_MAX) {
                            if (push_x < 0) {
                                push_x = -COL_PUSH_CLAMP_MAX;
                            } else {
                                push_z = COL_PUSH_CLAMP_MAX;
                            }
                        }
                        az = push_z < 0 ? -push_z : push_z;
                        if (az > COL_PUSH_CLAMP_MAX) {
                            if (push_z < 0) {
                                push_z = -COL_PUSH_CLAMP_MAX;
                            } else {
                                push_z = COL_PUSH_CLAMP_MAX;
                            }
                        }
                    }
                    g_omodel_actor_hit_flag = 1;
                    a1->x += push_x;
                    a1->z += push_z;
                    c1->x.w += push_x;
                    c1->z.w += push_z;
                    a1->last_hit_actor = a0->actor_slot_id;
                }
            }
        }
    }
    c1++;
    goto inner_loop;
next_outer:
    c0++;
    goto outer_loop;
exit_outer:
    return g_omodel_actor_hit_flag;
}

s32 col_point_vs_actors(Vec3s *pos, s32 radius, s32 half_h) {

    Re2GameState *g = (Re2GameState *)g_game_state;
    RE2_PTR_CELL(OmodelActorWork) *pp = g->target_actor_ptrs;

    while (pp != RE2_PTR_GET(g->enemy_list_end, RE2_PTR_CELL(OmodelActorWork))) {
        OmodelActorWork *ent = RE2_PTR_GET(*pp, OmodelActorWork);
        if (ent->flags & 1) {
            if (!(ent->flags & 2)) {
                OmodelColBox *box = ent->u.col;
                g_omodel_point_part_rem = ent->count;
loop_box:
                if (--g_omodel_point_part_rem >= 0) {
                    s32 r = radius + box->radius;
                    s32 dx = box->x.w - pos->x;
                    if ((u32)(dx + r) <= (u32)(r * 2)) {
                        s32 dz = box->z.w - pos->z;
                        if ((u32)(dz + r) <= (u32)(r * 2)) {
                            r -= gte_sqrt_u32(dx * dx + dz * dz);
                            if (r > 0) {
                                s32 h = box->half_h + half_h;
                                s32 dy = box->y.w - pos->y;
                                if (dy > -h && dy < h) {
                                    return 1;
                                }
                            }
                        }
                    }
                    box++;
                    goto loop_box;
                }
            }
        }
        pp++;
    }
    return 0;
}

s32 col_pos_vs_actor(Vec3i *pos, OmodelActorWork *actor_a, OmodelActorWork *actor_b) {
    OmodelColBox *s1;
    OmodelColBox *s2;
    s32 r, dx, dz, hy, dy;

    if ((actor_a->flags | actor_b->flags) & 2) {
        return 0;
    }
    if ((actor_a->flags & actor_b->flags) & COL_FLAG_NO_ACTOR_COL) {
        return 0;
    }
    s1 = &actor_a->u.col[0];
    s2 = &actor_b->u.col[0];
    r = s1->radius + s2->radius;
    dx = actor_b->u.col[0].x.w - (pos->x + s1->rot_ofs_x);
    dz = s2->z.w - (pos->z + s1->rot_ofs_z);
    if ((u32)(dx + r) > (u32)(r * 2)) {
        return 0;
    }
    if ((u32)(dz + r) > (u32)(r * 2)) {
        return 0;
    }
    if (r - gte_sqrt_u32(dx * dx + dz * dz) <= 0) {
        return 0;
    }
    hy = s2->half_h + s1->half_h;
    dy = s2->y.w - (pos->y + s1->ofs_y);
    if (dy <= -hy || dy >= hy) {
        return 0;
    }
    return 1;
}

void col_update_actor_cylinders(OmodelActorWork *actor, Re2Vec *base_pos) {

    Re2SVec sv;
    Re2Vec v;
    Re2Matrix mat;
    s32 n = actor->count;
    OmodelColBox *p = actor->u.col;

    while (n != 0) {
        s16 y = actor->yaw;
        sv.vz = 0;
        sv.vx = 0;
        sv.vy = y;
        gte_rot_matrix_yxz(&sv, &mat);
        if (actor->flags & COL_FLAG_HAS_PARENT_MTX) {
            gte_mtx_mul_inplace(RE2_PTR(void, actor->parent_mtx), &mat);
        }
        sv.vx = p->ofs_x;
        sv.vy = p->ofs_y;
        sv.vz = p->ofs_z;
        gte_apply_matrix_asm(&mat, &sv, &v);
        p->rot_ofs_x = v.vx;
        p->rot_ofs_z = v.vz;
        p->x.w = base_pos->vx + v.vx;
        p->y.w = base_pos->vy + v.vy;
        p->z.w = base_pos->vz + v.vz;
        p++;
        n--;
    }
}

void col_resolve_actor_all(OmodelActorWork *actor) {

    RE2_PTR_CELL(OmodelActorWork) *p;

    col_update_actor_cylinders(actor, (Re2Vec *)&actor->x);
    actor->last_hit_actor = INVALID_IDX_U8;
    for (p = (RE2_PTR_CELL(OmodelActorWork) *)g_actor_ptr_list; p != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(OmodelActorWork)); p++) {
        OmodelActorWork *o = RE2_PTR_GET(*p, OmodelActorWork);
        if (actor != o && (o->flags & 1)) {
            col_actor_vs_actor(o, actor);
        }
    }
}

void col_resolve_actor_mask(OmodelActorWork *actor) {

    RE2_PTR_CELL(OmodelActorWork) *p;
    u32 bit;
    u16 flags;

    col_update_actor_cylinders(actor, (Re2Vec *)&actor->x);
    bit = S16_SIGN_BIT;
    actor->last_hit_actor = INVALID_IDX_U8;
    flags = 0;
    for (p = (RE2_PTR_CELL(OmodelActorWork) *)g_actor_ptr_list; p != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(OmodelActorWork)); p++) {
        OmodelActorWork *o = RE2_PTR_GET(*p, OmodelActorWork);
        if (actor != o && (o->flags & 1) && col_actor_vs_actor(o, actor) != 0) {
            flags |= bit;
        }
        bit >>= 1;
    }
    actor->hit_actor_mask = flags;
}

void col_check_actor_bg(OmodelActorWork *actor, s32 col_mask) {

    actor->u.bg.bg_hit_flags = 0;
    if (!(actor->flags & 8) && (RE2_PTR_GET(actor->standing_omodel, void) == NULL)) {
        actor->flags &= ~COL_FLAG_BG_HIT_CLEAR;
        actor->u.bg.bg_hit_flags = sca_check_actor_collision(&actor->u.bg.primary, actor->u.bg.primary.half_x, 1 << actor->u.bg.floor_no, col_mask | SCA_COL_FLAG_ACTOR_BG);
        actor->u.bg.bg_hit_type = ((Re2GameState *)g_game_state)->sca_hit_box;
    }
    actor->u.bg.prev_col_x = actor->u.bg.primary.x.u.lo;
    actor->u.bg.prev_col_z = actor->u.bg.primary.z.u.lo;
}

static inline void add_x(Re2OmodelWork *p, s32 dx) {
    if (((u32)dx << 1) & 1U) {
        dx = 0;
    }
    p->col_pos_x += dx;
    p->pos_x += dx;
}

static inline void add_z(Re2OmodelWork *p, s32 dz) {
    if (((u32)dz << 1) & 1U) {
        dz = 0;
    }
    p->col_pos_z += dz;
    p->pos_z += dz;
}

s32 col_actor_vs_omodel(Re2OmodelWork *actor, Re2OmodelWork *omodel, s32 push_mode) {

    s32 sx, sz, dx, dz, dy, sy;
    s32 in_y;
    s32 x1, z1;

    if ((actor->flags & COL_FLAG_NO_OMODEL_COL) || (omodel->flags & 2)) {
        return 0;
    }
    sz = actor->col_size_x;
    sx = sz + omodel->col_half_x;
    sz += omodel->col_half_z;
    dx = omodel->col_pos_x - actor->col_pos_x;
    dz = omodel->col_pos_z - actor->col_pos_z;
    if ((u32)(dx + sx) > (u32)(sx * 2)) {
        return 0;
    }
    if ((u32)(dz + sz) > (u32)(sz * 2)) {
        return 0;
    }
    dy = omodel->col_pos_y - actor->col_pos_y;
    sy = actor->col_size_y + omodel->col_size_y;
    in_y = (u32)(dy + sy) < (u32)(sy * 2);
    if (!in_y) {
        return 0;
    }
    if (push_mode == 2) {
        return 1;
    }
    actor->hit_omodel_idx = (s8)(omodel - (Re2OmodelWork *)g_omodel_array);
    omodel->last_hit_actor = actor->actor_slot_id;
    {
        s32 pdy = omodel->prev_col_y - actor->prev_col_y;
        g_omodel_y_overlap_flag = (u32)(pdy + sy) < (u32)(sy * 2);
        if ((g_omodel_y_overlap_flag ^ in_y) & in_y) {
            if (push_mode != 0) {
                s32 b = actor->col_pos_y - omodel->col_ofs_y;
                s32 y = (dy < 0) ? (b - sy) : (b + sy);
                omodel->pos_y = y;
                omodel->col_pos_y = y + omodel->col_ofs_y;
            } else {
                s32 b = omodel->col_pos_y - actor->col_ofs_y;
                s32 y;
                if (dy < 0) {
                    b += 1;
                    y = b + sy;
                } else {
                    y = b - sy;
                }
                actor->pos_y = y;
                actor->col_pos_y = y + actor->col_ofs_y;
            }
        } else {
            s32 prev_x = actor->prev_col_x;
            x1 = omodel->col_pos_x;
            if ((u32)((x1 - prev_x) + sx) > (u32)(sx * 2)) {
                s32 x0 = actor->col_pos_x;
                s32 d = x0 - prev_x;
                sx++;
                if (push_mode != 0) {
                    add_x(omodel, ((d < 0) ? (x0 - sx) : (x0 + sx)) - x1);
                } else {
                    add_x(actor, ((d >= 0) ? (x1 - sx) : (x1 + sx)) - x0);
                }
                return 1;
            }
            {
                s32 prev_z = actor->prev_col_z;
                z1 = omodel->col_pos_z;
                if ((u32)((z1 - prev_z) + sz) > (u32)(sz * 2)) {
                    s32 z0 = actor->col_pos_z;
                    s32 d = z0 - prev_z;
                    sz++;
                    if (push_mode != 0) {
                        add_z(omodel, ((d < 0) ? (z0 - sz) : (z0 + sz)) - z1);
                    } else {
                        add_z(actor, ((d >= 0) ? (z1 - sz) : (z1 + sz)) - z0);
                    }
                    return 1;
                }
            }
            {
                s32 ax = dx * sz;
                s32 az;
                if (ax < 0) ax = -ax;
                az = dz * sx;
                if (az < 0) az = -az;
                if (az < ax) {
                    sx++;
                    if (push_mode != 0) {
                        s32 x0 = actor->col_pos_x;
                        add_x(omodel, ((dx < 0) ? (x0 - sx) : (x0 + sx)) - x1);
                    } else {
                        s32 x0 = actor->col_pos_x;
                        add_x(actor, ((dx >= 0) ? (x1 - sx) : (x1 + sx)) - x0);
                    }
                } else {
                    sz++;
                    if (push_mode != 0) {
                        s32 z0 = actor->col_pos_z;
                        add_z(omodel, ((dz < 0) ? (z0 - sz) : (z0 + sz)) - z1);
                    } else {
                        s32 z0 = actor->col_pos_z;
                        add_z(actor, ((dz >= 0) ? (z1 - sz) : (z1 + sz)) - z0);
                    }
                }
            }
        }
    }
    return 1;
}

s32 col_omodel_vs_omodel(OmodelWork *omodel_a, OmodelWork *omodel_b) {
    s32 pad[2];
    s32 dx, dz, dy;
    u32 sx, sz, sy;
    s32 in_y;
    s32 prev_in_y;
    s32 c1, c2;
    s32 old_v, b_v, n_v;
    s32 ytmp, a0_134;

    if ((omodel_a->flags | omodel_b->flags) & COL_FLAG_NO_OMODEL_COL) {
        return 0;
    }
    if ((omodel_a->flags & omodel_b->flags) & COL_FLAG_NO_OMODEL_PAIR) {
        return 0;
    }
    dx = omodel_b->box.x.w - omodel_a->box.x.w;
    dz = omodel_b->box.z.w - omodel_a->box.z.w;
    sx = omodel_a->box.half_x + omodel_b->box.half_x;
    sz = omodel_a->box.half_z + omodel_b->box.half_z;
    if ((u32)(dx + sx) > sx * 2) {
        return 0;
    }
    if ((u32)(dz + sz) > sz * 2) {
        return 0;
    }
    dy = omodel_b->box.y.w - omodel_a->box.y.w;
    sy = omodel_a->box.half_h + omodel_b->box.half_h;
    in_y = ((u32)(dy + sy) <= sy * 2);
    if (!in_y) {
        return 0;
    }
    ytmp = omodel_b->prev_pos_y + omodel_b->box.ofs_y;
    ytmp -= (omodel_a->prev_pos_y + (a0_134 = omodel_a->box.ofs_y));
    prev_in_y = ((u32)(ytmp + sy) <= sy * 2);
    if ((prev_in_y ^ in_y) & in_y) {
        s32 ny = omodel_a->pos_y.w + a0_134 - omodel_b->box.ofs_y;
        if (dy < 0) {
            ny--;
            ny -= sy;
        } else {
            ny++;
            ny += sy;
        }
        omodel_b->pos_y.w = ny;
        if ((RE2_PTR_ADDR(omodel_b) << 1) & 1U) { omodel_b->pos_x.w = ytmp + a0_134 + omodel_a->pos_x.w + omodel_a->pos_y.w + omodel_a->pos_z.w + omodel_b->pos_x.w; }
        return 1;
    }
    c1 = dx * (s32)sz;
    if (c1 < 0) c1 = -c1;
    c2 = dz * (s32)sx;
    if (c2 < 0) c2 = -c2;
    if (c2 < c1) {
        old_v = omodel_b->pos_x.w;
        b_v = omodel_a->pos_x.w;
        if (dx < 0) {
            b_v--;
            n_v = b_v - sx;
        } else {
            b_v++;
            n_v = b_v + sx;
        }
        omodel_b->pos_x.w = n_v;
        omodel_b->box.x.w += n_v - old_v;
    } else {
        old_v = omodel_b->pos_z.w;
        b_v = omodel_a->pos_z.w;
        if (dz < 0) {
            b_v--;
            n_v = b_v - sz;
        } else {
            b_v++;
            n_v = b_v + sz;
        }
        omodel_b->pos_z.w = n_v;
        omodel_b->box.z.w += n_v - old_v;
    }
    return 1;
}

s32 col_check_push_contact(Re2Actor *actor, Re2Actor *omodel) {

    Re2SVec sv;
    s32 dx, dz;
    s32 wx, wz;
    s32 adx, adz;

    sv.vx = (actor->col_size_x * COL_PUSH_REACH_PCT) / COL_PCT_DENOM + COL_CONTACT_MARGIN;
    sv.vz = 0;
    camutil_rotate_vec_y(actor->rot_y.s, &sv, &sv);
    sv.vx += actor->pos_x.w;
    sv.vz += actor->pos_z.w;
    wx = omodel->col_half_x - COL_CONTACT_MARGIN;
    wz = omodel->col_half_z - COL_CONTACT_MARGIN;
    dx = omodel->pos_x.w - actor->pos_x.w;
    dz = omodel->pos_z.w - actor->pos_z.w;
    if ((u32)(dx + wx) > (u32)(wx * 2) && (u32)(dz + wz) > (u32)(wz * 2)) {
        return 0;
    }
    adx = dx < 0 ? -dx : dx;
    adz = dz < 0 ? -dz : dz;
    if (adz < adx) {
        dx = sv.vx - omodel->col_x;
        dz = actor->pos_z.w - omodel->col_z;
        wz += actor->col_half_x;
    } else {
        dx = actor->pos_x.w - omodel->col_x;
        dz = sv.vz - omodel->col_z;
        wx += actor->col_half_x;
    }
    if ((u32)(dx + wx) > (u32)(wx * 2)) {
        return 0;
    }
    return (u32)(dz + wz) <= (u32)(wz * 2);
}

s32 col_pl_check_climb_drop(s32 char_idx) {


    Re2SVec sv;
    Vec3i pos;
    s16 rot;
    s32 res;
    Re2OmodelWork *om;
    Re2OmodelWork *om2;
    s32 flg;
    s32 h;
    Re2Actor *pl = (Re2Actor *)g_player_actor;

    rot = (pl->rot_y.u + ANGLE_45) & ~ANGLE_QUADRANT_MASK;
    if (pl->floor_no < COL_MAX_FLOOR_NO) {
        sv.vx = k_omodel_pl_climb_dist_table[char_idx];
        sv.vz = 0;
        camutil_rotate_vec_y(rot, &sv, &sv);
        pos.x = sv.vx + pl->pos_x.w;
        pos.y = pl->pos_y.w - FLOOR_HEIGHT_STEP;
        pos.z = sv.vz + pl->pos_z.w;
        res = sca_check_actor_collision(&pos, 0, 1 << pl->floor_no, SCA_COL_MASK_CLIMB_PL);
        om = (Re2OmodelWork *)col_find_climb_omodel((Re2OmodelWork *)pl);
        if ((res & 2) || om != NULL) {
            if (pos.y >= (s16)sca_query_floor_ceil_y(&pos, pl->col_size_x, SCA_COL_MASK_CLIMB_PL, 0)) {
                if (!(g_sca_query_hit_flags & 1)) {
                    if (col_pos_vs_all_actors(&pos, (s32 *)pl) == 0) {
                        if (om != NULL) {
                            RE2_PTR_SET(pl->standing_omodel, Re2OmodelWork, om);
                        } else {
                            RE2_PTR_SET(pl->standing_omodel, Re2OmodelWork, NULL);
                        }
                        pl->routine.sbytes.routine_1 = 8;
                        pl->routine.sbytes.routine_3 = 0;
                        pl->routine.sbytes.routine_2 = 0;
                        return 1;
                    }
                }
            }
        }
    }
    sv.vx = k_omodel_pl_drop_dist_table[char_idx];
    sv.vz = 0;
    camutil_rotate_vec_y(rot, &sv, &sv);
    pos.x = sv.vx + pl->pos_x.w;
    pos.z = sv.vz + pl->pos_z.w;
    pos.y = pl->pos_y.w;
    h = sca_query_floor_ceil_y(&pos, pl->col_size_x, pl->type << 8, 0);
    pos.y = h;
    if (g_sca_query_ceil_y < pos.y) {
        pos.y = g_sca_query_ceil_y;
    }
    flg = sca_check_actor_collision(&pos, 0, 1 << pl->floor_no, pl->type << 8) & 4;
    if (pos.y > pl->pos_y.w) {
        if (flg != 0 || RE2_PTR_GET(pl->standing_omodel, Re2OmodelWork) != NULL) {
            for (om2 = (Re2OmodelWork *)g_omodel_array; om2 < RE2_PTR_GET(((Re2GameState *)g_game_state)->omodel_end, Re2OmodelWork); om2++) {
                if (om2->flags & 1) {
                    if (!(om2->flags & 2) && om2 != RE2_PTR_GET(pl->standing_omodel, Re2OmodelWork)) {
                        if (col_point_vs_omodel(&pos, (Re2OmodelWork *)om2, pl->col_size_x, 1) != 0) {
                            return 0;
                        }
                        {
                            s16 saved_y = pos.y;
                            pos.y = pl->pos_y.w;
                            if (col_point_vs_omodel(&pos, (Re2OmodelWork *)om2, pl->col_size_x, 1) != 0) {
                                return 0;
                            }
                            pos.y = saved_y;
                        }
                    }
                }
            }
            if (col_pos_vs_all_actors(&pos, (s32 *)pl) == 0) {
                if (RE2_PTR_GET(pl->standing_omodel, Re2OmodelWork) != NULL) {
                    RE2_PTR_SET(pl->standing_omodel, Re2OmodelWork, NULL);
                }
                pl->routine.sbytes.routine_1 = 8;
                pl->routine.sbytes.routine_2 = 2;
                pl->routine.sbytes.routine_3 = 0;
                return 1;
            }
        }
    }
    return 0;
}

s32 col_em_check_climb_drop(OmodelWork *actor) {

    Vec3s sv;
    VEC v;
    s16 rot;
    s32 hit;
    OmodelWork *p;

    rot = (actor->yaw.u + ANGLE_45) & ANGLE_CARDINAL_MASK;
    if (actor->char_id < COL_PLAYER_CHAR_ID_LIMIT) {
        sv.x = k_omodel_em_climb_dist_table[actor->char_id + COL_PLAYER_CHAR_ID_LIMIT];
    } else {
        sv.x = k_omodel_em_climb_dist_table[actor->char_id - COL_NPC_CHAR_ID_BASE];
    }
    sv.z = 0;
    camutil_rotate_vec_y(rot, &sv, &sv);

    v.x = sv.x + actor->pos_x.w;
    v.y.l = actor->pos_y.w - FLOOR_HEIGHT_STEP;
    v.z = sv.z + actor->pos_z.w;

    if (actor->char_id == COL_CHAR_ID_PARTNER_A || actor->char_id == COL_CHAR_ID_ADA || actor->char_id == COL_CHAR_ID_SHERRY) {
        hit = sca_check_actor_collision(&v, 0, 1 << actor->floor_no, SCA_COL_MASK_PARTNER);
    } else {
        hit = sca_check_actor_collision(&v, 0, 1 << actor->floor_no, SCA_COL_MASK_ENEMY);
    }

    if ((hit & 2) && actor->floor_no < COL_MAX_FLOOR_NO && v.y.l >= (s16)sca_query_floor_ceil_y(&v, actor->box.radius, actor->col_mask_hi << 8, 0) && !(g_sca_query_hit_flags & 1) && col_pos_vs_all_actors(&v, (s32 *)actor) == 0) {
        if ((((Re2GameState *)g_game_state)->status_flg & SYS_FLAG_PARTNER_ACTIVE) && actor == RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], OmodelWork)) {
            actor->render_flags.bytes.routine_1 = 8;
        } else if (actor->render_flags.bytes.routine_1 == 4) {
            actor->render_flags.bytes.routine_1 = EM_SUB_CLIMB_WALK;
        } else {
            actor->render_flags.bytes.routine_1 = EM_SUB_CLIMB_RUN;
        }
        actor->render_flags.sbytes.routine_2 = 0;
        goto ret1;
    }

    if (actor->char_id < COL_PLAYER_CHAR_ID_LIMIT) {
        sv.x = k_omodel_em_drop_dist_table[actor->char_id + COL_PLAYER_CHAR_ID_LIMIT];
    } else {
        sv.x = k_omodel_em_drop_dist_table[actor->char_id - COL_NPC_CHAR_ID_BASE];
    }
    sv.z = 0;
    camutil_rotate_vec_y(rot, &sv, &sv);

    v.x = sv.x + actor->pos_x.w;
    v.z = sv.z + actor->pos_z.w;
    v.y.l = actor->pos_y.w;
    v.y.l = sca_query_floor_ceil_y(&v, actor->box.radius, actor->col_mask_hi << 8, 0);

    if (actor->char_id == COL_CHAR_ID_PARTNER_A || actor->char_id == COL_CHAR_ID_ADA || actor->char_id == COL_CHAR_ID_SHERRY) {
        hit = sca_check_actor_collision(&v, 0, 1 << actor->floor_no, SCA_COL_MASK_PARTNER);
    } else {
        hit = sca_check_actor_collision(&v, 0, 1 << actor->floor_no, SCA_COL_MASK_ENEMY);
    }

    if (v.y.l > actor->pos_y.w && (hit & 4)) {
        for (p = (OmodelWork *)g_omodel_array; p < RE2_PTR_GET(((Re2GameState *)g_game_state)->omodel_end, OmodelWork); p++) {
            if (p->flags & 1) {
                if (!(p->flags & 2) && (void *)p != RE2_PTR_GET(actor->part.standing_omodel, void)) {
                    s16 old_y;
                    if (col_point_vs_omodel((Vec3i *)&v, (Re2OmodelWork *)p, actor->box.radius, 1) != 0) {
                        return 0;
                    }
                    old_y = v.y.w.l;
                    v.y.l = actor->pos_y.w;
                    if (col_point_vs_omodel((Vec3i *)&v, (Re2OmodelWork *)p, actor->box.radius, 1) != 0) {
                        return 0;
                    }
                    v.y.l = old_y;
                }
            }
        }
        if (col_pos_vs_all_actors(&v, (s32 *)actor) == 0) {
            if ((((Re2GameState *)g_game_state)->status_flg & SYS_FLAG_PARTNER_ACTIVE) && actor == RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], OmodelWork)) {
                actor->render_flags.bytes.routine_1 = 8;
            } else if (actor->render_flags.bytes.routine_1 == 4) {
                actor->render_flags.bytes.routine_1 = EM_SUB_DROP_WALK;
            } else {
                actor->render_flags.bytes.routine_1 = EM_SUB_DROP_RUN;
            }
            actor->render_flags.sbytes.routine_2 = 2;
ret1:
            actor->render_flags.sbytes.routine_3 = 0;
            if ((RE2_PTR_ADDR(actor) << 1) & 1U) {
                actor->render_flags.sbytes.routine_3 = 1;
            }
            actor->part.part_mesh_ptr.climb_yaw = actor->yaw.u;
            return 1;
        }
    }

    return 0;
}

s32 col_check_climb_contact(OmodelWork *actor, OmodelWork *omodel) {

    Re2SVec sv;
    s32 dx, dz;
    s32 rx, rz;
    s32 ax, az;
    s32 tx, tz;

    sv.vx = (actor->box.radius * COL_CLIMB_REACH_PCT) / COL_PCT_DENOM + COL_CONTACT_MARGIN;
    sv.vz = 0;
    camutil_rotate_vec_y(actor->yaw.s, &sv, &sv);
    sv.vx += actor->pos_x.u.lo;
    sv.vz += actor->pos_z.u.lo;
    dx = omodel->pos_x.w - actor->pos_x.w;
    dz = omodel->pos_z.w - actor->pos_z.w;
    rx = omodel->box.half_x - COL_CONTACT_MARGIN;
    rz = omodel->box.half_z - COL_CONTACT_MARGIN;
    if ((u32)(dx + rx) > (u32)(rx * 2) && (u32)(dz + rz) > (u32)(rz * 2)) {
        return 0;
    }
    ax = dx;
    if (dx < 0) {
        ax = -dx;
    }
    az = dz;
    if (dz < 0) {
        az = -dz;
    }
    if (az < ax) {
        dx = sv.vx - omodel->box.x.w;
        dz = actor->pos_z.w - omodel->box.z.w;
    } else {
        dx = actor->pos_x.w - omodel->box.x.w;
        dz = sv.vz - omodel->box.z.w;
    }
    if ((u32)(dx + rx) > (u32)(rx * 2)) {
        return 0;
    }
    return (u32)(dz + rz) <= (u32)(rz * 2);
}

Re2OmodelWork *col_find_climb_omodel(Re2OmodelWork *actor) {

    Re2OmodelWork *p;

    for (p = (Re2OmodelWork *)g_omodel_array; p < RE2_PTR_GET(((Re2GameState *)g_game_state)->omodel_end, Re2OmodelWork); p++) {
        if ((p->flags & OMODEL_FLAG_CLIMBABLE_ACT) == OMODEL_FLAG_CLIMBABLE_ACT && actor->floor_no == p->floor_no && RE2_PTR_GET(actor->standing_omodel, struct Re2OmodelWork) != p && col_check_climb_contact((OmodelWork *)actor, (OmodelWork *)p) != 0) {
            return p;
        }
    }
    return (void *)0;
}

void col_clamp_on_omodel(OmodelWork *actor, OmodelWork *omodel) {

    OmodelClampVec4 arr = k_omodel_clamp_default_vec;
    s32 unused_vec[4];
    OmodelColBox *b0;
    OmodelColBox *b1;
    s32 dx_lim;
    s32 dz_lim;
    s32 dx;
    s32 dz;
    u32 out_flags;
    u32 prev_flags;
    OmodelWork *p;
    s32 px, pz;
    s32 z_overlap_flags, x_overlap_flags;

    (void)unused_vec;

    arr.a[0] += actor->box.radius;
    if (actor->flags & COL_FLAG_NO_OMODEL_COL) {
        return;
    }
    if (omodel->flags & 2) {
        return;
    }
    b0 = &actor->box;
    RE2_PTR_SET(actor->part.standing_omodel, void, col_find_standing_omodel((Re2Actor *)actor, b0));
    if (RE2_PTR_GET(actor->part.standing_omodel, OmodelWork) != omodel) {
        return;
    }
    b1 = &omodel->box;
    dz_lim = -(s32)(b0->half_x >> 1);
    dx_lim = dz_lim + b1->half_x;
    dx = b1->x.w - b0->x.w;
    dz_lim += b1->half_z;
    dz = b1->z.w - b0->z.w;
    out_flags = ((u32)(dx + dx_lim) > (u32)(dx_lim * 2));
    if ((u32)(dz + dz_lim) > (u32)(dz_lim * 2)) {
        out_flags |= 2;
    }
    {
        px = b1->x.w - (actor->prev_col_x + b0->ofs_x);
        pz = b1->z.w - (actor->prev_col_z + b0->ofs_z);
        prev_flags = ((u32)(px + dx_lim) > (u32)(dx_lim * 2));
        if ((u32)(pz + dz_lim) > (u32)(dz_lim * 2)) {
            prev_flags |= 2;
        }
    }
    if (out_flags & 1) {
        p = (OmodelWork *)g_omodel_array;
        while (p < RE2_PTR_GET(((Re2GameState *)g_game_state)->omodel_end, OmodelWork)) {
            OmodelColBox *pb;
            if (p == omodel) {
                goto next_p_1;
            }
            if ((p->flags & OMODEL_FLAG_CLIMBABLE_ACT) != OMODEL_FLAG_CLIMBABLE_ACT) {
                goto next_p_1;
            }
            if (p->flags & 2) {
                goto next_p_1;
            }
            pb = &p->box;
            if ((b1->y.w - b1->half_h) != (pb->y.w - pb->half_h)) {
                goto next_p_1;
            }
            {
                {
                    u16 rz1 = b1->half_z;
                    u16 rz_p = pb->half_z;
                    s32 l1 = (rz1 + rz_p) - b0->half_x;
                    s32 z_p = pb->z.w;
                    s32 z1 = b1->z.w;
                    if ((u32)((z_p - z1) + l1) < (u32)(l1 * 2)) {
                        s32 z0 = b0->z.w;
                        s32 dz_p = z_p - z0;
                        l1 = rz_p;
                        if ((u32)(dz_p + l1) <= (u32)(l1 * 2)) {
                            s32 x1 = b1->x.w;
                            s32 x_p = pb->x.w;
                            s32 diff_x = (x1 - x_p) ^ dx;
                            s32 rx_sum = b1->half_x + pb->half_x + OMODEL_ADJ_GAP_MARGIN;
                            if ((u32)((x_p - x1) + rx_sum) <= (u32)(rx_sum * 2) && diff_x > 0) {
                                s32 l2;
                                l2 = -(s32)(b0->half_z >> 1);
                                l1 = l2 + rz1;
                                l2 += rz_p;
                                z_overlap_flags = ((u32)((z1 - z0) + l1) < (u32)(l1 * 2));
                                if ((u32)(dz_p + l2) < (u32)(l2 * 2)) {
                                z_overlap_flags |= 2;
                            }
                            if (z_overlap_flags == 3) {
                                pz = actor->prev_col_z + b0->ofs_z;
                                z_overlap_flags = ((u32)((z1 - pz) + l1) > (u32)(l1 * 2));
                                if ((u32)((z_p - pz) + l2) > (u32)(l2 * 2)) {
                                    z_overlap_flags |= 2;
                                }
                                if (z_overlap_flags != 0) {
                                    col_clamp_omodel_x(actor, b1, dx, dx_lim);
                                }
                                return;
                            }
                            if (prev_flags == 0 && (z_overlap_flags & 1)) {
                                col_clamp_omodel_x(actor, b1, dx, dx_lim);
                                return;
                            }
                            out_flags = 2;
                            if (z_overlap_flags == 1) {
                                b1 = pb;
                                col_clamp_omodel_z(actor, b1, b1->z.w - z0, dz_lim);
                                return;
                            }
                            {
                                pz = actor->prev_col_z + b0->ofs_z;
                                if ((u32)((z1 - pz) + l1) < (u32)(l1 * 2) && (u32)((pb->z.w - pz) + l2) < (u32)(l2 * 2)) {
                                    col_clamp_omodel_z(actor, b1, dz, dz_lim);
                                    return;
                                }
                                if ((dz ^ (z1 - pb->z.w)) < 0) {
                                    col_clamp_omodel_x(actor, b1, dx, dx_lim);
                                }
                            }
                        }
                    }
                }
                }
            }
        next_p_1:; p++;
        }
    }
    if (out_flags & 2) {
        p = (OmodelWork *)g_omodel_array;
        while (p < RE2_PTR_GET(((Re2GameState *)g_game_state)->omodel_end, OmodelWork)) {
            OmodelColBox *pb;
            if (p == omodel) {
                goto next_p_2;
            }
            if ((p->flags & OMODEL_FLAG_CLIMBABLE_ACT) != OMODEL_FLAG_CLIMBABLE_ACT) {
                goto next_p_2;
            }
            if (p->flags & 2) {
                goto next_p_2;
            }
            pb = &p->box;
            if ((b1->y.w - b1->half_h) != (pb->y.w - pb->half_h)) {
                goto next_p_2;
            }
            {
                {
                    u16 rx1 = b1->half_x;
                    u16 rx_p = pb->half_x;
                    u16 rx0 = b0->half_x;
                    s32 l1 = (rx1 + rx_p) - rx0;
                    s32 x_p = pb->x.w;
                    s32 x1 = b1->x.w;
                    if ((u32)((x_p - x1) + l1) < (u32)(l1 * 2)) {
                        s32 x0 = b0->x.w;
                        s32 dx_p = x_p - x0;
                        l1 = rx_p;
                        if ((u32)(dx_p + l1) <= (u32)(l1 * 2)) {
                            s32 z1 = b1->z.w;
                            s32 z_p = pb->z.w;
                            s32 diff_z = (z1 - z_p) ^ dz;
                            s32 rz_sum = b1->half_z + pb->half_z + OMODEL_ADJ_GAP_MARGIN;
                            if ((u32)((z_p - z1) + rz_sum) <= (u32)(rz_sum * 2) && diff_z > 0) {
                                s32 l2;
                                l2 = -(s32)(rx0 >> 1);
                                l1 = l2 + rx1;
                                l2 += rx_p;
                                x_overlap_flags = ((u32)((x1 - x0) + l1) < (u32)(l1 * 2));
                                if ((u32)(dx_p + l2) < (u32)(l2 * 2)) {
                                x_overlap_flags |= 2;
                            }
                            if (x_overlap_flags == 3) {
                                px = actor->prev_col_x + b0->ofs_x;
                                x_overlap_flags = ((u32)((x1 - px) + l1) < (u32)(l1 * 2));
                                if ((u32)((x_p - px) + l2) < (u32)(l2 * 2)) {
                                    x_overlap_flags |= 2;
                                }
                                if (x_overlap_flags != 3) {
                                    col_clamp_omodel_z(actor, b1, dz, dz_lim);
                                }
                                return;
                            }
                            if (prev_flags == 0 && (x_overlap_flags & 1)) {
                                col_clamp_omodel_z(actor, b1, dz, dz_lim);
                                return;
                            }
                            out_flags = 1;
                            if (x_overlap_flags == 1) {
                                col_clamp_omodel_x(actor, pb, pb->x.w - x0, dx_lim);
                                return;
                            }
                            {
                                px = actor->prev_col_x + b0->ofs_x;
                                if ((u32)((x1 - px) + l1) < (u32)(l1 * 2) && (u32)((pb->x.w - px) + l2) < (u32)(l2 * 2)) {
                                    col_clamp_omodel_x(actor, b1, dx, dx_lim);
                                    return;
                                }
                                if ((dx ^ (x1 - pb->x.w)) < 0) {
                                    col_clamp_omodel_z(actor, b1, dz, dz_lim);
                                }
                            }
                        }
                    }
                }
                }
            }
        next_p_2:; p++;
        }
    }
    if (((u32)dz << 1) & 1U) {
        if (dz) { s32 t0, t1; z_overlap_flags = ((OmodelWork *)g_omodel_array)[0].flags; t0 = ((OmodelWork *)g_omodel_array)[0].pos_x.w; t1 = ((OmodelWork *)g_omodel_array)[0].pos_z.w; ((OmodelWork *)g_omodel_array)[0].pos_x.w = (t0 ^ t1) + z_overlap_flags; } else { s32 t0, t1; x_overlap_flags = ((OmodelWork *)g_omodel_array)[0].flags; t0 = ((OmodelWork *)g_omodel_array)[0].pos_x.w; t1 = ((OmodelWork *)g_omodel_array)[0].pos_z.w; ((OmodelWork *)g_omodel_array)[0].pos_x.w = (t0 ^ t1) + x_overlap_flags; }
    }
    out_flags &= prev_flags ^ out_flags;
    if (out_flags & 1) {
        s32 old_x = actor->pos_x.w;
        s32 base = b1->x.w - b0->ofs_x;
        s32 new_x;
        if (dx >= 0) {
            new_x = base - dx_lim;
        } else {
            new_x = base + dx_lim;
        }
        actor->pos_x.w = new_x;
        b0->x.w += new_x - old_x;
    }
    if (out_flags & 2) {
        s32 old_z = actor->pos_z.w;
        s32 base = b1->z.w - b0->ofs_z;
        s32 new_z;
        if (dz >= 0) {
            new_z = base - dz_lim;
        } else {
            new_z = base + dz_lim;
        }
        actor->pos_z.w = new_z;
        b0->z.w += new_z - old_z;
    }
    RE2_PTR_SET(actor->part.standing_omodel, void, col_find_standing_omodel((Re2Actor *)actor, b0));
}

void col_clamp_omodel_x(OmodelWork *actor, OmodelColBox *box_obj, s32 dx, s32 limit_x) {
    s32 old_x;
    s32 base_x;
    s32 new_x;
    OmodelColBox *box;

    box = &actor->box;
    old_x = actor->pos_x.w;
    base_x = box_obj->x.w - box->ofs_x;
    if (dx >= 0) {
        new_x = base_x - limit_x;
    } else {
        new_x = base_x + limit_x;
    }
    actor->pos_x.w = new_x;
    box->x.w += new_x - old_x;
    RE2_PTR_SET(actor->part.standing_omodel, void, col_find_standing_omodel((Re2Actor *)actor, box));
}

void col_clamp_omodel_z(OmodelWork *actor, OmodelColBox *box_obj, s32 dz, s32 limit_z) {
    s32 old_z;
    s32 base_z;
    s32 new_z;
    OmodelColBox *box;

    box = &actor->box;
    old_z = actor->pos_z.w;
    base_z = box_obj->z.w - box->ofs_z;
    if (dz >= 0) {
        new_z = base_z - limit_z;
    } else {
        new_z = base_z + limit_z;
    }
    actor->pos_z.w = new_z;
    box->z.w += new_z - old_z;
    RE2_PTR_SET(actor->part.standing_omodel, void, col_find_standing_omodel((Re2Actor *)actor, box));
}

Re2OmodelWork *col_find_standing_omodel(Re2Actor *actor, OmodelColBox *bounds) {

    Re2OmodelWork *p;
    s32 r, rx, flags;

    for (p = (Re2OmodelWork *)g_omodel_array; p < RE2_PTR_GET(((Re2GameState *)g_game_state)->omodel_end, Re2OmodelWork); p++) {
        if ((p->flags & OMODEL_FLAG_CLIMBABLE_ACT) != OMODEL_FLAG_CLIMBABLE_ACT) {
            continue;
        }
        if (p->flags & 2) {
            continue;
        }
        if (actor->pos_y.w != p->col_pos_y - p->col_size_y) {
            continue;
        }
        r = -(s32)(bounds->half_x >> 1);
        rx = r + p->col_half_x;
        r += p->col_half_z;
        flags = ((u32)((p->col_pos_x - bounds->x.w) + rx) > (u32)(rx * 2));
        if ((u32)((p->col_pos_z - bounds->z.w) + r) > (u32)(r * 2)) {
            flags |= 2;
        }
        if (flags == 0) {
            return p;
        }
    }
    return RE2_PTR_GET(actor->standing_omodel, Re2OmodelWork);
}

void col_pull_inside_omodel(Re2Actor *actor, Re2Actor *omodel, s32 unused_param, u32 max_step) {
    s32 dx;
    s32 dz;
    s32 r;
    s32 rx;
    s32 flags;
    u32 d;

    if ((actor->be_flg & COL_FLAG_NO_OMODEL_COL) || (omodel->be_flg & 2)) {
        return;
    }
    dx = omodel->col_x - actor->col_x;
    dz = omodel->col_z - actor->col_z;
    r = -(s32)(actor->col_half_x >> 1);
    rx = r + omodel->col_half_x;
    r += omodel->col_half_z;
    flags = ((u32)(dx + rx) > (u32)(rx * 2));
    if ((u32)(dz + r) > (u32)(r * 2)) {
        flags |= 2;
    }
    if (flags == 0) {
        return;
    }
    if (flags & 1) {
        s32 a;
        d = max_step;
        if (dx < 0) {
            a = -dx;
        } else {
            a = dx;
        }
        if ((u32)(a - rx) < max_step) {
            s32 b;
            if (dx < 0) {
                b = -dx;
            } else {
                b = dx;
            }
            d = b - rx;
        }
        {
            s32 v = d;
            if (dx >= 0) {
                v = -v;
            }
            dx = v;
        }
        actor->pos_x.w -= dx;
        actor->col_x -= dx;
    }
    if (flags & 2) {
        s32 a;
        if (dz < 0) {
            a = -dz;
        } else {
            a = dz;
        }
        if ((u32)(a - r) < max_step) {
            s32 b;
            if (dz < 0) {
                b = -dz;
            } else {
                b = dz;
            }
            max_step = b - r;
        }
        if (dz >= 0) {
            max_step = -(s32)max_step;
        }
        dz = max_step;
        actor->pos_z.w -= dz;
        actor->col_z -= dz;
    }
}

s32 col_point_vs_omodel(Vec3i *pos, Re2OmodelWork *omodel, s32 margin_xz, s32 check_y) {
    s32 dx = pos->x - omodel->col_pos_x;
    s32 dz = pos->z - omodel->col_pos_z;
    s32 rx = omodel->col_half_x + margin_xz;
    s32 rz = omodel->col_half_z + margin_xz;

    if ((u32)(dx + rx) > (u32)(rx * 2)) {
        return 0;
    }
    if ((u32)(dz + rz) > (u32)(rz * 2)) {
        return 0;
    }
    if (check_y != 0) {
        s32 dy = pos->y - omodel->col_pos_y;
        s32 ry = omodel->col_size_y - 1;
        if (ry < 0) {
            return 0;
        }
        if ((u32)(dy + ry) > (u32)(ry * 2 + 1)) {
            return 0;
        }
    }
    return 1;
}

s32 col_pos_vs_all_actors(void *pos_ptr, s32 *self_actor) {

    RE2_PTR_CELL(s32) *p;

    if (*self_actor & 2) {
        return 0;
    }
    for (p = (RE2_PTR_CELL(s32) *)g_actor_ptr_list; p != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(s32)); p++) {
        s32 *e = RE2_PTR_GET(*p, s32);
        if (self_actor != e && (*e & 1) && col_pos_vs_actor((Vec3i *)pos_ptr, (OmodelActorWork *)self_actor, (OmodelActorWork *)e) != 0) {
            return 1;
        }
    }
    return 0;
}

OmodelWork *col_pos_find_omodel(Vec3i *pos, OmodelWork *actor) {

    OmodelWork *p;
    OmodelColBox *s1;
    s32 r0;

    if (actor->flags & COL_FLAG_NO_OMODEL_COL) {
        return NULL;
    }
    s1 = &actor->box;
    r0 = s1->half_x;
    for (p = (OmodelWork *)g_omodel_array; p < RE2_PTR_GET(((Re2GameState *)g_game_state)->omodel_end, OmodelWork); p++) {
        s32 px, dy, ry, dx, dz, rx, rz;
        if (p->flags & 2) {
            continue;
        }
        px = p->box.x.w;
        dy = px - pos->y;
        ry = s1->half_h + p->box.half_h;
        if ((u32)(dy + ry) >= (u32)(ry * 2)) {
            continue;
        }
        dx = px - pos->x;
        dz = p->box.z.w - pos->z;
        rx = r0 + p->box.half_x;
        rz = r0 + p->box.half_z;
        if ((u32)(dx + rx) < (u32)(rx * 2) && (u32)(dz + rz) < (u32)(rz * 2)) {
            return p;
        }
    }
    return NULL;
}

void omodel_debug_check_noop(void *actor) {

    OmodelDebugFrame f;
    f.s = *(OmodelDebugPad8 *)&k_omodel_clamp_default_vec;
}

void omodel_init_slot(s32 slot_idx, OmodelInitDesc *desc) {

    OmodelWork *e = &((OmodelWork *)g_omodel_array)[slot_idx];
    s16 *p;
    s16 key;
    s32 tex_b;

    e->tex_a.tex_handle_a = desc->tex_handle_a;
    e->tex_handle_b = desc->tex_handle_b;
    e->vtx_buf = desc->vtx_buf;
    RE2_PTR_SET(e->model_hdr, OmodelModelHdr, RE2_PTR_GET(desc->model_hdr, OmodelModelHdr));
    e->mesh_id_a = desc->mesh_id_a;
    e->mesh_id_b = desc->mesh_id_b;
    e->mesh_flags = desc->mesh_flags;
    RE2_PTR_SET(e->mesh_ptr, void, RE2_PTR_GET(desc->mesh_ptr, void));

    e->part.part_tex_a = desc->tex_handle_a;
    e->part.part_tex_b = desc->tex_handle_b;
    e->part.part_vtx_buf = desc->vtx_buf;
    RE2_PTR_SET(e->part.part_model_hdr, OmodelModelHdr, RE2_PTR_GET(desc->model_hdr, OmodelModelHdr));
    e->part.part_mesh_id_a = desc->mesh_id_a;
    e->part.part_mesh_id_b = desc->mesh_id_b;
    e->part.part_mesh_flags = desc->mesh_flags;
    RE2_PTR_SET(e->part.part_mesh_ptr.ptr, void, RE2_PTR_GET(desc->mesh_ptr, void));

    if (RE2_PTR_GET(e->model_hdr, OmodelModelHdr) != NULL) {
        RE2_PTR_SET(e->part.part_mesh_ptr.ptr, void, RE2_PTR_GET(RE2_PTR_GET(e->model_hdr, OmodelModelHdr)->meshes, OmodelMeshHdr));
        ((Re2GameState *)g_game_state)->morph_pool_ptr = RE2_PTR_ADDR(em_mgr_alloc_mesh_vtx_buf(e->part_work, RE2_PTR(void, ((Re2GameState *)g_game_state)->morph_pool_ptr)));
    } else {
        RE2_PTR_SET(e->part.part_mesh_ptr.ptr, void, NULL);
    }

    {
        s32 *part_tex_a_ptr = &e->part.part_tex_a;
        s32 *render_flags_ptr = &e->render_flags.s_word;
        *part_tex_a_ptr = desc->tex_handle_a;
        tex_b = desc->tex_handle_b;
        *render_flags_ptr = 0;
    }
    e->tint_color = OMODEL_TINT_NEUTRAL;
    e->mesh_flags = -1;
    e->part.part_tex_b = tex_b;
    p = k_omodel_slot_preset_table;
    key = (((u16)((Re2GameState *)g_game_state)->stage_no + 1) << 12) + ((u16)((Re2GameState *)g_game_state)->room_no * OMODEL_CUTS_PER_ROOM);
    RE2_PTR_SET(e->uv_scroll_cfg, OmodelUvScrollCfg, NULL);
    while (p[0] != -1) {
        if (p[0] == key && slot_idx == p[1]) {
            RE2_PTR_SET(e->uv_scroll_cfg, OmodelUvScrollCfg, (OmodelUvScrollCfg *)&p[2]);
            e->char_id = 1;
            break;
        }
        p += 4;
    }

    if (e->char_id == 1) {
        OmodelMeshHdr *sub = RE2_PTR_GET(RE2_PTR_GET(e->model_hdr, OmodelModelHdr)->meshes, OmodelMeshHdr);
        OmodelMeshPrim *s0 = RE2_PTR_GET(sub->base_prim, OmodelMeshPrim);
        s32 i;
        OmodelScrollVtx *vp;

        RE2_PTR_SET(sub->active_prim, OmodelMeshPrim, s0);
        if (e->vtx_buf != 0) {
            memcpy(RE2_PTR(void, e->vtx_buf), RE2_PTR_GET(s0->verts, OmodelScrollVtx), s0->vtx_count * OMODEL_VTX_STRIDE_BYTES);
        }
        i = s0->vtx_count;
        vp = RE2_PTR_GET(s0->verts, OmodelScrollVtx);
        while (--i != -1) {
            vp->r = BYTE_MASK;
            vp->g = BYTE_MASK;
            vp->b = BYTE_MASK;
            vp->a = BYTE_MASK;
            vp++;
        }
    }
}

void omodel_pre_anim_noop(s32 idx, void *entry) {

}

void omodel_post_anim_noop(s32 idx, void *entry) {

}

void omodel_tex_anim_update(void) {

    u32 i;
    OmodelTexAnimEntry *p;
    u32 count;
    u32 slot_idx;

    count = g_omodel_tex_anim_table.count;
    if (count != 0) {
        slot_idx = ((Re2GameState *)g_game_state)->frame_toggle;
        p = g_omodel_tex_anim_table.entries;
        i = 0;
        do {
            void *a1 = &p->slots[slot_idx];
            if (p->flags & OMODEL_TEX_ANIM_ACTIVE) {
                omodel_tex_anim_step((OmodelTexAnimCtrl *)p, a1, p->flags & ~OMODEL_TEX_ANIM_ACTIVE);
            } else if (p->flags & OMODEL_TEX_ANIM_ALT) {
                omodel_tex_anim_alt_noop(p, a1, p->flags & ~OMODEL_TEX_ANIM_ALT);
            }
            p++;
            i++;
        } while (i < count);
    }
}

enum OmodelTexAnimMode {
    OMODEL_TEX_ANIM_STATIC       = 0,
    OMODEL_TEX_ANIM_ONCE         = 1,
    OMODEL_TEX_ANIM_LOOP         = 2,
    OMODEL_TEX_ANIM_PINGPONG_FWD = 3,
    OMODEL_TEX_ANIM_PINGPONG_REV = 4
};

void omodel_tex_anim_step(OmodelTexAnimCtrl *ctrl, s16 *out_uv_ofs, s32 mode) {
    switch (mode) {
    case OMODEL_TEX_ANIM_STATIC:
        *out_uv_ofs = ctrl->num_frames << 4;
        break;
    case OMODEL_TEX_ANIM_ONCE:
        *out_uv_ofs = (ctrl->frame / ctrl->frame_div) << 4;
        if (ctrl->frame != ctrl->num_frames * ctrl->frame_div - 1) {
            ctrl->frame++;
        }
        break;
    case OMODEL_TEX_ANIM_LOOP:
        *out_uv_ofs = (ctrl->frame / ctrl->frame_div) << 4;
        ctrl->frame++;
        if (ctrl->frame == ctrl->num_frames * ctrl->frame_div) {
            ctrl->frame = 0;
        }
        break;
    case OMODEL_TEX_ANIM_PINGPONG_FWD:
        *out_uv_ofs = (ctrl->frame / ctrl->frame_div) << 4;
        ctrl->frame++;
        if (ctrl->frame == ctrl->num_frames * ctrl->frame_div) {
            ctrl->frame -= ctrl->frame_div;
            ctrl->mode = OMODEL_TEX_ANIM_MODE_REV;
        }
        break;
    case OMODEL_TEX_ANIM_PINGPONG_REV:
        ctrl->frame--;
        *out_uv_ofs = (ctrl->frame / ctrl->frame_div) << 4;
        if (ctrl->frame == 0) {
            ctrl->frame += ctrl->frame_div;
            ctrl->mode = OMODEL_TEX_ANIM_MODE_FWD;
        }
        break;
    }
}

void omodel_tex_anim_alt_noop(void *ctrl, void *out_slot, s32 mode) {

}

void omodel_update_all(void) {


    OmodelUpdateGameState *g = (OmodelUpdateGameState *)g_game_state;
    s32 hit_cnt;
    OmodelWork *hit_obj;
    OmodelWork *p;
    RE2_PTR_CELL(OmodelWork) *ep;

    if (g->sys_flags_b & SYS_FLAG_B_PAUSE_OMODEL) {
        return;
    }
    hit_cnt = 0;
    hit_obj = NULL;
    g->sys_flags_a &= ~SYS_FLAG_A_PUSHING_OMODEL;
    omodel_tex_anim_update();
    omodel_debug_check_noop((s32 *)g_player_actor);

    for (p = g->omodel_array; p != RE2_PTR_GET(g->omodel_end, OmodelWork); p++) {
        if (p->flags & 1) {
            if (p->char_id == 2) {
                omodel_tip_fall_update(p);
            }
            omodel_update_bounds((Re2OmodelWork *)p);
            p->floor_no = p->pos_y.w / FLOOR_HEIGHT_NEG;
            if (g->player_sub_state != 1 && g->player_sub_state != PL_SUB_STATE_PUSH_ALT && g->player_sub_state != 2) {
                p->push_timer = 0;
            }
            for (ep = g->enemy_ptr_list; ep != RE2_PTR_GET(g->actor_list_end, RE2_PTR_CELL(OmodelWork)); ep++) {
                if (RE2_PTR_GET(*ep, OmodelWork)->flags & 1) {
                    col_actor_vs_omodel((Re2OmodelWork *)RE2_PTR_GET(*ep, OmodelWork), (Re2OmodelWork *)p, 0);
                }
            }
            if (p->flags & OMODEL_FLAG_AUTO_PUSH) {
                col_actor_vs_omodel((Re2OmodelWork *)g->player_actor_buf, (Re2OmodelWork *)p, 1);
            } else if (p != RE2_PTR_GET(g->player_standing_omodel, OmodelWork)) {
                if (col_actor_vs_omodel((Re2OmodelWork *)g_player_actor, (Re2OmodelWork *)p, 2) != 0) {
                    hit_cnt++;
                    if (g->player_floor_no == p->floor_no) {
                        if (col_check_push_contact((Re2Actor *)g_player_actor, (Re2Actor *)p) != 0) {
                            hit_obj = p;
                        }
                    }
                }
            } else {
                col_clamp_on_omodel((OmodelWork *)g->player_actor_buf, p);
            }
            if (p->char_id == 2 && p->render_flags.bytes.routine_0 == 0 && (sca_check_object_collision(p, SCA_COL_MASK_OMODEL, SCA_OBJ_CHECK_TIP_EDGE) & 4)) {
                omodel_init_tip_dir(p);
                p->render_flags.bytes.routine_0 = 1;
            }
        }
        p->water_y = 0;
    }

    if (hit_cnt == 1 && hit_obj != NULL) {
        p = hit_obj;
        if (!(p->flags & 2)) {
            if (p->flags & OMODEL_FLAG_PUSHABLE) {
                s16 sx = p->pos_x.s.lo;
                s16 sz = p->pos_z.s.lo;
                p->push_timer++;
                if (p->push_timer >= 6) {
                    OmodelWork *q;
                    col_actor_vs_omodel((Re2OmodelWork *)g->player_actor_buf, (Re2OmodelWork *)p, 1);
                    if (sca_check_object_collision(p, SCA_COL_MASK_OMODEL, 0) & 1) {
                        p->push_timer = 0;
                        goto restore;
                    }
                    hit_cnt = 0;
                    for (ep = g->enemy_ptr_list; ep != RE2_PTR_GET(g->actor_list_end, RE2_PTR_CELL(OmodelWork)); ep++) {
                        if (RE2_PTR_GET(*ep, OmodelWork)->flags & 1) {
                            hit_cnt += col_actor_vs_omodel((Re2OmodelWork *)RE2_PTR_GET(*ep, OmodelWork), (Re2OmodelWork *)p, 1);
                        }
                    }
                    for (q = g->omodel_array; q != RE2_PTR_GET(g->omodel_end, OmodelWork); q++) {
                        if (p != q && (q->flags & 1)) {
                            hit_cnt += col_omodel_vs_omodel(q, p);
                        }
                    }
                    if (hit_cnt != 0) {
                        p->push_timer = 0;
                        goto restore;
                    }
                    ((OmodelUpdateGameState *)g_game_state)->sys_flags_a |= SYS_FLAG_A_PUSHING_OMODEL;
                    if (p->push_timer == 6) {
                        goto restore;
                    }
                    p->push_timer = 7;
                } else {
                restore:
                    p->pos_x.w = sx;
                    p->pos_z.w = sz;
                    omodel_update_bounds((Re2OmodelWork *)p);
                    sca_check_object_collision(p, SCA_COL_MASK_OMODEL, 0);
                }
            }
        }
    }

    for (p = g->omodel_array; p != RE2_PTR_GET(g->omodel_end, OmodelWork); p++) {
        if (p->flags & 1) {
            col_actor_vs_omodel((Re2OmodelWork *)g->player_actor_buf, (Re2OmodelWork *)p, 0);
        }
        p->col_prev_x = p->box.x.u.lo;
        p->col_prev_z = p->box.z.u.lo;
    }

    if (RE2_PTR_GET(g->player_standing_omodel, OmodelWork) == NULL) {
        g->player_anim_flags &= ~PL_ANIM_FLAG_OMODEL_CLIMB;
    }
}

void omodel_render_all(void) {


    s32 light_mtx[8];
    u32 count;
    s32 stage_room;
    u32 i;
    count = RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->count;
    stage_room = ((((Re2GameState *)g_game_state)->stage_no + 1) << 12) | (((Re2GameState *)g_game_state)->room_no << 4) | ((Re2GameState *)g_game_state)->cam_id;
    if (stage_room == ROOM_CUT_FLICKER_5076) {
        g_omodel_flicker_phase = ((u32)g_omodel_flicker_phase < 5U) ? (g_omodel_flicker_phase + 1) : 0;
    }

    i = 0;
    while (1) {
        OmodelWork *obj;
        OmodelPart *sub;
        if (i >= count) {
            break;
        }
        obj = &((OmodelWork *)g_omodel_array)[i];
        i++;
        if (!(obj->flags & 1)) {
            continue;
        }
        if (obj->flags & OMODEL_FLAG_HIDDEN) {
            continue;
        }
        if (stage_room == ROOM_CUT_PAL_LERP_615C && g_scd_col_chg_anim_timer != 0 && i == 7) {
            u16 *p0 = RE2_PTR_GET(*RE2_PTR_GET(obj->tex_a.tex_palette_ptr, RE2_PTR_CELL(u16)), u16);
            u16 *p1;
            u16 *p2;
            s32 k;
            u32 t, inv;

            p0 += 8;
            p1 = p0 + 8;
            p2 = p0 + OMODEL_PAL_BACKUP_OFFSET;

            if (g_scd_col_chg_anim_timer == 1) {
                for (k = 7; k != -1; k--) {
                    *p2++ = *p0++;
                }
                p0 -= 8;
                p2 -= 8;
            }
            t = g_scd_col_chg_anim_timer << 5;
            g_scd_col_chg_anim_timer++;
            if (t >= OMODEL_PAL_LERP_LIMIT_U) {
                t = FX_ONE;
            }
            inv = FX_ONE - t;
            k = 0;
            while (1) {
                u16 c0, c1;
                u8 r, gr, b;
                if (k >= 8) {
                    break;
                }
                k++;
                c0 = RE2_BE16(*p2++);
                c1 = RE2_BE16(*p1++);
                r = (u32)(((c0 >> 11) * inv) + ((c1 >> 11) * t)) >> FX_SHIFT;
                gr = (u32)((((c0 >> 6) & BIT_MASK_5) * inv) + (((c1 >> 6) & BIT_MASK_5) * t)) >> FX_SHIFT;
                b = (u32)((((c0 >> 1) & BIT_MASK_5) * inv) + (((c1 >> 1) & BIT_MASK_5) * t)) >> FX_SHIFT;
                *p0++ = RE2_BE16((r << 11) | (gr << 6) | (b << 1) | 1);
            }
        }

        gte_rot_matrix_yxz(&obj->rot_x, obj->local_mtx);
        gte_comp_matrix_asm(obj->parent_mtx, obj->local_mtx, obj->world_mtx);
        if (obj->char_id == 2) {
            obj->world_pos_y -= OMODEL_TIP_MODEL_Y_OFS;
        }
        camutil_calc_actor_lights(obj->part_work, &obj->world_pos_x);
        gte_mul_matrix0_asm(&g_gte_light_dir_mtx, obj->world_mtx, light_mtx);
        if (i == 2) {
            g_omodel_slot2_render_count++;
        }
        if (obj->char_id == 1) {
            g_t64rq_cur_draw_flags |= 2;
            if (RE2_PTR_GET(obj->model_hdr, OmodelModelHdr) != 0) {
                OmodelUvScrollCfg *s364 = RE2_PTR_GET(obj->uv_scroll_cfg, OmodelUvScrollCfg);
                s32 scroll_flags = s364->scroll_flags;
                s32 delta = s364->scroll_speed;
                s32 draw;
                if ((scroll_flags & 4) && i >= 2U) {
                    obj->flags |= OMODEL_FLAG_HIDDEN;
                    continue;
                }
                if (scroll_flags & 2) {
                    delta = -delta;
                }
                if (obj->uv_scroll_enabled != 0) {
                    s16 *p;
                    s32 n;
                    scroll_flags &= 1;
                    p = (s16 *)(RE2_PTR(u8, obj->vtx_buf) + 8 + (scroll_flags * 2));
                    n = RE2_PTR_GET(RE2_PTR_GET(RE2_PTR_GET(obj->model_hdr, OmodelModelHdr)->meshes, OmodelMeshHdr)->base_prim, OmodelMeshPrim)->vtx_count;
                    while (1) {
                        s32 v0, v1, v2;
                        if (n == 0) {
                            break;
                        }
                        v0 = p[0];
                        v1 = p[8];
                        v2 = p[16];
                        v0 += delta;
                        v1 += delta;
                        v2 += delta;
                        if (v0 > S16_MAX_VAL || v1 > S16_MAX_VAL || v2 > S16_MAX_VAL) {
                            v0 -= OMODEL_UV_WRAP_STEP;
                            v1 -= OMODEL_UV_WRAP_STEP;
                            v2 -= OMODEL_UV_WRAP_STEP;
                        } else if (v0 < -S16_MAX_VAL || v1 < -S16_MAX_VAL || v2 < -S16_MAX_VAL) {
                            v0 += OMODEL_UV_WRAP_STEP;
                            v1 += OMODEL_UV_WRAP_STEP;
                            v2 += OMODEL_UV_WRAP_STEP;
                        }
                        p[0] = v0;
                        p[8] = v1;
                        p[16] = v2;
                        p += OMODEL_TRI_VTX_S16_STRIDE;
                        n -= 3;
                    }
                }
                draw = 0;
                if ((u32)(stage_room - ROOM_CUT_SKIP_BASE_40A0) >= 3U) {
                    if ((stage_room & ROOM_CUT_MASK_ROOM) == ROOM_CUT_FORCE_4080 || stage_room == ROOM_CUT_FORCE_4052 || stage_room == ROOM_CUT_FORCE_4000 ||
                        stage_room == ROOM_CUT_FORCE_400A || stage_room == ROOM_CUT_FORCE_4091 || stage_room == ROOM_CUT_FORCE_40AC ||
                        geom2d_point_in_quad(&obj->world_pos_x, RE2_PTR_GET(g_game_state_hi.cur_cam_quad, void)) != 0 || (obj->flags & OMODEL_FLAG_ALWAYS_DRAW)) {
                        draw = 1;
                    }
                }
                if (draw != 0) {
                    sub = &obj->part;
                    gte_mtx_to_n64_mtx(obj->world_mtx, &obj->part.n64_mtx);
                    obj->part.part_flags |= 8;
                    t64rq_enqueue_skinned_part(sub, obj->part_work, NULL);
                    obj->part.part_flags &= ~8;
                }
            }
            g_t64rq_cur_draw_flags &= ~2;
        } else {
            if (RE2_PTR_GET(obj->model_hdr, OmodelModelHdr) != 0 &&
                (geom2d_point_in_quad(&obj->world_pos_x, RE2_PTR_GET(g_game_state_hi.cur_cam_quad, void)) != 0 || (obj->flags & OMODEL_FLAG_ALWAYS_DRAW))) {
                sub = &obj->part;
                if (stage_room == ROOM_CUT_FLICKER_5076 && i >= 4U && i < 7U) {
                    u32 tex_variant = 3;
                    g_t64rq_cur_draw_flags |= 8;
                    if (!(g_omodel_flicker_phase & 1)) {
                        tex_variant = (u32)g_omodel_flicker_phase >> 1;
                    }
                    t64rq_bind_primary_tex_variant(obj->part_work, sub, tex_variant);
                }
                if (obj->draw_flags & OMODEL_DRAW_FLAG_SPECIAL) {
                    g_t64rq_cur_draw_flags |= 4;
                }
                if (sub->part_flags & 8) {
                    mirror_displace_mesh_normals(obj->part_work, sub);
                    sub->shatter_flags++;
                    if (sub->shatter_flags == OMODEL_SHATTER_MAX_FRAMES) {
                        obj->flags = 0;
                    }
                }
                gte_mtx_to_n64_mtx(obj->world_mtx, &sub->n64_mtx);
                t64rq_enqueue_skinned_part(sub, obj->part_work, NULL);
                g_t64rq_cur_draw_flags &= ~T64RQ_DRAW_FLAG_CLR_MASK;
            }
        }
        obj->prev_pos_x = obj->pos_x.u.lo;
        obj->prev_pos_y = obj->pos_y.u.lo;
        obj->prev_pos_z = obj->pos_z.u.lo;
        obj->prev_col_x = obj->box.x.u.lo;
        obj->prev_col_y = obj->box.y.u.lo;
        obj->prev_col_z = obj->box.z.u.lo;
    }
}

enum OmodelTipState {
    OMODEL_TIP_IDLE          = 0,
    OMODEL_TIP_INIT          = 1,
    OMODEL_TIP_FALLING       = 2,
    OMODEL_TIP_BOUNCE_UP     = 3,
    OMODEL_TIP_BOUNCE_SETTLE = 4
};

void omodel_tip_fall_update(OmodelWork *omodel) {

    Vec3i pos;

    switch (omodel->render_flags.bytes.routine_0) {
    case OMODEL_TIP_IDLE:
        return;
    case OMODEL_TIP_INIT:
        g_omodel_tip_angle_total = 0;
        g_omodel_tip_horiz_accel = OMODEL_TIP_INIT_SPEED;
        g_omodel_tip_horiz_speed = OMODEL_TIP_INIT_SPEED;
        g_omodel_tip_ang_vel = 0;
        g_omodel_tip_ang_accel = 8;
        g_omodel_tip_rot_delta.x = 0;
        g_omodel_tip_rot_delta.y = 0;
        g_omodel_tip_rot_delta.z = 0;
        g_omodel_tip_fall_vel_y = 0;
        g_omodel_tip_landed_flag = 0;
        omodel->render_flags.bytes.routine_0 = 2;
        omodel->render_flags.bytes.routine_1 = 0;

    case OMODEL_TIP_FALLING:
        omodel->pos_x.w += g_omodel_tip_horiz_speed * g_omodel_tip_dir_x;
        omodel->pos_z.w += g_omodel_tip_horiz_speed * g_omodel_tip_dir_z;
        if (g_omodel_tip_angle_total < ANGLE_90) {
            g_omodel_tip_angle_total += g_omodel_tip_ang_vel;
            if (g_omodel_tip_angle_total > ANGLE_90) {
                g_omodel_tip_ang_vel -= g_omodel_tip_angle_total - ANGLE_90;
            }
            g_omodel_tip_rot_delta.x = g_omodel_tip_ang_vel * -g_omodel_tip_dir_z;
            g_omodel_tip_rot_delta.z = (u16)g_omodel_tip_ang_vel * (u16)g_omodel_tip_dir_x;
        } else {
            g_omodel_tip_rot_delta.z = 0;
            g_omodel_tip_rot_delta.x = 0;
        }
        g_omodel_tip_ang_vel += g_omodel_tip_ang_accel;
        g_omodel_tip_horiz_speed += g_omodel_tip_horiz_accel;
        if (++omodel->render_flags.bytes.routine_1 >= OMODEL_TIP_FALL_PHASE_CNT) {
            g_omodel_tip_horiz_accel = 0;
            omodel->pos_y.w += g_omodel_tip_fall_vel_y;
            g_omodel_tip_fall_vel_y += OMODEL_TIP_GRAVITY_Y;
            if (omodel->render_flags.bytes.routine_1 == OMODEL_TIP_FALL_PHASE_CNT) {
                s32 floor_y = sca_query_floor_ceil_y(&omodel->box, OMODEL_TIP_FLOOR_RADIUS, SCA_COL_MASK_OMODEL, 0);
                g_omodel_tip_floor_y = floor_y;
                omodel->prev_pos_x = omodel->pos_x.s.lo;
                omodel->prev_pos_z = omodel->pos_z.s.lo;
                omodel->floor_no = (s16)floor_y / FLOOR_HEIGHT_NEG;
            }
            if (g_omodel_tip_landed_flag == 0) {
                if (omodel->water_y != 0) {
                    if (omodel->water_y < omodel->pos_y.w) {
                        g_omodel_tip_landed_flag = 1;
                        pos.y = omodel->pos_y.w;
                        pos.x = omodel->pos_x.w + OMODEL_TIP_SPLASH_OUTER;
                        pos.z = omodel->pos_z.w + OMODEL_TIP_SPLASH_OUTER;
                        pos.z = omodel->pos_z.w + OMODEL_TIP_SPLASH_INNER;
                        pos.z = omodel->pos_z.w - OMODEL_TIP_SPLASH_INNER;
                        pos.z = omodel->pos_z.w - OMODEL_TIP_SPLASH_OUTER;
                        pos.x = omodel->pos_x.w + OMODEL_TIP_SPLASH_INNER;
                        pos.z = omodel->pos_z.w + OMODEL_TIP_SPLASH_OUTER;
                        pos.z = omodel->pos_z.w - OMODEL_TIP_SPLASH_OUTER;
                        pos.x = omodel->pos_x.w - OMODEL_TIP_SPLASH_INNER;
                        pos.z = omodel->pos_z.w + OMODEL_TIP_SPLASH_OUTER;
                        pos.z = omodel->pos_z.w - OMODEL_TIP_SPLASH_OUTER;
                        pos.x = omodel->pos_x.w - OMODEL_TIP_SPLASH_OUTER;
                        pos.z = omodel->pos_z.w + OMODEL_TIP_SPLASH_OUTER;
                        pos.z = omodel->pos_z.w + OMODEL_TIP_SPLASH_INNER;
                        pos.z = omodel->pos_z.w - OMODEL_TIP_SPLASH_INNER;
                        pos.z = omodel->pos_z.w - OMODEL_TIP_SPLASH_OUTER;
                    }
                }
            }
            if (g_omodel_tip_floor_y < omodel->pos_y.w) {
                omodel->pos_y.w = g_omodel_tip_floor_y;
                omodel->render_flags.bytes.routine_0 = 3;
            }
        } else {
            omodel->pos_y.w += (s16)(g_omodel_tip_horiz_speed / 3);
        }
        break;

    case OMODEL_TIP_BOUNCE_UP:
        omodel->pos_y.w -= OMODEL_TIP_BOUNCE_Y;
        omodel->pos_x.w += g_omodel_tip_dir_x * OMODEL_TIP_BOUNCE_XZ;
        omodel->pos_z.w += g_omodel_tip_dir_z * OMODEL_TIP_BOUNCE_XZ;
        g_omodel_tip_rot_delta.x = -(g_omodel_tip_dir_z * OMODEL_TIP_BOUNCE_ROT);
        g_omodel_tip_rot_delta.z = g_omodel_tip_dir_x * OMODEL_TIP_BOUNCE_ROT;
        omodel->render_flags.bytes.routine_0++;
        break;

    case OMODEL_TIP_BOUNCE_SETTLE:
        omodel->pos_y.w += OMODEL_TIP_BOUNCE_Y;
        omodel->pos_x.w += g_omodel_tip_dir_x * OMODEL_TIP_BOUNCE_XZ;
        omodel->pos_z.w += g_omodel_tip_dir_z * OMODEL_TIP_BOUNCE_XZ;
        g_omodel_tip_rot_delta.x = g_omodel_tip_dir_z * OMODEL_TIP_BOUNCE_ROT;
        g_omodel_tip_rot_delta.z = -(g_omodel_tip_dir_x * OMODEL_TIP_BOUNCE_ROT);
        omodel->render_flags.bytes.routine_0 = 0;
        break;
    }
    camutil_extract_euler_angles(&omodel->pos_x.w, &omodel->rot_x, omodel->local_mtx, &g_omodel_tip_rot_delta);
}

void omodel_init_tip_dir(OmodelWork *omodel) {

    s16 dx = omodel->pos_x.s.lo - ((Re2GameState *)g_game_state)->player_pos_x.s.lo;
    s16 dy = omodel->pos_z.s.lo - ((Re2GameState *)g_game_state)->player_pos_z.s.lo;
    s32 abs_dx = dx;

    if (abs_dx < 0) {
        abs_dx = -abs_dx;
    }
    if (abs_dx < OMODEL_TIP_DIR_AXIS_THRESH) {
        g_omodel_tip_dir_x = 0;
        g_omodel_tip_dir_z = (dy >> 15) | 1;
    } else {
        g_omodel_tip_dir_z = 0;
        g_omodel_tip_dir_x = (dx >> 15) | 1;
    }
    g_omodel_tip_init_rot_x = omodel->rot_x;
    g_omodel_tip_init_rot_z = omodel->rot_z;
}

void omodel_update_bounds(Re2OmodelWork *omodel) {
    if (omodel->yaw & ANGLE_90) {
        omodel->col_cur_ofs_x = omodel->col_ofs_z;
        omodel->col_cur_ofs_z = omodel->col_ofs_x;
        omodel->col_half_x = omodel->col_size_z;
        omodel->col_half_z = omodel->col_size_x;
    } else {
        omodel->col_cur_ofs_x = omodel->col_ofs_x;
        omodel->col_cur_ofs_z = omodel->col_ofs_z;
        omodel->col_half_x = omodel->col_size_x;
        omodel->col_half_z = omodel->col_size_z;
    }
    omodel->col_pos_x = omodel->pos_x + omodel->col_cur_ofs_x;
    omodel->col_pos_y = omodel->pos_y + omodel->col_ofs_y;
    omodel->col_pos_z = omodel->pos_z + omodel->col_cur_ofs_z;
}

void omodel_start_shatter(OmodelWork *omodel) {
    OmodelPart *sub;
    OmodelModelHdr *mdl;
    OmodelMeshPrim *mesh;
    OmodelShatterVtx *vtx;
    s32 i;
    s32 j;
    s32 r;
    s32 val;
    u16 tmp;

    omodel->part.part_flags |= OMODEL_SHATTER_PART_FLAGS;
    tmp = omodel->yaw.u;
    sub = &omodel->part;
    sub->shatter_param_a = 0;
    sub->shatter_param_b = 0;
    sub->shatter_timer = 0;
    sub->tint_color = OMODEL_SHATTER_TINT_COLOR;
    do { do { sub->shatter_yaw = tmp + ANGLE_180; } while (0); } while (0);
    sub->shatter_flags = OMODEL_SHATTER_INIT_FLAGS;
    sub->shatter_vel_y = OMODEL_SHATTER_INIT_VEL_Y;
    mdl = RE2_PTR_GET(sub->part_mesh_ptr.ptr, OmodelModelHdr);
    mesh = RE2_PTR_GET(mdl->meshes, OmodelMeshPrim);
    if (omodel->vtx_buf == 0 || mesh == NULL) {
        if (mesh != NULL) {
            RE2_PTR_SET(mdl->meshes, void, NULL);
        }
    } else {
        i = mdl->count;
        for (;;) {
            i--;
            if (i == -1) {
                return;
            }
            vtx = RE2_PTR_GET(mesh->verts, OmodelShatterVtx);
            j = mesh->vtx_count;
            for (;;) {
                if (j == 0) {
                    goto next_mesh;
                }
                r = g_lcg_rng_seed * OMODEL_LCG_MUL + OMODEL_LCG_ADD;
                g_lcg_rng_seed = r;
                val = vtx->v[0].nx + ((r >> 16) & BIT_MASK_4) - 8;
                if (val >= OMODEL_SHATTER_NORM_LIMIT) val = OMODEL_SHATTER_NORM_LIMIT;
                else if (val < -OMODEL_SHATTER_NORM_LIMIT) val = -OMODEL_SHATTER_NORM_LIMIT;
                vtx->v[0].nx = val;

                r = g_lcg_rng_seed * OMODEL_LCG_MUL + OMODEL_LCG_ADD;
                g_lcg_rng_seed = r;
                val = vtx->v[0].ny + ((r >> 16) & BIT_MASK_4) - 8;
                if (val >= OMODEL_SHATTER_NORM_LIMIT) val = OMODEL_SHATTER_NORM_LIMIT;
                else if (val < -OMODEL_SHATTER_NORM_LIMIT) val = -OMODEL_SHATTER_NORM_LIMIT;
                vtx->v[0].ny = val;

                r = g_lcg_rng_seed * OMODEL_LCG_MUL + OMODEL_LCG_ADD;
                g_lcg_rng_seed = r;
                val = vtx->v[0].nz + ((r >> 16) & BIT_MASK_4) - 8;
                if (val >= OMODEL_SHATTER_NORM_LIMIT) val = OMODEL_SHATTER_NORM_LIMIT;
                else if (val < -OMODEL_SHATTER_NORM_LIMIT) val = -OMODEL_SHATTER_NORM_LIMIT;
                vtx->v[0].nz = val;

                vtx++;
                j -= 3;
            }
            return;
        next_mesh:
            mesh++;
        }
    }
}

void omodel_queue_reset(void) {
    g_omodel_queue_count = 0;
}

void omodel_queue_push(s32 entry) {
    if (g_omodel_queue_count < 5) {
        (&g_omodel_queue_entries)[g_omodel_queue_count] = entry;
        g_omodel_queue_count += 1;
    }
}

void omodel_queue_flush_noop(void) {
    s32 idx;

    for (idx = 0; idx < g_omodel_queue_count; idx++) {
    }
}

void omodel_shutdown_noop(void) {

}
