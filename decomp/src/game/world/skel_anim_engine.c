/* game/world/skel_anim_engine.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[0x14];
    MATRIX world_mtx;
    u8 pad34[0x30];
    u8 parent_mtx[0xC];
    void *root_mtx_ptr;
    u8 pad74[4];
    u8 actor_work_buf[0x12B];
    u8 part_count;
    u8 pad1A4[0x6E];
    s16 render_scale;
} SkelRenderActor;
typedef struct {
    u32 be_flg;
    u8 pad4[0x34];
    u8 world_mtx_38[0x14];
    u8 world_tx[0x12C];
} SkelRenderPart;
typedef struct {
    u8 pad0[0x18290];
    s32 room_light_ptr;
} SkelGameStateRender;
typedef union {
    MATRIX m;
    s32 w[8];
} MatUnion;
typedef struct {
    s32 vx, vy, vz;
} SkelBoneVec3;
typedef struct {
    s32 a, b, c, d;
} Vec4;
typedef union {
    MATRIX m;
    s32 w[8];
    struct {
        u8 pad[0x14];
        Vec4 trans;
    } t4;
} SkelBoneMtx;
typedef struct SkelDrawBone {
    s32 be_flg;
    u8 pad_04[4];
    MatUnion mat;
    u8 pad_28[0x24];
    u8 world_trans_buf[0x18];
    s32 parent_mtx;
    u8 pad_68[0x68];
    u8 light_mtx_buf[0x54];
    s16 sx;
    s16 sy;
    s16 sz;
    u8 pad_12A[2];
    struct SkelDrawBone *parent;
} SkelDrawBone;
typedef struct {
    u8 pad_0[0x18290];
    s32 room_light_ptr;
} SkelGameStateDrawBone;
typedef struct {
    s32 be_flg;
    u8 pad4[4];
    u8 local_mtx_buf[0x5C];
    s32 parent_mtx;
    u8 pad68[0xC4];
    s32 *child_part_ptr;
} SkelCulledBone;
typedef struct { u8 pad[7]; u8 bone_count; } SkelMeshHeader;
typedef struct { u8 pad0[0xC4]; SkelMeshHeader *mesh_hdr_ptr; u8 pad1[0x1A3 - 0xC8]; u8 part_count; u8 pad2[0x234 - 0x1A4]; s32 parts; } SkelPartBufActor;
typedef struct {
    s32 be_flg;
    s32 bone_param;
    s16 mat3[3][3];
    u8 pad_0x1A[2];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u8 pad_0x2E[0xA];
    union {
        MATRIX m;
        struct {
            u8 pad[0x14];
            s16 world_mtx;
        } u;
    } m38;
    s32 rot_xy;
    s16 rot_z;
    u8 pad_0x5E[2];
    s32 bone_scale;
    void *parent_mtx;
    u8 pad_0x68[0x40];
    s32 mesh_param_a;
    s32 mesh_param_b;
    s32 mesh_param_c;
    void *mesh_buf_a;
    u8 pad_0xB8[4];
    s32 mesh_buf_b;
    u8 pad_0xC0[4];
    u16 mesh_hdr_or_vtx;
    u16 nrm_cnt;
    s32 mesh_ext_a;
    s32 mesh_ext_b;
    u8 pad_0xD0[0x40];
    s8 child_cnt;
    u8 pad_0x111[0x1B];
    void *child_part_ptr;
    s16 cur_rot_x;
    s16 cur_rot_y;
    s16 cur_rot_z;
    s16 ang_vel_x;
    s16 ang_vel_y;
    s16 ang_vel_z;
    u8 pad_0x13C[0x3C];
} SkelInitBone;
typedef struct {
    u8 pad_0[0x14];
    MATRIX world_mtx;
    u8 pad_0x34[0x3C];
    MATRIX *root_mtx_ptr;
    u8 pad_0x74[0x44];
    s32 model_param_a;
    s32 mesh_buf_b;
    s32 model_param_c;
    s32 *mesh_hdr_or_vtx;
    u8 pad_0xC8[0xC];
    u16 model_flg_a;
    u16 model_flg_b;
    u8 pad_0xD8[4];
    s32 model_ext;
    u8 pad_0xE0[0xC3];
    u8 part_count;
    u8 pad_0x1A4[0x14];
    MATRIX root_pose_mtx;
    s32 root_pos_y;
    s16 root_rot_y;
    u8 pad_0x1DE[0x56];
    SkelInitBone *parts;
} SkelInitActor;
typedef struct {
    u16 be_flg;
    u16 frame_count;
    u16 bone_param;
    u16 hdr_flags;
    s16 bone_tree[1];
} SkelHierarchyHdr;
typedef struct {
    s32 w[8];
} Mat32;
typedef struct {
    s16 m[3][3];
} Mat3x3;
typedef struct {
    s32 be_flg;
    s32 bone_param;
    s16 m[3][3];
    s16 mtx_pad;
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u8 pad2E[0xA];
    union {
        Mat32 m;
        struct {
            u8 pad[0x14];
            s16 tx_hi;
        } raw;
    } world_mtx_38;
    s32 rot_xy;
    s16 rot_z_5c;
    s16 rot_pad;
    s32 bone_scale;
    s32 parent_mtx;
    u8 pad68[0xC4];
    s32 child_part_ptr;
    s16 cur_rot_x;
    s16 cur_rot_y;
    s16 cur_rot_z;
    s16 ang_vel_x;
    s16 ang_vel_y;
    s16 ang_vel_z;
    u8 pad13C[0x3C];
} SkelResetBone;
typedef struct {
    u8 pad00[0x14];
    s32 world_mtx;
    u8 pad18[0x58];
    Mat32 *root_mtx_ptr;
    u8 pad74[0x12F];
    u8 part_count;
    u8 *ext_anim_ptr;
    u8 pad1A8[0x10];
    Mat32 root_pose_mtx;
    s32 root_pos_y;
    s16 root_rot_y;
    u8 pad1DE[0x56];
    SkelResetBone *parts;
} SkelResetActor;
typedef struct {
    s32 be_flg;
    s32 bone_param;
    u16 m[3][3];
    s16 pad1A;
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u8 pad2E[0xA];
    union {
        MATRIX m;
        struct {
            u8 pad[0x14];
            s16 tx_hi;
        } raw;
    } mat;
    s32 rot_xy;
    s16 rot_z_5c;
    s16 pad5E;
    s32 bone_scale;
    void *parent_mtx;
    u8 pad68[0xA8];
    s8 child_cnt;
    u8 pad111[0x1B];
    void *child_part_ptr;
    s16 cur_rot_x;
    s16 cur_rot_y;
    s16 cur_rot_z;
    s16 ang_vel_x;
    s16 ang_vel_y;
    s16 ang_vel_z;
    u8 pad13C[0x3C];
} SkelRebuildBone;
typedef struct {
    u8 pad0[0x14];
    u8 world_mtx[0x5C];
    void *root_mtx_ptr;
    u8 pad74[0x12F];
    u8 part_count;
    u8 pad1A4[0x14];
    MATRIX mat;
    s32 root_pos_y;
    s16 root_rot_y;
    u8 pad1DE[0x56];
    SkelRebuildBone *parts;
} SkelRebuildActor;
typedef struct {
    u16 be_flg;
    u16 frame_count;
    u16 bone_param;
    u16 hdr_flags;
    s16 bone_tree[1];
} SkelRebuildHdr;
typedef struct {
    u8 pad[0x14];
    s32 world_mtx;
} SkelMeshPartBuf;
typedef struct {
    u8 pad0[0xB4];
    SkelMeshPartBuf *mesh_buf_a;
    u8 padB8[4];
    SkelMeshPartBuf *mesh_buf_b;
    u8 padC0[0xB8];
} SkelMeshSizeBone;
typedef struct {
    u8 pad0[0x1A3];
    u8 part_count;
    u8 pad1[0x90];
    SkelMeshSizeBone *parts;
} SkelMeshSizeActor;
typedef struct SkelNodrawActor {
    s32 be_flg;
    u8 pad_04[0x10];
    MATRIX world_mtx;
    u8 pad_34[0x30];
    s16 rot[3];
    u8 pad_6A[0x139];
    u8 part_count;
    u8 pad_1A4[0x6E];
    s16 render_scale;
    u8 pad_214[0x20];
    s32 *parts;
} SkelNodrawActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x18288];
    u32 *cur_actor_ptr;
} SkelGameStateLimb;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s16 vx;             /* 0x028 */
    s16 vy;             /* 0x02A */
    s16 vz;             /* 0x02C */
    s16 rx;             /* 0x02E */
    s16 ry;             /* 0x030 */
    s16 rz;             /* 0x032 */
    u8 pad34[4];
    MATRIX mat;         /* 0x038 */
    u8 pad58[0xB9];
    s8 detach_timer;            /* 0x111 */
    s8 bounce_cnt;            /* 0x112 */
    u8 pad113[0xB];
    s16 state;          /* 0x11E */
    u8 pad120[4];
    s16 vel_x;           /* 0x124 */
    s16 vel_y;           /* 0x126 */
    s16 vel_z;           /* 0x128 */
} SkelDetachedLimb;
typedef struct {
    u32 be_flg;
    u8 pad4[0x48];
    s32 world_tx;
    s32 world_ty;
    s32 world_tz;
    u8 pad58[0xD8];
    s16 cur_rot_x;
    s16 cur_rot_y;
    s16 cur_rot_z;
    s16 ang_vel_x;
    u16 ang_vel_y;
    u16 pad13A;
    s16 gravity_y;
} SkelFlyingPart;
typedef struct {
    u8 pad[0x66];
    u16 rot_y_66;
} SkelDetachOwner;
typedef struct {
    u8 pad0[0x18288];
    SkelDetachOwner *cur_actor_ptr;
    u8 pad1[0x96D6];
    u8 detach_fx_flg;
} SkelGameStateDetach;
typedef struct {
    s32 be_flg;
    u8 pad0[0x24];
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    s16 rot_x;
    u16 rot_y;
    s16 rot_z;
    u8 pad1[0xDD];
    s8 detach_timer;
    u8 pad2[0xC];
    s16 detach_state;
    u8 pad3[0x10];
    u16 cur_rot_x;
    u16 cur_rot_y;
    s8 cur_rot_z;
    s8 detach_sub_b;
    u16 ang_vel_x;
} SkelDetachPart;
typedef struct {
    u8 pad0[0x1E8];
    u8 move_no;
    u8 move_cnt;
    u8 pad1[0x214 - 0x1EA];
    void *keyframe_flg_ptr;
} SkelEulerStepActor;
typedef struct {
    u8 pad0[0x1E8];
    u8 move_no;
    u8 move_cnt;
    u8 blend_flg;
    u8 pad1EB[0x49];
    void *parts;
    u8 pad238[0x42];
    s16 anim_mask_flg;
} SkelEulerBlendActor;
typedef struct {
    u8 pad0[0x18288];
    SkelEulerBlendActor *cur_actor_ptr;
} SkelGameStateEuler;
typedef struct {
    u16 be_flg;
    u16 frame_count;
    union {
        u32 bone_param;
        struct {
            u16 frame_stride_hi;
            u16 bone_count;
        } parts;
    } info;
} SkelAnimTableHdr;
typedef struct {
    u16 frame_table_off;
    u16 frame_count;
} SkelSeqDirEntry;
typedef union {
    u32 w;
    struct {
        u16 hi;
        u16 lo;
    } h;
    struct {
        u8 b0;
        u8 b1;
        u8 b2;
        u8 b3;
    } b;
} SkelPackedWord;
typedef struct {
    u32 be_flg;
    s32 bone_param;
    s32 local_mtx[5];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u8 pad2E[0x2A];
    union {
        u32 w;
        struct { s16 x; s16 y; } s;
    } rot_xy;
    s16 rot_z;
    u8 pad5E[0xB6];
    union {
        u32 w;
        struct { s16 x; s16 y; } s;
    } target_rot_xy;
    s16 target_rot_z;
    u8 pad11A[0x5E];
} SkelEulerBone;
typedef struct {
    u8 be_flg;
    u8 hdr_b1;
    u8 hdr_b2;
    u8 hdr_b3;
    u32 hdr_flags;
    u8 local_mtx_buf[0x18];
    s32 trans_y;
    u8 pad24[4];
    u32 ofs_x;
    s16 ofs_z;
} SkelMaskedAnimHdr;
typedef struct {
    u8 pad0[0x50];
    union {
        u32 xy_packed;
        struct {
            s16 rx;
            s16 ry;
        } pair;
    } rot_xy;
    u16 rz;
    u8 pad56[0xB6];
    union {
        u32 xy_packed;
        struct {
            s16 tx;
            s16 ty;
        } pair;
    } target_xy;
    s16 tz;
    u8 pad112[0x5E];
} SkelMtxBoneInner;
typedef struct {
    u8 pad0[8];
    SkelMtxBoneInner sub;
} SkelMtxBone;
typedef struct {
    u8 pad0[0x234];
    SkelMtxBone *parts;
    u8 pad238[0x42];
    s16 anim_mask_flg;
} SkelMaskedActor;
typedef struct {
    u8 pad0[0x18288];
    SkelMaskedActor *cur_actor_ptr;
} SkelGameStateMasked;
typedef struct {
    u8 pad0[0x1E8];
    u8 move_no;
    u8 move_cnt;
    u8 pad1[0x214 - 0x1EA];
    void *keyframe_flg_ptr;
} SkelMtxStepActor;
typedef struct {
    s32 m[5];
} Mat5;
typedef struct {
    u32 be_flg;
    s32 bone_param;
    Mat5 local_mtx;
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u8 pad2E[0xE6];
    union {
        u32 w;
        struct { s16 x; s16 y; } s;
    } target_rot_xy;
    s16 target_rot_z;
    u8 pad11A[0x5E];
} SkelMtxBlendBone;
typedef struct {
    u8 pad0[0x1E8];
    u8 move_no;
    u8 move_cnt;
    u8 pad1[0x214 - 0x1EA];
    void *keyframe_flg_ptr;
} SkelFrameOnlyActor;

extern s32 g_skelanim_blend_rot_tmp[3];
extern u8 g_game_state[];
extern MATRIX k_gte_identity_mtx;
extern s16 k_gte_identity_rot3x3[3][3];

extern void camutil_calc_actor_lights(void *, void *);
extern void gte_mtx_scale(void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_mul_matrix0_asm(void *, MATRIX *, MATRIX *);
extern void gte_mul_matrix2_asm(void *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern s32 geom2d_point_in_quad(void *, s32);
extern void gte_mtx_to_n64_mtx(MATRIX *, void *);
extern void mirror_displace_mesh_normals(s32, SkelDrawBone *);
extern void t64rq_enqueue_skinned_part(SkelDrawBone *, s32, s32);
extern u8 actor_rand_u8(void);
extern void esp_spawn_basic(u32, s32, MATRIX *, s32);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 sca_check_actor_collision(s32 *, s32, s32, s32);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern void gte_mtx_orthonormalize_y_alt();
extern void gte_mtx_normalize_xz(void *, void *);
void skelanim_update_draw_bone(s32 actor, SkelDrawBone *bone, s32 flags, SkelBoneMtx *world_mtx);
void skelanim_update_culled_bone(s32 actor, SkelCulledBone *bone, s32 flags, s32 world_mtx);
void skelanim_step_detached_limb(SkelDetachedLimb *limb, MATRIX *world_mtx);
void skelanim_step_flying_part(SkelFlyingPart *part);
void skelanim_countdown_detach_part(SkelDetachPart *part);
void skelanim_lerp_rot_matrix(void *src_a, void *src_b, void *dst, s32 weight);
s32 skelanim_unpack_blend_euler(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param);
s32 skelanim_unpack_blend_mtx(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param);

void skelanim_render_actor(SkelRenderActor *actor, SkelRenderPart *part, u32 flags, s32 root_pos) {
    VECTOR vec;
    MATRIX mat;
    u8 cnt;

    if (flags & 0x02000000) {
        gte_rot_matrix_yxz(actor->parent_mtx, &mat);
        if (flags & 0x01000000) {
            mat.t[0] = actor->world_mtx.t[0];
            mat.t[1] = actor->world_mtx.t[1];
            mat.t[2] = actor->world_mtx.t[2];
            gte_comp_matrix_asm(actor->root_mtx_ptr, &mat, &actor->world_mtx);
        } else {
            gte_mul_matrix0_asm(actor->root_mtx_ptr, &mat, &actor->world_mtx);
        }
    } else {
        gte_rot_matrix_yxz(actor->parent_mtx, &actor->world_mtx);
    }
    if (flags & 0x800) {
        vec.vx = actor->render_scale;
        vec.vy = actor->render_scale;
        vec.vz = actor->render_scale;
        gte_mtx_scale(&actor->world_mtx, &vec);
    }
    camutil_calc_actor_lights(actor->actor_work_buf, part->world_tx);
    cnt = actor->part_count;
    if (geom2d_point_in_quad((void *)root_pos, ((SkelGameStateRender *)g_game_state)->room_light_ptr) != 0 && !(flags & 0x80000)) {
        do {
            if (part->be_flg & 1) {
                skelanim_update_draw_bone(actor, part, part->be_flg, part->world_mtx_38);
            }
            part++;
        } while (--cnt != 0);
    } else {
        do {
            if (part->be_flg & 0x9000) {
                if (part->be_flg & 1) {
                    skelanim_update_draw_bone(actor, part, part->be_flg, part->world_mtx_38);
                }
            } else {
                if (part->be_flg & 1) {
                    skelanim_update_culled_bone(actor, part, part->be_flg, part->world_mtx_38);
                }
            }
            part++;
        } while (--cnt != 0);
    }
    if (((u32)actor << 1) & 1U) {
        actor->part_count = (u8)(actor->actor_work_buf[0] + actor->actor_work_buf[1] + actor->actor_work_buf[2] + actor->actor_work_buf[3] + actor->actor_work_buf[4] + actor->actor_work_buf[5] + actor->actor_work_buf[6]);
    }
}

void skelanim_update_draw_bone(s32 actor, SkelDrawBone *bone, s32 flags, SkelBoneMtx *world_mtx) {
    union {
        struct {
            MatUnion mat;
            SkelBoneVec3 vec;
        } s;
        struct {
            u8 pad[0x14];
            Vec4 trans;
        } t4;
    } loc;
    s32 parent_mtx;
    MATRIX *am;

    parent_mtx = bone->parent_mtx;
    am = &bone->mat.m;
    if (bone->parent != 0) {
        if (!(bone->parent->be_flg & 1)) {
            if (bone->parent->be_flg & 0x20) {
                bone->be_flg = 0x20;
                return;
            }
        }
    }
    if (!(flags & 0x40)) {
        gte_comp_matrix_asm((void *)parent_mtx, am, &world_mtx->m);
    }
    if (flags & 0x800) {
        s32 w4, t0;
        loc.s.mat.w[0] = bone->mat.w[0];
        loc.s.mat.w[1] = bone->mat.w[1];
        {
            s32 sx = bone->parent->sx;
            s32 w2 = bone->mat.w[2];
            s32 tx = bone->mat.m.t[0];
            loc.s.mat.w[2] = w2;
            t0 = (tx * sx) >> 12;
        }
        loc.s.mat.w[3] = bone->mat.w[3];
        w4 = bone->mat.w[4];
        loc.s.mat.m.t[0] = t0;
        loc.s.mat.m.t[1] = (bone->mat.m.t[1] * bone->parent->sy) >> 12;
        loc.s.mat.m.t[2] = (bone->mat.m.t[2] * bone->parent->sz) >> 12;
        loc.s.mat.w[4] = w4;
        gte_comp_matrix_asm((void *)parent_mtx, &loc.s.mat.m, &world_mtx->m);
    }
    if (flags & 0x20) {
        skelanim_step_detached_limb(bone, &world_mtx->m);
    }
    gte_mul_matrix2_asm(&world_mtx->m, &loc.s.mat.m);
    if (flags & 0x400) {
        loc.s.vec.vx = bone->sx;
        loc.s.vec.vy = bone->sy;
        loc.s.vec.vz = bone->sz;
        gte_mtx_scale(&loc.s.mat.m, &loc.s.vec);
    }
    if (flags & 0x2000) {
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
    if (geom2d_point_in_quad(bone->world_trans_buf, ((SkelGameStateDrawBone *)g_game_state)->room_light_ptr) == 0) {
        flags |= 0x4000;
    }
    if (!(flags & 0x4000)) {
        if (!(flags & 0x18)) {
            gte_mtx_to_n64_mtx(&loc.s.mat.m, bone->light_mtx_buf);
            t64rq_enqueue_skinned_part(bone, actor + 0x78, actor);
            return;
        }
        if (flags & 8) {
            mirror_displace_mesh_normals(actor + 0x78, bone);
        }
        gte_mtx_to_n64_mtx(&loc.s.mat.m, bone->light_mtx_buf);
        t64rq_enqueue_skinned_part(bone, actor + 0x78, actor);
    }
    if (flags & 8) {
        skelanim_step_flying_part(bone);
    } else if (flags & 0x10) {
        skelanim_countdown_detach_part(bone);
    }
}

void skelanim_update_culled_bone(s32 actor, SkelCulledBone *bone, s32 flags, s32 world_mtx) {
    s32 tmp_mtx[12];
    s32 *p = bone->child_part_ptr;
    s32 parent_mtx = bone->parent_mtx;
    void *local_mtx_buf = bone->local_mtx_buf;
    if (p != NULL) {
        if (!(*p & 1)) {
            if (*p & 0x20) {
                bone->be_flg = 0x20;
                return;
            }
        }
    }
    if (!(flags & 0x40)) {
        gte_comp_matrix_asm((void *)parent_mtx, local_mtx_buf, (void *)world_mtx);
    }
    gte_mul_matrix2_asm((void *)world_mtx, tmp_mtx);
    if (flags & 8) {
        skelanim_step_flying_part(bone);
        return;
    }
    if (flags & 0x10) {
        skelanim_countdown_detach_part(bone);
    }
}

s32 skelanim_assign_part_buffer(SkelPartBufActor *actor, s32 buf_addr) {
    actor->part_count = actor->mesh_hdr_ptr->bone_count;
    actor->parts = buf_addr;
    return buf_addr + actor->part_count * 0x178;
}

s32 skelanim_init_skeleton_full(SkelInitActor *actor, s32 ret_val, SkelHierarchyHdr *hier_hdr) {
    u8 unused[0x110];
    SkelInitBone *p;
    SkelInitBone *base;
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
    base = p = actor->parts;
    hier_base = hier_tbl = (u32 *)((u8 *)hier_hdr + (hier_hdr->frame_count & 0xFFFC));
    hier_cnt = hier_hdr->hdr_flags;
    pos_tbl = hier_hdr->bone_tree;
    model_off = actor->mesh_hdr_or_vtx[2];

    p->parent_mtx = &actor->world_mtx;
    p->child_part_ptr = actor;
    actor->root_pos_y = 0;
    actor->root_rot_y = 0;
    actor->root_pose_mtx = k_gte_identity_mtx;
    actor->root_mtx_ptr = &actor->root_pose_mtx;

    for (count--; count != -1; count--) {
        s16 *dst_row;
        s16 *src_row;
        s32 v;

        p->m38.m = k_gte_identity_mtx;
        dst_row = &p->mat3[0][0];
        i = 2;
        src_row = (u16 *)&k_gte_identity_rot3x3[0][0];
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
        p->bone_scale = 0x808080;
        p->bone_param = 0;
        p->rot_xy = 0;
        p->rot_z = 0;
        p->cur_rot_x = 0;
        p->cur_rot_y = 0;
        p->cur_rot_z = 0;
        p->ang_vel_x = 0;
        p->ang_vel_y = 0;
        p->ang_vel_z = 0;
        p->be_flg = 1;
        p->m38.u.world_mtx = 0;
        p->child_cnt = part_no;
        p->mesh_param_a = actor->model_param_a;
        p->mesh_param_b = actor->mesh_buf_b;
        p->mesh_param_c = actor->model_param_c;
        p->mesh_buf_a = actor->mesh_hdr_or_vtx;
        p->mesh_hdr_or_vtx = actor->model_flg_a;
        p->nrm_cnt = actor->model_flg_b;
        p->mesh_ext_b = actor->model_ext;
        p->mesh_ext_a = model_off;
        p->mesh_buf_a = NULL;
        p->mesh_buf_b = 0;

        p->ofs_x = p->trans_x = pos_tbl[pos_idx ^ 1];
        p->ofs_y = p->trans_y = pos_tbl[(pos_idx + 1) ^ 1];
        p->ofs_z = p->trans_z = pos_tbl[(pos_idx + 2) ^ 1];
        model_off += 0x10;
        pos_idx += 3;

        if (hier_cnt != 0) {
            u32 entry = *hier_tbl;
            u8 *child_ptr = (u8 *)hier_base + (entry >> 16);
            k = entry & 0xFFFF;
            for (k--; k != -1; k--) {
                u8 *cp = (u8 *)((u32)child_ptr ^ 3);
                child_ptr++;
                base[*cp].parent_mtx = &p->m38;
                base[*cp].child_part_ptr = p;
            }
            hier_tbl++;
            hier_cnt--;
        } else {
            p->parent_mtx = &k_gte_identity_mtx;
            p->child_part_ptr = NULL;
        }
        p++;
        part_no++;
    }
    return ret_val;
}

void skelanim_reset_bone_poses(SkelResetActor *actor) {
    u8 stack_pad[272];
    s32 cnt;
    SkelResetBone *p;
    s16 *tbl;
    s32 k;
    s32 i, j;

    (void)&stack_pad;
    k = 0;
    cnt = actor->part_count;
    p = actor->parts;
    tbl = (s16 *)(actor->ext_anim_ptr + 8);
    p->parent_mtx = (s32)&actor->world_mtx;
    p->child_part_ptr = (s32)actor;
    actor->root_pos_y = 0;
    actor->root_rot_y = 0;
    actor->root_pose_mtx = *(Mat32 *)&k_gte_identity_mtx;
    actor->root_mtx_ptr = &actor->root_pose_mtx;

    while (--cnt != -1) {
        s16 *dst;
        s16 *src;
        p->world_mtx_38.m = *(Mat32 *)&k_gte_identity_mtx;
        dst = &p->m[0][0];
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
        p->bone_scale = 0x00808080;
        p->bone_param = 0;
        p->rot_xy = 0;
        p->rot_z_5c = 0;
        p->be_flg = 1;
        p->world_mtx_38.raw.tx_hi = 0;
        p->cur_rot_x = 0;
        p->cur_rot_y = 0;
        p->cur_rot_z = 0;
        p->ang_vel_x = 0;
        p->ang_vel_y = 0;
        p->ang_vel_z = 0;
        p->ofs_x = p->trans_x = tbl[k ^ 1];
        p->ofs_y = p->trans_y = tbl[(k + 1) ^ 1];
        p->ofs_z = p->trans_z = tbl[(k + 2) ^ 1];
        k += 3;
        p++;
    }
}

void skelanim_rebuild_hierarchy(SkelRebuildActor *actor, SkelRebuildHdr *hier_hdr) {
    u8 pad_stack[0x110];
    s32 i, j, k;
    s32 idx;
    SkelRebuildBone *part;
    SkelRebuildBone *base_part;
    u32 *tree;
    u32 *tree_base;
    s32 n_parts;
    u32 n_tree;
    s16 *pos;
    s32 part_id;

    idx = part_id = 0;
    n_parts = actor->part_count;
    part = actor->parts;
    n_tree = hier_hdr->hdr_flags;
    tree = (u32 *)((u8 *)hier_hdr + (hier_hdr->frame_count & 0xFFFC));
    part->parent_mtx = actor->world_mtx;
    base_part = part;
    pos = hier_hdr->bone_tree;
    part->child_part_ptr = actor;
    actor->root_pos_y = 0;
    actor->root_rot_y = 0;
    actor->mat = k_gte_identity_mtx;
    actor->root_mtx_ptr = &actor->mat;
    tree_base = tree;
    while (--n_parts != -1) {
        u16 *dst_row;
        u16 *src_row;
        part->mat.m = k_gte_identity_mtx;
        dst_row = &part->m[0][0];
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
        part->bone_scale = 0x808080;
        part->bone_param = 0;
        part->rot_xy = 0;
        part->rot_z_5c = 0;
        part->cur_rot_x = 0;
        part->cur_rot_y = 0;
        part->cur_rot_z = 0;
        part->ang_vel_x = 0;
        part->ang_vel_y = 0;
        part->ang_vel_z = 0;
        part->be_flg = 1;
        part->mat.raw.tx_hi = 0;
        part->child_cnt = part_id;
        part->ofs_x = part->trans_x = pos[idx ^ 1];
        part->ofs_y = part->trans_y = pos[(idx + 1) ^ 1];
        part->ofs_z = part->trans_z = pos[(idx + 2) ^ 1];
        idx += 3;
        if (n_tree != 0) {
            u32 entry = *tree;
            u8 *ch = (u8 *)tree_base + (entry >> 16);
            k = entry & 0xFFFF;
            for (k--; k != -1; k--) {
                u8 *p = (u8 *)((u32)ch ^ 3);
                ch++;
                base_part[*p].parent_mtx = &part->mat.m;
                base_part[*p].child_part_ptr = part;
            }
            tree++;
            n_tree--;
        } else {
            part->parent_mtx = &k_gte_identity_mtx;
            part->child_part_ptr = 0;
        }
        part++;
        part_id++;
    }
}

s32 skelanim_calc_mesh_buf_size(SkelMeshSizeActor *actor) {
    s32 count = actor->part_count;
    SkelMeshSizeBone *p = actor->parts;
    s32 total = 0;

    while (--count != -1) {
        total += 0xC;
        total += p->mesh_buf_a->world_mtx * 0x14;
        total += p->mesh_buf_b->world_mtx * 0x1A;
        p++;
    }
    return total;
}

void skelanim_update_bones_nodraw(SkelNodrawActor *actor) {
    s32 scale_vec[3];
    s32 *parts;
    MATRIX *world_mtx;
    u8 rem;
    u8 cnt;
    world_mtx = &actor->world_mtx;
    parts = actor->parts;
    gte_rot_matrix_yxz(actor->rot, world_mtx);
    if (actor->be_flg & 0x800) {
        scale_vec[0] = (s32)actor->render_scale;
        scale_vec[1] = (s32)actor->render_scale;
        scale_vec[2] = (s32)actor->render_scale;
        gte_mtx_scale(world_mtx, scale_vec);
    }
    cnt = actor->part_count;
    do {
        skelanim_update_culled_bone(actor, parts, *parts, parts + 0xE);
        parts += 0x5E;
        rem = cnt - 1;
        cnt = rem;
    } while (rem);
}

void skelanim_step_detached_limb(SkelDetachedLimb *limb, MATRIX *world_mtx) {
    MATRIX m1;
    SVECTOR sv;
    MATRIX m2;
    MATRIX m3;
    MATRIX m4;
    u32 *gptr = ((SkelGameStateLimb *)g_game_state)->cur_actor_ptr;
    s32 floor_y;

    if (limb->state == 0) {
        sv.vy = limb->vx;
        sv.vz = 0;
        sv.vx = 0;
        gte_rot_matrix_yxz(&sv, &m1);
        sv.vx = limb->vz;
        sv.vy = limb->vy;
        gte_apply_matrix_sv_asm(&m1, &sv, (SVECTOR *)&limb->vx);
        limb->state = 3;
        limb->bounce_cnt = 15;
    }

    if (limb->state >= 2) {
        floor_y = sca_query_floor_ceil_y(&limb->mat.t[0], 100, 0x2000, 1);
        world_mtx->t[0] += limb->vx;
        limb->vy += limb->detach_timer;
        world_mtx->t[1] += limb->vy;
        world_mtx->t[2] += limb->vz;

        if (floor_y < world_mtx->t[1]) {
            limb->state--;
            world_mtx->t[1] = floor_y;
            limb->vy = (s16)(limb->vy * -1) >> 2;
            limb->vx >>= 2;
            limb->vz >>= 2;
            esp_spawn_basic((((*gptr >> 19) & 0x18) << 16) | 0x7D0, actor_rand_u8() * 16, &limb->mat, 0);
            if (limb->flags & 0x10) {
                limb->flags |= 0x2000;
                limb->vel_x = 7000;
                limb->vel_z = 7000;
                limb->vel_y = 0;
                limb->state = 1;
            }
            if (limb->state == 1) {
                world_mtx->t[1] = floor_y;
                limb->flags &= ~1;
            }
        }

        if (sca_check_actor_collision(&limb->mat.t[0], 100, 1 << (limb->mat.t[1] / -1800), 0x2000) != 0) {
            limb->vx >>= 2;
            limb->vz >>= 2;
            limb->vx *= -1;
            limb->vz *= -1;
        }
    }

    if (limb->bounce_cnt >= 0) {
        sv.vx = limb->rx;
        sv.vy = limb->ry;
        sv.vz = limb->rz;
        gte_rot_matrix_yxz(&sv, &m2);
        skelanim_lerp_rot_matrix(&limb->mat, &m2, &limb->mat, 0x1000 - (limb->bounce_cnt << 8));
        limb->bounce_cnt--;
    }
    (void)m3;
    (void)m4;
}

void skelanim_step_flying_part(SkelFlyingPart *part) {
    MATRIX mat;
    SVECTOR sv;
    SVECTOR out;

    if ((part->ang_vel_y & 0x7FFF) >= 29) {
        part->be_flg = 0;
    } else {
        part->ang_vel_y++;
    }
    part->cur_rot_y += part->ang_vel_x;
    part->world_ty += part->cur_rot_y;
    sv.vy = part->cur_rot_x;
    sv.vz = 0;
    sv.vx = 0;
    gte_rot_matrix_yxz(&sv, &mat);
    part->cur_rot_z += part->gravity_y;
    if (part->cur_rot_z < 0) {
        part->cur_rot_z = 0;
    }
    sv.vx = part->cur_rot_z;
    sv.vy = 0;
    gte_apply_matrix_sv_asm(&mat, &sv, &out);
    part->world_tx += out.vx;
    part->world_tz += out.vz;
}

void skelanim_countdown_detach_part(SkelDetachPart *part) {
    if (part->ang_vel_x & 0x7FFF) {
        part->ang_vel_x--;
        part->cur_rot_x += part->cur_rot_z;
        part->cur_rot_y += part->detach_sub_b;
        if (part->ang_vel_x == 0x8000) {
            s32 flags = part->be_flg;
            if (((SkelGameStateDetach *)g_game_state)->detach_fx_flg & 8) {
                flags |= 0x1062;
            }
            part->be_flg = flags;
            part->ofs_x = 0;
            part->detach_state = 0;
            part->ofs_z = 0;
            part->ofs_y = 0;
            part->detach_timer = 0x1E;
            part->rot_x = 0;
            part->rot_y = ((SkelGameStateDetach *)g_game_state)->cur_actor_ptr->rot_y_66;
            part->rot_z = 0x400;
        }
    }
}

void skelanim_lerp_rot_matrix(void *src_a, void *src_b, void *dst, s32 weight) {
    MATRIX *m0 = (MATRIX *)src_a;
    MATRIX *m1 = (MATRIX *)src_b;
    MATRIX *m2 = (MATRIX *)dst;
    s32 inv_w;

    inv_w = 0x1000 - weight;
    m2->m[0][0] = (s16)((u32)((m0->m[0][0] * inv_w) + (m1->m[0][0] * weight)) >> 0xC);
    m2->m[0][1] = (s16)((u32)((m0->m[0][1] * inv_w) + (m1->m[0][1] * weight)) >> 0xC);
    m2->m[0][2] = (s16)((u32)((m0->m[0][2] * inv_w) + (m1->m[0][2] * weight)) >> 0xC);
    m2->m[1][0] = (s16)((u32)((m0->m[1][0] * inv_w) + (m1->m[1][0] * weight)) >> 0xC);
    m2->m[1][1] = (s16)((u32)((m0->m[1][1] * inv_w) + (m1->m[1][1] * weight)) >> 0xC);
    m2->m[1][2] = (s16)((u32)((m0->m[1][2] * inv_w) + (m1->m[1][2] * weight)) >> 0xC);
    gte_mtx_orthonormalize_y_alt(m2, m2);
}

void skelanim_step_euler_keyframe(SkelEulerStepActor *actor, s32 anim_hdr, u8 *seq_tbl, u32 blend_param) {
    u8 *ptr = seq_tbl + (actor->move_no << 2);
    u32 v = *(u32 *)ptr;
    u32 cnt = v & 0xFFFF;
    s32 idx;
    if (blend_param & 0xFFFF0000) {
        v = (u32)(seq_tbl + (v >> 16));
        idx = cnt - actor->move_cnt - 1;
        if (((u32)blend_param << 1) & 1U) {
            ptr = seq_tbl + blend_param; cnt = blend_param ^ 1; { u32 p0 = seq_tbl[0]; u32 p1 = seq_tbl[1]; seq_tbl[9] = p0 + p1 + *ptr + cnt; seq_tbl[8] = *ptr ^ cnt; }
            return;
        }
    } else {
        u8 *b;
        v >>= 16;
        idx = actor->move_cnt;
        b = seq_tbl + v;
        v = (u32)b;
    }
    idx <<= 2;
    actor->keyframe_flg_ptr = (void *)(v + idx);
    skelanim_unpack_blend_euler(anim_hdr, seq_tbl, actor->keyframe_flg_ptr, blend_param);
}

s32 skelanim_unpack_blend_euler(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param) {
    u8 pad_stack[0x40];
    SkelEulerBlendActor *actor;
    SkelEulerBone *part;
    SkelEulerBone *part0;
    u32 *p;
    u32 count;
    u32 count2;
    u32 lerp_cnt;
    s32 weight;
    s32 inv_w;
    u32 max_frame;
    u32 cur_frame;

    actor = ((SkelGameStateEuler *)g_game_state)->cur_actor_ptr;
    {
        u32 off = (anim_hdr->info.bone_param >> 18) * (*frame_entry & 0xFFF);
        p = (u32 *)((u8 *)anim_hdr + anim_hdr->be_flg);
        max_frame = ((SkelSeqDirEntry *)seq_tbl)[actor->move_no].frame_count;
        part = (SkelEulerBone *)actor->parts;
        p += off;
    }
    part->trans_x = ((s16 *)p)[1];
    weight = ((s16 *)p)[0];
    weight *= actor->anim_mask_flg;
    part->trans_y = weight >> 12;
    part0 = part;
    part->trans_z = ((s16 *)p)[3];
    count = anim_hdr->info.parts.bone_count;
    lerp_cnt = actor->blend_flg;
    count2 = count;
    if (lerp_cnt != 0) {
        s32 x0;
        weight = (blend_param & 0xFFFF) * lerp_cnt;
        x0 = part->ofs_x;
        g_skelanim_blend_rot_tmp[0] = x0;
        g_skelanim_blend_rot_tmp[1] = part->ofs_y;
        g_skelanim_blend_rot_tmp[2] = part->ofs_z;
        inv_w = 0x1000 - weight;
        part->trans_x = (part->trans_x * inv_w + x0 * weight) >> 12;
        part->trans_y = (part->trans_y * inv_w + g_skelanim_blend_rot_tmp[1] * weight) >> 12;
        part->trans_z = (part->trans_z * inv_w + g_skelanim_blend_rot_tmp[2] * weight) >> 12;
    }
    p += 3;
    part->ofs_x = (s16)part->trans_x;
    part->ofs_y = (s16)part->trans_y;
    part->ofs_z = (s16)part->trans_z;
L_unpack:
    part->target_rot_xy.w = ((*p & 0xFFF) << 16) | ((*p & 0x00FFF000) >> 12);
    {
        u32 b = *p >> 24;
        p++;
        part->target_rot_z = (s16)(b | ((*p & 0xF) << 8));
    }
    part++;
    if (--count == 0) goto L_unpack_done;

    part->target_rot_xy.w = ((*p & 0xFFF0) << 12) | ((*p & 0x0FFF0000) >> 16);
    {
        u32 b = *p >> 28;
        p++;
        part->target_rot_z = (s16)(b | ((*p & 0xFF) << 4));
    }
    part++;
    if (--count == 0) goto L_unpack_done;

    part->target_rot_xy.w = ((*p & 0x000FFF00) << 8) | (*p >> 20);
    p++;
    part->target_rot_z = (s16)(*p & 0xFFF);
    part++;
    if (--count == 0) goto L_unpack_done;
    {
        u32 v = *p++;
        part->target_rot_xy.w = ((v & 0x00FFF000) << 4) | ((v >> 24) | ((*p & 0xF) << 8));
        part->target_rot_z = (s16)((*p & 0xFFF0) >> 4);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = (v & 0x0FFF0000) | ((v >> 28) | ((*p & 0xFF) << 4));
        part->target_rot_z = (s16)((*p & 0x000FFF00) >> 8);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = ((v >> 4) & 0x0FFF0000) | (*p & 0xFFF);
        part->target_rot_z = (s16)((*p & 0x00FFF000) >> 12);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = ((v >> 8) & 0x0FFF0000) | ((*p & 0xF) << 24) | ((*p & 0xFFF0) >> 4);
        part->target_rot_z = (s16)((*p & 0x0FFF0000) >> 16);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = ((v >> 12) & 0x0FFF0000) | ((*p & 0xFF) << 20) | ((*p & 0x000FFF00) >> 8);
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
        part0->rot_z = part0->target_rot_z;
        part0++;
        if (--count2 != 0) goto L_copy;
    } else {
        actor->blend_flg--;
    L_lerp:
        {
            u32 dx, dy, dz;
            s32 x1;
            part0->rot_xy.w &= 0x0FFF0FFF;
            part0->rot_z &= 0xFFF;
            x1 = part0->target_rot_xy.s.x;
            dx = (x1 - part0->rot_xy.s.x) + 0x800;
            dy = (part0->target_rot_xy.s.y - part0->rot_xy.s.y) + 0x800;
            dz = (part0->target_rot_z - part0->rot_z) + 0x800;
            if (dx > 0x1000) {
                part0->target_rot_xy.s.x = (dx & 0x8000) ? (x1 + 0x1000) : (x1 - 0x1000);
            }
            if (dy > 0x1000) {
                s32 y1 = part0->target_rot_xy.s.y;
                part0->target_rot_xy.s.y = (dy & 0x8000) ? (y1 + 0x1000) : (y1 - 0x1000);
            }
            if (dz > 0x1000) {
                s32 z1 = part0->target_rot_z;
                part0->target_rot_z = (dz & 0x8000) ? (z1 + 0x1000) : (z1 - 0x1000);
            }
            part0->rot_xy.s.x = (part0->rot_xy.s.x * weight + part0->target_rot_xy.s.x * (0x1000 - weight)) >> 12;
            part0->rot_xy.s.y = (part0->rot_xy.s.y * weight + part0->target_rot_xy.s.y * (0x1000 - weight)) >> 12;
            part0->rot_z = (part0->rot_z * weight + part0->target_rot_z * (0x1000 - weight)) >> 12;
            part0++;
            if (--count2 != 0) goto L_lerp;
        }
    }

L_rot:
    if (!(part->be_flg & 0x200)) {
        gte_rot_matrix_yxz(&part->rot_xy, &part->local_mtx);
    }
    part++;
    if (--count != 0) goto L_rot;

    cur_frame = ++actor->move_cnt;
    if (cur_frame >= max_frame) {
        actor->move_cnt = 0;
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
    SkelMaskedActor *obj;
    SkelMtxBone *bones;
    SkelMtxBone *bone;
    SkelPackedWord *pw;
    s32 bone_cnt;
    s32 i;
    s32 w1, w2;
    s32 ret;

    u32 *entry;

    entry = (u32 *)(seq_tbl + anim_state->be_flg * 4);
    hdr = *entry;
    cnt_frames = hdr & 0xFFFF;
    if (blend_param & 0xFFFF0000) {
        hdr >>= 16;
        tbl = seq_tbl + hdr;
        frame_idx = (cnt_frames - anim_state->hdr_b1) - 1;
    } else {
        hdr >>= 16;
        frame_idx = anim_state->hdr_b1;
        tbl = seq_tbl + hdr;
    }
    entry = (u32 *)(tbl + frame_idx * 4);
    obj = ((SkelGameStateMasked *)g_game_state)->cur_actor_ptr;
    blend_flag = anim_state->hdr_b2;
    root_idx = anim_state->hdr_b3;
    mask = anim_state->hdr_flags;
    {
        s32 off = ((anim_hdr->info.bone_param >> 18) * (*entry & 0xFFF));
        s16 scale;
        pw = (SkelPackedWord *)((u8 *)anim_hdr + anim_hdr->be_flg);
        bones = obj->parts;
        scale = obj->anim_mask_flg;
        bone = bones;
        pw += off;
        w1 = (s16)pw[0].h.hi;
        cnt_frames = ((SkelSeqDirEntry *)seq_tbl)[anim_state->be_flg].frame_count;
        pw += 3;
        w1 = w1 * scale;
        anim_state->trans_y = w1 >> 12;
    }
    bone_cnt = anim_hdr->info.parts.bone_count;
    w1 = blend_param & 0xFFFF;
    i = bone_cnt;

    do {
        if (mask & 1) {
            u32 v = pw[0].w;
            bone->sub.target_xy.xy_packed = ((v & 0xFFF) << 16) | ((v & 0x00FFF000) >> 12);
            bone->sub.tz = pw[0].b.b0 | ((pw[1].h.lo & 0xF) << 8);
        }
        if (root_idx == 0) {
            u32 v = pw[0].w;
            anim_state->ofs_x = ((v & 0xFFF) << 16) | ((v & 0x00FFF000) >> 12);
            anim_state->ofs_z = pw[0].b.b0 | ((pw[1].h.lo & 0xF) << 8);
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
                bone->sub.target_xy.xy_packed = ((v & 0xFFF0) << 12) | ((v & 0x0FFF0000) >> 16);
                bone->sub.tz = (pw[0].w >> 28) | (pw[1].b.b3 << 4);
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
                bone->sub.target_xy.xy_packed = ((v & 0x000FFF00) << 8) | (v >> 20);
                bone->sub.tz = pw[1].h.lo & 0xFFF;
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
                bone->sub.target_xy.xy_packed = ((v & 0x00FFF000) << 4) | ((v >> 24) | ((pw[1].w & 0xF) << 8));
                bone->sub.tz = (pw[1].w & 0xFFF0) >> 4;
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
                bone->sub.target_xy.xy_packed = (v & 0x0FFF0000) | ((v >> 28) | (pw[1].b.b3 << 4));
                bone->sub.tz = (pw[1].w & 0x000FFF00) >> 8;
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
                bone->sub.target_xy.xy_packed = ((pw[0].w >> 4) & 0x0FFF0000) | (pw[1].w & 0xFFF);
                bone->sub.tz = (pw[1].w & 0x00FFF000) >> 12;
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
            bone->sub.target_xy.xy_packed = ((pw[-1].w >> 8) & 0x0FFF0000) | ((v & 0xF) << 24) | ((v & 0xFFF0) >> 4);
            bone->sub.tz = (pw[0].w & 0x0FFF0000) >> 16;
        }
        mask >>= 1;
        bone++;
        if (--i == 0) {
            break;
        }

        pw++;
        if (mask & 1) {
            u32 v = pw[0].w;
            bone->sub.target_xy.xy_packed = ((pw[-1].w >> 12) & 0xF0000) | ((v & 0xFF) << 20) | ((v & 0x000FFF00) >> 8);
            bone->sub.tz = pw[0].w >> 20;
        }
        mask >>= 1;
        pw++;
        i -= 1;
        bone++;
    } while (i != 0);

    if (((u32)bone_cnt << 1) & 1U) { bones->sub.rz = bone_cnt; }
    mask = anim_state->hdr_flags;
    if (blend_flag == 0) {
        do {
            if (mask & 1) {
                bones->sub.rot_xy.xy_packed = bones->sub.target_xy.xy_packed;
                bones->sub.rz = bones->sub.tz;
                gte_rot_matrix_yxz(&bones->sub.target_xy.pair.tx, &bones->sub);
            }
            mask >>= 1;
            bones++;
            bone_cnt -= 1;
        } while (bone_cnt != 0);
    } else {
        w2 = 0x1000 - w1;
        do {
            if (mask & 1) {
                s32 tx;
                u16 rz;
                u32 dx, dy, dz;
                bones->sub.rot_xy.xy_packed &= 0x0FFF0FFF;
                rz = bones->sub.rz & 0xFFF;
                bones->sub.rz = rz;
                tx = bones->sub.target_xy.pair.tx;
                dx = (tx - bones->sub.rot_xy.pair.rx) + 0x800;
                dy = (bones->sub.target_xy.pair.ty - bones->sub.rot_xy.pair.ry) + 0x800;
                dz = (bones->sub.tz - rz) + 0x800;
                if (dx >= 0x1001U) {
                    if (dx & 0x8000) {
                        bones->sub.target_xy.pair.tx = tx + 0x1000;
                    } else {
                        bones->sub.target_xy.pair.tx = tx - 0x1000;
                    }
                }
                if (dy >= 0x1001U) {
                    s32 ty = bones->sub.target_xy.pair.ty;
                    if (dy & 0x8000) {
                        bones->sub.target_xy.pair.ty = ty + 0x1000;
                    } else {
                        bones->sub.target_xy.pair.ty = ty - 0x1000;
                    }
                }
                if (dz >= 0x1001U) {
                    s32 tz = bones->sub.tz;
                    if (dz & 0x8000) {
                        bones->sub.tz = tz + 0x1000;
                    } else {
                        bones->sub.tz = tz - 0x1000;
                    }
                }
                bones->sub.rot_xy.pair.rx = (bones->sub.rot_xy.pair.rx * w1 + bones->sub.target_xy.pair.tx * w2) >> 12;
                bones->sub.rot_xy.pair.ry = (bones->sub.rot_xy.pair.ry * w1 + bones->sub.target_xy.pair.ty * w2) >> 12;
                bones->sub.rz = ((s16)bones->sub.rz * w1 + bones->sub.tz * w2) >> 12;
                gte_rot_matrix_yxz(&bones->sub.rot_xy.pair.rx, &bones->sub);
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

void skelanim_step_mtx_keyframe(SkelMtxStepActor *actor, s32 anim_hdr, u8 *seq_tbl, u32 blend_param) {
    u32 val;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *ptr;

    ptr = seq_tbl + actor->move_no * 4;
    val = *(u32 *)ptr;
    cnt = val & 0xFFFF;
    if ((blend_param & 0xFFFF0000U) != 0) {
        base = seq_tbl + (val >> 16);
        idx = cnt - actor->move_cnt - 1;
    } else {
        val >>= 16;
        idx = actor->move_cnt;
        base = seq_tbl + val;
    }
    idx <<= 2;
    ptr = base + idx;
    actor->keyframe_flg_ptr = ptr;
    skelanim_unpack_blend_mtx(anim_hdr, seq_tbl, ptr, blend_param);
}

s32 skelanim_unpack_blend_mtx(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param) {
    s32 mat1[8];
    s32 mat2[8];
    u8 pad_hi[0x80];
    SkelEulerBlendActor *actor;
    SkelMtxBlendBone *part;
    SkelMtxBlendBone *part0;
    u32 *p;
    u32 count;
    u32 count2;
    u32 lerp_cnt;
    s32 weight;
    s32 inv_w;
    u32 max_frame;
    u32 cur_frame;
    u32 b;

    actor = ((SkelGameStateEuler *)g_game_state)->cur_actor_ptr;
    {
        u32 off = (anim_hdr->info.bone_param >> 18) * (*frame_entry & 0xFFF);
        p = (u32 *)((u8 *)anim_hdr + anim_hdr->be_flg);
        part0 = (SkelMtxBlendBone *)actor->parts;
        p += off;
    }
    weight = ((s16 *)p)[0];
    max_frame = ((SkelSeqDirEntry *)seq_tbl)[actor->move_no].frame_count;
    weight *= actor->anim_mask_flg;
    part0->trans_x = ((s16 *)p)[1];
    part0->trans_y = weight >> 12;
    part0->trans_z = ((s16 *)p)[3];
    lerp_cnt = actor->blend_flg;
    count2 = anim_hdr->info.parts.bone_count;
    if (lerp_cnt != 0) {
        s32 x0;
        weight = (blend_param & 0xFFFF) * lerp_cnt;
        x0 = part0->ofs_x;
        g_skelanim_blend_rot_tmp[0] = x0;
        g_skelanim_blend_rot_tmp[1] = part0->ofs_y;
        g_skelanim_blend_rot_tmp[2] = part0->ofs_z;
        inv_w = 0x1000 - weight;
        part0->trans_x = (part0->trans_x * inv_w + x0 * weight) >> 12;
        part0->trans_y = (part0->trans_y * inv_w + g_skelanim_blend_rot_tmp[1] * weight) >> 12;
        part0->trans_z = (part0->trans_z * inv_w + g_skelanim_blend_rot_tmp[2] * weight) >> 12;
    }
    p += 3;
    part0->ofs_x = (s16)part0->trans_x;
    part0->ofs_y = (s16)part0->trans_y;
    part0->ofs_z = (s16)part0->trans_z;

    part = part0;
    count = count2;
    while (
        part->target_rot_xy.w = ((*p & 0xFFF) << 16) | ((*p & 0x00FFF000) >> 12),
        b = *p >> 24,
        p++,
        part->target_rot_z = (s16)(b | ((*p & 0xF) << 8)),
        part++,
        --count != 0
    ) {
        part->target_rot_xy.w = ((*p & 0xFFF0) << 12) | ((*p & 0x0FFF0000) >> 16);
        {
            u32 b = *p >> 28;
            p++;
            part->target_rot_z = (s16)(b | ((*p & 0xFF) << 4));
        }
        part++;
        if (--count == 0) break;

        part->target_rot_xy.w = ((*p & 0x000FFF00) << 8) | (*p >> 20);
        p++;
        part->target_rot_z = (s16)(*p & 0xFFF);
        part++;
        if (--count == 0) break;

        {
            u32 v = *p++;
            part->target_rot_xy.w = ((v & 0x00FFF000) << 4) | ((v >> 24) | ((*p & 0xF) << 8));
            part->target_rot_z = (s16)((*p & 0xFFF0) >> 4);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = (v & 0x0FFF0000) | ((v >> 28) | ((*p & 0xFF) << 4));
            part->target_rot_z = (s16)((*p & 0x000FFF00) >> 8);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = ((v >> 4) & 0x0FFF0000) | (*p & 0xFFF);
            part->target_rot_z = (s16)((*p & 0x00FFF000) >> 12);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = ((v >> 8) & 0x0FFF0000) | ((*p & 0xF) << 24) | ((*p & 0xFFF0) >> 4);
            part->target_rot_z = (s16)((*p & 0x0FFF0000) >> 16);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = ((v >> 12) & 0x0FFF0000) | ((*p & 0xFF) << 20) | ((*p & 0x000FFF00) >> 8);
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
        actor->blend_flg--;
        do {
            mat1[0] = part0->local_mtx.m[0];
            mat1[1] = part0->local_mtx.m[1];
            mat1[2] = part0->local_mtx.m[2];
            mat1[3] = part0->local_mtx.m[3];
            mat1[4] = part0->local_mtx.m[4];
            gte_rot_matrix_yxz(&part0->target_rot_xy, mat2);
            skelanim_lerp_rot_matrix(mat1, mat2, &part0->local_mtx, 0xFFF - weight);
            part0++;
        } while (--count2 != 0);
    }

    cur_frame = ++actor->move_cnt;
    if (cur_frame >= max_frame) {
        actor->move_cnt = 0;
        return 1;
    }
    return 0;
}

s32 skelanim_advance_frame_only(SkelFrameOnlyActor *actor, u8 *seq_tbl) {
    u8 *ent = seq_tbl;
    u32 v;
    u32 cnt;
    u8 *base;
    u8 old;

    ent += actor->move_no * 4;
    v = *(u32 *)ent;
    cnt = v & 0xFFFF;
    base = seq_tbl + (v >> 16);
    old = actor->move_cnt;
    ent = base + old * 4;
    actor->keyframe_flg_ptr = ent;
    if (++actor->move_cnt >= cnt) {
        actor->move_cnt = 0;
        return 1;
    }
    return 0;
}
