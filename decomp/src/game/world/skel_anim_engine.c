/* game/world/skel_anim_engine.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#define SKEL_ACTOR_FLAG_USE_ROOT_MTX    0x02000000
#define SKEL_ACTOR_FLAG_COMP_ROOT_MTX   0x01000000
#define SKEL_ACTOR_FLAG_SCALED          0x0800
#define SKEL_ACTOR_FLAG_FORCE_CULL      0x00080000
#define SKEL_BONE_FLAG_ACTIVE           0x0001
#define SKEL_BONE_FLAG_FLYING           0x0008
#define SKEL_BONE_FLAG_DETACH_COUNTDOWN 0x0010
#define SKEL_BONE_FLAG_FX_ACTIVE_MASK   0x0018
#define SKEL_BONE_FLAG_DETACHED_LIMB    0x0020
#define SKEL_BONE_FLAG_WORLD_STATIC     0x0040
#define SKEL_BONE_FLAG_LOCK_ROT         0x0200
#define SKEL_BONE_FLAG_LOCAL_SCALE      0x0400
#define SKEL_BONE_FLAG_PARENT_SCALE     0x0800
#define SKEL_BONE_FLAG_WORLD_SCALE      0x2000
#define SKEL_BONE_FLAG_CULLED           0x4000
#define SKEL_BONE_FLAG_ALWAYS_DRAW_MASK 0x9000
#define SKEL_BONE_FLAG_DETACH_GORE_MASK 0x1062
#define SKEL_ACTOR_LIGHT_OFS            0x78
#define SKEL_PART_STRIDE                0x178
#define SKEL_PART_STRIDE_WORDS          0x5E
#define SKEL_PART_WORLD_MTX_WORDS       0x0E
#define SKEL_MTX_TRANS_OFS              20
#define SKEL_HIER_STACK_PAD_BYTES       272
#define SKEL_EULER_STACK_PAD_BYTES      64
#define SKEL_MTX_STACK_PAD_BYTES        128
#define SKEL_HIER_ALIGN_MASK            0xFFFC
#define SKEL_BONE_DEFAULT_SCALE_RGB     0x00808080
#define SKEL_MODEL_PART_HEADER_STEP     16
#define SKEL_MESH_PART_HDR_BYTES        12
#define SKEL_MESH_TRI_ENTRY_BYTES       20
#define SKEL_MESH_QUAD_ENTRY_BYTES      26
#define SKEL_LIMB_COL_RADIUS            100
#define SKEL_LIMB_COL_MASK              0x2000
#define SKEL_FLOOR_HEIGHT               1800
#define SKEL_LIMB_BLOOD_SHIFT_MASK      0x18
#define SKEL_LIMB_ESP_BLOOD_SCALE       0x07D0
#define SKEL_LIMB_SLIDE_VEL             7000
#define SKEL_FLY_PART_MAX_TICKS         29
#define SKEL_DETACH_INIT_TIMER          30
#define SKEL_BLEND_REVERSE_MASK         0xFFFF0000
#define SKEL_BLEND_REVERSE_MASK_U       0xFFFF0000U
#define SKEL_PACK12_BITS_4_15           0x0000FFF0
#define SKEL_PACK12_BITS_8_19           0x000FFF00
#define SKEL_PACK12_BITS_12_23          0x00FFF000
#define SKEL_PACK12_BITS_16_27          0x0FFF0000
#define SKEL_PACK12_BITS_16_19          0x000F0000
#define SKEL_ROT_XY_ANGLE_MASK          0x0FFF0FFF
#define SKEL_ANGLE_WRAP_THRESH_U        0x1001U
#define SKEL_LIMB_ROT_LERP_STEPS        15
#define SKEL_RAND_ANGLE_SCALE           16
#define SKEL_HALFWORD_SHIFT             16

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} SkelVec3;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} SkelVec4;

typedef union {
    u32 w;
    struct {
        s16 x;
        s16 y;
    } s;
} SkelRotXY;

typedef union {
    Re2Matrix m;
    s32 w[8];
    struct {
        s16 rot[10];
        s16 tx_hi;
    } raw;
} SkelMatUnion;

typedef union {
    Re2Matrix m;
    s32 w[8];
    struct {
        s16 rot[10];
        SkelVec4 trans;
    } t4;
} SkelBoneMtx;

typedef struct {
    u32 hdr0;
    RE2_BE_QUAD(u8 b4, u8 b5, u8 b6, u8 bone_count);
} SkelMeshHeader;

typedef struct {
    s32 hdr[5];
    s32 prim_count;
} SkelMeshPartBuf;

typedef struct {
    RE2_BE_PAIR(u16 be_flg, u16 frame_count);
    RE2_BE_PAIR(u16 bone_param, u16 hdr_flags);
    s16 bone_tree[1];
} SkelHierarchyHdr;

typedef struct {
    RE2_BE_PAIR(u16 be_flg, u16 frame_count);
    union {
        u32 bone_param;
        struct {
            RE2_BE_PAIR(u16 frame_stride_hi, u16 bone_count);
        } parts;
    } info;
} SkelAnimTableHdr;

typedef struct {
    RE2_BE_PAIR(u16 frame_table_off, u16 frame_count);
} SkelSeqDirEntry;

typedef union {
    u32 w;
    struct {
        RE2_BE_PAIR(u16 hi, u16 lo);
    } h;
    struct {
        RE2_BE_QUAD(u8 b0, u8 b1, u8 b2, u8 b3);
    } b;
} SkelPackedWord;

typedef struct {
    u8 be_flg;
    u8 hdr_b1;
    u8 hdr_b2;
    u8 hdr_b3;
    u32 hdr_flags;
    u8 local_mtx_buf[0x18];
    s32 trans_y;
    s32 trans_z;
    u32 ofs_x;
    s16 ofs_z;
} SkelMaskedAnimHdr;

typedef struct SkelBone {
    u32 be_flg;                         /* 0x000 */
    s32 bone_param;                     /* 0x004 */
    SkelMatUnion local_mtx;             /* 0x008..0x027 */
    s16 ofs_x;                          /* 0x028 */
    s16 ofs_y;                          /* 0x02A */
    s16 ofs_z;                          /* 0x02C */
    s16 scatter_rot_x;                  /* 0x02E */
    Re2I16 scatter_rot_y;               /* 0x030 */
    s16 scatter_rot_z;                  /* 0x032 */
    u32 reserved_34;                    /* 0x034 */
    SkelMatUnion world_mtx;             /* 0x038..0x057 */
    SkelRotXY rot_xy;                   /* 0x058 */
    Re2I16 rot_z;                       /* 0x05C */
    s16 rot_pad;                        /* 0x05E */
    s32 bone_scale;                     /* 0x060 */
    RE2_PTR_CELL(void) parent_mtx;       /* 0x064 */
    u8 pad_68[0x40];                    /* 0x068 */
    s32 mesh_param_a;                   /* 0x0A8 */
    s32 mesh_param_b;                   /* 0x0AC */
    s32 mesh_param_c;                   /* 0x0B0 */
    RE2_PTR_CELL(void) mesh_buf_a;       /* 0x0B4 */
    s32 mesh_vtx_b;                     /* 0x0B8 */
    RE2_PTR_CELL(void) mesh_buf_b;       /* 0x0BC */
    s32 mesh_prim_b;                    /* 0x0C0 */
    u16 mesh_hdr_or_vtx;                /* 0x0C4 */
    u16 nrm_cnt;                        /* 0x0C6 */
    s32 mesh_ext_a;                     /* 0x0C8 */
    s32 mesh_ext_b;                     /* 0x0CC */
    u8 light_mtx_buf[0x40];             /* 0x0D0..0x10F */
    s8 child_cnt;                       /* 0x110 */
    s8 detach_timer;                    /* 0x111 */
    s8 bounce_cnt;                      /* 0x112 */
    u8 reserved_113;                    /* 0x113 */
    SkelRotXY target_rot_xy;            /* 0x114 */
    s16 target_rot_z;                   /* 0x118 */
    u8 pad_11A[0x4];                    /* 0x11A */
    s16 detach_state;                   /* 0x11E */
    RE2_PTR_CELL(void) morph_weights;    /* 0x120 */
    s16 sx;                             /* 0x124 */
    s16 sy;                             /* 0x126 */
    s16 sz;                             /* 0x128 */
    s16 scale_pad;                      /* 0x12A */
    RE2_PTR_CELL(struct SkelBone) parent;/* 0x12C */
    Re2I16 cur_rot_x;                   /* 0x130 */
    Re2I16 cur_rot_y;                   /* 0x132 */
    union {
        s16 s;
        struct {
            s8 b0;
            s8 b1;
        } b;
    } cur_rot_z;                        /* 0x134 */
    Re2I16 ang_vel_x;                   /* 0x136 */
    Re2I16 ang_vel_y;                   /* 0x138 */
    s16 ang_vel_z;                      /* 0x13A */
    s16 gravity_y;                      /* 0x13C */
    u8 pad_13E[0x3A];                   /* 0x13E..0x177 */
} SkelBone;

typedef struct {
    s32 be_flg;                         /* 0x000 */
    u8 pad_04[0x10];                    /* 0x004 */
    Re2Matrix world_mtx;                /* 0x014..0x033 */
    u8 pad_34[0x30];                    /* 0x034 */
    s16 rot[3];                         /* 0x064..0x069 */
    u8 pad_6A[0x6];                     /* 0x06A */
    RE2_PTR_CELL(void) root_mtx_ptr;     /* 0x070 */
    u8 pad_74[0x4];                     /* 0x074 */
    u8 actor_work_buf[0x40];            /* 0x078..0x0B7 */
    s32 model_param_a;                  /* 0x0B8 */
    s32 mesh_buf_b;                     /* 0x0BC */
    s32 model_param_c;                  /* 0x0C0 */
    RE2_PTR_CELL(s32) mesh_hdr_or_vtx;   /* 0x0C4 */
    u8 pad_C8[0xC];                     /* 0x0C8 */
    u16 model_flg_a;                    /* 0x0D4 */
    u16 model_flg_b;                    /* 0x0D6 */
    u8 pad_D8[0x4];                     /* 0x0D8 */
    s32 model_ext;                      /* 0x0DC */
    u8 pad_E0[0xC3];                    /* 0x0E0 */
    u8 part_count;                      /* 0x1A3 */
    RE2_PTR_CELL(u8) ext_anim_ptr;       /* 0x1A4 */
    u8 pad_1A8[0x10];                   /* 0x1A8 */
    Re2Matrix root_pose_mtx;            /* 0x1B8..0x1D7 */
    s32 root_pos_y;                     /* 0x1D8 */
    s16 root_rot_y;                     /* 0x1DC */
    u8 pad_1DE[0x34];                   /* 0x1DE */
    s16 render_scale;                   /* 0x212 */
    u8 pad_214[0x20];                   /* 0x214 */
    RE2_PTR_CELL(SkelBone) parts;        /* 0x234 */
} SkelActor;

extern s32 g_skelanim_blend_rot_tmp[3];
extern u8 g_game_state[];
extern Re2Matrix k_gte_identity_mtx;
extern s16 k_gte_identity_rot3x3[3][3];

extern void camutil_calc_actor_lights(void *, void *);
extern void gte_mtx_scale(void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_mul_matrix0_asm(void *, Re2Matrix *, Re2Matrix *);
extern void gte_mul_matrix2_asm(void *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern s32 geom2d_point_in_quad(void *, void *);
extern void gte_mtx_to_n64_mtx(Re2Matrix *, void *);
extern void mirror_displace_mesh_normals(void *, SkelBone *);
extern void t64rq_enqueue_skinned_part(SkelBone *, void *, void *);
extern u8 actor_rand_u8(void);
extern s32 esp_spawn_basic(u32, s16, Re2Matrix *, s32 *);
extern void gte_apply_matrix_sv_asm(Re2Matrix *, Re2SVec *, Re2SVec *);
extern s32 sca_check_actor_collision(s32 *, s32, s32, s32);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern void gte_mtx_orthonormalize_y_alt(s16 *, s16 *);
extern void gte_mtx_normalize_xz(void *, void *);
void skelanim_update_draw_bone(void *actor, SkelBone *bone, s32 flags, SkelBoneMtx *world_mtx);
void skelanim_update_culled_bone(void *actor, SkelBone *bone, s32 flags, void *world_mtx);
void skelanim_step_detached_limb(SkelBone *limb, Re2Matrix *world_mtx);
void skelanim_step_flying_part(SkelBone *part);
void skelanim_countdown_detach_part(SkelBone *part);
void skelanim_lerp_rot_matrix(void *src_a, void *src_b, void *dst, s32 weight);
s32 skelanim_unpack_blend_euler(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param);
s32 skelanim_unpack_blend_mtx(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param);

void skelanim_render_actor(SkelActor *actor, SkelBone *part, u32 flags, void *root_pos) {
    SkelVec3 vec;
    Re2Matrix mat;
    u8 cnt;

    if (flags & SKEL_ACTOR_FLAG_USE_ROOT_MTX) {
        gte_rot_matrix_yxz(actor->rot, &mat);
        if (flags & SKEL_ACTOR_FLAG_COMP_ROOT_MTX) {
            mat.t[0] = actor->world_mtx.t[0];
            mat.t[1] = actor->world_mtx.t[1];
            mat.t[2] = actor->world_mtx.t[2];
            gte_comp_matrix_asm(RE2_PTR_GET(actor->root_mtx_ptr, void), &mat, &actor->world_mtx);
        } else {
            gte_mul_matrix0_asm(RE2_PTR_GET(actor->root_mtx_ptr, void), &mat, &actor->world_mtx);
        }
    } else {
        gte_rot_matrix_yxz(actor->rot, &actor->world_mtx);
    }
    if (flags & SKEL_ACTOR_FLAG_SCALED) {
        vec.vx = actor->render_scale;
        vec.vy = actor->render_scale;
        vec.vz = actor->render_scale;
        gte_mtx_scale(&actor->world_mtx, &vec);
    }
    camutil_calc_actor_lights(actor->actor_work_buf, part->world_mtx.m.t);
    cnt = actor->part_count;
    if (geom2d_point_in_quad(root_pos, RE2_PTR(void, ((Re2GameState *)g_game_state)->room_light_ptr)) != 0 && !(flags & SKEL_ACTOR_FLAG_FORCE_CULL)) {
        do {
            if (part->be_flg & SKEL_BONE_FLAG_ACTIVE) {
                skelanim_update_draw_bone(actor, part, part->be_flg, (SkelBoneMtx *)&part->world_mtx);
            }
            part++;
        } while (--cnt != 0);
    } else {
        do {
            if (part->be_flg & SKEL_BONE_FLAG_ALWAYS_DRAW_MASK) {
                if (part->be_flg & SKEL_BONE_FLAG_ACTIVE) {
                    skelanim_update_draw_bone(actor, part, part->be_flg, (SkelBoneMtx *)&part->world_mtx);
                }
            } else {
                if (part->be_flg & SKEL_BONE_FLAG_ACTIVE) {
                    skelanim_update_culled_bone(actor, part, part->be_flg, &part->world_mtx);
                }
            }
            part++;
        } while (--cnt != 0);
    }
    if ((RE2_PTR_ADDR(actor) << 1) & 1U) {
        actor->part_count = (u8)(actor->actor_work_buf[0] + actor->actor_work_buf[1] + actor->actor_work_buf[2] + actor->actor_work_buf[3] + actor->actor_work_buf[4] + actor->actor_work_buf[5] + actor->actor_work_buf[6]);
    }
}

void skelanim_update_draw_bone(void *actor, SkelBone *bone, s32 flags, SkelBoneMtx *world_mtx) {
    union {
        struct {
            SkelMatUnion mat;
            SkelVec3 vec;
        } s;
        struct {
            s16 rot[10];
            SkelVec4 trans;
        } t4;
    } loc;
    void *parent_mtx;
    Re2Matrix *am;

    parent_mtx = RE2_PTR_GET(bone->parent_mtx, void);
    am = &bone->local_mtx.m;
    if (RE2_PTR_GET(bone->parent, SkelBone) != 0) {
        if (!(RE2_PTR_GET(bone->parent, SkelBone)->be_flg & SKEL_BONE_FLAG_ACTIVE)) {
            if (RE2_PTR_GET(bone->parent, SkelBone)->be_flg & SKEL_BONE_FLAG_DETACHED_LIMB) {
                bone->be_flg = SKEL_BONE_FLAG_DETACHED_LIMB;
                return;
            }
        }
    }
    if (!(flags & SKEL_BONE_FLAG_WORLD_STATIC)) {
        gte_comp_matrix_asm(parent_mtx, am, &world_mtx->m);
    }
    if (flags & SKEL_BONE_FLAG_PARENT_SCALE) {
        s32 w4, t0;
        loc.s.mat.w[0] = bone->local_mtx.w[0];
        loc.s.mat.w[1] = bone->local_mtx.w[1];
        {
            s32 sx = RE2_PTR_GET(bone->parent, SkelBone)->sx;
            s32 w2 = bone->local_mtx.w[2];
            s32 tx = bone->local_mtx.m.t[0];
            loc.s.mat.w[2] = w2;
            t0 = (tx * sx) >> FX_SHIFT;
        }
        loc.s.mat.w[3] = bone->local_mtx.w[3];
        w4 = bone->local_mtx.w[4];
        loc.s.mat.m.t[0] = t0;
        loc.s.mat.m.t[1] = (bone->local_mtx.m.t[1] * RE2_PTR_GET(bone->parent, SkelBone)->sy) >> FX_SHIFT;
        loc.s.mat.m.t[2] = (bone->local_mtx.m.t[2] * RE2_PTR_GET(bone->parent, SkelBone)->sz) >> FX_SHIFT;
        loc.s.mat.w[4] = w4;
        gte_comp_matrix_asm(parent_mtx, &loc.s.mat.m, &world_mtx->m);
    }
    if (flags & SKEL_BONE_FLAG_DETACHED_LIMB) {
        skelanim_step_detached_limb(bone, &world_mtx->m);
    }
    gte_mul_matrix2_asm(&world_mtx->m, &loc.s.mat.m);
    if (flags & SKEL_BONE_FLAG_LOCAL_SCALE) {
        loc.s.vec.vx = bone->sx;
        loc.s.vec.vy = bone->sy;
        loc.s.vec.vz = bone->sz;
        gte_mtx_scale(&loc.s.mat.m, &loc.s.vec);
    }
    if (flags & SKEL_BONE_FLAG_WORLD_SCALE) {
        s16 *drow;
        s32 i, j;
        s16 *srow;
        drow = loc.s.mat.m.m[0];
        loc.s.vec.vx = bone->sx;
        i = 2;
        srow = k_gte_identity_rot3x3[0];
        loc.s.vec.vy = bone->sy;
        loc.s.vec.vz = bone->sz;
        do {
            s16 *dp = drow;
            j = 2;
            {
                s16 *sp = srow;
                do {
                    *dp++ = *sp++;
                } while (--j != -1);
            }
            drow += 3;
            srow += 3;
        } while (--i != -1);
        gte_mtx_scale(&loc.s.mat.m, &loc.s.vec);
        gte_mul_matrix0_asm(&loc.s.mat.m, &world_mtx->m, &loc.s.mat.m);
        loc.t4.trans = world_mtx->t4.trans;
    }
    if (geom2d_point_in_quad(bone->world_mtx.m.t, RE2_PTR(void, ((Re2GameState *)g_game_state)->room_light_ptr)) == 0) {
        flags |= SKEL_BONE_FLAG_CULLED;
    }
    if (!(flags & SKEL_BONE_FLAG_CULLED)) {
        if (!(flags & SKEL_BONE_FLAG_FX_ACTIVE_MASK)) {
            gte_mtx_to_n64_mtx(&loc.s.mat.m, bone->light_mtx_buf);
            t64rq_enqueue_skinned_part(bone, (u8 *)actor + SKEL_ACTOR_LIGHT_OFS, actor);
            return;
        }
        if (flags & SKEL_BONE_FLAG_FLYING) {
            mirror_displace_mesh_normals((u8 *)actor + SKEL_ACTOR_LIGHT_OFS, bone);
        }
        gte_mtx_to_n64_mtx(&loc.s.mat.m, bone->light_mtx_buf);
        t64rq_enqueue_skinned_part(bone, (u8 *)actor + SKEL_ACTOR_LIGHT_OFS, actor);
    }
    if (flags & SKEL_BONE_FLAG_FLYING) {
        skelanim_step_flying_part(bone);
    } else if (flags & SKEL_BONE_FLAG_DETACH_COUNTDOWN) {
        skelanim_countdown_detach_part(bone);
    }
}

void skelanim_update_culled_bone(void *actor, SkelBone *bone, s32 flags, void *world_mtx) {
    s32 tmp_mtx[12];
    s32 *p = RE2_PTR_GET(bone->parent, s32);
    void *parent_mtx = RE2_PTR_GET(bone->parent_mtx, void);
    void *local_mtx_buf = &bone->local_mtx;
    if (p != NULL) {
        if (!(*p & SKEL_BONE_FLAG_ACTIVE)) {
            if (*p & SKEL_BONE_FLAG_DETACHED_LIMB) {
                bone->be_flg = SKEL_BONE_FLAG_DETACHED_LIMB;
                return;
            }
        }
    }
    if (!(flags & SKEL_BONE_FLAG_WORLD_STATIC)) {
        gte_comp_matrix_asm(parent_mtx, local_mtx_buf, world_mtx);
    }
    gte_mul_matrix2_asm(world_mtx, tmp_mtx);
    if (flags & SKEL_BONE_FLAG_FLYING) {
        skelanim_step_flying_part(bone);
        return;
    }
    if (flags & SKEL_BONE_FLAG_DETACH_COUNTDOWN) {
        skelanim_countdown_detach_part(bone);
    }
}

void *skelanim_assign_part_buffer(Re2Actor *actor, void *buf_addr) {
    actor->part_count = RE2_PTR_GET(actor->part_hdr, SkelMeshHeader)->bone_count;
    RE2_PTR_SET(actor->parts, void, buf_addr);
    return (u8 *)buf_addr + actor->part_count * SKEL_PART_STRIDE;
}

void *skelanim_init_skeleton_full(SkelActor *actor, void *ret_val, SkelHierarchyHdr *hier_hdr, s32 unused_flag) {
    u8 unused[SKEL_HIER_STACK_PAD_BYTES];
    SkelBone *p;
    SkelBone *base;
    s16 *pos_tbl;
    u32 *hier_tbl;
    u32 *hier_base;
    s32 i, j, k;
    s32 count;
    s32 pos_idx;
    s32 model_off;
    s32 hier_cnt;
    s32 part_no;

    pos_idx = part_no = 0;
    count = actor->part_count;
    base = p = RE2_PTR_GET(actor->parts, SkelBone);
    hier_base = hier_tbl = (u32 *)((u8 *)hier_hdr + (hier_hdr->frame_count & SKEL_HIER_ALIGN_MASK));
    hier_cnt = hier_hdr->hdr_flags;
    pos_tbl = hier_hdr->bone_tree;
    model_off = RE2_PTR_GET(actor->mesh_hdr_or_vtx, s32)[2];

    RE2_PTR_SET(p->parent_mtx, void, &actor->world_mtx);
    RE2_PTR_SET(p->parent, SkelBone, (SkelBone *)actor);
    actor->root_pos_y = 0;
    actor->root_rot_y = 0;
    actor->root_pose_mtx = k_gte_identity_mtx;
    RE2_PTR_SET(actor->root_mtx_ptr, void, &actor->root_pose_mtx);

    for (count--; count != -1; count--) {
        s16 *dst_row;
        s16 *src_row;
        s32 v;

        p->world_mtx.m = k_gte_identity_mtx;
        dst_row = &p->local_mtx.m.m[0][0];
        i = 2;
        src_row = &k_gte_identity_rot3x3[0][0];
        do {
            s16 *dst = dst_row;
            s16 *src;
            j = 2;
            src = src_row;
            do {
                *dst++ = *src++;
            } while (--j != -1);
            dst_row += 3;
            src_row += 3;
        } while (--i != -1);
        p->bone_scale = SKEL_BONE_DEFAULT_SCALE_RGB;
        p->bone_param = 0;
        p->rot_xy.w = 0;
        p->rot_z.s = 0;
        p->cur_rot_x.s = 0;
        p->cur_rot_y.s = 0;
        p->cur_rot_z.s = 0;
        p->ang_vel_x.s = 0;
        p->ang_vel_y.s = 0;
        p->ang_vel_z = 0;
        p->be_flg = SKEL_BONE_FLAG_ACTIVE;
        p->world_mtx.raw.tx_hi = 0;
        p->child_cnt = part_no;
        p->mesh_param_a = actor->model_param_a;
        p->mesh_param_b = actor->mesh_buf_b;
        p->mesh_param_c = actor->model_param_c;
        RE2_PTR_SET(p->mesh_buf_a, void, RE2_PTR_GET(actor->mesh_hdr_or_vtx, s32));
        p->mesh_hdr_or_vtx = actor->model_flg_a;
        p->nrm_cnt = actor->model_flg_b;
        p->mesh_ext_b = actor->model_ext;
        p->mesh_ext_a = model_off;
        RE2_PTR_SET(p->mesh_buf_a, void, NULL);
        RE2_PTR_SET(p->mesh_buf_b, void, NULL);

        p->ofs_x = p->local_mtx.m.t[0] = pos_tbl[RE2_BE_XOR1(pos_idx)];
        p->ofs_y = p->local_mtx.m.t[1] = pos_tbl[RE2_BE_XOR1(pos_idx + 1)];
        p->ofs_z = p->local_mtx.m.t[2] = pos_tbl[RE2_BE_XOR1(pos_idx + 2)];
        model_off += SKEL_MODEL_PART_HEADER_STEP;
        pos_idx += 3;

        if (hier_cnt != 0) {
            u32 entry = *hier_tbl;
            u8 *child_ptr = (u8 *)hier_base + (entry >> 16);
            k = entry & HALFWORD_MASK;
            for (k--; k != -1; k--) {
                u8 *cp = RE2_BE_PTR_XOR3(child_ptr);
                child_ptr++;
                RE2_PTR_SET(base[*cp].parent_mtx, void, &p->world_mtx);
                RE2_PTR_SET(base[*cp].parent, SkelBone, p);
            }
            hier_tbl++;
            hier_cnt--;
        } else {
            RE2_PTR_SET(p->parent_mtx, void, &k_gte_identity_mtx);
            RE2_PTR_SET(p->parent, SkelBone, NULL);
        }
        p++;
        part_no++;
    }
    return ret_val;
}

void skelanim_reset_bone_poses(SkelActor *actor) {
    u8 stack_pad[SKEL_HIER_STACK_PAD_BYTES];
    s32 cnt;
    SkelBone *p;
    s16 *tbl;
    s32 k;
    s32 i, j;

    (void)&stack_pad;
    k = 0;
    cnt = actor->part_count;
    p = RE2_PTR_GET(actor->parts, SkelBone);
    tbl = (s16 *)(RE2_PTR_GET(actor->ext_anim_ptr, u8) + 8);
    RE2_PTR_SET(p->parent_mtx, void, &actor->world_mtx);
    RE2_PTR_SET(p->parent, SkelBone, (SkelBone *)actor);
    actor->root_pos_y = 0;
    actor->root_rot_y = 0;
    actor->root_pose_mtx = k_gte_identity_mtx;
    RE2_PTR_SET(actor->root_mtx_ptr, void, &actor->root_pose_mtx);

    while (--cnt != -1) {
        s16 *dst;
        s16 *src;
        p->world_mtx.m = k_gte_identity_mtx;
        dst = &p->local_mtx.m.m[0][0];
        i = 2;
        src = &k_gte_identity_rot3x3[0][0];
        do {
            s16 *d = dst;
            s16 *s;
            j = 2;
            s = src;
            do {
                *d++ = *s++;
            } while (--j != -1);
            dst += 3;
            src += 3;
        } while (--i != -1);
        p->bone_scale = SKEL_BONE_DEFAULT_SCALE_RGB;
        p->bone_param = 0;
        p->rot_xy.w = 0;
        p->rot_z.s = 0;
        p->be_flg = SKEL_BONE_FLAG_ACTIVE;
        p->world_mtx.raw.tx_hi = 0;
        p->cur_rot_x.s = 0;
        p->cur_rot_y.s = 0;
        p->cur_rot_z.s = 0;
        p->ang_vel_x.s = 0;
        p->ang_vel_y.s = 0;
        p->ang_vel_z = 0;
        p->ofs_x = p->local_mtx.m.t[0] = tbl[RE2_BE_XOR1(k)];
        p->ofs_y = p->local_mtx.m.t[1] = tbl[RE2_BE_XOR1(k + 1)];
        p->ofs_z = p->local_mtx.m.t[2] = tbl[RE2_BE_XOR1(k + 2)];
        k += 3;
        p++;
    }
}

void skelanim_rebuild_hierarchy(SkelActor *actor, SkelHierarchyHdr *hier_hdr) {
    u8 pad_stack[SKEL_HIER_STACK_PAD_BYTES];
    s32 i, j, k;
    s32 idx;
    SkelBone *part;
    SkelBone *base_part;
    u32 *tree;
    u32 *tree_base;
    s32 n_parts;
    u32 n_tree;
    s16 *pos;
    s32 part_id;

    idx = part_id = 0;
    n_parts = actor->part_count;
    part = RE2_PTR_GET(actor->parts, SkelBone);
    n_tree = hier_hdr->hdr_flags;
    tree = (u32 *)((u8 *)hier_hdr + (hier_hdr->frame_count & SKEL_HIER_ALIGN_MASK));
    RE2_PTR_SET(part->parent_mtx, void, &actor->world_mtx);
    base_part = part;
    pos = hier_hdr->bone_tree;
    RE2_PTR_SET(part->parent, SkelBone, (SkelBone *)actor);
    actor->root_pos_y = 0;
    actor->root_rot_y = 0;
    actor->root_pose_mtx = k_gte_identity_mtx;
    RE2_PTR_SET(actor->root_mtx_ptr, void, &actor->root_pose_mtx);
    tree_base = tree;
    while (--n_parts != -1) {
        u16 *dst_row;
        u16 *src_row;
        part->world_mtx.m = k_gte_identity_mtx;
        dst_row = (u16 *)&part->local_mtx.m.m[0][0];
        i = 2;
        src_row = (u16 *)&k_gte_identity_rot3x3[0][0];
        do {
            u16 *dst_p = dst_row;
            u16 *src_p;
            j = 2;
            src_p = src_row;
            do {
                *dst_p++ = *src_p++;
            } while (--j != -1);
            dst_row += 3;
            src_row += 3;
        } while (--i != -1);
        part->bone_scale = SKEL_BONE_DEFAULT_SCALE_RGB;
        part->bone_param = 0;
        part->rot_xy.w = 0;
        part->rot_z.s = 0;
        part->cur_rot_x.s = 0;
        part->cur_rot_y.s = 0;
        part->cur_rot_z.s = 0;
        part->ang_vel_x.s = 0;
        part->ang_vel_y.s = 0;
        part->ang_vel_z = 0;
        part->be_flg = SKEL_BONE_FLAG_ACTIVE;
        part->world_mtx.raw.tx_hi = 0;
        part->child_cnt = part_id;
        part->ofs_x = part->local_mtx.m.t[0] = pos[RE2_BE_XOR1(idx)];
        part->ofs_y = part->local_mtx.m.t[1] = pos[RE2_BE_XOR1(idx + 1)];
        part->ofs_z = part->local_mtx.m.t[2] = pos[RE2_BE_XOR1(idx + 2)];
        idx += 3;
        if (n_tree != 0) {
            u32 entry = *tree;
            u8 *ch = (u8 *)tree_base + (entry >> 16);
            k = entry & HALFWORD_MASK;
            for (k--; k != -1; k--) {
                u8 *p = RE2_BE_PTR_XOR3(ch);
                ch++;
                RE2_PTR_SET(base_part[*p].parent_mtx, void, &part->world_mtx.m);
                RE2_PTR_SET(base_part[*p].parent, SkelBone, part);
            }
            tree++;
            n_tree--;
        } else {
            RE2_PTR_SET(part->parent_mtx, void, &k_gte_identity_mtx);
            RE2_PTR_SET(part->parent, SkelBone, NULL);
        }
        part++;
        part_id++;
    }
}

s32 skelanim_calc_mesh_buf_size(Re2Actor *actor) {
    s32 count = actor->part_count;
    SkelBone *p = RE2_PTR_GET(actor->parts, SkelBone);
    s32 total = 0;

    while (--count != -1) {
        total += SKEL_MESH_PART_HDR_BYTES;
        total += RE2_PTR_GET(p->mesh_buf_a, SkelMeshPartBuf)->prim_count * SKEL_MESH_TRI_ENTRY_BYTES;
        total += RE2_PTR_GET(p->mesh_buf_b, SkelMeshPartBuf)->prim_count * SKEL_MESH_QUAD_ENTRY_BYTES;
        p++;
    }
    return total;
}

void skelanim_update_bones_nodraw(SkelActor *actor) {
    s32 scale_vec[3];
    s32 *parts;
    Re2Matrix *world_mtx;
    u8 rem;
    u8 cnt;
    world_mtx = &actor->world_mtx;
    parts = RE2_PTR_GET(actor->parts, s32);
    gte_rot_matrix_yxz(actor->rot, world_mtx);
    if (actor->be_flg & SKEL_ACTOR_FLAG_SCALED) {
        scale_vec[0] = (s32)actor->render_scale;
        scale_vec[1] = (s32)actor->render_scale;
        scale_vec[2] = (s32)actor->render_scale;
        gte_mtx_scale(world_mtx, scale_vec);
    }
    cnt = actor->part_count;
    do {
        skelanim_update_culled_bone(actor, (SkelBone *)parts, *parts, parts + SKEL_PART_WORLD_MTX_WORDS);
        parts += SKEL_PART_STRIDE_WORDS;
        rem = cnt - 1;
        cnt = rem;
    } while (rem);
}

void skelanim_step_detached_limb(SkelBone *limb, Re2Matrix *world_mtx) {
    Re2Matrix m1;
    Re2SVec sv;
    Re2Matrix m2;
    Re2Matrix m3;
    Re2Matrix m4;
    u32 *gptr = RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, u32);
    s32 floor_y;

    if (limb->detach_state == 0) {
        sv.vy = limb->ofs_x;
        sv.vz = 0;
        sv.vx = 0;
        gte_rot_matrix_yxz(&sv, &m1);
        sv.vx = limb->ofs_z;
        sv.vy = limb->ofs_y;
        gte_apply_matrix_sv_asm(&m1, &sv, (Re2SVec *)&limb->ofs_x);
        limb->detach_state = 3;
        limb->bounce_cnt = SKEL_LIMB_ROT_LERP_STEPS;
    }

    if (limb->detach_state >= 2) {
        floor_y = sca_query_floor_ceil_y(&limb->world_mtx.m.t[0], SKEL_LIMB_COL_RADIUS, SKEL_LIMB_COL_MASK, 1);
        world_mtx->t[0] += limb->ofs_x;
        limb->ofs_y += limb->detach_timer;
        world_mtx->t[1] += limb->ofs_y;
        world_mtx->t[2] += limb->ofs_z;

        if (floor_y < world_mtx->t[1]) {
            limb->detach_state--;
            world_mtx->t[1] = floor_y;
            limb->ofs_y = (s16)(limb->ofs_y * -1) >> 2;
            limb->ofs_x >>= 2;
            limb->ofs_z >>= 2;
            esp_spawn_basic((((*gptr >> 19) & SKEL_LIMB_BLOOD_SHIFT_MASK) << 16) | SKEL_LIMB_ESP_BLOOD_SCALE, actor_rand_u8() * SKEL_RAND_ANGLE_SCALE, &limb->world_mtx.m, NULL);
            if (limb->be_flg & SKEL_BONE_FLAG_DETACH_COUNTDOWN) {
                limb->be_flg |= SKEL_BONE_FLAG_WORLD_SCALE;
                limb->sx = SKEL_LIMB_SLIDE_VEL;
                limb->sz = SKEL_LIMB_SLIDE_VEL;
                limb->sy = 0;
                limb->detach_state = 1;
            }
            if (limb->detach_state == 1) {
                world_mtx->t[1] = floor_y;
                limb->be_flg &= ~SKEL_BONE_FLAG_ACTIVE;
            }
        }

        if (sca_check_actor_collision(&limb->world_mtx.m.t[0], SKEL_LIMB_COL_RADIUS, 1 << (limb->world_mtx.m.t[1] / -SKEL_FLOOR_HEIGHT), SKEL_LIMB_COL_MASK) != 0) {
            limb->ofs_x >>= 2;
            limb->ofs_z >>= 2;
            limb->ofs_x *= -1;
            limb->ofs_z *= -1;
        }
    }

    if (limb->bounce_cnt >= 0) {
        sv.vx = limb->scatter_rot_x;
        sv.vy = limb->scatter_rot_y.s;
        sv.vz = limb->scatter_rot_z;
        gte_rot_matrix_yxz(&sv, &m2);
        skelanim_lerp_rot_matrix(&limb->world_mtx.m, &m2, &limb->world_mtx.m, FX_ONE - (limb->bounce_cnt << 8));
        limb->bounce_cnt--;
    }
    (void)m3;
    (void)m4;
}

void skelanim_step_flying_part(SkelBone *part) {
    Re2Matrix mat;
    Re2SVec sv;
    Re2SVec out;

    if ((part->ang_vel_y.u & S16_MAX_VAL) >= SKEL_FLY_PART_MAX_TICKS) {
        part->be_flg = 0;
    } else {
        part->ang_vel_y.u++;
    }
    part->cur_rot_y.s += part->ang_vel_x.s;
    part->world_mtx.m.t[1] += part->cur_rot_y.s;
    sv.vy = part->cur_rot_x.s;
    sv.vz = 0;
    sv.vx = 0;
    gte_rot_matrix_yxz(&sv, &mat);
    part->cur_rot_z.s += part->gravity_y;
    if (part->cur_rot_z.s < 0) {
        part->cur_rot_z.s = 0;
    }
    sv.vx = part->cur_rot_z.s;
    sv.vy = 0;
    gte_apply_matrix_sv_asm(&mat, &sv, &out);
    part->world_mtx.m.t[0] += out.vx;
    part->world_mtx.m.t[2] += out.vz;
}

void skelanim_countdown_detach_part(SkelBone *part) {
    if (part->ang_vel_x.u & S16_MAX_VAL) {
        part->ang_vel_x.u--;
        part->cur_rot_x.u += part->cur_rot_z.b.b0;
        part->cur_rot_y.u += part->cur_rot_z.b.b1;
        if (part->ang_vel_x.u == S16_SIGN_BIT) {
            s32 flags = part->be_flg;
            if (((Re2GameState *)g_game_state)->opt_flags & 8) {
                flags |= SKEL_BONE_FLAG_DETACH_GORE_MASK;
            }
            part->be_flg = flags;
            part->ofs_x = 0;
            part->detach_state = 0;
            part->ofs_z = 0;
            part->ofs_y = 0;
            part->detach_timer = SKEL_DETACH_INIT_TIMER;
            part->scatter_rot_x = 0;
            part->scatter_rot_y.u = RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->rot_y.u;
            part->scatter_rot_z = ANGLE_90;
        }
    }
}

void skelanim_lerp_rot_matrix(void *src_a, void *src_b, void *dst, s32 weight) {
    Re2Matrix *m0 = (Re2Matrix *)src_a;
    Re2Matrix *m1 = (Re2Matrix *)src_b;
    Re2Matrix *m2 = (Re2Matrix *)dst;
    s32 inv_w;

    inv_w = FX_ONE - weight;
    m2->m[0][0] = (s16)((u32)((m0->m[0][0] * inv_w) + (m1->m[0][0] * weight)) >> FX_SHIFT);
    m2->m[0][1] = (s16)((u32)((m0->m[0][1] * inv_w) + (m1->m[0][1] * weight)) >> FX_SHIFT);
    m2->m[0][2] = (s16)((u32)((m0->m[0][2] * inv_w) + (m1->m[0][2] * weight)) >> FX_SHIFT);
    m2->m[1][0] = (s16)((u32)((m0->m[1][0] * inv_w) + (m1->m[1][0] * weight)) >> FX_SHIFT);
    m2->m[1][1] = (s16)((u32)((m0->m[1][1] * inv_w) + (m1->m[1][1] * weight)) >> FX_SHIFT);
    m2->m[1][2] = (s16)((u32)((m0->m[1][2] * inv_w) + (m1->m[1][2] * weight)) >> FX_SHIFT);
    gte_mtx_orthonormalize_y_alt((s16 *)m2, (s16 *)m2);
}

s32 skelanim_step_euler_keyframe(Re2Actor *actor, SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 blend_param) {
    u8 *ptr = seq_tbl + (actor->anim_state.bytes.routine_0 << 2);
    u32 v = *(u32 *)ptr;
    u32 cnt = v & HALFWORD_MASK;
    s32 idx;
    if (blend_param & SKEL_BLEND_REVERSE_MASK) {
        v = RE2_PTR_ADDR(seq_tbl + (v >> 16));
        idx = cnt - actor->anim_state.bytes.routine_1 - 1;
        if (((u32)blend_param << 1) & 1U) {
            ptr = seq_tbl + blend_param; cnt = blend_param ^ 1; { u32 p0 = seq_tbl[0]; u32 p1 = seq_tbl[1]; seq_tbl[9] = p0 + p1 + *ptr + cnt; seq_tbl[8] = *ptr ^ cnt; }
            return 0;
        }
    } else {
        u8 *b;
        v >>= SKEL_HALFWORD_SHIFT;
        idx = actor->anim_state.bytes.routine_1;
        b = seq_tbl + v;
        v = RE2_PTR_ADDR(b);
    }
    idx <<= 2;
    RE2_PTR_SET(actor->keyframe_flg_ptr, void, RE2_PTR(void, v + idx));
    return skelanim_unpack_blend_euler(anim_hdr, seq_tbl, RE2_PTR_GET(actor->keyframe_flg_ptr, void), blend_param);
}

s32 skelanim_unpack_blend_euler(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param) {
    u8 pad_stack[SKEL_EULER_STACK_PAD_BYTES];
    Re2Actor *actor;
    SkelBone *part;
    SkelBone *part0;
    u32 *p;
    u32 count;
    u32 count2;
    u32 lerp_cnt;
    s32 weight;
    s32 inv_w;
    u32 max_frame;
    u32 cur_frame;

    actor = RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor);
    {
        u32 off = (anim_hdr->info.bone_param >> 18) * (*frame_entry & ANGLE_MASK);
        p = (u32 *)((u8 *)anim_hdr + anim_hdr->be_flg);
        max_frame = ((SkelSeqDirEntry *)seq_tbl)[actor->anim_state.bytes.routine_0].frame_count;
        part = (SkelBone *)RE2_PTR_GET(actor->parts, void);
        p += off;
    }
    part->local_mtx.m.t[0] = ((s16 *)p)[RE2_BE_XOR1(0)];
    weight = ((s16 *)p)[RE2_BE_XOR1(1)];
    weight *= actor->anim_mask_flg;
    part->local_mtx.m.t[1] = weight >> FX_SHIFT;
    part0 = part;
    part->local_mtx.m.t[2] = ((s16 *)p)[RE2_BE_XOR1(2)];
    count = anim_hdr->info.parts.bone_count;
    lerp_cnt = actor->anim_state.bytes.routine_2;
    count2 = count;
    if (lerp_cnt != 0) {
        s32 x0;
        weight = (blend_param & HALFWORD_MASK) * lerp_cnt;
        x0 = part->ofs_x;
        g_skelanim_blend_rot_tmp[0] = x0;
        g_skelanim_blend_rot_tmp[1] = part->ofs_y;
        g_skelanim_blend_rot_tmp[2] = part->ofs_z;
        inv_w = FX_ONE - weight;
        part->local_mtx.m.t[0] = (part->local_mtx.m.t[0] * inv_w + x0 * weight) >> FX_SHIFT;
        part->local_mtx.m.t[1] = (part->local_mtx.m.t[1] * inv_w + g_skelanim_blend_rot_tmp[1] * weight) >> FX_SHIFT;
        part->local_mtx.m.t[2] = (part->local_mtx.m.t[2] * inv_w + g_skelanim_blend_rot_tmp[2] * weight) >> FX_SHIFT;
    }
    p += 3;
    part->ofs_x = (s16)part->local_mtx.m.t[0];
    part->ofs_y = (s16)part->local_mtx.m.t[1];
    part->ofs_z = (s16)part->local_mtx.m.t[2];
L_unpack:
    part->target_rot_xy.w = RE2_BE_HW_SWAP(((*p & ANGLE_MASK) << 16) | ((*p & SKEL_PACK12_BITS_12_23) >> 12));
    {
        u32 b = *p >> 24;
        p++;
        part->target_rot_z = (s16)(b | ((*p & BIT_MASK_4) << 8));
    }
    part++;
    if (--count == 0) goto L_unpack_done;

    part->target_rot_xy.w = RE2_BE_HW_SWAP(((*p & SKEL_PACK12_BITS_4_15) << 12) | ((*p & SKEL_PACK12_BITS_16_27) >> 16));
    {
        u32 b = *p >> 28;
        p++;
        part->target_rot_z = (s16)(b | ((*p & BYTE_MASK) << 4));
    }
    part++;
    if (--count == 0) goto L_unpack_done;

    part->target_rot_xy.w = RE2_BE_HW_SWAP(((*p & SKEL_PACK12_BITS_8_19) << 8) | (*p >> 20));
    p++;
    part->target_rot_z = (s16)(*p & ANGLE_MASK);
    part++;
    if (--count == 0) goto L_unpack_done;
    {
        u32 v = *p++;
        part->target_rot_xy.w = RE2_BE_HW_SWAP(((v & SKEL_PACK12_BITS_12_23) << 4) | ((v >> 24) | ((*p & BIT_MASK_4) << 8)));
        part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_4_15) >> 4);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = RE2_BE_HW_SWAP((v & SKEL_PACK12_BITS_16_27) | ((v >> 28) | ((*p & BYTE_MASK) << 4)));
        part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_8_19) >> 8);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = RE2_BE_HW_SWAP(((v >> 4) & SKEL_PACK12_BITS_16_27) | (*p & ANGLE_MASK));
        part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_12_23) >> 12);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = RE2_BE_HW_SWAP(((v >> 8) & SKEL_PACK12_BITS_16_27) | ((*p & BIT_MASK_4) << 24) | ((*p & SKEL_PACK12_BITS_4_15) >> 4));
        part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_16_27) >> 16);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = RE2_BE_HW_SWAP(((v >> 12) & SKEL_PACK12_BITS_16_27) | ((*p & BYTE_MASK) << 20) | ((*p & SKEL_PACK12_BITS_8_19) >> 8));
        part->target_rot_z = (s16)(*p++ >> 20);
        part++;
        if (--count != 0) goto L_unpack;
    }
L_unpack_done:

    count = count2;
    part = part0;
    if (lerp_cnt == 0) {
    L_copy:
        part0->rot_xy.w = part0->target_rot_xy.w;
        part0->rot_z.s = part0->target_rot_z;
        part0++;
        if (--count2 != 0) goto L_copy;
    } else {
        actor->anim_state.bytes.routine_2--;
    L_lerp:
        {
            u32 dx, dy, dz;
            s32 x1;
            part0->rot_xy.w &= SKEL_ROT_XY_ANGLE_MASK;
            part0->rot_z.s &= ANGLE_MASK;
            x1 = part0->target_rot_xy.s.x;
            dx = (x1 - part0->rot_xy.s.x) + ANGLE_180;
            dy = (part0->target_rot_xy.s.y - part0->rot_xy.s.y) + ANGLE_180;
            dz = (part0->target_rot_z - part0->rot_z.s) + ANGLE_180;
            if (dx > ANGLE_360) {
                part0->target_rot_xy.s.x = (dx & S16_SIGN_BIT) ? (x1 + ANGLE_360) : (x1 - ANGLE_360);
            }
            if (dy > ANGLE_360) {
                s32 y1 = part0->target_rot_xy.s.y;
                part0->target_rot_xy.s.y = (dy & S16_SIGN_BIT) ? (y1 + ANGLE_360) : (y1 - ANGLE_360);
            }
            if (dz > ANGLE_360) {
                s32 z1 = part0->target_rot_z;
                part0->target_rot_z = (dz & S16_SIGN_BIT) ? (z1 + ANGLE_360) : (z1 - ANGLE_360);
            }
            part0->rot_xy.s.x = (part0->rot_xy.s.x * weight + part0->target_rot_xy.s.x * (FX_ONE - weight)) >> FX_SHIFT;
            part0->rot_xy.s.y = (part0->rot_xy.s.y * weight + part0->target_rot_xy.s.y * (FX_ONE - weight)) >> FX_SHIFT;
            part0->rot_z.s = (part0->rot_z.s * weight + part0->target_rot_z * (FX_ONE - weight)) >> FX_SHIFT;
            part0++;
            if (--count2 != 0) goto L_lerp;
        }
    }

L_rot:
    if (!(part->be_flg & SKEL_BONE_FLAG_LOCK_ROT)) {
        gte_rot_matrix_yxz(&part->rot_xy, &part->local_mtx);
    }
    part++;
    if (--count != 0) goto L_rot;

    cur_frame = ++actor->anim_state.bytes.routine_1;
    if (cur_frame >= max_frame) {
        actor->anim_state.bytes.routine_1 = 0;
        return 1;
    }
    return 0;
}

s32 skelanim_unpack_masked_bones(SkelMaskedAnimHdr *anim_state, SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 blend_param) {
    u32 hdr;
    s32 blend_flag;
    u32 cnt_frames;
    s32 frame_idx;
    u8 *tbl;
    s32 root_idx;
    u32 mask;
    Re2Actor *obj;
    SkelBone *bones;
    SkelBone *bone;
    SkelPackedWord *pw;
    s32 bone_cnt;
    s32 i;
    s32 w1, w2;
    s32 ret;

    u32 *entry;

    entry = (u32 *)(seq_tbl + anim_state->be_flg * 4);
    hdr = *entry;
    cnt_frames = hdr & HALFWORD_MASK;
    if (blend_param & SKEL_BLEND_REVERSE_MASK) {
        hdr >>= SKEL_HALFWORD_SHIFT;
        tbl = seq_tbl + hdr;
        frame_idx = (cnt_frames - anim_state->hdr_b1) - 1;
    } else {
        hdr >>= SKEL_HALFWORD_SHIFT;
        frame_idx = anim_state->hdr_b1;
        tbl = seq_tbl + hdr;
    }
    entry = (u32 *)(tbl + frame_idx * 4);
    obj = RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor);
    blend_flag = anim_state->hdr_b2;
    root_idx = anim_state->hdr_b3;
    mask = anim_state->hdr_flags;
    {
        s32 off = ((anim_hdr->info.bone_param >> 18) * (*entry & ANGLE_MASK));
        s16 scale;
        pw = (SkelPackedWord *)((u8 *)anim_hdr + anim_hdr->be_flg);
        bones = RE2_PTR_GET(obj->parts, SkelBone);
        scale = obj->anim_mask_flg;
        bone = bones;
        pw += off;
        w1 = (s16)pw[0].h.hi;
        cnt_frames = ((SkelSeqDirEntry *)seq_tbl)[anim_state->be_flg].frame_count;
        pw += 3;
        w1 = w1 * scale;
        anim_state->trans_y = w1 >> FX_SHIFT;
    }
    bone_cnt = anim_hdr->info.parts.bone_count;
    w1 = blend_param & HALFWORD_MASK;
    i = bone_cnt;

    do {
        if (mask & 1) {
            u32 v = pw[0].w;
            bone->target_rot_xy.w = RE2_BE_HW_SWAP(((v & ANGLE_MASK) << 16) | ((v & SKEL_PACK12_BITS_12_23) >> 12));
            bone->target_rot_z = pw[0].b.b0 | ((pw[1].h.lo & BIT_MASK_4) << 8);
        }
        if (root_idx == 0) {
            u32 v = pw[0].w;
            anim_state->ofs_x = RE2_BE_HW_SWAP(((v & ANGLE_MASK) << 16) | ((v & SKEL_PACK12_BITS_12_23) >> 12));
            anim_state->ofs_z = pw[0].b.b0 | ((pw[1].h.lo & BIT_MASK_4) << 8);
            root_idx = -1;
            gte_rot_matrix_yxz(&anim_state->ofs_x, anim_state->local_mtx_buf);
        }
        mask >>= 1;
        bone++;
        pw++;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = pw[0].w;
                bone->target_rot_xy.w = RE2_BE_HW_SWAP(((v & SKEL_PACK12_BITS_4_15) << 12) | ((v & SKEL_PACK12_BITS_16_27) >> 16));
                bone->target_rot_z = (pw[0].w >> 28) | (pw[1].b.b3 << 4);
            }
        }
        pw++;
        bone++;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = pw[0].w;
                bone->target_rot_xy.w = RE2_BE_HW_SWAP(((v & SKEL_PACK12_BITS_8_19) << 8) | (v >> 20));
                bone->target_rot_z = pw[1].h.lo & ANGLE_MASK;
            }
        }
        pw++;
        bone++;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = pw[0].w;
                bone->target_rot_xy.w = RE2_BE_HW_SWAP(((v & SKEL_PACK12_BITS_12_23) << 4) | ((v >> 24) | ((pw[1].w & BIT_MASK_4) << 8)));
                bone->target_rot_z = (pw[1].w & SKEL_PACK12_BITS_4_15) >> 4;
            }
        }
        pw++;
        bone++;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = pw[0].w;
                bone->target_rot_xy.w = RE2_BE_HW_SWAP((v & SKEL_PACK12_BITS_16_27) | ((v >> 28) | (pw[1].b.b3 << 4)));
                bone->target_rot_z = (pw[1].w & SKEL_PACK12_BITS_8_19) >> 8;
            }
        }
        pw++;
        bone++;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                bone->target_rot_xy.w = RE2_BE_HW_SWAP(((pw[0].w >> 4) & SKEL_PACK12_BITS_16_27) | (pw[1].w & ANGLE_MASK));
                bone->target_rot_z = (pw[1].w & SKEL_PACK12_BITS_12_23) >> 12;
            }
        }
        pw++;
        bone++;
        if (--i == 0) {
            break;
        }

        pw++;
        if (mask & 1) {
            u32 v = pw[0].w;
            bone->target_rot_xy.w = RE2_BE_HW_SWAP(((pw[-1].w >> 8) & SKEL_PACK12_BITS_16_27) | ((v & BIT_MASK_4) << 24) | ((v & SKEL_PACK12_BITS_4_15) >> 4));
            bone->target_rot_z = (pw[0].w & SKEL_PACK12_BITS_16_27) >> 16;
        }
        mask >>= 1;
        bone++;
        if (--i == 0) {
            break;
        }

        pw++;
        if (mask & 1) {
            u32 v = pw[0].w;
            bone->target_rot_xy.w = RE2_BE_HW_SWAP(((pw[-1].w >> 12) & SKEL_PACK12_BITS_16_19) | ((v & BYTE_MASK) << 20) | ((v & SKEL_PACK12_BITS_8_19) >> 8));
            bone->target_rot_z = pw[0].w >> 20;
        }
        mask >>= 1;
        pw++;
        i -= 1;
        bone++;
    } while (i != 0);

    if (((u32)bone_cnt << 1) & 1U) { bones->rot_z.u = bone_cnt; }
    mask = anim_state->hdr_flags;
    if (blend_flag == 0) {
        do {
            if (mask & 1) {
                bones->rot_xy.w = bones->target_rot_xy.w;
                bones->rot_z.u = bones->target_rot_z;
                gte_rot_matrix_yxz(&bones->target_rot_xy.s.x, &bones->local_mtx);
            }
            mask >>= 1;
            bones++;
            bone_cnt -= 1;
        } while (bone_cnt != 0);
    } else {
        w2 = FX_ONE - w1;
        do {
            if (mask & 1) {
                s32 tx;
                u16 rz;
                u32 dx, dy, dz;
                bones->rot_xy.w &= SKEL_ROT_XY_ANGLE_MASK;
                rz = bones->rot_z.u & ANGLE_MASK;
                bones->rot_z.u = rz;
                tx = bones->target_rot_xy.s.x;
                dx = (tx - bones->rot_xy.s.x) + ANGLE_180;
                dy = (bones->target_rot_xy.s.y - bones->rot_xy.s.y) + ANGLE_180;
                dz = (bones->target_rot_z - rz) + ANGLE_180;
                if (dx >= SKEL_ANGLE_WRAP_THRESH_U) {
                    if (dx & S16_SIGN_BIT) {
                        bones->target_rot_xy.s.x = tx + ANGLE_360;
                    } else {
                        bones->target_rot_xy.s.x = tx - ANGLE_360;
                    }
                }
                if (dy >= SKEL_ANGLE_WRAP_THRESH_U) {
                    s32 ty = bones->target_rot_xy.s.y;
                    if (dy & S16_SIGN_BIT) {
                        bones->target_rot_xy.s.y = ty + ANGLE_360;
                    } else {
                        bones->target_rot_xy.s.y = ty - ANGLE_360;
                    }
                }
                if (dz >= SKEL_ANGLE_WRAP_THRESH_U) {
                    s32 tz = bones->target_rot_z;
                    if (dz & S16_SIGN_BIT) {
                        bones->target_rot_z = tz + ANGLE_360;
                    } else {
                        bones->target_rot_z = tz - ANGLE_360;
                    }
                }
                bones->rot_xy.s.x = (bones->rot_xy.s.x * w1 + bones->target_rot_xy.s.x * w2) >> FX_SHIFT;
                bones->rot_xy.s.y = (bones->rot_xy.s.y * w1 + bones->target_rot_xy.s.y * w2) >> FX_SHIFT;
                bones->rot_z.u = ((s16)bones->rot_z.u * w1 + bones->target_rot_z * w2) >> FX_SHIFT;
                gte_rot_matrix_yxz(&bones->rot_xy.s.x, &bones->local_mtx);
            }
            mask >>= 1;
            bones++;
            bone_cnt -= 1;
            anim_state->hdr_b2--;
        } while (bone_cnt != 0);
    }

    anim_state->hdr_b1++;
    if (anim_state->hdr_b1 >= cnt_frames) {
        anim_state->hdr_b1 = 0;
        return 1;
    }
    return 0;
}

s32 skelanim_step_mtx_keyframe(Re2Actor *actor, SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 blend_param) {
    u32 val;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *ptr;

    ptr = seq_tbl + actor->anim_state.bytes.routine_0 * 4;
    val = *(u32 *)ptr;
    cnt = val & HALFWORD_MASK;
    if ((blend_param & SKEL_BLEND_REVERSE_MASK_U) != 0) {
        base = seq_tbl + (val >> 16);
        idx = cnt - actor->anim_state.bytes.routine_1 - 1;
    } else {
        val >>= SKEL_HALFWORD_SHIFT;
        idx = actor->anim_state.bytes.routine_1;
        base = seq_tbl + val;
    }
    idx <<= 2;
    ptr = base + idx;
    RE2_PTR_SET(actor->keyframe_flg_ptr, void, ptr);
    return skelanim_unpack_blend_mtx(anim_hdr, seq_tbl, (u32 *)ptr, blend_param);
}

s32 skelanim_unpack_blend_mtx(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param) {
    s32 mat1[8];
    s32 mat2[8];
    u8 pad_hi[SKEL_MTX_STACK_PAD_BYTES];
    Re2Actor *actor;
    SkelBone *part;
    SkelBone *part0;
    u32 *p;
    u32 count;
    u32 count2;
    u32 lerp_cnt;
    s32 weight;
    s32 inv_w;
    u32 max_frame;
    u32 cur_frame;
    u32 b;

    actor = RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor);
    {
        u32 off = (anim_hdr->info.bone_param >> 18) * (*frame_entry & ANGLE_MASK);
        p = (u32 *)((u8 *)anim_hdr + anim_hdr->be_flg);
        part0 = (SkelBone *)RE2_PTR_GET(actor->parts, void);
        p += off;
    }
    weight = ((s16 *)p)[RE2_BE_XOR1(1)];
    max_frame = ((SkelSeqDirEntry *)seq_tbl)[actor->anim_state.bytes.routine_0].frame_count;
    weight *= actor->anim_mask_flg;
    part0->local_mtx.m.t[0] = ((s16 *)p)[RE2_BE_XOR1(0)];
    part0->local_mtx.m.t[1] = weight >> FX_SHIFT;
    part0->local_mtx.m.t[2] = ((s16 *)p)[RE2_BE_XOR1(2)];
    lerp_cnt = actor->anim_state.bytes.routine_2;
    count2 = anim_hdr->info.parts.bone_count;
    if (lerp_cnt != 0) {
        s32 x0;
        weight = (blend_param & HALFWORD_MASK) * lerp_cnt;
        x0 = part0->ofs_x;
        g_skelanim_blend_rot_tmp[0] = x0;
        g_skelanim_blend_rot_tmp[1] = part0->ofs_y;
        g_skelanim_blend_rot_tmp[2] = part0->ofs_z;
        inv_w = FX_ONE - weight;
        part0->local_mtx.m.t[0] = (part0->local_mtx.m.t[0] * inv_w + x0 * weight) >> FX_SHIFT;
        part0->local_mtx.m.t[1] = (part0->local_mtx.m.t[1] * inv_w + g_skelanim_blend_rot_tmp[1] * weight) >> FX_SHIFT;
        part0->local_mtx.m.t[2] = (part0->local_mtx.m.t[2] * inv_w + g_skelanim_blend_rot_tmp[2] * weight) >> FX_SHIFT;
    }
    p += 3;
    part0->ofs_x = (s16)part0->local_mtx.m.t[0];
    part0->ofs_y = (s16)part0->local_mtx.m.t[1];
    part0->ofs_z = (s16)part0->local_mtx.m.t[2];

    part = part0;
    count = count2;
    while (
        part->target_rot_xy.w = RE2_BE_HW_SWAP(((*p & ANGLE_MASK) << 16) | ((*p & SKEL_PACK12_BITS_12_23) >> 12)),
        b = *p >> 24,
        p++,
        part->target_rot_z = (s16)(b | ((*p & BIT_MASK_4) << 8)),
        part++,
        --count != 0
    ) {
        part->target_rot_xy.w = RE2_BE_HW_SWAP(((*p & SKEL_PACK12_BITS_4_15) << 12) | ((*p & SKEL_PACK12_BITS_16_27) >> 16));
        {
            u32 b = *p >> 28;
            p++;
            part->target_rot_z = (s16)(b | ((*p & BYTE_MASK) << 4));
        }
        part++;
        if (--count == 0) break;

        part->target_rot_xy.w = RE2_BE_HW_SWAP(((*p & SKEL_PACK12_BITS_8_19) << 8) | (*p >> 20));
        p++;
        part->target_rot_z = (s16)(*p & ANGLE_MASK);
        part++;
        if (--count == 0) break;

        {
            u32 v = *p++;
            part->target_rot_xy.w = RE2_BE_HW_SWAP(((v & SKEL_PACK12_BITS_12_23) << 4) | ((v >> 24) | ((*p & BIT_MASK_4) << 8)));
            part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_4_15) >> 4);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = RE2_BE_HW_SWAP((v & SKEL_PACK12_BITS_16_27) | ((v >> 28) | ((*p & BYTE_MASK) << 4)));
            part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_8_19) >> 8);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = RE2_BE_HW_SWAP(((v >> 4) & SKEL_PACK12_BITS_16_27) | (*p & ANGLE_MASK));
            part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_12_23) >> 12);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = RE2_BE_HW_SWAP(((v >> 8) & SKEL_PACK12_BITS_16_27) | ((*p & BIT_MASK_4) << 24) | ((*p & SKEL_PACK12_BITS_4_15) >> 4));
            part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_16_27) >> 16);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = RE2_BE_HW_SWAP(((v >> 12) & SKEL_PACK12_BITS_16_27) | ((*p & BYTE_MASK) << 20) | ((*p & SKEL_PACK12_BITS_8_19) >> 8));
            part->target_rot_z = (s16)(*p++ >> 20);
            part++;
            if (--count == 0) break;
        }
    }

    if (lerp_cnt == 0) {
        do {
            gte_rot_matrix_yxz(&part0->target_rot_xy, &part0->local_mtx);
            gte_mtx_normalize_xz(&part0->local_mtx, &part0->local_mtx);
            part0++;
        } while (--count2 != 0);
    } else {
        actor->anim_state.bytes.routine_2--;
        do {
            mat1[0] = part0->local_mtx.w[0];
            mat1[1] = part0->local_mtx.w[1];
            mat1[2] = part0->local_mtx.w[2];
            mat1[3] = part0->local_mtx.w[3];
            mat1[4] = part0->local_mtx.w[4];
            gte_rot_matrix_yxz(&part0->target_rot_xy, mat2);
            skelanim_lerp_rot_matrix(mat1, mat2, &part0->local_mtx, ANGLE_MASK - weight);
            part0++;
        } while (--count2 != 0);
    }

    cur_frame = ++actor->anim_state.bytes.routine_1;
    if (cur_frame >= max_frame) {
        actor->anim_state.bytes.routine_1 = 0;
        return 1;
    }
    return 0;
}

s32 skelanim_advance_frame_only(Re2Actor *actor, u8 *seq_tbl) {
    u8 *ent = seq_tbl;
    u32 v;
    u32 cnt;
    u8 *base;
    u8 old;

    ent += actor->anim_state.bytes.routine_0 * 4;
    v = *(u32 *)ent;
    cnt = v & HALFWORD_MASK;
    base = seq_tbl + (v >> 16);
    old = actor->anim_state.bytes.routine_1;
    ent = base + old * 4;
    RE2_PTR_SET(actor->keyframe_flg_ptr, void, ent);
    if (++actor->anim_state.bytes.routine_1 >= cnt) {
        actor->anim_state.bytes.routine_1 = 0;
        return 1;
    }
    return 0;
}
