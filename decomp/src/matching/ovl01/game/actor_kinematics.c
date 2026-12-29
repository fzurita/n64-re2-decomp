/* Merged Pure-C TU: ovl01/game/ovl01_mod_043 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad1[0x32];
    u16 rot_y;
    u8 pad2[0x178];
    s32 spd_vec[3];
} KinVelXzActor;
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
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    u16 ry;
    u16 rz;
    u8 pad6A[0x176];
    SVECTOR spd_x;
} KinVelYzActor;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    u16 rot_y;
    u16 rot_z;
    u8 pad6A[6];
    s32 root_mtx_ptr;
    u8 pad74[0x16C];
    u8 spd_x[0x10];
} KinSurfaceVelActor;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x32];
    u16 rot_y;
} KinTurnXzActor;
typedef struct {
    u8 pad[0x66];
    u16 rot_y;
} KinTurnYawActor;
typedef struct {
    u8 pad[0x14];
    s32 x;
    s32 y;
    s32 z;
} KinDistOrigin;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} KinDistTarget;
typedef struct {
    s32 field_a;
    s16 field_c;
} KinDistOffset;
typedef struct {
    u8 pad[0x18268];
    s32 pad_trigger_flg;
} KinGameStateStruggle;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
} KinGrappleSvec;
typedef struct {
    u8 pad0[0x2A];
    u16 pos_x_lo;
    u8 pad2C[2];
    u16 pos_y_lo;
    u8 pad30[2];
    u16 pos_z_lo;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x198];
    u16 grapple_ofs_x;
    u16 grapple_ofs_y;
    u16 grapple_ofs_z;
} KinGrappleSyncActor;
typedef struct {
    u8 pad0[0x18288];
    KinGrappleSyncActor *cur_actor_ptr;
} KinGameStateGrapple;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} KinGrappleOfsSvec;
typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    s16 ry;
    u8 pad68[0x198];
    s16 ox;
    s16 oy;
    s16 oz;
} KinGrappleOfsActor;
typedef struct { u16 hdr_a; u16 hdr_b; u16 hdr_c; } KinRootSampleOut;
typedef struct { u16 hdr_a; u16 hdr_b; u16 hdr_c; } KinRootSampleIn;
typedef struct { u8 pad0[4]; u16 hdr_c; u8 pad6[2]; u16 hdr_e; u16 hdr_f; } KinRootSampleFrame;
typedef struct { u8 pad0[0x1E8]; u8 move_no; u8 move_cnt; } KinRootSamplePlayer;
typedef struct { u8 pad0[0x18288]; KinRootSamplePlayer *cur_actor_ptr; } KinGameStateRootSample;
typedef struct {
    u8 pad0[0x1E0];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    u8 move_no;
    u8 move_cnt;
    u8 pad1EA[0xBE];
    union {
        s32 xy_word;
        struct {
            s16 x;
            s16 y;
        } xy;
    } root_prev;
    s16 root_prev_z;
} KinRootDeltaActor;
typedef struct {
    u32 off : 16;
    u32 cnt : 16;
} KinRootDeltaHdr;
typedef struct {
    u16 hdr_a;
    u16 hdr_b;
    u16 hdr_c;
    u16 hdr_d;
    u16 hdr_e;
    u16 hdr_f;
} KinRootDeltaFrame;
typedef struct {
    u8 pad[0x18270];
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } rng_seed;
} KinGameStateRand;
typedef struct {
    u8 pad0[8];
    MATRIX mat;
    u8 pad28[0x24];
    s32 world_tx;
    s32 world_ty;
    s32 world_tz;
    u8 pad58[0x120];
} KinFootIkPart;
typedef struct {
    u8 pad0[0x14];
    MATRIX world_mtx;
    u8 pad34[0x30];
    s16 rot_x[3];
    u8 pad6A[0x176];
    s16 spd_x;
    u8 pad1E2[0x52];
    KinFootIkPart *parts_ptr;
} KinFootIkActor;
typedef struct {
    u32 hdr_a;
    u32 hdr_c;
    u32 hdr_e;
    u32 hdr_g;
    u32 slot_param;
    u8 *world_mtx;
    u8 *tex_or_mtx;
} ShadowTexHeader;
typedef struct {
    u8 pad0[0xE];
    u8 slot_flg;
    u8 padF[9];
    u32 tex_or_mtx;
    u8 pad1C[0x24];
    u8 mtx_buf[0x28];
} ShadowSlotEntry;
typedef struct {
    s16 ob[3];
    s16 flag;
    s16 tc[2];
    u8 cn[4];
} ShadowInitVtx;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} ShadowPosSvec;
typedef struct {
    s32 hdr_a;
    s16 hdr_c;
    s16 hdr_d;
} ShadowLocalOfs;
typedef struct {
    u16 hdr_a;
    u16 hdr_b;
    u16 hdr_c;
    u16 hdr_d;
    u16 hdr_e;
    u16 hdr_f;
} ShadowAnchorBone;
typedef struct {
    s16 hdr_a;
    u16 hdr_b;
    u8 pad4[4];
    s16 hdr_e;
    s16 hdr_f;
    s16 hdr_g;
    u8 slot_flg;
    u8 padF;
    s16 slot_param;
    u16 pad12;
    ShadowAnchorBone *world_mtx;
} ShadowUpdateSlot;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x18204];
    Gfx *gdl;
    u8 pad18208[0x88];
    s32 room_light_ptr;
    u8 pad18294[0x17A8];
    s32 sys_flg_0;
    u8 pad19A40[0x40];
    s32 shadow_render_flg;
} ShadowGameState;
typedef struct {
    u32 field_a;
    u32 w;
    s32 h;
    u32 param_c;
    u32 slot_param;
    u32 img;
} ShadowTexDesc;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Vec4i;
typedef struct {
    s32 m[5];
    Vec4i t;
} ShadowMtxSlot;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 tc0;
    s16 tc1;
    u32 col;
} ShadowQuadVtx;
typedef struct {
    s32 field_a;
    u16 w;
    u16 h;
    s16 x;
    s16 y;
    s16 z;
    u8 flags;
    u8 pad0F;
    s16 ry;
    u8 pad12[6];
    u8 r;
    u8 g;
    u8 b;
    u8 mode;
    u8 pad1C[0x4C];
} ShadowRenderSlot;
typedef struct {
    u8 pad0[8];
    u16 hdr_e;
    u16 hdr_f;
    u8 padC[4];
} TexScrollVtx;
typedef struct {
    u8 pad0[8];
    s32 hdr_e;
} TexScrollMat;
typedef struct {
    TexScrollVtx *hdr_a;
    s32 hdr_c;
    TexScrollMat *hdr_e;
    s16 hdr_g;
    s16 slot_flg;
} TexScrollPart;
typedef struct {
    s32 hdr_a;
    TexScrollPart *hdr_c;
} TexScrollModel;
typedef struct {
    u8 pad0[0xC8];
    TexScrollModel *model_ptr;
} TexScrollActor;
typedef struct {
    s16 vx, vy, vz, pad;
} IkHeadSvec;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u8 pad00[0x08];
    u8 local_mtx[0x44];
    union {
        VECTOR v;
        struct {
            s32 vx, vy, vz;
            IkHeadSvec rot;
        } s;
    } u4C;
    u8 pad60[0xD0];
    s16 ik_rot_x;
    s16 ik_rot_y;
    s16 ik_rot_z;
    s16 ik_vel_x;
    s16 ik_vel_y;
    s16 ik_vel_z;
    u8 ik_state;
    u8 ik_sub_state;
    u8 pad13E[0x3A];
} IkHeadLookPart;
typedef struct IkHeadLookActor {
    u8 pad00[0x20C];
    s16 look_ofs_x;
    s16 look_ofs_y;
    s16 look_ofs_z;
    u8 pad212[0x22];
    IkHeadLookPart *parts_ptr;
    u8 pad238[0x1C];
    struct IkHeadLookActor *look_target_actor;
    u8 pad258[4];
    u8 ik_flags;
    u8 ik_target_idx;
} IkHeadLookActor;
typedef struct {
    u8 pad00[0x19D38];
    IkHeadLookActor *enemy_work_ptrs[32];
} IkGameStateHeadLook;
typedef struct {
    s16 x, y, z, pad;
} SVEC;
typedef struct {
    s32 w[4];
} IkYawVec4;
typedef struct {
    u8 pad00[0x08];
    u8 local_mtx[0x44];
    s32 world_tx[4];
    u8 pad5C[0xD4];
    u16 ik_rot_x;
    u8 pad132[2];
    u16 ik_rot_z;
    u8 pad136[2];
    u16 ik_vel_y;
    u8 pad13A[2];
    u8 ik_state;
    u8 pad13D[0x3B];
} IkHeadYawPart;
typedef struct IkHeadYawActor IkHeadYawActor;
struct IkHeadYawActor {
    u8 pad00[0x234];
    IkHeadYawPart *parts_ptr;
    u8 pad238[0x18];
    IkHeadYawActor *target_actor;
    u8 pad254[8];
    u8 ik_flags;
    u8 ik_target_idx;
};
typedef struct {
    u8 pad00[0x4C];
    s32 world_tx[4];
    u8 pad5C[0xD4];
    u16 ik_rot_x;
    u8 pad132[2];
    u16 ik_rot_z;
    u8 pad136[2];
    u16 ik_vel_y;
    u8 pad13A[2];
    u8 ik_state;
    u8 pad13D[0x3B];
} IkHeadOfsPart;
typedef struct IkHeadOfsActor IkHeadOfsActor;
struct IkHeadOfsActor {
    u8 pad00[0x234];
    IkHeadOfsPart *parts_ptr;
    u8 pad238[0x18];
    IkHeadOfsActor *target_actor;
    u8 pad254[8];
    u8 ik_flags;
    u8 ik_target_idx;
};
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} IkPonytailVec3;
typedef struct {
    u8 pad0[8];
    s32 local_mtx[8];
    u8 pad1[0x32];
    u16 rot_y_5a;
    u16 rot_z_5c;
    u8 pad2[0x11A];
} IkPonytailPart;
typedef struct {
    u8 pad0[0x14];
    s32 world_mtx[8];
    u8 pad1[0x30];
    s16 rot_x;
    u16 rot_y;
    u8 pad2[0x1CC];
    IkPonytailPart *parts_ptr;
} IkPonytailActor;
typedef struct {
    s32 pad0[8];
    s32 mat[8];
    s32 pad1[16];
} IkPonytailMtxBuf;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} IkHairChainVec3;
typedef struct {
    u8 pad0[0x1C];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    u8 pad28[0x10];
    MATRIX mat;
    SVECTOR rot;
    u8 pad60[0x118];
} IkHairChainPart;
typedef struct {
    u8 pad0[0x234];
    IkHairChainPart *parts;
} IkHairChainActor;
typedef struct {
    u16 field_a;
    u16 field_b;
    s16 field_c;
    s16 field_d;
    s16 local_mtx;
    s16 param_a;
    s16 param_c;
} IkHairChainParam;
typedef struct {
    u8 pad0[8];
    s32 local_mtx[8];
    u8 pad1[0x10];
    s32 world_mtx_38[8];
    u16 pad2;
    u16 rot_y_5a;
    u16 rot_z_5c;
    u8 pad3[0xD2];
    u16 ik_rot_x;
    u8 pad4[0x46];
} IkHairAllPart;
typedef struct {
    s32 field_a;
    u8 pad0[0x10];
    s32 world_mtx[8];
    u8 pad1[0x30];
    s16 rot_x;
    u16 rot_y;
    u8 pad2[0x1CC];
    IkHairAllPart *parts_ptr;
    u8 pad3[0x24];
    u8 ik_flags;
} IkHairAllActor;
typedef struct {
    s32 pad0[8];
    s32 mat[8];
    s32 pad1[16];
} IkHairAllMtxBuf;
typedef struct {
    u8 pad0[0x8];
    u8 hdr_e[0x30];
    u8 world_mtx_38[0x22];
    u16 rot_y_5a;
    u16 rot_z_5c;
    u8 pad5E[0x15AA];
    u8 coat_tail_ref[4];
} IkCoatTailPart;
typedef struct {
    u32 flags;
    u8 pad4[0x10];
    u8 world_mtx[0x50];
    u16 rot_x;
    u16 rot_y;
    u8 pad68[0x1CC];
    IkCoatTailPart *parts_ptr;
} IkCoatTailActor;
typedef struct {
    union {
        s32 xy;
        struct {
            s16 x;
            s16 y;
        } s;
    } u;
    s16 z;
    s16 pad;
} IkPendulumSvec;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} IkPendulumVec;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 tx;
    s32 ty;
    s32 tz;
} IkPendulumMtx;
typedef struct {
    u8 pad0[0x1E];
    u16 prev_tx;
    u8 pad20[2];
    u16 prev_ty;
    u8 pad24[2];
    u16 prev_tz;
    u8 pad28[0x10];
    IkPendulumMtx mat;
    IkPendulumSvec rot;
    u8 pad60[0xD0];
    u16 ik_rot_x;
    u16 ik_rot_y;
} IkPendulumBone;
typedef struct {
    u8 pad0[0x19CB4];
    u8 *pendulum_cfg_ptr;
} IkGameStatePendulum;
typedef struct {
    u8 pad0[0x60];
    s32 room_anim_ptr;
} EvtAnimStageInfo;
typedef struct {
    u8 pad0[0x1827C];
    EvtAnimStageInfo *stage_info;
    u8 pad1[4];
    s32 event_anim_buf;
    u8 pad2[0x17D4];
    s32 game_status_flg;
    u8 pad3[0x7B98];
    s16 room_id;
    s16 stage_id;
} EvtAnimGameStateLoad;
typedef struct {
    u32 flags;
    u8 pad4[0x228];
    void *wpn_anim_tbl;
    void *wpn_anim_data;
} EntObj;
typedef struct {
    u8 pad0[0x60];
    u8 *room_anim_ptr;
} RoomObj;
typedef struct {
    u8 pad0[0x1827C];
    RoomObj *stage_info;
    u8 pad18280[0x17DC];
    u32 game_status_flg;
    u8 pad19A60[0x24C];
    void *evt_anim_tbl;
    void *evt_anim_data;
    u8 pad19CB4[0x84];
    EntObj *enemy_work_ptrs[32];
} EvtAnimGameStateBind;
typedef struct {
    s32 a;
    s32 b;
} Pair8;
typedef struct {
    u8 pad0[0x26A];
    u8 defeated_bit_idx;
} DefeatedFlagActor;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    u8 pad1[0x215F8 - 0x19A60];
    s16 room_id;
} DefeatedFlagGameState;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} SkinCamMtx;
typedef struct {
    u8 pad0[0x24];
    u8 *trans_z;
} SkinStageInfo;
typedef struct {
    u8 pad0[0x1827C];
    SkinStageInfo *stage_info;
    u8 pad18280[0x17C1];
    u8 mirror_room_flg;
    u8 pad19A42[0x1A];
    u32 game_status_flg;
    u8 pad19A60[0x7B9C];
    s16 cur_cam_idx;
} SkinGameStateMirror;
typedef struct {
    u8 pad0[0x28];
    u8 pos_x[0x20C];
    void *parts_ptr;
    u8 pad238[8];
    void *skin_buf_ptr;
} SkinMirrorActor;
typedef struct {
    s16 x, y, z, pad;
} SkinVec16;
typedef struct {
    s16 field_a;
    s16 field_b;
    s16 field_c;
    u8 pad06[6];
    s8 param_c;
    s8 nrm_y;
    s8 nrm_z;
    s8 nrm_pad;
} SkinSrcVtx;
typedef struct {
    SkinSrcVtx *verts;
    s32 field_c;
    s32 local_mtx;
    s32 param_c;
} SkinSrcPart;
typedef struct {
    u32 count;
    SkinSrcPart *parts;
    s32 local_mtx;
    s32 *morph;
} SkinSrcModel;
typedef struct {
    u8 pad0[0xC8];
    SkinSrcModel *model;
} SkinAllocActor;
typedef struct {
    u16 field_a;
    u16 count;
    SkinVec16 *field_c;
    SkinVec16 *local_mtx;
    SkinVec16 *param_c;
    SkinVec16 *slot_param;
    SkinVec16 world_mtx;
    SkinVec16 *trans_x;
    SkinVec16 *trans_y;
    SkinVec16 *trans_z;
    s32 pos_x;
    SkinVec16 pos_y;
    u16 *blend_idx_tbl;
} SkinJointBlendBuf;
typedef struct {
    s16 field_a;
    s16 field_b;
} SkinGroupPair;
typedef struct {
    u8 hdr_a;
    u8 buf_b1;
    u16 hdr_b;
    u8 pad4[8];
    u8 *hdr_g;
    u8 *slot_param;
    u8 pad14[0x10];
    u8 *trans_z;
    u8 pad28[0xC];
    void *blend_idx_tbl;
} SkinBlendBufArg;
typedef struct {
    u32 count;
    u32 *ptrs;
    u32 model_flags;
    u32 *hdr;
} ModelInfo;
typedef struct {
    u8 pad0[0xC8];
    ModelInfo *info;
} SkinBlendModelActor;
typedef struct {
    u8 pad0[0x234];
    u8 *parts;
} SkinBlendPartsActor;
typedef struct {
    u8 pad0[0x16];
    s16 tx;
    u8 pad18[2];
    s16 ty;
    u8 pad1C[2];
    s16 tz;
} SkinBoneTransMtx;
typedef struct {
    u16 count;
    s16 off;
} VtxGrp;
typedef struct {
    u16 grp_idx;
    u16 weight;
} BlendEntry;
typedef struct {
    s16 x, y, z, pad;
} SVec3;
typedef struct {
    s16 x, y, z;
    u8 pad6[6];
    s8 nx, ny, nz, padF;
} VtxOut;
typedef struct {
    u32 field_a;
    u8 pad0[0x28 - 4];
    u8 pos_x;
    u8 pad1[0x78 - 0x29];
    u8 actor_work_buf;
    u8 pad2[0x234 - 0x79];
    u8 *parts_ptr;
} SkinRootDlActor;
typedef struct {
    u8 pad0[0x18290];
    s32 room_light_ptr;
} SkinRootDlGameState;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} SkinScaledMtx;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} SkinScaledVec;
typedef struct {
    u8 pad0[0x18290];
    s32 room_light_ptr;
} SkinScaledGameState;
typedef struct {
    u8 pad0[0x4C];
    s32 world_tx;
} SkinScaledRootPart;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s32 pos_x;            /* 0x028 */
    u8 pad2C[0x4C];
    s32 actor_work_buf;            /* 0x078 */
    u8 pad7C[0x1B8];
    SkinScaledRootPart *parts_ptr;       /* 0x234 */
} SkinScaledActor;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x34];
    SkinScaledMtx mat;         /* 0x038 */
    u8 pad58[0x78];
    s32 light_mtx_buf;            /* 0x0D0 */
    u8 padD4[0x50];
    s16 scale_x;           /* 0x124 */
    s16 scale_y;           /* 0x126 */
    s16 scale_z;           /* 0x128 */
} SkinScaledBone;

extern s32 g_pad_stick_dir_pressed;
extern s32 k_tag_e64;
extern ShadowSlotEntry g_shadow_slot_pool[50];
extern ShadowTexHeader g_shadow_tex_buf;
extern s32 g_shadow_rot_x;
extern s32 g_shadow_rot_y;
extern s32 g_shadow_rot_z;
extern u8 g_shadow_mtx_pool[50][0x40];
extern IkHairChainParam *k_ik_hair_chain_tables[];
extern IkPendulumMtx g_player_world_mtx;
extern u16 **k_actor_room_event_anim_scen_a;
extern u16 **k_actor_room_event_anim_scen_b;
extern s32 g_enemy_defeated_flags_a;
extern s32 g_enemy_defeated_flags_b;
extern s32 k_skin_joint_pelvis_torso;
extern s32 k_skin_joint_torso_r_arm;
extern s32 k_skin_joint_torso_l_arm;
extern s32 k_skin_joint_pelvis_r_leg;
extern s32 k_skin_joint_pelvis_l_leg;
extern s32 k_skin_joint_r_elbow;
extern SkinCamMtx g_cam_view_mtx;
extern SkinCamMtx g_cam_mirror_view_mtx;
extern s32 k_skin_joint_mirror_torso;

extern s32 gte_ratan(s32);
extern s32 sndmgr_queue_actor_sfx();
extern void rom_archive_load_entry(s32, void *, s32, void *);
extern void camutil_byte_copy(void *, void *, s32);
extern void gte_rot_matrix_x(s32, ShadowMtxSlot *);
extern Gfx *gfx_cam_emit_setup_dl(Gfx *);
extern f32 fmath_atan2f(f32, f32);
extern s32 gte_rsin(s32);
extern void mirror_calc_rel_matrix(void *, IkPendulumMtx *, IkPendulumMtx *);
extern s32 rom_load_paired_bundle(u16, s32);
extern void bitflag_set(void *, u32);
extern void mirror_clone_actor_parts(SkinMirrorActor *);
extern u8 mirror_is_point_visible(void *, u32, void *);
extern void camutil_noop_d(void *);
extern void gte_mtx_scale(SkinScaledMtx *, SkinScaledVec *);
extern void gte_mtx_transpose(SkinScaledMtx *, SkinScaledMtx *);
void actor_sample_player_root_pos(KinRootSampleOut *arg0, s32 arg1, KinRootSampleIn *arg2, u32 *arg3);
void ik_calc_aim_yaw_pitch(void *a0, void *a1, void *a2, s16 arg3);
void ik_step_pendulum_spring(IkPendulumBone *arg0, IkPendulumMtx *arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, s16 arg10, s16 arg11, s16 arg12);
s16 ik_atan2_pitch(s16 arg0, s16 arg1);
s16 ik_atan2_roll(s16 arg0, s16 arg1);
SkinVec16 *skin_alloc_joint_blend_bufs(s32 arg0, SkinAllocActor *arg1, SkinJointBlendBuf *arg2, SkinVec16 *arg3);
void skin_blend_joint_vertices(SkinBlendPartsActor *arg0, SkinBlendModelActor *arg1, SkinBlendBufArg *arg2);
void skin_submit_root_part_dl(SkinRootDlActor *arg0);
void skin_submit_scaled_part_dl(SkinScaledActor *arg0, SkinScaledBone *arg1);

s32 actor_point_in_xz_rect(void *arg0, void *arg1) {
    if (((u32) (*(s16 *)((s8 *)(arg1) + (4))) < (u32) ((*(s32 *)(arg0)) - (*(s16 *)(arg1)))) || ((u32) (*(s16 *)((s8 *)(arg1) + (6))) < (u32) ((*(s32 *)((s8 *)(arg0) + (8))) - (*(s16 *)((s8 *)(arg1) + (2)))))) {
        return 0;
    }
    return 1;
}

void actor_apply_local_vel_xz(KinVelXzActor *arg0, s32 arg1) {
    extern void gte_rot_matrix_yxz(s16 *, s32 *);
    extern void gte_apply_matrix_sv_asm(s32 *, s32 *, s16 *);

    s16 sp10[4];
    s32 sp18[8];

    sp10[0] = 0;
    sp10[1] = arg0->rot_y + arg1;
    sp10[2] = 0;
    gte_rot_matrix_yxz(sp10, sp18);
    gte_apply_matrix_sv_asm(sp18, arg0->spd_vec, sp10);
    arg0->x += sp10[0];
    arg0->z += sp10[2];
}

void actor_apply_local_vel_yz(KinVelYzActor *arg0, s32 arg1, s32 arg2) {
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    SVECTOR rot;
    MATRIX mat;

    rot.vx = 0;
    rot.vy = arg0->ry + arg1;
    rot.vz = arg0->rz + arg2;
    gte_rot_matrix_yxz(&rot, &mat);
    gte_apply_matrix_sv_asm(&mat, &arg0->spd_x, &rot);
    arg0->x += rot.vx;
    arg0->y += rot.vy;
    arg0->z += rot.vz;
}

void actor_apply_surface_vel(KinSurfaceVelActor *arg0, s32 arg1, s32 arg2) {
    extern void gte_comp_matrix_asm(s32, Mat32 *, Mat32 *);

    extern void gte_rot_matrix_yxz(SVec *, Mat32 *);
    extern void gte_apply_matrix_sv_asm(Mat32 *, void *, SVec *);

    SVec v;
    Mat32 m1;
    Mat32 m2;
    v.x = 0;
    v.y = arg0->rot_y + arg1;
    v.z = arg0->rot_z + arg2;
    gte_rot_matrix_yxz(&v, &m1);
    gte_comp_matrix_asm(arg0->root_mtx_ptr, &m1, &m2);
    gte_apply_matrix_sv_asm(&m2, arg0->spd_x, &v);
    arg0->x += v.x;
    arg0->y += v.y;
    arg0->z += v.z;
}

s32 actor_atan2_xz(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s32 temp_v1;
    s32 temp_a0;
    s32 temp_s0;
    s32 var_v0;

    var_v0 = 0x400;
    temp_s0 = arg2 - arg0;
    temp_a0 = arg3 - arg1;
    if (temp_a0 > 0) {
        var_v0 = 0xC00;
    }
    if (temp_s0 != 0) {
        temp_v1 = (s16)gte_ratan((s32)(temp_a0 << 0xC) / temp_s0);
        var_v0 = ((temp_s0 < 0 ? 0x800 : 0x1000) - temp_v1) & 0xFFF;
    }
    return var_v0;
}

void actor_turn_toward_xz(KinTurnXzActor *arg0, s16 arg1, s16 arg2, s32 arg3) {
    u16 step;
    s32 tgt;
    u16 cur;
    s32 diff;

    step = arg3;
    tgt = actor_atan2_xz(arg0->pos_x_lo, arg0->pos_z_lo, arg1, arg2);
    arg3 <<= 16;
    arg3 >>= 16;
    if (arg3 & 0x8000) {
        step = -arg3;
        tgt = (tgt + 0x800) & 0xFFF;
    }
    cur = arg0->rot_y;
    diff = (u16)(step + (u16)(tgt - cur)) & 0xFFF;
    if (diff < ((s32)((s16)step) * 2)) {
        arg0->rot_y = tgt;
    } else {
        u16 nv = cur - step;
        arg0->rot_y = nv;
        if ((u32)diff < 0x801U) {
            arg0->rot_y = (u16)(nv + (u16)(step << 1));
        }
    }
}

s32 actor_calc_turn_step_xz(void *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s32 temp_v1;
    s32 a3;

    temp_v1 = (arg3 + (actor_atan2_xz((s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32))), (s32) arg1, (s32) arg2) - (*(u16 *)((s8 *)(arg0) + (0x66))))) & 0xFFF;
    a3 = (s16) arg3;
    if (temp_v1 < (a3 * 2)) {
        return 0;
    }
    if ((u32) temp_v1 < 0x801U) {
        return a3;
    }
    return -a3;
}

void actor_turn_toward_yaw(KinTurnYawActor *arg0, s32 arg1, s32 arg2) {
    s32 spd = (s32)((u32)arg2 | (((u32)arg2 << 1) & 1U));
    s32 target = (s32)((u32)arg1 | (((u32)arg1 << 1) & 1U));
    u16 cur;
    s32 diff;

    arg2 <<= 16;
    arg2 >>= 16;
    if (arg2 & 0x8000) {
        spd = -arg2;
        target = (arg1 + 0x800) & 0xFFF;
    }
    cur = arg0->rot_y;
    diff = (spd + (target - cur)) & 0xFFF;
    if (diff < ((s16)spd * 2)) {
        arg0->rot_y = target;
        return;
    }
    arg0->rot_y = cur - spd;
    if ((u32)diff < 0x801U) {
        arg0->rot_y = (cur - spd) + (spd * 2);
    }
}

s32 actor_calc_turn_step_yaw(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;

    temp_a1 = (arg2 + (arg1 - (*(u16 *)((s8 *)(arg0) + (0x66))))) & 0xFFF;
    if (temp_a1 < ((s16) arg2 * 2)) {
        return 0;
    }
    if ((u32) temp_a1 < 0x801U) {
        return (s16) arg2;
    }
    return (s32) -(s16) arg2;
}

s32 actor_is_outside_yaw_cone(void *arg0, void *arg1, s16 arg2, s16 arg3) {
    return (u32) ((((s16)actor_atan2_xz((*(s16 *)((s8 *)(arg0) + (2))), (*(s16 *)((s8 *)(arg0) + (0xA))), (*(s16 *)((s8 *)(arg1) + (2))), (*(s16 *)((s8 *)(arg1) + (0xA)))) - arg2) + arg3) & 0xFFF) >= (u32) (arg3 * 2);
}

s32 actor_within_xz_dist(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 gte_sqrt_u32();

    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = (*(s32 *)(arg0)) - (*(s32 *)(arg1));
    temp_v0_2 = (*(s32 *)((s8 *)(arg0) + (8))) - (*(s32 *)((s8 *)(arg1) + (8)));
    return gte_sqrt_u32((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) < (u32) arg2;
}

s32 actor_offset_within_xz_dist(KinDistOrigin *arg0, KinDistTarget *arg1, u32 arg2, KinDistOffset *arg3) {
    extern void gte_apply_matrix_asm(KinDistOrigin *, KinDistOffset *, KinDistTarget *);

    extern u32 gte_sqrt_u32(s32);

    KinDistOffset off;
    KinDistTarget pos;
    s32 dx;
    s32 dz;

    if (arg3 == NULL) {
        off.field_a = 0;
        off.field_c = 0;
    } else {
        s32 t0 = arg3->field_a;
        u16 t1 = arg3->field_c;
        off.field_a = t0;
        off.field_c = t1;
    }
    gte_apply_matrix_asm(arg0, &off, &pos);
    pos.x += arg0->x;
    pos.y += arg0->y;
    pos.z += arg0->z;
    dx = pos.x - arg1->x;
    dz = pos.z - arg1->z;
    return gte_sqrt_u32(dx * dx + dz * dz) < arg2;
}

s32 actor_same_facing_hemi(void *arg0, void *arg1) {
    return ((((*(s16 *)((s8 *)(arg1) + (0x66))) - (*(s16 *)((s8 *)(arg0) + (0x66)))) + 0x400) & 0xFFF) < 0x800;
}

s32 actor_is_target_in_front(void *arg0, void *arg1) {
    return ((((*(s16 *)((s8 *)(arg1) + (0x66))) - (s16)actor_atan2_xz((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), (*(s16 *)((s8 *)(arg1) + (0x2A))), (*(s16 *)((s8 *)(arg1) + (0x32))))) + 0x400) & 0xFFF) < 0x800;
}

s32 actor_check_struggle_input(void) {
    extern KinGameStateStruggle g_game_state;

    if ((g_game_state.pad_trigger_flg & 0x34F) || (g_pad_stick_dir_pressed & 0xF000)) {
        return 1;
    }
    return 0;
}

void actor_sync_grapple_origin(KinGrappleSyncActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void gte_rot_matrix_y(s32, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, KinGrappleSvec *, KinGrappleSvec *);
    extern KinGameStateGrapple g_game_state;
    extern MATRIX k_gte_identity_mtx;

    MATRIX mat;
    KinGrappleSvec sv;
    KinGrappleSyncActor *p = g_game_state.cur_actor_ptr;

    actor_sample_player_root_pos(&sv, arg3, arg1, arg2);
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(p->rot_y, &mat);
    gte_apply_matrix_sv_asm(&mat, &sv, &sv);
    p->grapple_ofs_x = p->pos_x_lo - sv.vx;
    p->grapple_ofs_y = p->pos_y_lo - sv.vy;
    p->grapple_ofs_z = p->pos_z_lo - sv.vz;
    arg0->grapple_ofs_x = p->grapple_ofs_x;
    arg0->grapple_ofs_y = p->grapple_ofs_y;
    arg0->grapple_ofs_z = p->grapple_ofs_z;
}

void actor_apply_grapple_offset(KinGrappleOfsActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void gte_rot_matrix_y(s32, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, KinGrappleOfsSvec *, KinGrappleOfsSvec *);
    extern MATRIX k_gte_identity_mtx;

    MATRIX mat;
    KinGrappleOfsSvec vec;

    actor_sample_player_root_pos(&vec, arg3, arg1, arg2);
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(arg0->ry, &mat);
    gte_apply_matrix_sv_asm(&mat, &vec, &vec);
    arg0->x = arg0->ox + vec.vx;
    arg0->y = arg0->oy + vec.vy;
    arg0->z = arg0->oz + vec.vz;
}

void actor_sample_player_root_pos(KinRootSampleOut *arg0, s32 arg1, KinRootSampleIn *arg2, u32 *arg3) {
    extern KinGameStateRootSample g_game_state;

    u32 *p;
    u32 entry;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *fr_base;
    u16 hdr_c;
    u32 off;
    p = &arg3[g_game_state.cur_actor_ptr->move_no];
    entry = *p;
    cnt = entry & 0xFFFF;
    if (arg1 != 0) {
        off = entry >> 16;
        idx = cnt - g_game_state.cur_actor_ptr->move_cnt - 1;
        base = (u8 *)arg3 + off;
    } else {
        off = entry >> 16;
        idx = g_game_state.cur_actor_ptr->move_cnt;
        base = (u8 *)arg3 + off;
    }
    p = (u32 *)(base + idx * 4);
    fr_base = (u8 *)arg2 + arg2->hdr_a;
    hdr_c = arg2->hdr_c;
    if (*p & 0x8000) {
        do {
            p++;
        } while (*p & 0x8000);
    }
    fr_base += (hdr_c >> 2) * (*p & 0xFFF) * 4;
    arg0->hdr_a = ((KinRootSampleFrame *)fr_base)->hdr_c;
    arg0->hdr_b = ((KinRootSampleFrame *)fr_base)->hdr_f;
    arg0->hdr_c = ((KinRootSampleFrame *)fr_base)->hdr_e;
    if (((u32)arg0 << 1) & 1U) {
        do { do { do { arg0->hdr_a = *(u16 *)((u8 *)arg3 + (u32)arg0); } while (0); } while (0); } while (0);
    }
}

void actor_extract_anim_root_delta(KinRootDeltaActor *arg0, u8 *arg1, u8 *arg2, s32 arg3) {
    u32 off0 = arg0->move_no * 4;
    KinRootDeltaHdr hdr = *(KinRootDeltaHdr *)(arg2 + off0);
    u8 *base;
    u32 cnt;
    u32 off;
    u32 idx;
    u32 stride;
    u32 mul;
    KinRootDeltaFrame *frame;
    u32 x, z;
    u16 y;
    s16 vx, vz;
    s16 old0, old1, old2;

    cnt = hdr.cnt;
    if (arg3 != 0) {
        off = hdr.off;
        idx = cnt - arg0->move_cnt - 1;
        base = arg2 + off;
    } else {
        off = hdr.off;
        idx = arg0->move_cnt;
        base = arg2 + off;
    }
    stride = *(u32 *)(arg1 + 4) >> 18;
    {
        u32 off1 = idx * 4;
        mul = stride * (*(u32 *)(base + off1) & 0xFFF);
        frame = (KinRootDeltaFrame *)(arg1 + *(u16 *)arg1);
        frame = (KinRootDeltaFrame *)((u8 *)frame + mul * 4);
    }
    x = frame->hdr_c;
    z = frame->hdr_e;
    y = frame->hdr_f;
    vx = x;
    vz = z;
    if (arg0->move_cnt == 0) {
        arg0->root_prev.xy_word = 0;
        arg0->root_prev_z = 0;
        if (arg3 != 0) {
            u32 off2;
            arg0->root_prev.xy.x = x;
            arg0->root_prev.xy.y = y;
            arg0->root_prev_z = z;
            off2 = arg0->move_no * 4;
            mul = stride * (*(u32 *)(arg2 + ((KinRootDeltaHdr *)(arg2 + off2))->off) & 0xFFF);
            frame = (KinRootDeltaFrame *)(arg1 + *(u16 *)arg1);
            frame = (KinRootDeltaFrame *)((u8 *)frame + mul * 4);
            arg0->root_prev.xy.x += frame->hdr_c;
            arg0->root_prev.xy.y += frame->hdr_f;
            arg0->root_prev_z += frame->hdr_e;
        }
    }
    old0 = arg0->root_prev.xy.x;
    old1 = arg0->root_prev.xy.y;
    old2 = arg0->root_prev_z;
    arg0->root_prev.xy.x = vx;
    arg0->root_prev.xy.y = y;
    arg0->root_prev_z = vz;
    arg0->spd_x = vx - old0;
    arg0->spd_y = y - old1;
    arg0->spd_z = vz - old2;
}

s32 actor_rand_u8(void) {
    extern KinGameStateRand g_game_state;

    u8 pad[4];
    u32 v0 = g_game_state.rng_seed.h.lo;
    u32 v1 = (v0 >> 7) & 0xFF;

    (void)pad;
    do {
        v0 = ((v0 + v1) & 0xFF) | (v1 << 8);
    } while (0);
    g_game_state.rng_seed.w = v0;
    return v0 & 0xFF;
}

void actor_trigger_anim_sfx(void *arg0) {
    u32 temp_a0;

    temp_a0 = *(*(u32 **)((s8 *)(arg0) + (0x214)));
    if (temp_a0 & 0x08000000) {
        sndmgr_queue_actor_sfx(temp_a0 >> 0x1C, arg0);
    }
}

void actor_pin_foot_ik_anchor(KinFootIkActor *arg0, s32 arg1, s32 arg2) {
    extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);

    extern s32 gte_sqrt_u32(s32);
    extern void gte_rot_matrix_yxz(s16 *, MATRIX *);

    MATRIX mat;
    KinFootIkPart *parts = arg0->parts_ptr;

    gte_rot_matrix_yxz(arg0->rot_x, &arg0->world_mtx);
    gte_comp_matrix_asm(&arg0->world_mtx, &parts[0].mat, &mat);
    gte_comp_matrix_asm(&mat, &parts[1].mat, &mat);
    parts = &parts[arg2 * 3 + 4];
    gte_comp_matrix_asm(&mat, &parts[-2].mat, &mat);
    gte_comp_matrix_asm(&mat, &parts[-1].mat, &mat);
    gte_comp_matrix_asm(&mat, &parts[0].mat, &mat);
    if (arg1 == 0) {
        arg0->world_mtx.t[0] -= mat.t[0] - parts->world_tx;
        arg0->world_mtx.t[2] -= mat.t[2] - parts->world_tz;
    } else {
        s32 dx = mat.t[0] - parts->world_tx;
        s32 dz = mat.t[2] - parts->world_tz;
        arg0->spd_x = gte_sqrt_u32(dx * dx + dz * dz);
    }
}

void shadow_system_init(void) {
    extern ShadowTexHeader g_shadow_tex_hdr;
    extern ShadowInitVtx g_shadow_vtx_pool[50][4];

    u32 sz1, sz2;
    u8 *src1, *dst1;
    u8 *src2;
    s32 i;

    rom_archive_load_entry(0x1EC2, &g_shadow_tex_buf, 1, &k_tag_e64);
    g_shadow_tex_hdr = g_shadow_tex_buf;
    {
        u32 p1 = g_shadow_tex_hdr.hdr_c * g_shadow_tex_hdr.hdr_e;
        u32 p2 = g_shadow_tex_hdr.hdr_g * g_shadow_tex_hdr.slot_param;
        dst1 = (u8 *)(((u32)&g_shadow_tex_buf + 27) & ~7);
        src1 = (u8 *)&g_shadow_tex_buf + 20;
        g_shadow_tex_hdr.world_mtx = dst1;
        sz1 = p1 >> 1;
        sz2 = p2 << 1;
    }
    if (dst1 != src1) {
        u32 n = sz1 + sz2;
        while (n-- != 0) {
            *(u8 *)((u32)dst1 + n - 1) = *(u8 *)((u32)src1 + n - 1);
        }
    }
    src2 = g_shadow_tex_hdr.world_mtx + sz1;
    dst1 = (u8 *)(((u32)src2 + 7) & ~7);
    g_shadow_tex_hdr.tex_or_mtx = dst1;
    if (src2 != dst1) {
        u32 n = sz2;
        while (n-- != 0) {
            *(u8 *)((u32)dst1 + n - 1) = *(u8 *)((u32)src2 + n - 1);
        }
    }
    {
        ShadowSlotEntry *ep = g_shadow_slot_pool;
        ShadowInitVtx *vp = g_shadow_vtx_pool[0];
        i = 50;
        do {
            ep->slot_flg = 0;
            ep->tex_or_mtx = 0x80808000;
            vp[0].tc[0] = (g_shadow_tex_hdr.hdr_c - 1) << 6;
            vp[0].tc[1] = (g_shadow_tex_hdr.hdr_e - 1) << 6;
            vp[1].tc[0] = 0;
            vp[1].tc[1] = (g_shadow_tex_hdr.hdr_e - 1) << 6;
            vp[2].tc[0] = 0;
            vp[2].tc[1] = 0;
            vp[3].tc[0] = (g_shadow_tex_hdr.hdr_c - 1) << 6;
            vp[3].tc[1] = 0;
            vp[0].ob[1] = 0;
            vp[1].ob[1] = 0;
            vp[2].ob[1] = 0;
            vp[3].ob[1] = 0;
            camutil_byte_copy(ep->mtx_buf, &ep->tex_or_mtx, 40);
            vp += 4;
            ep++;
        } while (--i != 0);
    }
}

void shadow_alloc_slot(s32 **arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    extern s32 g_shadow_slots;

    s32 *var_v1;
    s32 var_t0;
    s32 var_v0;

    var_v1 = &g_shadow_slots;
    var_t0 = 0x32;
    if ((*(u8 *)((s8 *)(&g_shadow_slots) + (0xE))) != 0) {
        do {
            var_t0 -= 1;
            var_v1 += 0x1A;
            if (var_t0 == 0) {
                
                *arg0 = NULL;
                return;
            }
        } while ((*(u8 *)((s8 *)(var_v1) + (0xE))) != 0);
    }
    if (var_t0 == 0) {
        *arg0 = NULL;
        return;
    }
    *arg0 = var_v1;
    (*(s8 *)((s8 *)(var_v1) + (0xE))) = 5;
    (*(s32 *)((s8 *)(var_v1) + (0x14))) = arg4;
    if (arg3 != 0) {
        var_v0 = (*(u8 *)((s8 *)(var_v1) + (0x1B))) | arg3;
    } else {
        var_v0 = 0x80808000;
    }
    (*(s32 *)((s8 *)(var_v1) + (0x18))) = var_v0;
    (*(s16 *)((s8 *)(var_v1) + (2))) = (s16) (arg1 >> 0x10);
    (*(u16 *)(var_v1)) = arg1;
    (*(u16 *)((s8 *)(var_v1) + (4))) = arg2;
    (*(s16 *)((s8 *)(var_v1) + (6))) = (s16) (arg2 >> 0x10);
}

void shadow_update_slot_pos(ShadowUpdateSlot *arg0, s16 arg1, s16 arg2, s32 arg3) {
    extern void gte_rot_matrix_y(s32, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, ShadowLocalOfs *, ShadowPosSvec *);
    extern MATRIX k_gte_identity_mtx;

    MATRIX mtx;
    ShadowLocalOfs v1;
    ShadowPosSvec v2;

    if (arg0 != NULL && arg0->slot_flg != 0) {
        mtx = k_gte_identity_mtx;
        gte_rot_matrix_y(arg2, &mtx);
        {
            s32 x = arg0->hdr_a;
            u16 y = arg0->hdr_b;
            v1.hdr_a = x;
            v1.hdr_c = y;
        }
        gte_apply_matrix_sv_asm(&mtx, &v1, &v2);
        arg0->slot_param = arg2;
        arg0->hdr_e = v2.vx + arg0->world_mtx->hdr_b;
        arg0->hdr_f = arg1;
        arg0->hdr_g = v2.vz + arg0->world_mtx->hdr_f;
        arg0->slot_flg |= 4;
        if (arg3 != 0) {
            arg0->slot_flg &= ~4;
        }
    }
}

#define GBI(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
void shadow_render_all(void) {
    extern void gte_mtx_to_n64_mtx(ShadowMtxSlot *, void *);
    extern void gte_rot_matrix_z(s32, ShadowMtxSlot *);
    extern s32 geom2d_point_in_quad(Vec4i *, s32);

    extern void gte_rot_matrix_y(s32, ShadowMtxSlot *);
    extern ShadowGameState g_game_state;
    extern ShadowRenderSlot g_shadow_slots[50];
    extern Mat32 k_gte_identity_mtx;
    extern ShadowTexDesc g_shadow_tex_hdr;
    extern ShadowQuadVtx g_shadow_vtx_pool[50][4];

    ShadowMtxSlot mat;
    s32 pad_stack[5];
    Vec4i pos;
    s32 sp60;
    s32 i;
    ShadowRenderSlot *e;
    u8 (*mtx)[0x40];
    ShadowQuadVtx (*vtx)[4];

    if (!(g_game_state.shadow_render_flg & 0x80000) || (g_game_state.sys_flg_0 & 0x100)) {
        mtx = g_shadow_mtx_pool;
        vtx = g_shadow_vtx_pool;
        sp60 = g_game_state.room_light_ptr;
        GBI(g_game_state.gdl++, 0xE7000000, 0);
        e = g_shadow_slots;
        g_game_state.gdl = gfx_cam_emit_setup_dl(g_game_state.gdl);
        GBI(g_game_state.gdl++, 0xD9FDFFFF, 0);
        GBI(g_game_state.gdl++, 0xE2001D00, 0);
        GBI(g_game_state.gdl++, 0xD7000002, 0x80008000);
        GBI(g_game_state.gdl++, 0xE200001C, 0x504A50);
        GBI(g_game_state.gdl++, 0xFC119623, 0xFF2FFFFF);
        GBI(g_game_state.gdl++, 0xE3001001, 0);
        GBI(g_game_state.gdl++, 0xFD900000, g_shadow_tex_hdr.img);
        GBI(g_game_state.gdl++, 0xF5900000, 0x07080200);
        GBI(g_game_state.gdl++, 0xE6000000, 0);
        {
            Gfx *_g = g_game_state.gdl++;
            u32 _l;
            u32 _n;
            u32 _t;
            i = 50;
            _g->w0 = 0xF3000000;
            _l = g_shadow_tex_hdr.w >> 3;
            _n = _l ? (_l + 0x7FF) : 0x800;
            _t = ((g_shadow_tex_hdr.w * g_shadow_tex_hdr.h + 1) >> 1) - 1;
            if (_t >= 0x800) {
                _t = 0x7FF;
            }
            {
                u32 _w1 = 0x07000000 | ((_t & 0xFFF) << 12);
                u32 _w2 = _l ? (_w1 | ((_n / _l) & 0xFFF)) : (_w1 | (_n & 0xFFF));
                _g->w1 = _w2;
            }
        }
        GBI(g_game_state.gdl++, 0xE7000000, 0);
        GBI(g_game_state.gdl++, 0xF5880000 | ((((g_shadow_tex_hdr.w + 7) >> 3) & 0x1FF) << 9), 0x80200);
        GBI(g_game_state.gdl++, 0xF2000000, ((((g_shadow_tex_hdr.w - 1) * 4) & 0xFFF) << 12) | (((g_shadow_tex_hdr.h - 1) * 4) & 0xFFF));

        do {
            u8 fl = e->flags;
            if (!(fl & 4)) {
                goto skip;
            }
            if (fl & 8) {
            skip:
                do { mtx++; } while (0);
                do { vtx++; } while (0);
                e++;
            } else {
                s32 r, b, gv;
                u32 col, col2;
                u16 hw;
                *(Mat32 *)&mat = k_gte_identity_mtx;
                gte_rot_matrix_x(g_shadow_rot_x, &mat);
                gte_rot_matrix_y(g_shadow_rot_y, &mat);
                gte_rot_matrix_z(g_shadow_rot_z, &mat);
                gte_rot_matrix_y(e->ry, &mat);
                mat.t.x = e->x;
                mat.t.y = e->y - 6;
                mat.t.z = e->z;
                hw = e->w;
                do { (*vtx)[0].x = -hw; } while (0);
                (*vtx)[1].x = hw;
                (*vtx)[2].x = hw;
                (*vtx)[3].x = -hw;
                (*vtx)[0].z = -e->h;
                (*vtx)[1].z = -e->h;
                (*vtx)[2].z = e->h;
                (*vtx)[3].z = e->h;
                if (e->mode == 0) {
                    s32 c;
                    c = e->r;
                    if ((u8)c > 0xC0) {
                        r = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        r = 0xC0 - c;
                    } else {
                        r = 0x80 - c;
                    }
                    c = e->g;
                    if ((u8)c > 0xC0) {
                        gv = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        gv = 0xC0 - c;
                    } else {
                        gv = 0x80 - c;
                    }
                    c = e->b;
                    if ((u8)c > 0xC0) {
                        b = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        b = 0xC0 - c;
                    } else {
                        b = 0x80 - c;
                    }
                } else {
                    r = 0xC8 - e->r;
                    gv = 0xC8 - e->g;
                    b = 0xC8 - e->b;
                }
                col = (r << 24) | ((gv & 0xFF) << 16) | ((b & 0xFF) << 8);
                col2 = col | 0xFF;
                if (e->mode == 0) {
                    GBI(g_game_state.gdl++, 0xFA000000, col | 0x80);
                } else {
                    GBI(g_game_state.gdl++, 0xFA000000, col | e->r);
                }
                (*vtx)[0].col = col2;
                (*vtx)[1].col = col2;
                (*vtx)[2].col = col2;
                (*vtx)[3].col = col2;
                pos = mat.t;
                if (geom2d_point_in_quad(&pos, sp60) != 0) {
                    gte_mtx_to_n64_mtx(&mat, mtx);
                    GBI(g_game_state.gdl++, 0xDA380003, (u32)mtx);
                    GBI(g_game_state.gdl++, 0x01004008, (u32)vtx);
                    GBI(g_game_state.gdl++, 0x07000204, 0x406);
                }
                e++;
                mtx++;
                vtx++;
            }
            i--;
        } while (i != 0);
    }
}

void shadow_set_slot_color(void *arg0, s32 arg1) {
    (*(s32 *)((s8 *)(arg0) + (0x18))) = (s32) ((*(u8 *)((s8 *)(arg0) + (0x1B))) | arg1);
}

void shadow_post_render_noop(void) {

}

void actor_scroll_part_tex_uv(TexScrollActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 >= 0) {
        TexScrollModel *s = arg0->model_ptr;
        TexScrollPart *e = s->hdr_c;
        s32 cnt = s->hdr_a;
        for (;;) {
            cnt--;
            if (cnt == -1) {
                return;
            }
            if (e->hdr_e->hdr_e == arg3) {
                s32 n = e->slot_flg;
                TexScrollVtx *v = e->hdr_a;
                while (--n != -1) {
                    v->hdr_e += arg1 << 8;
                    v->hdr_f += arg2 << 8;
                    v++;
                }
            }
            e++;
        }
    }
}

void ik_update_head_look_at(IkHeadLookActor *arg0, s16 arg1) {
    extern IkGameStateHeadLook g_game_state;
    extern void gte_rot_matrix_yxz(IkHeadSvec *, void *);

    IkHeadSvec sp10;
    VECTOR sp18;
    IkHeadLookActor *target;
    IkHeadLookPart *p;
    s16 s2;
    s16 lim;
    s16 step;
    s16 *cur;

    if (arg0->ik_flags & 1) {
        return;
    }

    target = arg0->look_target_actor;
    {
        IkHeadLookPart *tp;
        p = &arg0->parts_ptr[arg0->ik_target_idx];
        s2 = arg0->parts_ptr[0].u4C.s.rot.vy;
        tp = &target->parts_ptr[target->ik_target_idx];
        sp18 = tp->u4C.v;
    }

    if (arg0->ik_flags & 4) {
        s32 vx, vy;
        vy = arg0->look_ofs_y;
        sp18.vy = vy;
        vx = arg0->look_ofs_x;
        sp18.vx = vx;
        sp18.vz = arg0->look_ofs_z;
        if ((u16)vy == 0x8000) {
            IkHeadLookActor *o = g_game_state.enemy_work_ptrs[vx];
            IkHeadLookPart *tp = &o->parts_ptr[o->ik_target_idx];
            if (vx == 0x15) {
                tp = &arg0->parts_ptr[arg0->ik_target_idx];
            }
            sp18 = tp->u4C.v;
        }
    }

    ik_calc_aim_yaw_pitch(&p->u4C.v, &sp18, &sp10, arg1 + s2);

    if (arg0->ik_flags & 8) {
        sp10.vx = 0;
        sp10.vy = s2 + (arg0->look_ofs_y + arg1);
        sp10.vz = arg0->look_ofs_z;
    }

    if (arg0->ik_flags & 0x40) {
        if (arg0->look_ofs_z == 0) {
            s16 tmp = arg1 - 0x80;
            arg0->look_ofs_z = 1;
            arg0->look_ofs_y = s2 + (p->ik_vel_y + tmp);
        }
        sp10.vy = arg0->look_ofs_y;
    }

    if (arg0->ik_flags & 2) {
        sp10.vy = s2 + (arg1 + p->u4C.s.rot.vy);
    }

    if (arg0->ik_flags & 0x10) {
        sp10.vz = p->u4C.s.rot.vz;
    }

    if (arg0 == target && !(arg0->ik_flags & 0x80)) {
        sp10.vy = s2 + (arg1 + p->u4C.s.rot.vy);
        sp10.vz = p->u4C.s.rot.vz;
    }

    step = p->ik_rot_z;
    lim = p->ik_vel_y;
    if (arg0->ik_flags & 0x80) {
        step = p->ik_state;
    }

    {
        s32 diff = sp10.vy - arg1 - s2;
        if (((diff + lim) & 0xFFF) > (lim * 2)) {
            if (diff & 0x800) {
                sp10.vy = (arg1 + s2) - lim;
            } else {
                sp10.vy = lim + (arg1 + s2);
            }
        }
    }

    cur = &p->ik_rot_x;
    {
        s16 d = ((sp10.vy - (p->ik_rot_x + (s2 + (arg1 + p->u4C.s.rot.vy)))) + step) & 0xFFF;
        p->ik_rot_x -= step;
        if (!(d & 0x800)) {
            p->ik_rot_x += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->ik_rot_x = sp10.vy - (s2 + (arg1 + p->u4C.s.rot.vy));
            if (arg0->ik_flags & 0x40) {
                s32 t, u, r;
                arg0->look_ofs_x--;
                if (arg0->look_ofs_x == 0) {
                    arg0->ik_flags = 0x12;
                }
                t = arg1 + 0x80;
                u = arg0->look_ofs_y - t;
                r = s2 - u;
                arg0->look_ofs_y = s2 + (arg1 + r);
            }
        }
    }
    p->u4C.s.rot.vy += *cur;

    if (arg0->ik_flags & 0x20) {
        if (arg0->look_ofs_z == 0) {
            arg0->look_ofs_z = 1;
            arg0->look_ofs_y = p->ik_vel_z;
        }
        sp10.vz = arg0->look_ofs_y;
    }

    step = p->ik_vel_x;
    lim = p->ik_vel_z;
    if (arg0->ik_flags & 0x80) {
        step = p->ik_sub_state;
    }

    if (((sp10.vz + lim) & 0xFFF) > (lim * 2)) {
        if (sp10.vz & 0x800) {
            sp10.vz = -lim;
        } else {
            sp10.vz = lim;
        }
    }

    cur = &p->ik_rot_y;
    {
        s16 d = ((sp10.vz - (p->u4C.s.rot.vz + p->ik_rot_y)) + step) & 0xFFF;
        p->ik_rot_y -= step;
        if (!(d & 0x800)) {
            p->ik_rot_y += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->ik_rot_y = sp10.vz - p->u4C.s.rot.vz;
            if (arg0->ik_flags & 0x20) {
                if (sp10.vz != 0) {
                    arg0->look_ofs_x--;
                    if (arg0->look_ofs_x == 0) {
                        arg0->ik_flags = 0x12;
                    }
                    arg0->look_ofs_y = 0;
                }
                if ((arg0->ik_flags & 0x20) && sp10.vz == 0) {
                    arg0->look_ofs_y = p->ik_vel_z;
                }
            }
        }
    }

    p->u4C.s.rot.vz += *cur;
    gte_rot_matrix_yxz(&p->u4C.s.rot, p->local_mtx);
    p->u4C.s.rot.vy -= p->ik_rot_x;
    p->u4C.s.rot.vz -= *cur;
}

#define PART_F5A(p) (*(u16 *)((u8 *)(p) + 0x5A))
#define PART_F58(p) ((void *)((u8 *)(p) + 0x58))
#define PART_S16B(p) (*(IkYawVec4 *)((u8 *)(p) + 0x4C))
void ik_update_head_yaw_only(IkHeadYawActor *arg0, s16 arg1) {
    extern void gte_rot_matrix_yxz(void *, void *);

    SVEC sp10;
    IkYawVec4 sp18;
    IkHeadYawActor *other;
    IkHeadYawPart *base;
    IkHeadYawPart *p;
    IkHeadYawPart *op;
    s16 base_y;
    s16 sum_y;
    u16 spd;
    s16 lim;
    s32 diff;
    u16 cur;
    s16 next_cur;
    s16 delta;
    s32 delta_mod;

    if (arg0->ik_flags & 1) {
        return;
    }
    base = arg0->parts_ptr;
    p = &base[arg0->ik_target_idx];
    other = arg0->target_actor;
    base_y = PART_F5A(base);
    sum_y = arg1 + base_y;
    op = &other->parts_ptr[other->ik_target_idx];
    sp18 = PART_S16B(op);
    ik_calc_aim_yaw_pitch(&p->world_tx, &sp18, &sp10, sum_y);
    if (arg0->ik_flags & 2) {
        sp10.y = base_y + (arg1 + PART_F5A(p));
    }
    if (arg0 == other) {
        s16 y = base_y + (arg1 + PART_F5A(p));
        sp10.z = 0;
        sp10.y = y;
    }
    spd = p->ik_rot_z;
    lim = p->ik_vel_y;
    if (arg0->ik_flags & 0x80) {
        spd = p->ik_state;
    }
    diff = (sp10.y - arg1) - base_y;
    if (((diff + lim) & 0xFFF) > lim * 2) {
        if (diff & 0x800) {
            sp10.y = sum_y - lim;
        } else {
            sp10.y = lim + sum_y;
        }
    }
    {
        u16 py = PART_F5A(p);
        cur = p->ik_rot_x;
        next_cur = cur - spd;
        delta = spd + (sp10.y - (cur + (base_y + (arg1 + py))));
        delta_mod = delta & 0xFFF;
        p->ik_rot_x = next_cur;
        if (!(delta & 0x800)) {
            p->ik_rot_x = next_cur + spd * 2;
        }
        if (delta_mod < ((s16)spd * 2)) {
            p->ik_rot_x = sp10.y - (base_y + (arg1 + PART_F5A(p)));
        }
    }
    PART_F5A(p) += p->ik_rot_x;
    gte_rot_matrix_yxz(PART_F58(p), p->local_mtx);
    PART_F5A(p) -= p->ik_rot_x;
}

void ik_calc_head_yaw_offset(IkHeadOfsActor *arg0, s16 arg1, u16 *arg2) {

    SVEC sp10;
    IkYawVec4 sp18;
    IkHeadOfsActor *other;
    IkHeadOfsPart *base;
    IkHeadOfsPart *p;
    IkHeadOfsPart *op;
    s16 base_y;
    u16 spd;
    s16 lim;
    s32 diff;
    u16 cur;
    s16 next_cur;
    s16 delta;
    s32 delta_mod;
    u32 idx;

    if (arg0->ik_flags & 1) {
        return;
    }
    other = arg0->target_actor;
    idx = arg0->ik_target_idx;
    base = arg0->parts_ptr;
    base_y = PART_F5A(base);
    op = &other->parts_ptr[other->ik_target_idx];
    p = &base[idx];
    sp18 = PART_S16B(op);
    ik_calc_aim_yaw_pitch(&p->world_tx, &sp18, &sp10, (s16)(arg1 + base_y));
    if (arg0->ik_flags & 2) {
        sp10.y = base_y + (arg1 + PART_F5A(p));
    }
    if (arg0 == other) {
        s16 y = base_y + (arg1 + PART_F5A(p));
        sp10.z = 0;
        sp10.y = y;
    }
    spd = p->ik_rot_z;
    lim = p->ik_vel_y;
    if (arg0->ik_flags & 0x80) {
        spd = p->ik_state;
    }
    diff = (sp10.y - arg1) - base_y;
    if (((diff + lim) & 0xFFF) > lim * 2) {
        if (diff & 0x800) {
            sp10.y = (arg1 + base_y) - lim;
        } else {
            sp10.y = lim + (arg1 + base_y);
        }
    }
    {
        u16 py = PART_F5A(p);
        cur = p->ik_rot_x;
        next_cur = cur - spd;
        delta = spd + (sp10.y - (cur + (base_y + (arg1 + py))));
        delta_mod = delta & 0xFFF;
        p->ik_rot_x = next_cur;
        if (!(delta & 0x800)) {
            p->ik_rot_x = next_cur + spd * 2;
        }
        if (delta_mod < ((s16)spd * 2)) {
            p->ik_rot_x = sp10.y - (base_y + (arg1 + PART_F5A(p)));
        }
    }
    *arg2 = p->ik_rot_x;
}

void ik_calc_aim_yaw_pitch(void *a0, void *a1, void *a2, s16 arg3) {
    extern s32 gte_sqrt_u32(s32);

    IkPonytailVec3 *arg0 = a0;
    IkPonytailVec3 *arg1 = a1;
    SVECTOR *arg2 = a2;
    s32 dx = arg1->vx - arg0->vx;
    s32 dz = arg1->vz - arg0->vz;
    s32 dy = arg0->vy - arg1->vy;
    s32 dist = gte_sqrt_u32(dx * dx + dz * dz);

    if (dz != 0) {
        u32 m = dz & 0x80000000;
        s32 b = (m == 0);
        arg2->vy = (b << 11) + 0x400;
    }
    if (dx != 0) {
        s32 a = 0x1000 - gte_ratan((dz << 12) / dx);
        arg2->vy = (a - (((u32)dx >> 20) & 0x800)) & 0xFFF;
    }
    if (dy != 0) {
        u32 m = dy & 0x80000000;
        s32 b = (m == 0);
        arg2->vz = (b << 11) + 0xC00;
    }
    if (dist != 0) {
        arg2->vz = (0x1000 - gte_ratan((dy << 12) / dist)) & 0xFFF;
    }
}

void ik_update_ponytail_part9(IkPonytailActor *arg0) {
    extern void gte_rot_matrix_yxz(s16 *, s32 *);
    extern void gte_comp_matrix_asm(s32 *, s32 *, s32 *);

    IkPonytailMtxBuf st;
    IkPonytailPart *p;
    IkPonytailPart *p1;
    s16 ang;

    p = arg0->parts_ptr;
    gte_rot_matrix_yxz(&arg0->rot_x, arg0->world_mtx);
    p1 = p;
    p += 9;
    gte_comp_matrix_asm(arg0->world_mtx, p1->local_mtx, st.mat);
    ang = arg0->rot_y + p1->rot_y_5a;
    p1->rot_z_5c &= 0xFFF;
    ik_step_pendulum_spring(p, st.mat, 0x190, 0, 0x28, 4, 0, 0x190, 0, 0x18, 4, 0, ang);
}

void ik_step_hair_chain_segment(IkHairChainActor *arg0, s32 arg1, s16 arg2) {
    extern void gte_rot_matrix_zyx(SVECTOR *, MATRIX *);
    extern void gte_rot_matrix_y(s32, MATRIX *);
    extern void gte_apply_matrix_asm(MATRIX *, SVECTOR *, IkHairChainVec3 *);
    extern MATRIX k_gte_identity_mtx;

    IkHairChainVec3 pad_v;
    IkHairChainVec3 v0;
    SVECTOR sv0;
    SVECTOR pad_sv;
    MATRIX mat;
    SVECTOR sv1;
    IkHairChainVec3 v1;
    SVECTOR sv2;
    IkHairChainVec3 v2;
    IkHairChainParam *tbl;
    IkHairChainPart *parts;
    IkHairChainPart *cur;
    IkHairChainPart *prev;
    MATRIX *m_cur;
    MATRIX *m_prev;
    s32 *t_cur;
    u16 base_rot;
    s32 ang;

    tbl = k_ik_hair_chain_tables[arg1];
    parts = arg0->parts;
    cur = &parts[arg1 + 15];
    if (tbl->param_c == 0) {
        prev = &parts[8];
        base_rot = parts[0].rot.vz + prev->rot.vz;
    } else {
        prev = &parts[arg1 + 14];
        base_rot = prev->rot.vz;
    }

    m_cur = &cur->mat;
    m_prev = &prev->mat;
    sv1.vx = tbl->field_a * 16;
    sv1.vy = tbl->field_b * 16;
    sv1.vz = 0;
    gte_apply_matrix_asm(m_cur, &sv1, &v1);
    t_cur = cur->mat.t;
    v1.vx = (v1.vx >> 4) + t_cur[0];
    v1.vy = (v1.vy >> 4) + t_cur[1];
    v1.vz = (v1.vz >> 4) + t_cur[2];

    sv0.vx = (u16)cur->trans_x * 16;
    sv0.vy = (u16)cur->trans_y * 16;
    sv0.vz = (u16)cur->trans_z * 16;
    gte_apply_matrix_asm(m_prev, &sv0, &v0);
    t_cur[0] = v0.vx = (v0.vx >> 4) + m_prev->t[0];
    t_cur[1] = v0.vy = (v0.vy >> 4) + m_prev->t[1];
    t_cur[2] = v0.vz = (v0.vz >> 4) + m_prev->t[2];

    sv2.vx = ((u16)v1.vx - (u16)v0.vx) * 16;
    sv2.vy = ((u16)v1.vy - (u16)v0.vy) * 16;
    sv2.vz = ((u16)v1.vz - (u16)v0.vz) * 16;
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(-arg2, &mat);
    gte_apply_matrix_asm(&mat, &sv2, &v2);

    {
        s32 tmp = (s32)(fmath_atan2f((f32)v2.vy, (f32)v2.vx) * 651.89862060546875f);
        ang = ((tbl->field_c + (s16)base_rot) - tmp) & 0xFFF;
    }
    if (ang > 0x800) {
        ang -= 0x1000;
    }
    if (ang > tbl->field_d) {
        ang = tbl->field_d;
    }
    if (ang < tbl->local_mtx) {
        ang = tbl->local_mtx;
    }
    cur->rot.vz = (base_rot - ang) + (ang >> 4);
    cur->rot.vx = 0;
    cur->rot.vy = arg2;
    gte_rot_matrix_zyx(&cur->rot, m_cur);
}

void ik_update_hair_chain_all(IkHairAllActor *arg0) {
    extern void gte_rot_matrix_yxz(s16 *, s32 *);
    extern void gte_comp_matrix_asm(s32 *, s32 *, s32 *);

    IkHairAllMtxBuf st;
    IkHairAllPart *p1;
    IkHairAllPart *p2;
    s16 ang;

    p1 = arg0->parts_ptr;
    p2 = (IkHairAllPart *)((u8 *)p1 + (0xBC0 | (((u32)p1 << 1) & 1U)));
    if (!(arg0->field_a & 0x40000)) {
        gte_rot_matrix_yxz(&arg0->rot_x, arg0->world_mtx);
    }
    gte_comp_matrix_asm(arg0->world_mtx, p1->local_mtx, st.mat);
    do {
        gte_comp_matrix_asm(st.mat, p2->local_mtx, p2->world_mtx_38);
    } while (0);
    ang = p2->rot_y_5a + (arg0->rot_y + p1->rot_y_5a);
    p1->rot_z_5c &= 0xFFF;
    if (!(arg0->ik_flags & 1)) {
        ang += p2->ik_rot_x;
    }
    ik_step_hair_chain_segment(arg0, 0, ang);
    ik_step_hair_chain_segment(arg0, 1, ang);
    ik_step_hair_chain_segment(arg0, 2, ang);
    ik_step_hair_chain_segment(arg0, 3, ang);
}

void ik_update_coat_tail_part(IkCoatTailActor *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern void gte_comp_matrix_asm(void *, void *, void *);

    u8 pad[128];
    u8 *s1;
    IkCoatTailPart *s2;
    u8 *s0;
    s16 ang;

    s2 = arg0->parts_ptr;
    s1 = (u8 *)s2;
    s1 += 0x1608;
    if (!(arg0->flags & 0x40000)) {
        gte_rot_matrix_yxz(&arg0->rot_x, arg0->world_mtx);
    }
    s0 = s2->world_mtx_38;
    gte_comp_matrix_asm(arg0->world_mtx, s2->hdr_e, s0);
    ang = arg0->rot_y + s2->rot_y_5a;
    s2->rot_z_5c &= 0xFFF;
    ik_step_pendulum_spring(s1, s0, 400, 100, 48, 4, 0, 50, 0, 48, 6, 0, ang);
}

void ik_step_pendulum_spring(IkPendulumBone *arg0, IkPendulumMtx *arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, s16 arg10, s16 arg11, s16 arg12) {
    extern void gte_rot_matrix_z(s32, IkPendulumMtx *);

    extern void gte_rot_matrix_zyx(IkPendulumSvec *, IkPendulumMtx *);
    extern void gte_rot_matrix_y(s32, IkPendulumMtx *);
    extern void gte_apply_matrix_asm(IkPendulumMtx *, IkPendulumSvec *, IkPendulumVec *);

    extern void gte_comp_matrix_asm(void *, void *, void *);
    extern IkGameStatePendulum g_game_state;
    extern IkPendulumMtx k_gte_identity_mtx;

    IkPendulumMtx m1;
    IkPendulumSvec sv;
    IkPendulumVec v1;
    IkPendulumVec v2;
    IkPendulumVec v3;
    IkPendulumMtx m2;
    IkPendulumMtx m3;
    IkPendulumMtx *mat;
    s16 d;
    u8 *base;
    s16 ang1;
    s16 ang2;
    s32 tmp;

    sv.u.xy = (s32)((u16)arg0->rot.u.s.x + arg0->ik_rot_y) << 16;
    sv.z = (u16)arg0->rot.z + arg0->ik_rot_x;
    gte_rot_matrix_zyx(&sv, &m1);
    gte_rot_matrix_y(arg0->rot.u.s.y, &m1);
    mat = &arg0->mat;
    sv.u.xy = (u16)arg2;
    sv.z = 0;
    gte_apply_matrix_asm(&m1, &sv, &v1);
    d = arg7 - arg2;
    v1.x += mat->tx;
    v2.x = v1.x + ((d * m1.m[0][1]) >> 12);
    v1.y += mat->ty;
    v2.y = v1.y + arg8 + ((d * m1.m[1][1]) >> 12);
    v1.y += arg3;
    v1.z += mat->tz;
    v2.z = v1.z + ((d * m1.m[2][1]) >> 12);
    sv.u.s.y = arg7;
    base = g_game_state.pendulum_cfg_ptr;
    gte_comp_matrix_asm(&g_player_world_mtx, base + 8, &m2);
    gte_comp_matrix_asm(&m2, base + 0xBC8, base + 0xBF8);
    m2 = k_gte_identity_mtx;
    m2.tx = v1.x;
    m2.ty = v1.y;
    m2.tz = v1.z;
    mirror_calc_rel_matrix(base + 0xBF8, &m2, &m3);
    sv.u.s.x = arg0->prev_tx * 16;
    sv.u.s.y = arg0->prev_ty * 16;
    sv.z = arg0->prev_tz * 16;
    gte_apply_matrix_asm(arg1, &sv, &v3);
    mat->tx = (v3.x >> 4) + arg1->tx;
    mat->ty = (v3.y >> 4) + arg1->ty;
    mat->tz = (v3.z >> 4) + arg1->tz;
    m1 = k_gte_identity_mtx;
    gte_rot_matrix_y(-arg0->rot.u.s.y, &m1);
    sv.u.s.x = ((u16)mat->tx - (u16)v1.x) * 4;
    sv.u.s.y = ((u16)mat->ty - (u16)v1.y) * 4;
    sv.z = ((u16)mat->tz - (u16)v1.z) * 4;
    gte_apply_matrix_asm(&m1, &sv, &v3);
    ang1 = ik_atan2_pitch(v3.x, v3.y);
    sv.u.s.x = ((u16)mat->tx - (u16)v2.x) * 4;
    sv.u.s.x = ((u16)mat->ty - (u16)v2.y) * 4;
    sv.z = ((u16)mat->tz - (u16)v2.z) * 4;
    gte_rot_matrix_z(-(arg0->rot.z + (s16)arg0->ik_rot_x), &m1);
    gte_apply_matrix_asm(&m1, &sv, &v3);
    ang2 = ik_atan2_roll(v3.z * -1, v3.y);
    {
        s32 s = gte_rsin(ang1 - arg6);
        s32 q = (s16)arg0->ik_rot_x / arg5;
        s32 d1 = (arg4 * s) >> 12;
        tmp = arg0->ik_rot_x - q - d1;
    }
    arg0->ik_rot_x = tmp & 0xFFF;
    if (tmp & 0x800) {
        arg0->ik_rot_x -= 0x1000;
    }
    tmp = (arg0->ik_rot_y - ((s16)arg0->ik_rot_y / arg10)) - ((arg9 * gte_rsin(ang2 - arg11)) >> 12);
    arg0->ik_rot_y = tmp & 0xFFF;
    if (tmp & 0x800) {
        arg0->ik_rot_y -= 0x1000;
    }
    arg0->rot.z = ang1;
    arg0->rot.u.xy = (s32)ang2 << 16;
    m1 = k_gte_identity_mtx;
    gte_rot_matrix_zyx(&arg0->rot, mat);
    arg0->rot.u.s.y = arg12;
    gte_rot_matrix_y(arg12, mat);
}

s16 ik_atan2_pitch(s16 arg0, s16 arg1) {
    s32 x = arg0;
    s32 bit = x & 0x80000000;
    s32 is_pos = (bit == 0);
    s32 ret = (is_pos << 11) + 0xC00;
    s32 y = -arg1;

    if (y != 0) {
        s32 v = gte_ratan((x << 12) / y);
        if (y < 0) {
            if (((u32)y << 1) & 1U) {
                v = 1;
            }
            ret = v + 0x800;
        } else {
            if (((u32)y << 2) & 1U) {
                v = 2;
            }
            ret = v;
        }
        if (((u32)y << 3) & 1U) {
            ret += v;
        }
    }
    return ret;
}

static inline s32 sext16(s32 a) { return (s16)a; }

s16 ik_atan2_roll(s16 arg0, s16 arg1) {
    s32 x = arg0;
    s32 t = (((u32)x & (0x80000000U | (((u32)x << 1) & 1U))) == 0);
    s16 r = (t << 11) | 0x400;
    s32 s0 = -arg1;
    if (s0 != 0) {
        s32 v = gte_ratan((x << 12) / s0);
        r = v;
        if (s0 < 0) {
            r = -sext16(v);
        }
    }
    return r;
}

void actor_load_room_event_anim(void) {
    extern EvtAnimGameStateLoad g_game_state;

    u16 **tbl;

    if (g_game_state.game_status_flg < 0) {
        tbl = k_actor_room_event_anim_scen_b;
    } else {
        tbl = k_actor_room_event_anim_scen_a;
    }
    if (tbl[g_game_state.room_id][g_game_state.stage_id] != 0xFFFF) {
        g_game_state.stage_info->room_anim_ptr = g_game_state.event_anim_buf;
        g_game_state.event_anim_buf = rom_load_paired_bundle(tbl[g_game_state.room_id][g_game_state.stage_id], g_game_state.event_anim_buf);
    }
}

void actor_bind_room_event_anim(void) {
    extern EvtAnimGameStateBind g_game_state;

    u8 *base = g_game_state.stage_info->room_anim_ptr;

    if (base != NULL) {
        Pair8 *tbl = (Pair8 *)(base + *(s32 *)base);
        u8 cnt = base[7];
        u8 idx = 0;
        do {
            u32 *entry = (u32 *)(base + tbl->a);
            u32 mask = *entry;

            if (g_game_state.game_status_flg & 0x02000000) {
                if (mask & 0x80000000U) {
                    g_game_state.evt_anim_tbl = entry + 1;
                    g_game_state.evt_anim_data = base + tbl->b;
                }
            } else {
                if (mask & 1) {
                    g_game_state.evt_anim_tbl = entry + 1;
                    g_game_state.evt_anim_data = base + tbl->b;
                }
            }
            mask >>= 1;
            while (mask != 0) {
                if (mask & 1) {
                    if (g_game_state.enemy_work_ptrs[idx + 1]->flags & 1) {
                        g_game_state.enemy_work_ptrs[idx + 1]->wpn_anim_tbl = entry + 1;
                        g_game_state.enemy_work_ptrs[idx + 1]->wpn_anim_data = base + tbl->b;
                    }
                }
                mask >>= 1;
                idx++;
            }
            tbl++;
            idx = 0;
        } while (--cnt != 0);
    }
}

void actor_set_defeated_flag(DefeatedFlagActor *arg0) {
    extern DefeatedFlagGameState g_game_state;

    if (g_game_state.room_id >= 3) {
        bitflag_set(&g_enemy_defeated_flags_b, arg0->defeated_bit_idx);
    } else if (g_game_state.game_status_flg & 0x02000000) {
        bitflag_set(&g_enemy_defeated_flags_b, arg0->defeated_bit_idx);
    } else {
        bitflag_set(&g_enemy_defeated_flags_a, arg0->defeated_bit_idx);
    }
}

s32 skin_init_torso_limb_joints(s32 arg0, s32 arg1) {
    return skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &k_skin_joint_pelvis_l_leg, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &k_skin_joint_pelvis_r_leg, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &k_skin_joint_torso_l_arm, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &k_skin_joint_torso_r_arm, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &k_skin_joint_pelvis_torso, arg1)))));
}

void skin_update_and_draw_torso(void *arg0) {
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_comp_matrix_asm();

    u8 pad[32];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s3;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, temp_s1);
    temp_s3 = temp_s0 + 0x38;
    gte_comp_matrix_asm(temp_s1, temp_s0 + 8, temp_s3);
    temp_s1_2 = temp_s0 + 0x1B0;
    gte_comp_matrix_asm(temp_s3, temp_s0 + 0x180, temp_s1_2);
    gte_comp_matrix_asm(temp_s1_2, temp_s0 + 0x2F8, temp_s0 + 0x328);
    gte_comp_matrix_asm(temp_s1_2, temp_s0 + 0x760, temp_s0 + 0x790);
    gte_comp_matrix_asm(temp_s3, temp_s0 + 0xD40, temp_s0 + 0xD70);
    gte_comp_matrix_asm(temp_s3, temp_s0 + 0x11A8, temp_s0 + 0x11D8);
    skin_blend_joint_vertices(arg0, temp_s0, &k_skin_joint_pelvis_torso);
    skin_blend_joint_vertices(arg0, temp_s0, &k_skin_joint_torso_r_arm);
    skin_blend_joint_vertices(arg0, temp_s0, &k_skin_joint_torso_l_arm);
    skin_blend_joint_vertices(arg0, temp_s0, &k_skin_joint_pelvis_r_leg);
    skin_blend_joint_vertices(arg0, temp_s0, &k_skin_joint_pelvis_l_leg);
    skin_submit_root_part_dl(arg0);
}

void skin_init_single_joint_part(s32 arg0, s32 arg1) {
    skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0, (s32) &k_skin_joint_r_elbow, arg1);
}

void skin_update_and_draw_part(s32 arg0) {
    s32 temp_s0;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0;
    skin_blend_joint_vertices(arg0, temp_s0, (s32) &k_skin_joint_r_elbow);
    skin_submit_scaled_part_dl(arg0, temp_s0);
}

s32 skin_init_passthrough(s32 arg0, s32 arg1) {
    return arg1;
}

void skin_draw_with_mirror_check(SkinMirrorActor *arg0) {
    extern SkinGameStateMirror g_game_state;

    void *p = arg0->parts_ptr;

    skin_blend_joint_vertices(arg0, p, &k_skin_joint_mirror_torso);
    skin_submit_scaled_part_dl(arg0, p);
    if ((g_game_state.game_status_flg & 0x10000) &&
        (g_game_state.mirror_room_flg == 2 || mirror_is_point_visible(g_game_state.stage_info->trans_z + (g_game_state.cur_cam_idx << 5), g_game_state.mirror_room_flg, arg0->pos_x))) {
        SkinCamMtx saved;
        void *old_p;

        mirror_clone_actor_parts(arg0);
        old_p = arg0->parts_ptr;
        arg0->parts_ptr = arg0->skin_buf_ptr;
        skin_blend_joint_vertices(arg0, p, &k_skin_joint_mirror_torso);
        saved = g_cam_view_mtx;
        g_cam_view_mtx = g_cam_mirror_view_mtx;
        skin_submit_scaled_part_dl(arg0, arg0->parts_ptr);
        g_cam_view_mtx = saved;
        arg0->parts_ptr = old_p;
    }
}

SkinVec16 *skin_alloc_joint_blend_bufs(s32 arg0, SkinAllocActor *arg1, SkinJointBlendBuf *arg2, SkinVec16 *arg3) {
    SkinSrcVtx *sp[8];
    u32 cnt;
    SkinSrcModel *mdl;
    SkinSrcPart *p;
    u32 i;
    s32 *p1;
    s32 *p2;
    SkinVec16 *dst;
    SkinVec16 *off;
    u16 *idxp;

    cnt = arg2->count;
    arg2->field_c = arg3;
    arg3 += cnt;
    arg2->local_mtx = arg3;
    arg3 += cnt;
    arg2->trans_x = arg3;
    arg3 += cnt;
    arg2->trans_y = arg3;
    arg3 += cnt;
    mdl = arg1->model;
    if (mdl->morph != NULL) {
        p1 = mdl->morph;
        p2 = p1;
        p = mdl->parts;
        for (i = 0; i < mdl->count; i++) {
            sp[i] = p->verts;
            p++;
        }
        for (; i < 8; i++) {
            sp[i] = NULL;
        }
        i = *p2++;
        dst = arg3;
        off = &arg2->world_mtx;
        idxp = arg2->blend_idx_tbl;
        arg2->param_c = arg3;
        p1 = (s32 *)((u8 *)p1 + ((i * 4) + 4));
        i = cnt;
        arg3 += i;
        do {
            SkinGroupPair *e2 = (SkinGroupPair *)((u32)(((SkinGroupPair *)p2)[*idxp].field_b * 4) + (u32)p1);
            SkinSrcVtx *v = &sp[e2->field_a][e2->field_b];
            idxp += 2;
            dst->x = v->field_a + off->x;
            dst->y = v->field_b + off->y;
            dst->z = v->field_c + off->z;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = arg3;
        off = &arg2->pos_y;
        arg2->trans_z = arg3;
        arg3 += i;
        idxp = arg2->blend_idx_tbl;
        do {
            SkinGroupPair *e2 = (SkinGroupPair *)((u32)(((SkinGroupPair *)p2)[*idxp].field_b * 4) + (u32)p1);
            SkinSrcVtx *v = &sp[e2->field_a][e2->field_b];
            idxp += 2;
            dst->x = v->field_a + off->x;
            dst->y = v->field_b + off->y;
            dst->z = v->field_c + off->z;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = arg3;
        arg2->slot_param = arg3;
        arg3 += i;
        idxp = arg2->blend_idx_tbl;
        do {
            SkinGroupPair *e2 = (SkinGroupPair *)((u32)(((SkinGroupPair *)p2)[*idxp].field_b * 4) + (u32)p1);
            SkinSrcVtx *v = &sp[e2->field_a][e2->field_b];
            idxp += 2;
            dst->x = off->x + (v->param_c * 256);
            dst->y = off->y + (v->nrm_y * 256);
            dst->z = off->z + (v->nrm_z * 256);
            dst++;
        } while (--i != 0);
    }
    return arg3;
}

void skin_blend_joint_vertices(SkinBlendPartsActor *arg0, SkinBlendModelActor *arg1, SkinBlendBufArg *arg2) {
    extern void gte_apply_matrix_sv_asm(void *, void *, void *);

    u8 *bufs[8];
    SVec3 pos0;
    SVec3 norm0;
    SVec3 pos1;
    SVec3 norm1;
    u32 *base;
    u8 *src0;
    ModelInfo *info;
    u32 *hdr;
    u32 i;

    info = arg1->info;
    if (info->hdr != NULL) {
        u32 *src_ptrs = info->ptrs;
        base = info->hdr;
        hdr = info->hdr;
        i = 0;
        if (info->count != 0) {
            do {
                bufs[i] = (u8 *)*src_ptrs;
                src_ptrs += 4;
                i++;
            } while (i < info->count);
        }
        if (((u32)i << 1) & 1U) { *base = (i ^ 5) + (i ^ 7) + (i ^ 9) + (i ^ 11) + (i ^ 13) + (i ^ 15) + (i ^ 17) + (i ^ 19) + (i ^ 21) + (i ^ 23) + (i ^ 25) + (i ^ 27) + (i ^ 29) + (i ^ 31) + (i ^ 33) + (i ^ 35); }
        while (i < 8) {
            bufs[i] = NULL;
            i++;
        }
        {
            BlendEntry *ent;
            u8 *src2;
            u8 *src1;
            SkinBoneTransMtx *m0;
            SkinBoneTransMtx *m1;
            u8 *parts;
            s16 p1x;
            s16 m1tx;

            i = *hdr++;
            ent = (BlendEntry *)arg2->blend_idx_tbl;
            src0 = arg2->hdr_g;
            src2 = arg2->trans_z;
            src1 = arg2->slot_param;
            base = (u32 *)((u8 *)base + (i * 4 + 4));
            parts = arg0->parts;
            m0 = (SkinBoneTransMtx *)(parts + arg2->hdr_a * 0x178 + 0x38);
            m1 = (SkinBoneTransMtx *)(parts + arg2->buf_b1 * 0x178 + 0x38);
            i = arg2->hdr_b;
            do {
                u16 w = ent->weight;
                u32 w32 = w;
                if (w32 != 0) {
                    gte_apply_matrix_sv_asm(m0, src0, &pos0);
                    gte_apply_matrix_sv_asm(m0, src1, &norm0);
                    pos0.x += m0->tx;
                    pos0.y += m0->ty;
                    pos0.z += m0->tz;
                }
                if (w32 == 0) {
                    gte_apply_matrix_sv_asm(m1, src2, &pos0);
                    gte_apply_matrix_sv_asm(m1, src1, &norm0);
                    pos0.x += m1->tx;
                    pos0.y += m1->ty;
                    pos0.z += m1->tz;
                } else if (w32 < 0x1000) {
                    s32 iw;
                    gte_apply_matrix_sv_asm(m1, src2, &pos1);
                    gte_apply_matrix_sv_asm(m1, src1, &norm1);
                    iw = (u16)(0x1000 - w);
                    p1x = pos1.x;
                    m1tx = m1->tx;
                    pos1.x = p1x + m1tx;
                    pos1.y += m1->ty;
                    pos1.z += m1->tz;
                    pos0.x = (pos0.x * (s32)w32 + pos1.x * iw) >> 12;
                    pos0.y = (pos0.y * (s32)w32 + pos1.y * iw) >> 12;
                    pos0.z = (pos0.z * (s32)w32 + pos1.z * iw) >> 12;
                    norm0.x = (norm0.x * (s32)w32 + norm1.x * iw) >> 12;
                    norm0.y = (norm0.y * (s32)w32 + norm1.y * iw) >> 12;
                    norm0.z = (norm0.z * (s32)w32 + norm1.z * iw) >> 12;
                }
            L_apply:
                {
                    u8 **bp = bufs;
                    VtxGrp *g = (VtxGrp *)((u32)(ent->grp_idx * 4) + (u32)hdr);
                    u16 n = g->count;
                    u16 *idxp = (u16 *)(base + g->off);
                L_inner:
                    if (n != 0) {
                        u16 bi;
                        u16 vi;
                        VtxOut *vo;
                        bi = *idxp++;
                        vi = *idxp;
                        vo = (VtxOut *)(*(u8 **)((u32)bp + ((u32)bi << 2)) + vi * 0x10);
                        vo->x = pos0.x;
                        vo->y = pos0.y;
                        vo->z = pos0.z;
                        idxp++;
                        vo->nx = (s8)((u16)norm0.x >> 8);
                        vo->ny = (s8)((u16)norm0.y >> 8);
                        vo->nz = (s8)((u16)norm0.z >> 8);
                        n--;
                        goto L_inner;
                    }
                }
                src1 += 8;
                src2 += 8;
                i--;
                ent++;
                src0 += 8;
            } while (i != 0);
            if (((u32)hdr << 1) & 1U) { u32 a = hdr[1]; p1x = ((s16 *)hdr)[6]; m1tx = ((s16 *)hdr)[4]; base[1] = a; base[2] = p1x; *base = (u32)hdr + m1tx; }
        }
    }
}

void skin_submit_root_part_dl(SkinRootDlActor *arg0) {
    extern void gte_mtx_to_n64_mtx(void *, void *);
    extern s32 geom2d_point_in_quad(void *, s32);

    extern void gte_mul_matrix2_asm(void *, void *);
    extern void t64rq_enqueue_skinned_part(void *, void *, s32);
    extern SkinRootDlGameState g_game_state;
    extern s32 k_gte_identity_mtx;

    s32 sp10[16];
    u8 *sub = arg0->parts_ptr;

    camutil_noop_d(sub + 0x4C);
    gte_mul_matrix2_asm(&k_gte_identity_mtx, sp10);
    if (geom2d_point_in_quad(&arg0->pos_x, g_game_state.room_light_ptr) != 0) {
        if (!(arg0->field_a & 0x80000)) {
            gte_mtx_to_n64_mtx(&k_gte_identity_mtx, sub + 0xD0);
            t64rq_enqueue_skinned_part(sub, &arg0->actor_work_buf, 0);
        }
    }
}

void skin_submit_scaled_part_dl(SkinScaledActor *arg0, SkinScaledBone *arg1) {
    extern void gte_mtx_to_n64_mtx(void *, void *);
    extern s32 geom2d_point_in_quad(void *, s32);

    extern void gte_mul_matrix2_asm(SkinScaledMtx *, void *);
    extern void gte_comp_matrix_asm(SkinScaledMtx *, SkinScaledMtx *, SkinScaledMtx *);
    extern void t64rq_enqueue_skinned_part(SkinScaledBone *, void *, s32);
    extern SkinScaledGameState g_game_state;
    extern SkinScaledMtx k_gte_identity_mtx;

    u8 m0[0x40];
    SkinScaledMtx m1;
    SkinScaledMtx m2;
    SkinScaledMtx m3;
    u8 pad_b0[0x40];
    SkinScaledVec v;

    if (arg1->flags & 1) {
        camutil_noop_d(&arg0->parts_ptr->world_tx);
        gte_mul_matrix2_asm(&k_gte_identity_mtx, m0);

        if (arg1->flags & 0x400) {
            m1 = arg1->mat;
            v.vx = arg1->scale_x;
            v.vy = arg1->scale_y;
            v.vz = arg1->scale_z;
            gte_mtx_scale(&m1, &v);
            gte_mtx_transpose(&arg1->mat, &m2);
            m2.t[0] = 0;
            m2.t[1] = 0;
            m2.t[2] = 0;
            m3 = k_gte_identity_mtx;
            m3.t[0] = -m1.t[0];
            m3.t[1] = -m1.t[1];
            m3.t[2] = -m1.t[2];
            gte_comp_matrix_asm(&m2, &m3, &m2);
            gte_comp_matrix_asm(&m1, &m2, &m1);
            gte_mul_matrix2_asm(&m1, m0);
        }

        if (arg1->flags & 0x2000) {
            m1 = k_gte_identity_mtx;
            m1.t[0] = arg1->mat.t[0];
            m1.t[1] = arg1->mat.t[1];
            m1.t[2] = arg1->mat.t[2];
            v.vx = arg1->scale_x;
            v.vy = arg1->scale_y;
            v.vz = arg1->scale_z;
            gte_mtx_scale(&m1, &v);
            m2 = k_gte_identity_mtx;
            m2.t[0] = -m1.t[0];
            m2.t[1] = -m1.t[1];
            m2.t[2] = -m1.t[2];
            gte_comp_matrix_asm(&m1, &m2, &m1);
            gte_mul_matrix2_asm(&m1, m0);
        }

        if (geom2d_point_in_quad(&arg0->pos_x, g_game_state.room_light_ptr) != 0) {
            if (!(arg0->flags & 0x80000)) {
                gte_mtx_to_n64_mtx(m0, &arg1->light_mtx_buf);
                t64rq_enqueue_skinned_part(arg1, &arg0->actor_work_buf, 0);
            }
        }
    }
    (void)pad_b0;
}
