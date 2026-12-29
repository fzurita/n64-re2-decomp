/* game/world/skel_anim_engine.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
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
    s16 m[3][3];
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
    F5_PTR_CELL(void) root_mtx_ptr;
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
    F5_PTR_CELL(struct SkelDrawBone) parent;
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
    F5_PTR_CELL(s32) child_part_ptr;
} SkelCulledBone;
typedef struct { u8 pad[7]; u8 bone_count; } SkelMeshHeader;
typedef struct {
    u8 pad0[0xC4];
    F5_PTR_CELL(SkelMeshHeader) mesh_hdr_ptr;
    u8 pad1[0x1A3 - 0xC8];
    u8 part_count;
    u8 pad2[0x234 - 0x1A4];
    F5_PTR_CELL(void) parts;
} SkelPartBufActor;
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
    F5_PTR_CELL(void) parent_mtx;
    u8 pad_0x68[0x40];
    s32 mesh_param_a;
    s32 mesh_param_b;
    s32 mesh_param_c;
    F5_PTR_CELL(void) mesh_buf_a;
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
    F5_PTR_CELL(void) child_part_ptr;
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
    F5_PTR_CELL(MATRIX) root_mtx_ptr;
    u8 pad_0x74[0x44];
    s32 model_param_a;
    s32 mesh_buf_b;
    s32 model_param_c;
    F5_PTR_CELL(s32) mesh_hdr_or_vtx;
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
    F5_PTR_CELL(SkelInitBone) parts;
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
    F5_PTR_CELL(Mat32) root_mtx_ptr;
    u8 pad74[0x12F];
    u8 part_count;
    F5_PTR_CELL(u8) ext_anim_ptr;
    u8 pad1A8[0x10];
    Mat32 root_pose_mtx;
    s32 root_pos_y;
    s16 root_rot_y;
    u8 pad1DE[0x56];
    F5_PTR_CELL(SkelResetBone) parts;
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
    F5_PTR_CELL(void) parent_mtx;
    u8 pad68[0xA8];
    s8 child_cnt;
    u8 pad111[0x1B];
    F5_PTR_CELL(void) child_part_ptr;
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
    F5_PTR_CELL(void) root_mtx_ptr;
    u8 pad74[0x12F];
    u8 part_count;
    u8 pad1A4[0x14];
    MATRIX mat;
    s32 root_pos_y;
    s16 root_rot_y;
    u8 pad1DE[0x56];
    F5_PTR_CELL(SkelRebuildBone) parts;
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
    F5_PTR_CELL(SkelMeshPartBuf) mesh_buf_a;
    u8 padB8[4];
    F5_PTR_CELL(SkelMeshPartBuf) mesh_buf_b;
    u8 padC0[0xB8];
} SkelMeshSizeBone;
typedef struct {
    u8 pad0[0x1A3];
    u8 part_count;
    u8 pad1[0x90];
    F5_PTR_CELL(SkelMeshSizeBone) parts;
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
    F5_PTR_CELL(s32) parts;
} SkelNodrawActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x18288];
    F5_PTR_CELL(u32) cur_actor_ptr;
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
    F5_PTR_CELL(SkelDetachOwner) cur_actor_ptr;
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
    F5_PTR_CELL(void) keyframe_flg_ptr;
} SkelEulerStepActor;
typedef struct {
    u8 pad0[0x1E8];
    u8 move_no;
    u8 move_cnt;
    u8 blend_flg;
    u8 pad1EB[0x49];
    F5_PTR_CELL(void) parts;
    u8 pad238[0x42];
    s16 anim_mask_flg;
} SkelEulerBlendActor;
typedef struct {
    u8 pad0[0x18288];
    F5_PTR_CELL(SkelEulerBlendActor) cur_actor_ptr;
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
    F5_PTR_CELL(SkelMtxBone) parts;
    u8 pad238[0x42];
    s16 anim_mask_flg;
} SkelMaskedActor;
typedef struct {
    u8 pad0[0x18288];
    F5_PTR_CELL(SkelMaskedActor) cur_actor_ptr;
} SkelGameStateMasked;
typedef struct {
    u8 pad0[0x1E8];
    u8 move_no;
    u8 move_cnt;
    u8 pad1[0x214 - 0x1EA];
    F5_PTR_CELL(void) keyframe_flg_ptr;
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
    F5_PTR_CELL(void) keyframe_flg_ptr;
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
extern s32 geom2d_point_in_quad(void *, void *);
extern void gte_mtx_to_n64_mtx(MATRIX *, void *);
extern void mirror_displace_mesh_normals(void *, SkelDrawBone *);
extern void t64rq_enqueue_skinned_part(SkelDrawBone *, void *, void *);
extern u8 actor_rand_u8(void);
extern s32 esp_spawn_basic(u32, s16, MATRIX *, s32 *);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 sca_check_actor_collision(s32 *, s32, s32, s32);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern void gte_mtx_orthonormalize_y_alt(s16 *, s16 *);
extern void gte_mtx_normalize_xz(void *, void *);
void skelanim_update_draw_bone(void *actor, SkelDrawBone *bone, s32 flags, SkelBoneMtx *world_mtx);
void skelanim_update_culled_bone(void *actor, SkelCulledBone *bone, s32 flags, void *world_mtx);
void skelanim_step_detached_limb(SkelDetachedLimb *limb, MATRIX *world_mtx);
void skelanim_step_flying_part(SkelFlyingPart *part);
void skelanim_countdown_detach_part(SkelDetachPart *part);
void skelanim_lerp_rot_matrix(void *src_a, void *src_b, void *dst, s32 weight);
s32 skelanim_unpack_blend_euler(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param);
s32 skelanim_unpack_blend_mtx(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param);

void skelanim_render_actor(SkelRenderActor *actor, SkelRenderPart *part, u32 flags, void *root_pos) {
    VECTOR vec;
    MATRIX mat;
    u8 cnt;

    if (flags & SKEL_ACTOR_FLAG_USE_ROOT_MTX) {
        gte_rot_matrix_yxz(actor->parent_mtx, &mat);
        if (flags & SKEL_ACTOR_FLAG_COMP_ROOT_MTX) {
            mat.t[0] = actor->world_mtx.t[0];
            mat.t[1] = actor->world_mtx.t[1];
            mat.t[2] = actor->world_mtx.t[2];
            gte_comp_matrix_asm(F5_PTR_GET(actor->root_mtx_ptr, void), &mat, &actor->world_mtx);
        } else {
            gte_mul_matrix0_asm(F5_PTR_GET(actor->root_mtx_ptr, void), &mat, &actor->world_mtx);
        }
    } else {
        gte_rot_matrix_yxz(actor->parent_mtx, &actor->world_mtx);
    }
    if (flags & SKEL_ACTOR_FLAG_SCALED) {
        vec.vx = actor->render_scale;
        vec.vy = actor->render_scale;
        vec.vz = actor->render_scale;
        gte_mtx_scale(&actor->world_mtx, &vec);
    }
    camutil_calc_actor_lights(actor->actor_work_buf, part->world_tx);
    cnt = actor->part_count;
    if (geom2d_point_in_quad(root_pos, F5_PTR(void, ((SkelGameStateRender *)g_game_state)->room_light_ptr)) != 0 && !(flags & SKEL_ACTOR_FLAG_FORCE_CULL)) {
        do {
            if (part->be_flg & SKEL_BONE_FLAG_ACTIVE) {
                skelanim_update_draw_bone(actor, (SkelDrawBone *)part, part->be_flg, (SkelBoneMtx *)part->world_mtx_38);
            }
            part++;
        } while (--cnt != 0);
    } else {
        do {
            if (part->be_flg & SKEL_BONE_FLAG_ALWAYS_DRAW_MASK) {
                if (part->be_flg & SKEL_BONE_FLAG_ACTIVE) {
                    skelanim_update_draw_bone(actor, (SkelDrawBone *)part, part->be_flg, (SkelBoneMtx *)part->world_mtx_38);
                }
            } else {
                if (part->be_flg & SKEL_BONE_FLAG_ACTIVE) {
                    skelanim_update_culled_bone(actor, (SkelCulledBone *)part, part->be_flg, part->world_mtx_38);
                }
            }
            part++;
        } while (--cnt != 0);
    }
    if ((F5_PTR_ADDR(actor) << 1) & 1U) {
        actor->part_count = (u8)(actor->actor_work_buf[0] + actor->actor_work_buf[1] + actor->actor_work_buf[2] + actor->actor_work_buf[3] + actor->actor_work_buf[4] + actor->actor_work_buf[5] + actor->actor_work_buf[6]);
    }
}

void skelanim_update_draw_bone(void *actor, SkelDrawBone *bone, s32 flags, SkelBoneMtx *world_mtx) {
    union {
        struct {
            MatUnion mat;
            SkelBoneVec3 vec;
        } s;
        struct {
            u8 pad[SKEL_MTX_TRANS_OFS];
            Vec4 trans;
        } t4;
    } loc;
    s32 parent_mtx;
    MATRIX *am;

    parent_mtx = bone->parent_mtx;
    am = &bone->mat.m;
    if (F5_PTR_GET(bone->parent, struct SkelDrawBone) != 0) {
        if (!(F5_PTR_GET(bone->parent, struct SkelDrawBone)->be_flg & SKEL_BONE_FLAG_ACTIVE)) {
            if (F5_PTR_GET(bone->parent, struct SkelDrawBone)->be_flg & SKEL_BONE_FLAG_DETACHED_LIMB) {
                bone->be_flg = SKEL_BONE_FLAG_DETACHED_LIMB;
                return;
            }
        }
    }
    if (!(flags & SKEL_BONE_FLAG_WORLD_STATIC)) {
        gte_comp_matrix_asm(F5_PTR(void, parent_mtx), am, &world_mtx->m);
    }
    if (flags & SKEL_BONE_FLAG_PARENT_SCALE) {
        s32 w4, t0;
        loc.s.mat.w[0] = bone->mat.w[0];
        loc.s.mat.w[1] = bone->mat.w[1];
        {
            s32 sx = F5_PTR_GET(bone->parent, struct SkelDrawBone)->sx;
            s32 w2 = bone->mat.w[2];
            s32 tx = bone->mat.m.t[0];
            loc.s.mat.w[2] = w2;
            t0 = (tx * sx) >> FX_SHIFT;
        }
        loc.s.mat.w[3] = bone->mat.w[3];
        w4 = bone->mat.w[4];
        loc.s.mat.m.t[0] = t0;
        loc.s.mat.m.t[1] = (bone->mat.m.t[1] * F5_PTR_GET(bone->parent, struct SkelDrawBone)->sy) >> FX_SHIFT;
        loc.s.mat.m.t[2] = (bone->mat.m.t[2] * F5_PTR_GET(bone->parent, struct SkelDrawBone)->sz) >> FX_SHIFT;
        loc.s.mat.w[4] = w4;
        gte_comp_matrix_asm(F5_PTR(void, parent_mtx), &loc.s.mat.m, &world_mtx->m);
    }
    if (flags & SKEL_BONE_FLAG_DETACHED_LIMB) {
        skelanim_step_detached_limb((SkelDetachedLimb *)bone, &world_mtx->m);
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
    if (geom2d_point_in_quad(bone->world_trans_buf, F5_PTR(void, ((SkelGameStateDrawBone *)g_game_state)->room_light_ptr)) == 0) {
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
        skelanim_step_flying_part((SkelFlyingPart *)bone);
    } else if (flags & SKEL_BONE_FLAG_DETACH_COUNTDOWN) {
        skelanim_countdown_detach_part((SkelDetachPart *)bone);
    }
}

void skelanim_update_culled_bone(void *actor, SkelCulledBone *bone, s32 flags, void *world_mtx) {
    s32 tmp_mtx[12];
    s32 *p = F5_PTR_GET(bone->child_part_ptr, s32);
    s32 parent_mtx = bone->parent_mtx;
    void *local_mtx_buf = bone->local_mtx_buf;
    if (p != NULL) {
        if (!(*p & SKEL_BONE_FLAG_ACTIVE)) {
            if (*p & SKEL_BONE_FLAG_DETACHED_LIMB) {
                bone->be_flg = SKEL_BONE_FLAG_DETACHED_LIMB;
                return;
            }
        }
    }
    if (!(flags & SKEL_BONE_FLAG_WORLD_STATIC)) {
        gte_comp_matrix_asm(F5_PTR(void, parent_mtx), local_mtx_buf, world_mtx);
    }
    gte_mul_matrix2_asm(world_mtx, tmp_mtx);
    if (flags & SKEL_BONE_FLAG_FLYING) {
        skelanim_step_flying_part((SkelFlyingPart *)bone);
        return;
    }
    if (flags & SKEL_BONE_FLAG_DETACH_COUNTDOWN) {
        skelanim_countdown_detach_part((SkelDetachPart *)bone);
    }
}

void *skelanim_assign_part_buffer(SkelPartBufActor *actor, void *buf_addr) {
    actor->part_count = F5_PTR_GET(actor->mesh_hdr_ptr, SkelMeshHeader)->bone_count;
    F5_PTR_SET(actor->parts, void, buf_addr);
    return (u8 *)buf_addr + actor->part_count * SKEL_PART_STRIDE;
}

void *skelanim_init_skeleton_full(SkelInitActor *actor, void *ret_val, SkelHierarchyHdr *hier_hdr, s32 unused_flag) {
    u8 unused[SKEL_HIER_STACK_PAD_BYTES];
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
    base = p = F5_PTR_GET(actor->parts, SkelInitBone);
    hier_base = hier_tbl = (u32 *)((u8 *)hier_hdr + (hier_hdr->frame_count & SKEL_HIER_ALIGN_MASK));
    hier_cnt = hier_hdr->hdr_flags;
    pos_tbl = hier_hdr->bone_tree;
    model_off = F5_PTR_GET(actor->mesh_hdr_or_vtx, s32)[2];

    F5_PTR_SET(p->parent_mtx, void, &actor->world_mtx);
    F5_PTR_SET(p->child_part_ptr, void, actor);
    actor->root_pos_y = 0;
    actor->root_rot_y = 0;
    actor->root_pose_mtx = k_gte_identity_mtx;
    F5_PTR_SET(actor->root_mtx_ptr, MATRIX, &actor->root_pose_mtx);

    for (count--; count != -1; count--) {
        s16 *dst_row;
        s16 *src_row;
        s32 v;

        p->m38.m = k_gte_identity_mtx;
        dst_row = &p->mat3[0][0];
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
        p->rot_xy = 0;
        p->rot_z = 0;
        p->cur_rot_x = 0;
        p->cur_rot_y = 0;
        p->cur_rot_z = 0;
        p->ang_vel_x = 0;
        p->ang_vel_y = 0;
        p->ang_vel_z = 0;
        p->be_flg = SKEL_BONE_FLAG_ACTIVE;
        p->m38.u.world_mtx = 0;
        p->child_cnt = part_no;
        p->mesh_param_a = actor->model_param_a;
        p->mesh_param_b = actor->mesh_buf_b;
        p->mesh_param_c = actor->model_param_c;
        F5_PTR_SET(p->mesh_buf_a, void, F5_PTR_GET(actor->mesh_hdr_or_vtx, s32));
        p->mesh_hdr_or_vtx = actor->model_flg_a;
        p->nrm_cnt = actor->model_flg_b;
        p->mesh_ext_b = actor->model_ext;
        p->mesh_ext_a = model_off;
        F5_PTR_SET(p->mesh_buf_a, void, NULL);
        p->mesh_buf_b = 0;

        p->ofs_x = p->trans_x = pos_tbl[pos_idx ^ 1];
        p->ofs_y = p->trans_y = pos_tbl[(pos_idx + 1) ^ 1];
        p->ofs_z = p->trans_z = pos_tbl[(pos_idx + 2) ^ 1];
        model_off += SKEL_MODEL_PART_HEADER_STEP;
        pos_idx += 3;

        if (hier_cnt != 0) {
            u32 entry = *hier_tbl;
            u8 *child_ptr = (u8 *)hier_base + (entry >> 16);
            k = entry & HALFWORD_MASK;
            for (k--; k != -1; k--) {
                u8 *cp = F5_PTR(u8, F5_PTR_ADDR(child_ptr) ^ 3);
                child_ptr++;
                F5_PTR_SET(base[*cp].parent_mtx, void, &p->m38);
                F5_PTR_SET(base[*cp].child_part_ptr, void, p);
            }
            hier_tbl++;
            hier_cnt--;
        } else {
            F5_PTR_SET(p->parent_mtx, void, &k_gte_identity_mtx);
            F5_PTR_SET(p->child_part_ptr, void, NULL);
        }
        p++;
        part_no++;
    }
    return ret_val;
}

void skelanim_reset_bone_poses(SkelResetActor *actor) {
    u8 stack_pad[SKEL_HIER_STACK_PAD_BYTES];
    s32 cnt;
    SkelResetBone *p;
    s16 *tbl;
    s32 k;
    s32 i, j;

    (void)&stack_pad;
    k = 0;
    cnt = actor->part_count;
    p = F5_PTR_GET(actor->parts, SkelResetBone);
    tbl = (s16 *)(F5_PTR_GET(actor->ext_anim_ptr, u8) + 8);
    p->parent_mtx = (s32)F5_PTR_ADDR(&actor->world_mtx);
    p->child_part_ptr = (s32)F5_PTR_ADDR(actor);
    actor->root_pos_y = 0;
    actor->root_rot_y = 0;
    actor->root_pose_mtx = *(Mat32 *)&k_gte_identity_mtx;
    F5_PTR_SET(actor->root_mtx_ptr, Mat32, &actor->root_pose_mtx);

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
        p->bone_scale = SKEL_BONE_DEFAULT_SCALE_RGB;
        p->bone_param = 0;
        p->rot_xy = 0;
        p->rot_z_5c = 0;
        p->be_flg = SKEL_BONE_FLAG_ACTIVE;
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
    u8 pad_stack[SKEL_HIER_STACK_PAD_BYTES];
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
    part = F5_PTR_GET(actor->parts, SkelRebuildBone);
    n_tree = hier_hdr->hdr_flags;
    tree = (u32 *)((u8 *)hier_hdr + (hier_hdr->frame_count & SKEL_HIER_ALIGN_MASK));
    F5_PTR_SET(part->parent_mtx, void, actor->world_mtx);
    base_part = part;
    pos = hier_hdr->bone_tree;
    F5_PTR_SET(part->child_part_ptr, void, actor);
    actor->root_pos_y = 0;
    actor->root_rot_y = 0;
    actor->mat = k_gte_identity_mtx;
    F5_PTR_SET(actor->root_mtx_ptr, void, &actor->mat);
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
        part->bone_scale = SKEL_BONE_DEFAULT_SCALE_RGB;
        part->bone_param = 0;
        part->rot_xy = 0;
        part->rot_z_5c = 0;
        part->cur_rot_x = 0;
        part->cur_rot_y = 0;
        part->cur_rot_z = 0;
        part->ang_vel_x = 0;
        part->ang_vel_y = 0;
        part->ang_vel_z = 0;
        part->be_flg = SKEL_BONE_FLAG_ACTIVE;
        part->mat.raw.tx_hi = 0;
        part->child_cnt = part_id;
        part->ofs_x = part->trans_x = pos[idx ^ 1];
        part->ofs_y = part->trans_y = pos[(idx + 1) ^ 1];
        part->ofs_z = part->trans_z = pos[(idx + 2) ^ 1];
        idx += 3;
        if (n_tree != 0) {
            u32 entry = *tree;
            u8 *ch = (u8 *)tree_base + (entry >> 16);
            k = entry & HALFWORD_MASK;
            for (k--; k != -1; k--) {
                u8 *p = F5_PTR(u8, F5_PTR_ADDR(ch) ^ 3);
                ch++;
                F5_PTR_SET(base_part[*p].parent_mtx, void, &part->mat.m);
                F5_PTR_SET(base_part[*p].child_part_ptr, void, part);
            }
            tree++;
            n_tree--;
        } else {
            F5_PTR_SET(part->parent_mtx, void, &k_gte_identity_mtx);
            F5_PTR_SET(part->child_part_ptr, void, NULL);
        }
        part++;
        part_id++;
    }
}

s32 skelanim_calc_mesh_buf_size(SkelMeshSizeActor *actor) {
    s32 count = actor->part_count;
    SkelMeshSizeBone *p = F5_PTR_GET(actor->parts, SkelMeshSizeBone);
    s32 total = 0;

    while (--count != -1) {
        total += SKEL_MESH_PART_HDR_BYTES;
        total += F5_PTR_GET(p->mesh_buf_a, SkelMeshPartBuf)->world_mtx * SKEL_MESH_TRI_ENTRY_BYTES;
        total += F5_PTR_GET(p->mesh_buf_b, SkelMeshPartBuf)->world_mtx * SKEL_MESH_QUAD_ENTRY_BYTES;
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
    parts = F5_PTR_GET(actor->parts, s32);
    gte_rot_matrix_yxz(actor->rot, world_mtx);
    if (actor->be_flg & SKEL_ACTOR_FLAG_SCALED) {
        scale_vec[0] = (s32)actor->render_scale;
        scale_vec[1] = (s32)actor->render_scale;
        scale_vec[2] = (s32)actor->render_scale;
        gte_mtx_scale(world_mtx, scale_vec);
    }
    cnt = actor->part_count;
    do {
        skelanim_update_culled_bone(actor, (SkelCulledBone *)parts, *parts, parts + SKEL_PART_WORLD_MTX_WORDS);
        parts += SKEL_PART_STRIDE_WORDS;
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
    u32 *gptr = F5_PTR_GET(((SkelGameStateLimb *)g_game_state)->cur_actor_ptr, u32);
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
        limb->bounce_cnt = SKEL_LIMB_ROT_LERP_STEPS;
    }

    if (limb->state >= 2) {
        floor_y = sca_query_floor_ceil_y(&limb->mat.t[0], SKEL_LIMB_COL_RADIUS, SKEL_LIMB_COL_MASK, 1);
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
            esp_spawn_basic((((*gptr >> 19) & SKEL_LIMB_BLOOD_SHIFT_MASK) << 16) | SKEL_LIMB_ESP_BLOOD_SCALE, actor_rand_u8() * SKEL_RAND_ANGLE_SCALE, &limb->mat, NULL);
            if (limb->flags & SKEL_BONE_FLAG_DETACH_COUNTDOWN) {
                limb->flags |= SKEL_BONE_FLAG_WORLD_SCALE;
                limb->vel_x = SKEL_LIMB_SLIDE_VEL;
                limb->vel_z = SKEL_LIMB_SLIDE_VEL;
                limb->vel_y = 0;
                limb->state = 1;
            }
            if (limb->state == 1) {
                world_mtx->t[1] = floor_y;
                limb->flags &= ~SKEL_BONE_FLAG_ACTIVE;
            }
        }

        if (sca_check_actor_collision(&limb->mat.t[0], SKEL_LIMB_COL_RADIUS, 1 << (limb->mat.t[1] / -SKEL_FLOOR_HEIGHT), SKEL_LIMB_COL_MASK) != 0) {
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
        skelanim_lerp_rot_matrix(&limb->mat, &m2, &limb->mat, FX_ONE - (limb->bounce_cnt << 8));
        limb->bounce_cnt--;
    }
    (void)m3;
    (void)m4;
}

void skelanim_step_flying_part(SkelFlyingPart *part) {
    MATRIX mat;
    SVECTOR sv;
    SVECTOR out;

    if ((part->ang_vel_y & S16_MAX_VAL) >= SKEL_FLY_PART_MAX_TICKS) {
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
    if (part->ang_vel_x & S16_MAX_VAL) {
        part->ang_vel_x--;
        part->cur_rot_x += part->cur_rot_z;
        part->cur_rot_y += part->detach_sub_b;
        if (part->ang_vel_x == S16_SIGN_BIT) {
            s32 flags = part->be_flg;
            if (((SkelGameStateDetach *)g_game_state)->detach_fx_flg & 8) {
                flags |= SKEL_BONE_FLAG_DETACH_GORE_MASK;
            }
            part->be_flg = flags;
            part->ofs_x = 0;
            part->detach_state = 0;
            part->ofs_z = 0;
            part->ofs_y = 0;
            part->detach_timer = SKEL_DETACH_INIT_TIMER;
            part->rot_x = 0;
            part->rot_y = F5_PTR_GET(((SkelGameStateDetach *)g_game_state)->cur_actor_ptr, SkelDetachOwner)->rot_y_66;
            part->rot_z = ANGLE_90;
        }
    }
}

void skelanim_lerp_rot_matrix(void *src_a, void *src_b, void *dst, s32 weight) {
    MATRIX *m0 = (MATRIX *)src_a;
    MATRIX *m1 = (MATRIX *)src_b;
    MATRIX *m2 = (MATRIX *)dst;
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

s32 skelanim_step_euler_keyframe(SkelEulerStepActor *actor, SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 blend_param) {
    u8 *ptr = seq_tbl + (actor->move_no << 2);
    u32 v = *(u32 *)ptr;
    u32 cnt = v & HALFWORD_MASK;
    s32 idx;
    if (blend_param & SKEL_BLEND_REVERSE_MASK) {
        v = F5_PTR_ADDR(seq_tbl + (v >> 16));
        idx = cnt - actor->move_cnt - 1;
        if (((u32)blend_param << 1) & 1U) {
            ptr = seq_tbl + blend_param; cnt = blend_param ^ 1; { u32 p0 = seq_tbl[0]; u32 p1 = seq_tbl[1]; seq_tbl[9] = p0 + p1 + *ptr + cnt; seq_tbl[8] = *ptr ^ cnt; }
            return 0;
        }
    } else {
        u8 *b;
        v >>= SKEL_HALFWORD_SHIFT;
        idx = actor->move_cnt;
        b = seq_tbl + v;
        v = F5_PTR_ADDR(b);
    }
    idx <<= 2;
    F5_PTR_SET(actor->keyframe_flg_ptr, void, F5_PTR(void, v + idx));
    return skelanim_unpack_blend_euler(anim_hdr, seq_tbl, F5_PTR_GET(actor->keyframe_flg_ptr, void), blend_param);
}

s32 skelanim_unpack_blend_euler(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param) {
    u8 pad_stack[SKEL_EULER_STACK_PAD_BYTES];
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

    actor = F5_PTR_GET(((SkelGameStateEuler *)g_game_state)->cur_actor_ptr, SkelEulerBlendActor);
    {
        u32 off = (anim_hdr->info.bone_param >> 18) * (*frame_entry & ANGLE_MASK);
        p = (u32 *)((u8 *)anim_hdr + anim_hdr->be_flg);
        max_frame = ((SkelSeqDirEntry *)seq_tbl)[actor->move_no].frame_count;
        part = (SkelEulerBone *)F5_PTR_GET(actor->parts, void);
        p += off;
    }
    part->trans_x = ((s16 *)p)[1];
    weight = ((s16 *)p)[0];
    weight *= actor->anim_mask_flg;
    part->trans_y = weight >> FX_SHIFT;
    part0 = part;
    part->trans_z = ((s16 *)p)[3];
    count = anim_hdr->info.parts.bone_count;
    lerp_cnt = actor->blend_flg;
    count2 = count;
    if (lerp_cnt != 0) {
        s32 x0;
        weight = (blend_param & HALFWORD_MASK) * lerp_cnt;
        x0 = part->ofs_x;
        g_skelanim_blend_rot_tmp[0] = x0;
        g_skelanim_blend_rot_tmp[1] = part->ofs_y;
        g_skelanim_blend_rot_tmp[2] = part->ofs_z;
        inv_w = FX_ONE - weight;
        part->trans_x = (part->trans_x * inv_w + x0 * weight) >> FX_SHIFT;
        part->trans_y = (part->trans_y * inv_w + g_skelanim_blend_rot_tmp[1] * weight) >> FX_SHIFT;
        part->trans_z = (part->trans_z * inv_w + g_skelanim_blend_rot_tmp[2] * weight) >> FX_SHIFT;
    }
    p += 3;
    part->ofs_x = (s16)part->trans_x;
    part->ofs_y = (s16)part->trans_y;
    part->ofs_z = (s16)part->trans_z;
L_unpack:
    part->target_rot_xy.w = ((*p & ANGLE_MASK) << 16) | ((*p & SKEL_PACK12_BITS_12_23) >> 12);
    {
        u32 b = *p >> 24;
        p++;
        part->target_rot_z = (s16)(b | ((*p & BIT_MASK_4) << 8));
    }
    part++;
    if (--count == 0) goto L_unpack_done;

    part->target_rot_xy.w = ((*p & SKEL_PACK12_BITS_4_15) << 12) | ((*p & SKEL_PACK12_BITS_16_27) >> 16);
    {
        u32 b = *p >> 28;
        p++;
        part->target_rot_z = (s16)(b | ((*p & BYTE_MASK) << 4));
    }
    part++;
    if (--count == 0) goto L_unpack_done;

    part->target_rot_xy.w = ((*p & SKEL_PACK12_BITS_8_19) << 8) | (*p >> 20);
    p++;
    part->target_rot_z = (s16)(*p & ANGLE_MASK);
    part++;
    if (--count == 0) goto L_unpack_done;
    {
        u32 v = *p++;
        part->target_rot_xy.w = ((v & SKEL_PACK12_BITS_12_23) << 4) | ((v >> 24) | ((*p & BIT_MASK_4) << 8));
        part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_4_15) >> 4);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = (v & SKEL_PACK12_BITS_16_27) | ((v >> 28) | ((*p & BYTE_MASK) << 4));
        part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_8_19) >> 8);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = ((v >> 4) & SKEL_PACK12_BITS_16_27) | (*p & ANGLE_MASK);
        part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_12_23) >> 12);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = ((v >> 8) & SKEL_PACK12_BITS_16_27) | ((*p & BIT_MASK_4) << 24) | ((*p & SKEL_PACK12_BITS_4_15) >> 4);
        part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_16_27) >> 16);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->target_rot_xy.w = ((v >> 12) & SKEL_PACK12_BITS_16_27) | ((*p & BYTE_MASK) << 20) | ((*p & SKEL_PACK12_BITS_8_19) >> 8);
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
            part0->rot_xy.w &= SKEL_ROT_XY_ANGLE_MASK;
            part0->rot_z &= ANGLE_MASK;
            x1 = part0->target_rot_xy.s.x;
            dx = (x1 - part0->rot_xy.s.x) + ANGLE_180;
            dy = (part0->target_rot_xy.s.y - part0->rot_xy.s.y) + ANGLE_180;
            dz = (part0->target_rot_z - part0->rot_z) + ANGLE_180;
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
            part0->rot_z = (part0->rot_z * weight + part0->target_rot_z * (FX_ONE - weight)) >> FX_SHIFT;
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
    obj = F5_PTR_GET(((SkelGameStateMasked *)g_game_state)->cur_actor_ptr, SkelMaskedActor);
    blend_flag = anim_state->hdr_b2;
    root_idx = anim_state->hdr_b3;
    mask = anim_state->hdr_flags;
    {
        s32 off = ((anim_hdr->info.bone_param >> 18) * (*entry & ANGLE_MASK));
        s16 scale;
        pw = (SkelPackedWord *)((u8 *)anim_hdr + anim_hdr->be_flg);
        bones = F5_PTR_GET(obj->parts, SkelMtxBone);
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
            bone->sub.target_xy.xy_packed = ((v & ANGLE_MASK) << 16) | ((v & SKEL_PACK12_BITS_12_23) >> 12);
            bone->sub.tz = pw[0].b.b0 | ((pw[1].h.lo & BIT_MASK_4) << 8);
        }
        if (root_idx == 0) {
            u32 v = pw[0].w;
            anim_state->ofs_x = ((v & ANGLE_MASK) << 16) | ((v & SKEL_PACK12_BITS_12_23) >> 12);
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
                bone->sub.target_xy.xy_packed = ((v & SKEL_PACK12_BITS_4_15) << 12) | ((v & SKEL_PACK12_BITS_16_27) >> 16);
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
                bone->sub.target_xy.xy_packed = ((v & SKEL_PACK12_BITS_8_19) << 8) | (v >> 20);
                bone->sub.tz = pw[1].h.lo & ANGLE_MASK;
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
                bone->sub.target_xy.xy_packed = ((v & SKEL_PACK12_BITS_12_23) << 4) | ((v >> 24) | ((pw[1].w & BIT_MASK_4) << 8));
                bone->sub.tz = (pw[1].w & SKEL_PACK12_BITS_4_15) >> 4;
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
                bone->sub.target_xy.xy_packed = (v & SKEL_PACK12_BITS_16_27) | ((v >> 28) | (pw[1].b.b3 << 4));
                bone->sub.tz = (pw[1].w & SKEL_PACK12_BITS_8_19) >> 8;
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
                bone->sub.target_xy.xy_packed = ((pw[0].w >> 4) & SKEL_PACK12_BITS_16_27) | (pw[1].w & ANGLE_MASK);
                bone->sub.tz = (pw[1].w & SKEL_PACK12_BITS_12_23) >> 12;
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
            bone->sub.target_xy.xy_packed = ((pw[-1].w >> 8) & SKEL_PACK12_BITS_16_27) | ((v & BIT_MASK_4) << 24) | ((v & SKEL_PACK12_BITS_4_15) >> 4);
            bone->sub.tz = (pw[0].w & SKEL_PACK12_BITS_16_27) >> 16;
        }
        mask >>= 1;
        bone++;
        if (--i == 0) {
            break;
        }

        pw++;
        if (mask & 1) {
            u32 v = pw[0].w;
            bone->sub.target_xy.xy_packed = ((pw[-1].w >> 12) & SKEL_PACK12_BITS_16_19) | ((v & BYTE_MASK) << 20) | ((v & SKEL_PACK12_BITS_8_19) >> 8);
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
        w2 = FX_ONE - w1;
        do {
            if (mask & 1) {
                s32 tx;
                u16 rz;
                u32 dx, dy, dz;
                bones->sub.rot_xy.xy_packed &= SKEL_ROT_XY_ANGLE_MASK;
                rz = bones->sub.rz & ANGLE_MASK;
                bones->sub.rz = rz;
                tx = bones->sub.target_xy.pair.tx;
                dx = (tx - bones->sub.rot_xy.pair.rx) + ANGLE_180;
                dy = (bones->sub.target_xy.pair.ty - bones->sub.rot_xy.pair.ry) + ANGLE_180;
                dz = (bones->sub.tz - rz) + ANGLE_180;
                if (dx >= SKEL_ANGLE_WRAP_THRESH_U) {
                    if (dx & S16_SIGN_BIT) {
                        bones->sub.target_xy.pair.tx = tx + ANGLE_360;
                    } else {
                        bones->sub.target_xy.pair.tx = tx - ANGLE_360;
                    }
                }
                if (dy >= SKEL_ANGLE_WRAP_THRESH_U) {
                    s32 ty = bones->sub.target_xy.pair.ty;
                    if (dy & S16_SIGN_BIT) {
                        bones->sub.target_xy.pair.ty = ty + ANGLE_360;
                    } else {
                        bones->sub.target_xy.pair.ty = ty - ANGLE_360;
                    }
                }
                if (dz >= SKEL_ANGLE_WRAP_THRESH_U) {
                    s32 tz = bones->sub.tz;
                    if (dz & S16_SIGN_BIT) {
                        bones->sub.tz = tz + ANGLE_360;
                    } else {
                        bones->sub.tz = tz - ANGLE_360;
                    }
                }
                bones->sub.rot_xy.pair.rx = (bones->sub.rot_xy.pair.rx * w1 + bones->sub.target_xy.pair.tx * w2) >> FX_SHIFT;
                bones->sub.rot_xy.pair.ry = (bones->sub.rot_xy.pair.ry * w1 + bones->sub.target_xy.pair.ty * w2) >> FX_SHIFT;
                bones->sub.rz = ((s16)bones->sub.rz * w1 + bones->sub.tz * w2) >> FX_SHIFT;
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

s32 skelanim_step_mtx_keyframe(SkelMtxStepActor *actor, SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 blend_param) {
    u32 val;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *ptr;

    ptr = seq_tbl + actor->move_no * 4;
    val = *(u32 *)ptr;
    cnt = val & HALFWORD_MASK;
    if ((blend_param & SKEL_BLEND_REVERSE_MASK_U) != 0) {
        base = seq_tbl + (val >> 16);
        idx = cnt - actor->move_cnt - 1;
    } else {
        val >>= SKEL_HALFWORD_SHIFT;
        idx = actor->move_cnt;
        base = seq_tbl + val;
    }
    idx <<= 2;
    ptr = base + idx;
    F5_PTR_SET(actor->keyframe_flg_ptr, void, ptr);
    return skelanim_unpack_blend_mtx(anim_hdr, seq_tbl, (u32 *)ptr, blend_param);
}

s32 skelanim_unpack_blend_mtx(SkelAnimTableHdr *anim_hdr, u8 *seq_tbl, u32 *frame_entry, u32 blend_param) {
    s32 mat1[8];
    s32 mat2[8];
    u8 pad_hi[SKEL_MTX_STACK_PAD_BYTES];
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

    actor = F5_PTR_GET(((SkelGameStateEuler *)g_game_state)->cur_actor_ptr, SkelEulerBlendActor);
    {
        u32 off = (anim_hdr->info.bone_param >> 18) * (*frame_entry & ANGLE_MASK);
        p = (u32 *)((u8 *)anim_hdr + anim_hdr->be_flg);
        part0 = (SkelMtxBlendBone *)F5_PTR_GET(actor->parts, void);
        p += off;
    }
    weight = ((s16 *)p)[0];
    max_frame = ((SkelSeqDirEntry *)seq_tbl)[actor->move_no].frame_count;
    weight *= actor->anim_mask_flg;
    part0->trans_x = ((s16 *)p)[1];
    part0->trans_y = weight >> FX_SHIFT;
    part0->trans_z = ((s16 *)p)[3];
    lerp_cnt = actor->blend_flg;
    count2 = anim_hdr->info.parts.bone_count;
    if (lerp_cnt != 0) {
        s32 x0;
        weight = (blend_param & HALFWORD_MASK) * lerp_cnt;
        x0 = part0->ofs_x;
        g_skelanim_blend_rot_tmp[0] = x0;
        g_skelanim_blend_rot_tmp[1] = part0->ofs_y;
        g_skelanim_blend_rot_tmp[2] = part0->ofs_z;
        inv_w = FX_ONE - weight;
        part0->trans_x = (part0->trans_x * inv_w + x0 * weight) >> FX_SHIFT;
        part0->trans_y = (part0->trans_y * inv_w + g_skelanim_blend_rot_tmp[1] * weight) >> FX_SHIFT;
        part0->trans_z = (part0->trans_z * inv_w + g_skelanim_blend_rot_tmp[2] * weight) >> FX_SHIFT;
    }
    p += 3;
    part0->ofs_x = (s16)part0->trans_x;
    part0->ofs_y = (s16)part0->trans_y;
    part0->ofs_z = (s16)part0->trans_z;

    part = part0;
    count = count2;
    while (
        part->target_rot_xy.w = ((*p & ANGLE_MASK) << 16) | ((*p & SKEL_PACK12_BITS_12_23) >> 12),
        b = *p >> 24,
        p++,
        part->target_rot_z = (s16)(b | ((*p & BIT_MASK_4) << 8)),
        part++,
        --count != 0
    ) {
        part->target_rot_xy.w = ((*p & SKEL_PACK12_BITS_4_15) << 12) | ((*p & SKEL_PACK12_BITS_16_27) >> 16);
        {
            u32 b = *p >> 28;
            p++;
            part->target_rot_z = (s16)(b | ((*p & BYTE_MASK) << 4));
        }
        part++;
        if (--count == 0) break;

        part->target_rot_xy.w = ((*p & SKEL_PACK12_BITS_8_19) << 8) | (*p >> 20);
        p++;
        part->target_rot_z = (s16)(*p & ANGLE_MASK);
        part++;
        if (--count == 0) break;

        {
            u32 v = *p++;
            part->target_rot_xy.w = ((v & SKEL_PACK12_BITS_12_23) << 4) | ((v >> 24) | ((*p & BIT_MASK_4) << 8));
            part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_4_15) >> 4);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = (v & SKEL_PACK12_BITS_16_27) | ((v >> 28) | ((*p & BYTE_MASK) << 4));
            part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_8_19) >> 8);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = ((v >> 4) & SKEL_PACK12_BITS_16_27) | (*p & ANGLE_MASK);
            part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_12_23) >> 12);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = ((v >> 8) & SKEL_PACK12_BITS_16_27) | ((*p & BIT_MASK_4) << 24) | ((*p & SKEL_PACK12_BITS_4_15) >> 4);
            part->target_rot_z = (s16)((*p & SKEL_PACK12_BITS_16_27) >> 16);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->target_rot_xy.w = ((v >> 12) & SKEL_PACK12_BITS_16_27) | ((*p & BYTE_MASK) << 20) | ((*p & SKEL_PACK12_BITS_8_19) >> 8);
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
            skelanim_lerp_rot_matrix(mat1, mat2, &part0->local_mtx, ANGLE_MASK - weight);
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
    cnt = v & HALFWORD_MASK;
    base = seq_tbl + (v >> 16);
    old = actor->move_cnt;
    ent = base + old * 4;
    F5_PTR_SET(actor->keyframe_flg_ptr, void, ent);
    if (++actor->move_cnt >= cnt) {
        actor->move_cnt = 0;
        return 1;
    }
    return 0;
}
