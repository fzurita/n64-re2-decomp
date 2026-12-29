/* game/world/actor_kinematics.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

/* Kinematics / angle / animation / struggle constants */
#define ANGLE_HALF_TURN_EXCL_U        0x801U
#define STRUGGLE_PAD_BTN_MASK         0x34F
#define STRUGGLE_STICK_DIR_MASK       0xF000
#define ANIM_SEQ_SKIP_FLAG            0x8000
#define ANIM_FRAME_IDX_MASK           0xFFF
#define ANIM_SFX_TRIGGER_FLAG         0x08000000
#define ANIM_SFX_ID_SHIFT             28
#define KIN_S16_SIGN_EXT_SHIFT        16
#define RAD_TO_ANGLE_SCALE_F          651.89862060546875f

/* Shadow pool, color banding, and F3DEX2/RDP GBI command constants */
#define SHADOW_ROM_TEX_ID             0x1EC2
#define SHADOW_DEFAULT_RGBA           0x80808000
#define SHADOW_SLOT_COUNT             50
#define SHADOW_PACKED_HI_SHIFT        16
#define SHADOW_TEX_DATA_ALIGN_OFS     27
#define SHADOW_SLOT_MTX_BYTES         40
#define N64_MTX_BYTES                 0x40
#define GAME_FLG_SHADOW_SKIP          0x80000
#define SYS_FLG0_SHADOW_FORCE         0x100
#define SHADOW_COL_BAND_HI            0xC0
#define SHADOW_COL_BAND_LO            0x80
#define SHADOW_COL_MAX                0xFF
#define SHADOW_COL_ALT_BASE           0xC8
#define SHADOW_ALPHA_HALF             0x80
#define SHADOW_ALPHA_OPAQUE           0xFF
#define GBI_RDPPIPESYNC_HI            0xE7000000
#define GBI_RDPLOADSYNC_HI            0xE6000000
#define GBI_GEOMMODE_CLEAR_SHADOW     0xD9FDFFFF
#define GBI_SETOTHERMODE_L_SHADOW_CLR 0xE2001D00
#define GBI_TEXTURE_SCALE_HALF_HI     0xD7000002
#define GBI_TEXTURE_SCALE_HALF_LO     0x80008000
#define GBI_SETOTHERMODE_L_RM_HI      0xE200001C
#define GBI_SETOTHERMODE_L_RM_SHADOW  0x504A50
#define GBI_SETCOMBINE_SHADOW_HI      0xFC119623
#define GBI_SETCOMBINE_SHADOW_LO      0xFF2FFFFF
#define GBI_SETOTHERMODE_H_SHADOW_HI  0xE3001001
#define GBI_SETTIMG_I4_HI             0xFD900000
#define GBI_SETTILE_LOAD_HI           0xF5900000
#define GBI_SETTILE_LOAD_LO           0x07080200
#define GBI_LOADBLOCK_HI              0xF3000000
#define GBI_LOADBLOCK_TILE_MASK       0x07000000
#define GBI_LOADBLOCK_TEXEL_MAX       0x7FF
#define GBI_LOADBLOCK_TEXEL_LIMIT     0x800
#define GBI_LOADBLOCK_FIELD_MASK      0xFFF
#define GBI_SETTILE_RENDER_HI         0xF5880000
#define GBI_SETTILE_LINE_MASK         0x1FF
#define GBI_SETTILE_RENDER_LO         0x80200
#define GBI_SETTILESIZE_HI            0xF2000000
#define GBI_SETTILESIZE_COORD_MASK    0xFFF
#define GBI_SETPRIMCOLOR_HI           0xFA000000
#define GBI_MTX_PUSH_MODELVIEW        0xDA380003
#define GBI_VTX_QUAD_4                0x01004008
#define GBI_TRI2_QUAD_HI              0x07000204
#define GBI_TRI2_QUAD_LO              0x406

/* Head / hair / pendulum IK flags and part byte offsets */
#define IK_FLAG_DISABLED              0x01
#define IK_FLAG_LOCK_YAW              0x02
#define IK_FLAG_CUSTOM_TARGET         0x04
#define IK_FLAG_DIRECT_ANGLE          0x08
#define IK_FLAG_LOCK_PITCH            0x10
#define IK_FLAG_NOD_PITCH             0x20
#define IK_FLAG_SHAKE_YAW             0x40
#define IK_FLAG_FAST_STEP             0x80
#define IK_FLAG_LOCK_BOTH             (IK_FLAG_LOCK_YAW | IK_FLAG_LOCK_PITCH)
#define IK_TARGET_ACTOR_SENTINEL      0x8000
#define IK_TARGET_SELF_IDX            0x15
#define IK_PONYTAIL_LEN               0x190
#define IK_PONYTAIL_STIFF_A           0x28
#define IK_PONYTAIL_STIFF_B           0x18
#define IK_COAT_LEN_A                 400
#define IK_COAT_GRAV_A                100
#define IK_COAT_STIFF_A               48
#define IK_COAT_LEN_B                 50
#define IK_COAT_STIFF_B               48
#define IK_HAIR_CHAIN_BASE_PART       15
#define IK_HAIR_CHAIN_PREV_PART       14
#define IK_GTE_VEC_PRESCALE           16
#define IK_HAIR_PART_OFS              0xBC0
#define IK_COAT_PART_OFS              0x1608
#define IK_PENDULUM_LOCAL_MTX_OFS     0xBC8
#define IK_PENDULUM_WORLD_MTX_OFS     0xBF8
#define IK_ACTOR_SKIP_ROOT_MTX_FLAG   0x40000

/* Event animation, mirror, and joint skinning constants */
#define GAME_STATUS_ALT_FLAG          0x02000000
#define GAME_STATUS_MIRROR_ROOM_FLAG  0x10000
#define SKIN_PART_STRIDE              0x178
#define SKIN_PART_WORLD_MTX_OFS       0x38
#define SKIN_VTX_STRIDE               0x10
#define SKIN_SUB_LIGHT_OFS            0x4C
#define SKIN_SUB_MTX_OFS              0xD0
#define SKIN_ACTOR_HIDE_FLAG          0x80000
#define SKIN_BONE_SCALE_LOCAL_FLAG    0x400
#define SKIN_BONE_SCALE_WORLD_FLAG    0x2000
#define SKIN_NORMAL_SHIFT_SCALE       256
#define SKIN_BLEND_SCHED_GUARD(dst_ptr, idx) if (((u32)(idx) << 1) & 1U) { *(dst_ptr) = ((idx) ^ 5) + ((idx) ^ 7) + ((idx) ^ 9) + ((idx) ^ 11) + ((idx) ^ 13) + ((idx) ^ 15) + ((idx) ^ 17) + ((idx) ^ 19) + ((idx) ^ 21) + ((idx) ^ 23) + ((idx) ^ 25) + ((idx) ^ 27) + ((idx) ^ 29) + ((idx) ^ 31) + ((idx) ^ 33) + ((idx) ^ 35); }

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
    s16 x;
    s16 z;
    s16 width;
    s16 depth;
} KinXzRect;
typedef struct {
    u8 pad_00[2];
    s16 x_lo;
    u8 pad_04[6];
    s16 z_lo;
} KinPosHalfPair;
typedef struct {
    u8 pad_00[0x2A];
    s16 pos_x_lo;
    u8 pad_2C[6];
    s16 pos_z_lo;
    u8 pad_34[0x32];
    s16 rot_y;
} KinFacingActor;
typedef struct {
    u16 frame_data_off;
    u32 stride_word;
} KinRootDeltaDataHdr;
typedef struct {
    u8 pad_00[0x214];
    F5_PTR_CELL(u32) anim_sfx_ptr;
} KinAnimSfxActor;
typedef struct {
    u16 ofs_x;
    s16 ofs_z;
    u16 half_w;
    s16 half_h;
    u8 pad_08[6];
    u8 flags;
    u8 pad_0F[5];
    F5_PTR_CELL(void) anchor_ptr;
    union {
        s32 color_word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 mode;
        } rgba;
    } color;
    u8 pad_1C[0x4C];
} ShadowAllocSlot;
typedef struct {
    u8 pad_00[8];
    u8 local_mtx[0x30];
    u8 world_mtx[0x140];
} SkinTorsoPart;
typedef struct {
    u8 pad_00[0x14];
    u8 world_mtx[0x50];
    u8 rot[0x1D0];
    F5_PTR_CELL(SkinTorsoPart) parts_ptr;
} SkinTorsoActor;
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
    s32 xy_packed;
    s16 z;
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
    F5_PTR_CELL(KinGrappleSyncActor) cur_actor_ptr;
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
typedef struct { u8 pad0[0x18288]; F5_PTR_CELL(KinRootSamplePlayer) cur_actor_ptr; } KinGameStateRootSample;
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
    F5_PTR_CELL(KinFootIkPart) parts_ptr;
} KinFootIkActor;
typedef struct {
    u32 hdr_a;
    u32 hdr_c;
    u32 hdr_e;
    u32 hdr_g;
    u32 slot_param;
    F5_PTR_CELL(u8) world_mtx;
    F5_PTR_CELL(u8) tex_or_mtx;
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
    s16 slot_param;
    F5_PTR_CELL(ShadowAnchorBone) world_mtx;
} ShadowUpdateSlot;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x18204];
    F5_PTR_CELL(Gfx) gdl;
    u8 pad18208[0x88];
    s32 room_light_ptr;
    u8 pad18294[0x17A8];
    s32 sys_flg_0;
    u8 pad19A40[0x40];
    s32 shadow_render_flg;
} ShadowGameState;
typedef struct {
    u32 tex_type;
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
    s32 ofs_xz;
    u16 w;
    u16 h;
    s16 x;
    s16 y;
    s16 z;
    u8 flags;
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
    F5_PTR_CELL(TexScrollVtx) hdr_a;
    s32 hdr_c;
    F5_PTR_CELL(TexScrollMat) hdr_e;
    s16 hdr_g;
    s16 slot_flg;
} TexScrollPart;
typedef struct {
    s32 hdr_a;
    F5_PTR_CELL(TexScrollPart) hdr_c;
} TexScrollModel;
typedef struct {
    u8 pad0[0xC8];
    F5_PTR_CELL(TexScrollModel) model_ptr;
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
    F5_PTR_CELL(IkHeadLookPart) parts_ptr;
    u8 pad238[0x1C];
    F5_PTR_CELL(struct IkHeadLookActor) look_target_actor;
    u8 pad258[4];
    u8 ik_flags;
    u8 ik_target_idx;
} IkHeadLookActor;
typedef struct {
    u8 pad00[0x19D38];
    F5_PTR_CELL(IkHeadLookActor) enemy_work_ptrs[32];
} IkGameStateHeadLook;
typedef struct {
    s16 x, y, z, pad;
} SVEC;
typedef struct {
    s32 w[4];
} IkYawVec4;
typedef struct {
    u16 x, y, z, pad;
} IkYawRot;
typedef struct {
    u8 pad00[0x08];
    u8 local_mtx[0x44];
    union {
        IkYawVec4 v;
        struct {
            s32 vx, vy, vz;
            IkYawRot rot;
        } s;
    } u4C;
    u8 pad60[0xD0];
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
    F5_PTR_CELL(IkHeadYawPart) parts_ptr;
    u8 pad238[0x18];
    F5_PTR_CELL(IkHeadYawActor) target_actor;
    u8 pad254[8];
    u8 ik_flags;
    u8 ik_target_idx;
};
typedef struct {
    u8 pad00[0x4C];
    union {
        IkYawVec4 v;
        struct {
            s32 vx, vy, vz;
            IkYawRot rot;
        } s;
    } u4C;
    u8 pad60[0xD0];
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
    F5_PTR_CELL(IkHeadOfsPart) parts_ptr;
    u8 pad238[0x18];
    F5_PTR_CELL(IkHeadOfsActor) target_actor;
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
    F5_PTR_CELL(IkPonytailPart) parts_ptr;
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
    F5_PTR_CELL(IkHairChainPart) parts;
} IkHairChainActor;
typedef struct {
    u16 seg_len_x;
    u16 seg_len_y;
    s16 rest_ang;
    s16 max_ang;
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
    s32 flags;
    u8 pad0[0x10];
    s32 world_mtx[8];
    u8 pad1[0x30];
    s16 rot_x;
    u16 rot_y;
    u8 pad2[0x1CC];
    F5_PTR_CELL(IkHairAllPart) parts_ptr;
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
    F5_PTR_CELL(IkCoatTailPart) parts_ptr;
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
    F5_PTR_CELL(u8) pendulum_cfg_ptr;
} IkGameStatePendulum;
typedef struct {
    u8 pad0[0x60];
    s32 room_anim_ptr;
} EvtAnimStageInfo;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(EvtAnimStageInfo) stage_info;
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
    F5_PTR_CELL(void) wpn_anim_tbl;
    F5_PTR_CELL(void) wpn_anim_data;
} EntObj;
typedef struct {
    u8 pad0[0x60];
    F5_PTR_CELL(u8) room_anim_ptr;
} RoomObj;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(RoomObj) stage_info;
    u8 pad18280[0x17DC];
    u32 game_status_flg;
    u8 pad19A60[0x24C];
    F5_PTR_CELL(void) evt_anim_tbl;
    F5_PTR_CELL(void) evt_anim_data;
    u8 pad19CB4[0x84];
    F5_PTR_CELL(EntObj) enemy_work_ptrs[32];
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
    s32 t[3];
} SkinCamMtx;
typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(u8) trans_z;
} SkinStageInfo;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(SkinStageInfo) stage_info;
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
    F5_PTR_CELL(void) parts_ptr;
    u8 pad238[8];
    F5_PTR_CELL(void) skin_buf_ptr;
} SkinMirrorActor;
typedef struct {
    s16 x, y, z, pad;
} SkinVec16;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad06[6];
    s8 param_c;
    s8 nrm_y;
    s8 nrm_z;
    s8 nrm_pad;
} SkinSrcVtx;
typedef struct {
    F5_PTR_CELL(SkinSrcVtx) verts;
    s32 vert_cnt;
    s32 local_mtx;
    s32 param_c;
} SkinSrcPart;
typedef struct {
    u32 count;
    F5_PTR_CELL(SkinSrcPart) parts;
    s32 local_mtx;
    F5_PTR_CELL(s32) morph;
} SkinSrcModel;
typedef struct {
    u8 pad0[0xC8];
    F5_PTR_CELL(SkinSrcModel) model;
} SkinAllocActor;
typedef struct {
    u16 bone_idx;
    u16 count;
    F5_PTR_CELL(SkinVec16) pos_buf_a;
    F5_PTR_CELL(SkinVec16) local_mtx;
    F5_PTR_CELL(SkinVec16) param_c;
    F5_PTR_CELL(SkinVec16) slot_param;
    SkinVec16 world_mtx;
    F5_PTR_CELL(SkinVec16) trans_x;
    F5_PTR_CELL(SkinVec16) trans_y;
    F5_PTR_CELL(SkinVec16) trans_z;
    s32 pos_x;
    SkinVec16 pos_y;
    F5_PTR_CELL(u16) blend_idx_tbl;
} SkinJointBlendBuf;
typedef struct {
    s16 part_idx;
    s16 vtx_idx;
} SkinGroupPair;
typedef struct {
    u8 hdr_a;
    u8 buf_b1;
    u16 hdr_b;
    u8 pad4[8];
    F5_PTR_CELL(u8) hdr_g;
    F5_PTR_CELL(u8) slot_param;
    u8 pad14[0x10];
    F5_PTR_CELL(u8) trans_z;
    u8 pad28[0xC];
    F5_PTR_CELL(void) blend_idx_tbl;
} SkinBlendBufArg;
typedef struct {
    u32 count;
    F5_PTR_CELL(u32) ptrs;
    u32 model_flags;
    F5_PTR_CELL(u32) hdr;
} ModelInfo;
typedef struct {
    u8 pad0[0xC8];
    F5_PTR_CELL(ModelInfo) info;
} SkinBlendModelActor;
typedef struct {
    u8 pad0[0x234];
    F5_PTR_CELL(u8) parts;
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
    u32 flags;
    u8 pad0[0x28 - 4];
    u8 pos_x;
    u8 pad1[0x78 - 0x29];
    u8 actor_work_buf;
    u8 pad2[0x234 - 0x79];
    F5_PTR_CELL(u8) parts_ptr;
} SkinRootDlActor;
typedef struct {
    u8 pad0[0x18290];
    s32 room_light_ptr;
} SkinRootDlGameState;
typedef struct {
    s16 m[3][3];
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
    F5_PTR_CELL(SkinScaledRootPart) parts_ptr;       /* 0x234 */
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
extern F5_PTR_CELL(IkHairChainParam) k_ik_hair_chain_tables[];
extern IkPendulumMtx g_player_world_mtx;
extern F5_PTR_CELL(F5_PTR_CELL(u16)) k_actor_room_event_anim_scen_a;
extern F5_PTR_CELL(F5_PTR_CELL(u16)) k_actor_room_event_anim_scen_b;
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
extern void sndmgr_queue_actor_sfx(u8, void *);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern void camutil_byte_copy(void *, void *, s32);
extern void gte_rot_matrix_x(s32, ShadowMtxSlot *);
extern Gfx *gfx_cam_emit_setup_dl(Gfx *);
extern f32 fmath_atan2f(f32, f32);
extern s32 gte_rsin(s32);
extern void mirror_calc_rel_matrix(void *, IkPendulumMtx *, IkPendulumMtx *);
extern u32 *rom_load_paired_bundle(u16, u32 *);
extern void bitflag_set(void *, u32);
extern void mirror_clone_actor_parts(SkinMirrorActor *);
extern u8 mirror_is_point_visible(void *, u32, void *);
extern void camutil_noop_d(void *);
extern void gte_mtx_scale(SkinScaledMtx *, SkinScaledVec *);
extern void gte_mtx_transpose(SkinScaledMtx *, SkinScaledMtx *);
extern u8 g_game_state[];
extern ShadowRenderSlot g_shadow_slots[50];
extern ShadowTexHeader g_shadow_tex_hdr;
extern ShadowInitVtx g_shadow_vtx_pool[50][4];
extern MATRIX k_gte_identity_mtx;

extern s32 geom2d_point_in_quad(void *, void *);
extern void gte_apply_matrix_asm(void *, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_mtx_to_n64_mtx(void *, void *);
extern void gte_mul_matrix2_asm(void *, void *);
extern void gte_rot_matrix_y(s32, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_rot_matrix_z(s32, void *);
extern void gte_rot_matrix_zyx(void *, void *);
extern u32 gte_sqrt_u32(s32);
extern void t64rq_enqueue_skinned_part(void *, void *, void *);
void actor_sample_player_root_pos(KinRootSampleOut *out_pos, s32 reverse_flg, KinRootSampleIn *anim_data, u32 *anim_tbl);
void ik_calc_aim_yaw_pitch(void *src_ptr, void *dst_ptr, void *out_ptr, s16 base_yaw);
void ik_step_pendulum_spring(IkPendulumBone *bone, IkPendulumMtx *parent_mtx, s16 len_a, s16 grav_a, s16 stiff_a, s16 damp_a, s16 rest_a, s16 len_b, s16 grav_b, s16 stiff_b, s16 damp_b, s16 rest_b, s16 base_yaw);
s16 ik_atan2_pitch(s16 dx, s16 dy);
s16 ik_atan2_roll(s16 dz, s16 dy);
SkinVec16 *skin_alloc_joint_blend_bufs(void *actor_unused, SkinAllocActor *part_actor, SkinJointBlendBuf *blend_buf, SkinVec16 *out_cursor);
void skin_blend_joint_vertices(SkinBlendPartsActor *actor, SkinBlendModelActor *model_actor, SkinBlendBufArg *blend_cfg);
void skin_submit_root_part_dl(SkinRootDlActor *actor);
void skin_submit_scaled_part_dl(SkinScaledActor *actor, SkinScaledBone *bone);

s32 actor_point_in_xz_rect(KinDistTarget *pos, KinXzRect *rect) {
    if (((u32)rect->width < (u32)(pos->x - rect->x)) || ((u32)rect->depth < (u32)(pos->z - rect->z))) {
        return 0;
    }
    return 1;
}

void actor_apply_local_vel_xz(KinVelXzActor *actor, s32 yaw_ofs) {

    s16 rot_vec[4];
    s32 rot_mtx[8];

    rot_vec[0] = 0;
    rot_vec[1] = actor->rot_y + yaw_ofs;
    rot_vec[2] = 0;
    gte_rot_matrix_yxz(rot_vec, rot_mtx);
    gte_apply_matrix_sv_asm(rot_mtx, actor->spd_vec, rot_vec);
    actor->x += rot_vec[0];
    actor->z += rot_vec[2];
}

void actor_apply_local_vel_yz(KinVelYzActor *actor, s32 yaw_ofs, s32 roll_ofs) {

    SVECTOR rot;
    MATRIX mat;

    rot.vx = 0;
    rot.vy = actor->ry + yaw_ofs;
    rot.vz = actor->rz + roll_ofs;
    gte_rot_matrix_yxz(&rot, &mat);
    gte_apply_matrix_sv_asm(&mat, &actor->spd_x, &rot);
    actor->x += rot.vx;
    actor->y += rot.vy;
    actor->z += rot.vz;
}

void actor_apply_surface_vel(KinSurfaceVelActor *actor, s32 yaw_ofs, s32 roll_ofs) {


    SVec v;
    Mat32 m1;
    Mat32 m2;
    v.x = 0;
    v.y = actor->rot_y + yaw_ofs;
    v.z = actor->rot_z + roll_ofs;
    gte_rot_matrix_yxz(&v, &m1);
    gte_comp_matrix_asm(F5_PTR(void, actor->root_mtx_ptr), &m1, &m2);
    gte_apply_matrix_sv_asm(&m2, actor->spd_x, &v);
    actor->x += v.x;
    actor->y += v.y;
    actor->z += v.z;
}

s32 actor_atan2_xz(s16 src_x, s16 src_z, s16 dst_x, s16 dst_z) {
    s32 atan_val;
    s32 dz;
    s32 dx;
    s32 angle;

    angle = ANGLE_90;
    dx = dst_x - src_x;
    dz = dst_z - src_z;
    if (dz > 0) {
        angle = ANGLE_270;
    }
    if (dx != 0) {
        atan_val = (s16)gte_ratan((s32)(dz << FX_SHIFT) / dx);
        angle = ((dx < 0 ? ANGLE_180 : ANGLE_360) - atan_val) & ANGLE_MASK;
    }
    return angle;
}

void actor_turn_toward_xz(KinTurnXzActor *actor, s16 dst_x, s16 dst_z, s32 turn_spd) {
    u16 step;
    s32 tgt;
    u16 cur;
    s32 diff;

    step = turn_spd;
    tgt = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, dst_x, dst_z);
    turn_spd <<= KIN_S16_SIGN_EXT_SHIFT;
    turn_spd >>= KIN_S16_SIGN_EXT_SHIFT;
    if (turn_spd & S16_SIGN_BIT) {
        step = -turn_spd;
        tgt = (tgt + ANGLE_180) & ANGLE_MASK;
    }
    cur = actor->rot_y;
    diff = (u16)(step + (u16)(tgt - cur)) & ANGLE_MASK;
    if (diff < ((s32)((s16)step) * 2)) {
        actor->rot_y = tgt;
    } else {
        u16 nv = cur - step;
        actor->rot_y = nv;
        if ((u32)diff < ANGLE_HALF_TURN_EXCL_U) {
            actor->rot_y = (u16)(nv + (u16)(step << 1));
        }
    }
}

s32 actor_calc_turn_step_xz(KinTurnXzActor *actor, s16 dst_x, s16 dst_z, s32 turn_spd) {
    s32 diff;
    s32 step_s16;

    diff = (turn_spd + (actor_atan2_xz((s32)actor->pos_x_lo, (s32)actor->pos_z_lo, (s32)dst_x, (s32)dst_z) - actor->rot_y)) & ANGLE_MASK;
    step_s16 = (s16)turn_spd;
    if (diff < (step_s16 * 2)) {
        return 0;
    }
    if ((u32)diff < ANGLE_HALF_TURN_EXCL_U) {
        return step_s16;
    }
    return -step_s16;
}

void actor_turn_toward_yaw(KinTurnYawActor *actor, s32 target_yaw, s32 turn_spd) {
    s32 spd = (s32)((u32)turn_spd | (((u32)turn_spd << 1) & 1U));
    s32 target = (s32)((u32)target_yaw | (((u32)target_yaw << 1) & 1U));
    u16 cur;
    s32 diff;

    turn_spd <<= KIN_S16_SIGN_EXT_SHIFT;
    turn_spd >>= KIN_S16_SIGN_EXT_SHIFT;
    if (turn_spd & S16_SIGN_BIT) {
        spd = -turn_spd;
        target = (target_yaw + ANGLE_180) & ANGLE_MASK;
    }
    cur = actor->rot_y;
    diff = (spd + (target - cur)) & ANGLE_MASK;
    if (diff < ((s16)spd * 2)) {
        actor->rot_y = target;
        return;
    }
    actor->rot_y = cur - spd;
    if ((u32)diff < ANGLE_HALF_TURN_EXCL_U) {
        actor->rot_y = (cur - spd) + (spd * 2);
    }
}

s32 actor_calc_turn_step_yaw(KinTurnYawActor *actor, s32 target_yaw, s32 turn_spd) {
    s32 diff;

    diff = (turn_spd + (target_yaw - actor->rot_y)) & ANGLE_MASK;
    if (diff < ((s16)turn_spd * 2)) {
        return 0;
    }
    if ((u32)diff < ANGLE_HALF_TURN_EXCL_U) {
        return (s16)turn_spd;
    }
    return (s32)-(s16)turn_spd;
}

s32 actor_is_outside_yaw_cone(KinPosHalfPair *src, KinPosHalfPair *dst, s16 base_yaw, s16 half_cone) {
    return (u32)((((s16)actor_atan2_xz(src->x_lo, src->z_lo, dst->x_lo, dst->z_lo) - base_yaw) + half_cone) & ANGLE_MASK) >= (u32)(half_cone * 2);
}

s32 actor_within_xz_dist(KinDistTarget *pos_a, KinDistTarget *pos_b, s32 max_dist) {

    s32 dx;
    s32 dz;

    dx = pos_a->x - pos_b->x;
    dz = pos_a->z - pos_b->z;
    return gte_sqrt_u32((dx * dx) + (dz * dz)) < (u32)max_dist;
}

s32 actor_offset_within_xz_dist(KinDistOrigin *origin, KinDistTarget *target, u32 max_dist, KinDistOffset *ofs) {


    KinDistOffset off;
    KinDistTarget pos;
    s32 dx;
    s32 dz;

    if (ofs == NULL) {
        off.xy_packed = 0;
        off.z = 0;
    } else {
        s32 t0 = ofs->xy_packed;
        u16 t1 = ofs->z;
        off.xy_packed = t0;
        off.z = t1;
    }
    gte_apply_matrix_asm(origin, &off, &pos);
    pos.x += origin->x;
    pos.y += origin->y;
    pos.z += origin->z;
    dx = pos.x - target->x;
    dz = pos.z - target->z;
    return gte_sqrt_u32(dx * dx + dz * dz) < max_dist;
}

s32 actor_same_facing_hemi(KinFacingActor *actor_a, KinFacingActor *actor_b) {
    return (((actor_b->rot_y - actor_a->rot_y) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
}

s32 actor_is_target_in_front(KinFacingActor *actor, KinFacingActor *target) {
    return (((target->rot_y - (s16)actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, target->pos_x_lo, target->pos_z_lo)) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
}

s32 actor_check_struggle_input(void) {

    if ((((KinGameStateStruggle *)g_game_state)->pad_trigger_flg & STRUGGLE_PAD_BTN_MASK) || (g_pad_stick_dir_pressed & STRUGGLE_STICK_DIR_MASK)) {
        return 1;
    }
    return 0;
}

void actor_sync_grapple_origin(KinGrappleSyncActor *actor, s32 anim_data, s32 anim_tbl, s32 reverse_flg) {

    MATRIX mat;
    KinGrappleSvec sv;
    KinGrappleSyncActor *p = F5_PTR_GET(((KinGameStateGrapple *)g_game_state)->cur_actor_ptr, KinGrappleSyncActor);

    actor_sample_player_root_pos((KinRootSampleOut *)&sv, reverse_flg, F5_PTR(KinRootSampleIn, anim_data), F5_PTR(u32, anim_tbl));
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(p->rot_y, &mat);
    gte_apply_matrix_sv_asm(&mat, &sv, &sv);
    p->grapple_ofs_x = p->pos_x_lo - sv.vx;
    p->grapple_ofs_y = p->pos_y_lo - sv.vy;
    p->grapple_ofs_z = p->pos_z_lo - sv.vz;
    actor->grapple_ofs_x = p->grapple_ofs_x;
    actor->grapple_ofs_y = p->grapple_ofs_y;
    actor->grapple_ofs_z = p->grapple_ofs_z;
}

void actor_apply_grapple_offset(KinGrappleOfsActor *actor, KinRootSampleIn *anim_data, u32 *anim_tbl, s32 reverse_flg) {

    MATRIX mat;
    KinGrappleOfsSvec vec;

    actor_sample_player_root_pos((KinRootSampleOut *)&vec, reverse_flg, anim_data, anim_tbl);
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(actor->ry, &mat);
    gte_apply_matrix_sv_asm(&mat, &vec, &vec);
    actor->x = actor->ox + vec.vx;
    actor->y = actor->oy + vec.vy;
    actor->z = actor->oz + vec.vz;
}

void actor_sample_player_root_pos(KinRootSampleOut *out_pos, s32 reverse_flg, KinRootSampleIn *anim_data, u32 *anim_tbl) {

    u32 *p;
    u32 entry;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *fr_base;
    u16 hdr_c;
    u32 off;
    p = &anim_tbl[F5_PTR_GET(((KinGameStateRootSample *)g_game_state)->cur_actor_ptr, KinRootSamplePlayer)->move_no];
    entry = *p;
    cnt = entry & HALFWORD_MASK;
    if (reverse_flg != 0) {
        off = entry >> 16;
        idx = cnt - F5_PTR_GET(((KinGameStateRootSample *)g_game_state)->cur_actor_ptr, KinRootSamplePlayer)->move_cnt - 1;
        base = (u8 *)anim_tbl + off;
    } else {
        off = entry >> 16;
        idx = F5_PTR_GET(((KinGameStateRootSample *)g_game_state)->cur_actor_ptr, KinRootSamplePlayer)->move_cnt;
        base = (u8 *)anim_tbl + off;
    }
    p = (u32 *)(base + idx * 4);
    fr_base = (u8 *)anim_data + anim_data->hdr_a;
    hdr_c = anim_data->hdr_c;
    if (*p & ANIM_SEQ_SKIP_FLAG) {
        do {
            p++;
        } while (*p & ANIM_SEQ_SKIP_FLAG);
    }
    fr_base += (hdr_c >> 2) * (*p & ANIM_FRAME_IDX_MASK) * 4;
    out_pos->hdr_a = ((KinRootSampleFrame *)fr_base)->hdr_c;
    out_pos->hdr_b = ((KinRootSampleFrame *)fr_base)->hdr_f;
    out_pos->hdr_c = ((KinRootSampleFrame *)fr_base)->hdr_e;
    if ((F5_PTR_ADDR(out_pos) << 1) & 1U) {
        do { do { do { out_pos->hdr_a = *(u16 *)((u8 *)anim_tbl + F5_PTR_ADDR(out_pos)); } while (0); } while (0); } while (0);
    }
}

void actor_extract_anim_root_delta(KinRootDeltaActor *actor, u8 *anim_data, u8 *anim_tbl, s32 reverse_flg) {
    u32 off0 = actor->move_no * 4;
    KinRootDeltaHdr hdr = *(KinRootDeltaHdr *)(anim_tbl + off0);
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
    if (reverse_flg != 0) {
        off = hdr.off;
        idx = cnt - actor->move_cnt - 1;
        base = anim_tbl + off;
    } else {
        off = hdr.off;
        idx = actor->move_cnt;
        base = anim_tbl + off;
    }
    stride = ((KinRootDeltaDataHdr *)anim_data)->stride_word >> 18;
    {
        u32 off1 = idx * 4;
        mul = stride * (*(u32 *)(base + off1) & ANIM_FRAME_IDX_MASK);
        frame = (KinRootDeltaFrame *)(anim_data + *(u16 *)anim_data);
        frame = (KinRootDeltaFrame *)((u8 *)frame + mul * 4);
    }
    x = frame->hdr_c;
    z = frame->hdr_e;
    y = frame->hdr_f;
    vx = x;
    vz = z;
    if (actor->move_cnt == 0) {
        actor->root_prev.xy_word = 0;
        actor->root_prev_z = 0;
        if (reverse_flg != 0) {
            u32 off2;
            actor->root_prev.xy.x = x;
            actor->root_prev.xy.y = y;
            actor->root_prev_z = z;
            off2 = actor->move_no * 4;
            mul = stride * (*(u32 *)(anim_tbl + ((KinRootDeltaHdr *)(anim_tbl + off2))->off) & ANIM_FRAME_IDX_MASK);
            frame = (KinRootDeltaFrame *)(anim_data + *(u16 *)anim_data);
            frame = (KinRootDeltaFrame *)((u8 *)frame + mul * 4);
            actor->root_prev.xy.x += frame->hdr_c;
            actor->root_prev.xy.y += frame->hdr_f;
            actor->root_prev_z += frame->hdr_e;
        }
    }
    old0 = actor->root_prev.xy.x;
    old1 = actor->root_prev.xy.y;
    old2 = actor->root_prev_z;
    actor->root_prev.xy.x = vx;
    actor->root_prev.xy.y = y;
    actor->root_prev_z = vz;
    actor->spd_x = vx - old0;
    actor->spd_y = y - old1;
    actor->spd_z = vz - old2;
}

s32 actor_rand_u8(void) {

    u8 pad[4];
    u32 v0 = ((KinGameStateRand *)g_game_state)->rng_seed.h.lo;
    u32 v1 = (v0 >> 7) & BYTE_MASK;

    (void)pad;
    do {
        v0 = ((v0 + v1) & BYTE_MASK) | (v1 << 8);
    } while (0);
    ((KinGameStateRand *)g_game_state)->rng_seed.w = v0;
    return v0 & BYTE_MASK;
}

void actor_trigger_anim_sfx(KinAnimSfxActor *actor) {
    u32 sfx_word;

    sfx_word = *F5_PTR_GET(actor->anim_sfx_ptr, u32);
    if (sfx_word & ANIM_SFX_TRIGGER_FLAG) {
        sndmgr_queue_actor_sfx(sfx_word >> ANIM_SFX_ID_SHIFT, actor);
    }
}

void actor_pin_foot_ik_anchor(KinFootIkActor *actor, s32 mode, s32 side_idx) {


    MATRIX mat;
    KinFootIkPart *parts = F5_PTR_GET(actor->parts_ptr, KinFootIkPart);

    gte_rot_matrix_yxz(actor->rot_x, &actor->world_mtx);
    gte_comp_matrix_asm(&actor->world_mtx, &parts[0].mat, &mat);
    gte_comp_matrix_asm(&mat, &parts[1].mat, &mat);
    parts = &parts[side_idx * 3 + 4];
    gte_comp_matrix_asm(&mat, &parts[-2].mat, &mat);
    gte_comp_matrix_asm(&mat, &parts[-1].mat, &mat);
    gte_comp_matrix_asm(&mat, &parts[0].mat, &mat);
    if (mode == 0) {
        actor->world_mtx.t[0] -= mat.t[0] - parts->world_tx;
        actor->world_mtx.t[2] -= mat.t[2] - parts->world_tz;
    } else {
        s32 dx = mat.t[0] - parts->world_tx;
        s32 dz = mat.t[2] - parts->world_tz;
        actor->spd_x = gte_sqrt_u32(dx * dx + dz * dz);
    }
}

void shadow_system_init(void) {

    u32 sz1, sz2;
    u8 *src1, *dst1;
    u8 *src2;
    s32 i;

    rom_archive_load_entry(SHADOW_ROM_TEX_ID, &g_shadow_tex_buf, 1, &k_tag_e64);
    g_shadow_tex_hdr = g_shadow_tex_buf;
    {
        u32 p1 = g_shadow_tex_hdr.hdr_c * g_shadow_tex_hdr.hdr_e;
        u32 p2 = g_shadow_tex_hdr.hdr_g * g_shadow_tex_hdr.slot_param;
        dst1 = F5_PTR(u8, (F5_PTR_ADDR(&g_shadow_tex_buf) + SHADOW_TEX_DATA_ALIGN_OFS) & ~7);
        src1 = (u8 *)&g_shadow_tex_buf.world_mtx;
        F5_PTR_SET(g_shadow_tex_hdr.world_mtx, u8, dst1);
        sz1 = p1 >> 1;
        sz2 = p2 << 1;
    }
    if (dst1 != src1) {
        u32 n = sz1 + sz2;
        while (n-- != 0) {
            *(dst1 + n - 1) = *(src1 + n - 1);
        }
    }
    src2 = F5_PTR_GET(g_shadow_tex_hdr.world_mtx, u8) + sz1;
    dst1 = F5_PTR(u8, (F5_PTR_ADDR(src2) + 7) & ~7);
    F5_PTR_SET(g_shadow_tex_hdr.tex_or_mtx, u8, dst1);
    if (src2 != dst1) {
        u32 n = sz2;
        while (n-- != 0) {
            *(dst1 + n - 1) = *(src2 + n - 1);
        }
    }
    {
        ShadowSlotEntry *ep = g_shadow_slot_pool;
        ShadowInitVtx *vp = g_shadow_vtx_pool[0];
        i = SHADOW_SLOT_COUNT;
        do {
            ep->slot_flg = 0;
            ep->tex_or_mtx = SHADOW_DEFAULT_RGBA;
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
            camutil_byte_copy(ep->mtx_buf, &ep->tex_or_mtx, SHADOW_SLOT_MTX_BYTES);
            vp += 4;
            ep++;
        } while (--i != 0);
    }
}

void shadow_alloc_slot(ShadowAllocSlot **out_slot, u32 packed_ofs, u32 packed_size, s32 color_rgb, void *anchor_ptr) {

    ShadowAllocSlot *slot;
    s32 rem;
    s32 color_word;

    slot = (ShadowAllocSlot *)g_shadow_slots;
    rem = SHADOW_SLOT_COUNT;
    if (((ShadowAllocSlot *)g_shadow_slots)->flags != 0) {
        do {
            rem -= 1;
            slot++;
            if (rem == 0) {
                *out_slot = NULL;
                return;
            }
        } while (slot->flags != 0);
    }
    if (rem == 0) {
        *out_slot = NULL;
        return;
    }
    *out_slot = slot;
    slot->flags = 5;
    F5_PTR_SET(slot->anchor_ptr, void, anchor_ptr);
    if (color_rgb != 0) {
        color_word = slot->color.rgba.mode | color_rgb;
    } else {
        color_word = SHADOW_DEFAULT_RGBA;
    }
    slot->color.color_word = color_word;
    slot->ofs_z = (s16)(packed_ofs >> SHADOW_PACKED_HI_SHIFT);
    slot->ofs_x = packed_ofs;
    slot->half_w = packed_size;
    slot->half_h = (s16)(packed_size >> SHADOW_PACKED_HI_SHIFT);
}

void shadow_update_slot_pos(ShadowUpdateSlot *slot, s16 floor_y, s16 rot_y, s32 hide_flg) {

    MATRIX mtx;
    ShadowLocalOfs v1;
    ShadowPosSvec v2;

    if (slot != NULL && slot->slot_flg != 0) {
        mtx = k_gte_identity_mtx;
        gte_rot_matrix_y(rot_y, &mtx);
        {
            s32 x = slot->hdr_a;
            u16 y = slot->hdr_b;
            v1.hdr_a = x;
            v1.hdr_c = y;
        }
        gte_apply_matrix_sv_asm(&mtx, &v1, &v2);
        slot->slot_param = rot_y;
        slot->hdr_e = v2.vx + F5_PTR_GET(slot->world_mtx, ShadowAnchorBone)->hdr_b;
        slot->hdr_f = floor_y;
        slot->hdr_g = v2.vz + F5_PTR_GET(slot->world_mtx, ShadowAnchorBone)->hdr_f;
        slot->slot_flg |= 4;
        if (hide_flg != 0) {
            slot->slot_flg &= ~4;
        }
    }
}

#define GBI(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
void shadow_render_all(void) {


    ShadowMtxSlot mat;
    s32 pad_stack[5];
    Vec4i pos;
    s32 room_light;
    s32 i;
    ShadowRenderSlot *e;
    u8 (*mtx)[N64_MTX_BYTES];
    ShadowQuadVtx (*vtx)[4];

    if (!(((ShadowGameState *)g_game_state)->shadow_render_flg & GAME_FLG_SHADOW_SKIP) || (((ShadowGameState *)g_game_state)->sys_flg_0 & SYS_FLG0_SHADOW_FORCE)) {
        mtx = g_shadow_mtx_pool;
        vtx = (ShadowQuadVtx (*)[4])g_shadow_vtx_pool;
        room_light = ((ShadowGameState *)g_game_state)->room_light_ptr;
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_RDPPIPESYNC_HI, 0);
        e = g_shadow_slots;
        F5_PTR_SET(((ShadowGameState *)g_game_state)->gdl, Gfx, gfx_cam_emit_setup_dl(F5_PTR_GET(((ShadowGameState *)g_game_state)->gdl, Gfx)));
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_GEOMMODE_CLEAR_SHADOW, 0);
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_SETOTHERMODE_L_SHADOW_CLR, 0);
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_TEXTURE_SCALE_HALF_HI, GBI_TEXTURE_SCALE_HALF_LO);
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_SETOTHERMODE_L_RM_HI, GBI_SETOTHERMODE_L_RM_SHADOW);
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_SETCOMBINE_SHADOW_HI, GBI_SETCOMBINE_SHADOW_LO);
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_SETOTHERMODE_H_SHADOW_HI, 0);
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_SETTIMG_I4_HI, ((ShadowTexDesc *)&g_shadow_tex_hdr)->img);
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_SETTILE_LOAD_HI, GBI_SETTILE_LOAD_LO);
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_RDPLOADSYNC_HI, 0);
        {
            Gfx *_g = F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx);
            u32 _l;
            u32 _n;
            u32 _t;
            i = SHADOW_SLOT_COUNT;
            _g->w0 = GBI_LOADBLOCK_HI;
            _l = ((ShadowTexDesc *)&g_shadow_tex_hdr)->w >> 3;
            _n = _l ? (_l + GBI_LOADBLOCK_TEXEL_MAX) : GBI_LOADBLOCK_TEXEL_LIMIT;
            _t = ((((ShadowTexDesc *)&g_shadow_tex_hdr)->w * ((ShadowTexDesc *)&g_shadow_tex_hdr)->h + 1) >> 1) - 1;
            if (_t >= GBI_LOADBLOCK_TEXEL_LIMIT) {
                _t = GBI_LOADBLOCK_TEXEL_MAX;
            }
            {
                u32 _w1 = GBI_LOADBLOCK_TILE_MASK | ((_t & GBI_LOADBLOCK_FIELD_MASK) << 12);
                u32 _w2 = _l ? (_w1 | ((_n / _l) & GBI_LOADBLOCK_FIELD_MASK)) : (_w1 | (_n & GBI_LOADBLOCK_FIELD_MASK));
                _g->w1 = _w2;
            }
        }
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_RDPPIPESYNC_HI, 0);
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_SETTILE_RENDER_HI | ((((((ShadowTexDesc *)&g_shadow_tex_hdr)->w + 7) >> 3) & GBI_SETTILE_LINE_MASK) << 9), GBI_SETTILE_RENDER_LO);
        GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_SETTILESIZE_HI, ((((((ShadowTexDesc *)&g_shadow_tex_hdr)->w - 1) * 4) & GBI_SETTILESIZE_COORD_MASK) << 12) | (((((ShadowTexDesc *)&g_shadow_tex_hdr)->h - 1) * 4) & GBI_SETTILESIZE_COORD_MASK));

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
                *(Mat32 *)&mat = *(Mat32 *)&k_gte_identity_mtx;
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
                    if ((u8)c > SHADOW_COL_BAND_HI) {
                        r = SHADOW_COL_MAX - c;
                    } else if ((u8)c > SHADOW_COL_BAND_LO) {
                        r = SHADOW_COL_BAND_HI - c;
                    } else {
                        r = SHADOW_COL_BAND_LO - c;
                    }
                    c = e->g;
                    if ((u8)c > SHADOW_COL_BAND_HI) {
                        gv = SHADOW_COL_MAX - c;
                    } else if ((u8)c > SHADOW_COL_BAND_LO) {
                        gv = SHADOW_COL_BAND_HI - c;
                    } else {
                        gv = SHADOW_COL_BAND_LO - c;
                    }
                    c = e->b;
                    if ((u8)c > SHADOW_COL_BAND_HI) {
                        b = SHADOW_COL_MAX - c;
                    } else if ((u8)c > SHADOW_COL_BAND_LO) {
                        b = SHADOW_COL_BAND_HI - c;
                    } else {
                        b = SHADOW_COL_BAND_LO - c;
                    }
                } else {
                    r = SHADOW_COL_ALT_BASE - e->r;
                    gv = SHADOW_COL_ALT_BASE - e->g;
                    b = SHADOW_COL_ALT_BASE - e->b;
                }
                col = (r << 24) | ((gv & BYTE_MASK) << 16) | ((b & BYTE_MASK) << 8);
                col2 = col | SHADOW_ALPHA_OPAQUE;
                if (e->mode == 0) {
                    GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_SETPRIMCOLOR_HI, col | SHADOW_ALPHA_HALF);
                } else {
                    GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_SETPRIMCOLOR_HI, col | e->r);
                }
                (*vtx)[0].col = col2;
                (*vtx)[1].col = col2;
                (*vtx)[2].col = col2;
                (*vtx)[3].col = col2;
                pos = mat.t;
                if (geom2d_point_in_quad(&pos, F5_PTR(void, room_light)) != 0) {
                    gte_mtx_to_n64_mtx(&mat, mtx);
                    GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_MTX_PUSH_MODELVIEW, F5_PTR_ADDR(mtx));
                    GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_VTX_QUAD_4, F5_PTR_ADDR(vtx));
                    GBI(F5_PTR_POSTINC(((ShadowGameState *)g_game_state)->gdl, Gfx), GBI_TRI2_QUAD_HI, GBI_TRI2_QUAD_LO);
                }
                e++;
                mtx++;
                vtx++;
            }
            i--;
        } while (i != 0);
    }
}

void shadow_set_slot_color(ShadowAllocSlot *slot, s32 color_rgb) {
    slot->color.color_word = slot->color.rgba.mode | color_rgb;
}

void shadow_post_render_noop(void *tex_slot, s32 tex_page, s32 flags, s32 clut_id) {
    (void)tex_slot;
    (void)tex_page;
    (void)flags;
    (void)clut_id;
}

void actor_scroll_part_tex_uv(TexScrollActor *actor, s32 du, s32 dv, s32 mat_id) {
    if (mat_id >= 0) {
        TexScrollModel *s = F5_PTR_GET(actor->model_ptr, TexScrollModel);
        TexScrollPart *e = F5_PTR_GET(s->hdr_c, TexScrollPart);
        s32 cnt = s->hdr_a;
        for (;;) {
            cnt--;
            if (cnt == -1) {
                return;
            }
            if (F5_PTR_GET(e->hdr_e, TexScrollMat)->hdr_e == mat_id) {
                s32 n = e->slot_flg;
                TexScrollVtx *v = F5_PTR_GET(e->hdr_a, TexScrollVtx);
                while (--n != -1) {
                    v->hdr_e += du << 8;
                    v->hdr_f += dv << 8;
                    v++;
                }
            }
            e++;
        }
    }
}

void ik_update_head_look_at(IkHeadLookActor *actor, s16 actor_yaw) {

    IkHeadSvec aim_rot;
    VECTOR target_pos;
    IkHeadLookActor *target;
    IkHeadLookPart *p;
    s16 s2;
    s16 lim;
    s16 step;
    s16 *cur;

    if (actor->ik_flags & IK_FLAG_DISABLED) {
        return;
    }

    target = F5_PTR_GET(actor->look_target_actor, IkHeadLookActor);
    {
        IkHeadLookPart *tp;
        p = &F5_PTR_GET(actor->parts_ptr, IkHeadLookPart)[actor->ik_target_idx];
        s2 = F5_PTR_GET(actor->parts_ptr, IkHeadLookPart)[0].u4C.s.rot.vy;
        tp = &F5_PTR_GET(target->parts_ptr, IkHeadLookPart)[target->ik_target_idx];
        target_pos = tp->u4C.v;
    }

    if (actor->ik_flags & IK_FLAG_CUSTOM_TARGET) {
        s32 vx, vy;
        vy = actor->look_ofs_y;
        target_pos.vy = vy;
        vx = actor->look_ofs_x;
        target_pos.vx = vx;
        target_pos.vz = actor->look_ofs_z;
        if ((u16)vy == IK_TARGET_ACTOR_SENTINEL) {
            IkHeadLookActor *o = F5_PTR_GET(((IkGameStateHeadLook *)g_game_state)->enemy_work_ptrs[vx], IkHeadLookActor);
            IkHeadLookPart *tp = &F5_PTR_GET(o->parts_ptr, IkHeadLookPart)[o->ik_target_idx];
            if (vx == IK_TARGET_SELF_IDX) {
                tp = &F5_PTR_GET(actor->parts_ptr, IkHeadLookPart)[actor->ik_target_idx];
            }
            target_pos = tp->u4C.v;
        }
    }

    ik_calc_aim_yaw_pitch(&p->u4C.v, &target_pos, &aim_rot, actor_yaw + s2);

    if (actor->ik_flags & IK_FLAG_DIRECT_ANGLE) {
        aim_rot.vx = 0;
        aim_rot.vy = s2 + (actor->look_ofs_y + actor_yaw);
        aim_rot.vz = actor->look_ofs_z;
    }

    if (actor->ik_flags & IK_FLAG_SHAKE_YAW) {
        if (actor->look_ofs_z == 0) {
            s16 tmp = actor_yaw - ANGLE_11_25;
            actor->look_ofs_z = 1;
            actor->look_ofs_y = s2 + (p->ik_vel_y + tmp);
        }
        aim_rot.vy = actor->look_ofs_y;
    }

    if (actor->ik_flags & IK_FLAG_LOCK_YAW) {
        aim_rot.vy = s2 + (actor_yaw + p->u4C.s.rot.vy);
    }

    if (actor->ik_flags & IK_FLAG_LOCK_PITCH) {
        aim_rot.vz = p->u4C.s.rot.vz;
    }

    if (actor == target && !(actor->ik_flags & IK_FLAG_FAST_STEP)) {
        aim_rot.vy = s2 + (actor_yaw + p->u4C.s.rot.vy);
        aim_rot.vz = p->u4C.s.rot.vz;
    }

    step = p->ik_rot_z;
    lim = p->ik_vel_y;
    if (actor->ik_flags & IK_FLAG_FAST_STEP) {
        step = p->ik_state;
    }

    {
        s32 diff = aim_rot.vy - actor_yaw - s2;
        if (((diff + lim) & ANGLE_MASK) > (lim * 2)) {
            if (diff & ANGLE_180) {
                aim_rot.vy = (actor_yaw + s2) - lim;
            } else {
                aim_rot.vy = lim + (actor_yaw + s2);
            }
        }
    }

    cur = &p->ik_rot_x;
    {
        s16 d = ((aim_rot.vy - (p->ik_rot_x + (s2 + (actor_yaw + p->u4C.s.rot.vy)))) + step) & ANGLE_MASK;
        p->ik_rot_x -= step;
        if (!(d & ANGLE_180)) {
            p->ik_rot_x += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->ik_rot_x = aim_rot.vy - (s2 + (actor_yaw + p->u4C.s.rot.vy));
            if (actor->ik_flags & IK_FLAG_SHAKE_YAW) {
                s32 t, u, r;
                actor->look_ofs_x--;
                if (actor->look_ofs_x == 0) {
                    actor->ik_flags = IK_FLAG_LOCK_BOTH;
                }
                t = actor_yaw + ANGLE_11_25;
                u = actor->look_ofs_y - t;
                r = s2 - u;
                actor->look_ofs_y = s2 + (actor_yaw + r);
            }
        }
    }
    p->u4C.s.rot.vy += *cur;

    if (actor->ik_flags & IK_FLAG_NOD_PITCH) {
        if (actor->look_ofs_z == 0) {
            actor->look_ofs_z = 1;
            actor->look_ofs_y = p->ik_vel_z;
        }
        aim_rot.vz = actor->look_ofs_y;
    }

    step = p->ik_vel_x;
    lim = p->ik_vel_z;
    if (actor->ik_flags & IK_FLAG_FAST_STEP) {
        step = p->ik_sub_state;
    }

    if (((aim_rot.vz + lim) & ANGLE_MASK) > (lim * 2)) {
        if (aim_rot.vz & ANGLE_180) {
            aim_rot.vz = -lim;
        } else {
            aim_rot.vz = lim;
        }
    }

    cur = &p->ik_rot_y;
    {
        s16 d = ((aim_rot.vz - (p->u4C.s.rot.vz + p->ik_rot_y)) + step) & ANGLE_MASK;
        p->ik_rot_y -= step;
        if (!(d & ANGLE_180)) {
            p->ik_rot_y += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->ik_rot_y = aim_rot.vz - p->u4C.s.rot.vz;
            if (actor->ik_flags & IK_FLAG_NOD_PITCH) {
                if (aim_rot.vz != 0) {
                    actor->look_ofs_x--;
                    if (actor->look_ofs_x == 0) {
                        actor->ik_flags = IK_FLAG_LOCK_BOTH;
                    }
                    actor->look_ofs_y = 0;
                }
                if ((actor->ik_flags & IK_FLAG_NOD_PITCH) && aim_rot.vz == 0) {
                    actor->look_ofs_y = p->ik_vel_z;
                }
            }
        }
    }

    p->u4C.s.rot.vz += *cur;
    gte_rot_matrix_yxz(&p->u4C.s.rot, p->local_mtx);
    p->u4C.s.rot.vy -= p->ik_rot_x;
    p->u4C.s.rot.vz -= *cur;
}

void ik_update_head_yaw_only(IkHeadYawActor *actor, s16 actor_yaw) {

    SVEC aim_rot;
    IkYawVec4 target_pos;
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

    if (actor->ik_flags & IK_FLAG_DISABLED) {
        return;
    }
    base = F5_PTR_GET(actor->parts_ptr, IkHeadYawPart);
    p = &base[actor->ik_target_idx];
    other = F5_PTR_GET(actor->target_actor, IkHeadYawActor);
    base_y = base->u4C.s.rot.y;
    sum_y = actor_yaw + base_y;
    op = &F5_PTR_GET(other->parts_ptr, IkHeadYawPart)[other->ik_target_idx];
    target_pos = op->u4C.v;
    ik_calc_aim_yaw_pitch(&p->u4C.s.vx, &target_pos, &aim_rot, sum_y);
    if (actor->ik_flags & IK_FLAG_LOCK_YAW) {
        aim_rot.y = base_y + (actor_yaw + p->u4C.s.rot.y);
    }
    if (actor == other) {
        s16 y = base_y + (actor_yaw + p->u4C.s.rot.y);
        aim_rot.z = 0;
        aim_rot.y = y;
    }
    spd = p->ik_rot_z;
    lim = p->ik_vel_y;
    if (actor->ik_flags & IK_FLAG_FAST_STEP) {
        spd = p->ik_state;
    }
    diff = (aim_rot.y - actor_yaw) - base_y;
    if (((diff + lim) & ANGLE_MASK) > lim * 2) {
        if (diff & ANGLE_180) {
            aim_rot.y = sum_y - lim;
        } else {
            aim_rot.y = lim + sum_y;
        }
    }
    {
        u16 py = p->u4C.s.rot.y;
        cur = p->ik_rot_x;
        next_cur = cur - spd;
        delta = spd + (aim_rot.y - (cur + (base_y + (actor_yaw + py))));
        delta_mod = delta & ANGLE_MASK;
        p->ik_rot_x = next_cur;
        if (!(delta & ANGLE_180)) {
            p->ik_rot_x = next_cur + spd * 2;
        }
        if (delta_mod < ((s16)spd * 2)) {
            p->ik_rot_x = aim_rot.y - (base_y + (actor_yaw + p->u4C.s.rot.y));
        }
    }
    p->u4C.s.rot.y += p->ik_rot_x;
    gte_rot_matrix_yxz(&p->u4C.s.rot, p->local_mtx);
    p->u4C.s.rot.y -= p->ik_rot_x;
}

void ik_calc_head_yaw_offset(IkHeadOfsActor *actor, s16 actor_yaw, u16 *out_yaw_ofs) {

    SVEC aim_rot;
    IkYawVec4 target_pos;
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

    if (actor->ik_flags & IK_FLAG_DISABLED) {
        return;
    }
    other = F5_PTR_GET(actor->target_actor, IkHeadOfsActor);
    idx = actor->ik_target_idx;
    base = F5_PTR_GET(actor->parts_ptr, IkHeadOfsPart);
    base_y = base->u4C.s.rot.y;
    op = &F5_PTR_GET(other->parts_ptr, IkHeadOfsPart)[other->ik_target_idx];
    p = &base[idx];
    target_pos = op->u4C.v;
    ik_calc_aim_yaw_pitch(&p->u4C.s.vx, &target_pos, &aim_rot, (s16)(actor_yaw + base_y));
    if (actor->ik_flags & IK_FLAG_LOCK_YAW) {
        aim_rot.y = base_y + (actor_yaw + p->u4C.s.rot.y);
    }
    if (actor == other) {
        s16 y = base_y + (actor_yaw + p->u4C.s.rot.y);
        aim_rot.z = 0;
        aim_rot.y = y;
    }
    spd = p->ik_rot_z;
    lim = p->ik_vel_y;
    if (actor->ik_flags & IK_FLAG_FAST_STEP) {
        spd = p->ik_state;
    }
    diff = (aim_rot.y - actor_yaw) - base_y;
    if (((diff + lim) & ANGLE_MASK) > lim * 2) {
        if (diff & ANGLE_180) {
            aim_rot.y = (actor_yaw + base_y) - lim;
        } else {
            aim_rot.y = lim + (actor_yaw + base_y);
        }
    }
    {
        u16 py = p->u4C.s.rot.y;
        cur = p->ik_rot_x;
        next_cur = cur - spd;
        delta = spd + (aim_rot.y - (cur + (base_y + (actor_yaw + py))));
        delta_mod = delta & ANGLE_MASK;
        p->ik_rot_x = next_cur;
        if (!(delta & ANGLE_180)) {
            p->ik_rot_x = next_cur + spd * 2;
        }
        if (delta_mod < ((s16)spd * 2)) {
            p->ik_rot_x = aim_rot.y - (base_y + (actor_yaw + p->u4C.s.rot.y));
        }
    }
    *out_yaw_ofs = p->ik_rot_x;
}

void ik_calc_aim_yaw_pitch(void *src_ptr, void *dst_ptr, void *out_ptr, s16 base_yaw) {

    IkPonytailVec3 *src = src_ptr;
    IkPonytailVec3 *dst = dst_ptr;
    SVECTOR *out_rot = out_ptr;
    s32 dx = dst->vx - src->vx;
    s32 dz = dst->vz - src->vz;
    s32 dy = src->vy - dst->vy;
    s32 dist = gte_sqrt_u32(dx * dx + dz * dz);

    if (dz != 0) {
        u32 m = dz & S32_SIGN_BIT;
        s32 b = (m == 0);
        out_rot->vy = (b << 11) + ANGLE_90;
    }
    if (dx != 0) {
        s32 a = ANGLE_360 - gte_ratan((dz << FX_SHIFT) / dx);
        out_rot->vy = (a - (((u32)dx >> 20) & ANGLE_180)) & ANGLE_MASK;
    }
    if (dy != 0) {
        u32 m = dy & S32_SIGN_BIT;
        s32 b = (m == 0);
        out_rot->vz = (b << 11) + ANGLE_270;
    }
    if (dist != 0) {
        out_rot->vz = (ANGLE_360 - gte_ratan((dy << FX_SHIFT) / dist)) & ANGLE_MASK;
    }
}

void ik_update_ponytail_part9(IkPonytailActor *actor) {

    IkPonytailMtxBuf st;
    IkPonytailPart *p;
    IkPonytailPart *p1;
    s16 ang;

    p = F5_PTR_GET(actor->parts_ptr, IkPonytailPart);
    gte_rot_matrix_yxz(&actor->rot_x, actor->world_mtx);
    p1 = p;
    p += 9;
    gte_comp_matrix_asm(actor->world_mtx, p1->local_mtx, st.mat);
    ang = actor->rot_y + p1->rot_y_5a;
    p1->rot_z_5c &= ANGLE_MASK;
    ik_step_pendulum_spring((IkPendulumBone *)p, (IkPendulumMtx *)st.mat, IK_PONYTAIL_LEN, 0, IK_PONYTAIL_STIFF_A, 4, 0, IK_PONYTAIL_LEN, 0, IK_PONYTAIL_STIFF_B, 4, 0, ang);
}

void ik_step_hair_chain_segment(IkHairChainActor *actor, s32 seg_idx, s16 base_yaw) {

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

    tbl = F5_PTR_GET(k_ik_hair_chain_tables[seg_idx], IkHairChainParam);
    parts = F5_PTR_GET(actor->parts, IkHairChainPart);
    cur = &parts[seg_idx + IK_HAIR_CHAIN_BASE_PART];
    if (tbl->param_c == 0) {
        prev = &parts[8];
        base_rot = parts[0].rot.vz + prev->rot.vz;
    } else {
        prev = &parts[seg_idx + IK_HAIR_CHAIN_PREV_PART];
        base_rot = prev->rot.vz;
    }

    m_cur = &cur->mat;
    m_prev = &prev->mat;
    sv1.vx = tbl->seg_len_x * IK_GTE_VEC_PRESCALE;
    sv1.vy = tbl->seg_len_y * IK_GTE_VEC_PRESCALE;
    sv1.vz = 0;
    gte_apply_matrix_asm(m_cur, &sv1, &v1);
    t_cur = cur->mat.t;
    v1.vx = (v1.vx >> 4) + t_cur[0];
    v1.vy = (v1.vy >> 4) + t_cur[1];
    v1.vz = (v1.vz >> 4) + t_cur[2];

    sv0.vx = (u16)cur->trans_x * IK_GTE_VEC_PRESCALE;
    sv0.vy = (u16)cur->trans_y * IK_GTE_VEC_PRESCALE;
    sv0.vz = (u16)cur->trans_z * IK_GTE_VEC_PRESCALE;
    gte_apply_matrix_asm(m_prev, &sv0, &v0);
    t_cur[0] = v0.vx = (v0.vx >> 4) + m_prev->t[0];
    t_cur[1] = v0.vy = (v0.vy >> 4) + m_prev->t[1];
    t_cur[2] = v0.vz = (v0.vz >> 4) + m_prev->t[2];

    sv2.vx = ((u16)v1.vx - (u16)v0.vx) * IK_GTE_VEC_PRESCALE;
    sv2.vy = ((u16)v1.vy - (u16)v0.vy) * IK_GTE_VEC_PRESCALE;
    sv2.vz = ((u16)v1.vz - (u16)v0.vz) * IK_GTE_VEC_PRESCALE;
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(-base_yaw, &mat);
    gte_apply_matrix_asm(&mat, &sv2, &v2);

    {
        s32 tmp = (s32)(fmath_atan2f((f32)v2.vy, (f32)v2.vx) * RAD_TO_ANGLE_SCALE_F);
        ang = ((tbl->rest_ang + (s16)base_rot) - tmp) & ANGLE_MASK;
    }
    if (ang > ANGLE_180) {
        ang -= ANGLE_360;
    }
    if (ang > tbl->max_ang) {
        ang = tbl->max_ang;
    }
    if (ang < tbl->local_mtx) {
        ang = tbl->local_mtx;
    }
    cur->rot.vz = (base_rot - ang) + (ang >> 4);
    cur->rot.vx = 0;
    cur->rot.vy = base_yaw;
    gte_rot_matrix_zyx(&cur->rot, m_cur);
}

void ik_update_hair_chain_all(IkHairAllActor *actor) {

    IkHairAllMtxBuf st;
    IkHairAllPart *p1;
    IkHairAllPart *p2;
    s16 ang;

    p1 = F5_PTR_GET(actor->parts_ptr, IkHairAllPart);
    p2 = (IkHairAllPart *)((u8 *)p1 + (IK_HAIR_PART_OFS | ((F5_PTR_ADDR(p1) << 1) & 1U)));
    if (!(actor->flags & IK_ACTOR_SKIP_ROOT_MTX_FLAG)) {
        gte_rot_matrix_yxz(&actor->rot_x, actor->world_mtx);
    }
    gte_comp_matrix_asm(actor->world_mtx, p1->local_mtx, st.mat);
    do {
        gte_comp_matrix_asm(st.mat, p2->local_mtx, p2->world_mtx_38);
    } while (0);
    ang = p2->rot_y_5a + (actor->rot_y + p1->rot_y_5a);
    p1->rot_z_5c &= ANGLE_MASK;
    if (!(actor->ik_flags & IK_FLAG_DISABLED)) {
        ang += p2->ik_rot_x;
    }
    ik_step_hair_chain_segment((IkHairChainActor *)actor, 0, ang);
    ik_step_hair_chain_segment((IkHairChainActor *)actor, 1, ang);
    ik_step_hair_chain_segment((IkHairChainActor *)actor, 2, ang);
    ik_step_hair_chain_segment((IkHairChainActor *)actor, 3, ang);
}

void ik_update_coat_tail_part(IkCoatTailActor *actor) {

    u8 pad[128];
    u8 *s1;
    IkCoatTailPart *s2;
    u8 *s0;
    s16 ang;

    s2 = F5_PTR_GET(actor->parts_ptr, IkCoatTailPart);
    s1 = (u8 *)s2;
    s1 += IK_COAT_PART_OFS;
    if (!(actor->flags & IK_ACTOR_SKIP_ROOT_MTX_FLAG)) {
        gte_rot_matrix_yxz(&actor->rot_x, actor->world_mtx);
    }
    s0 = s2->world_mtx_38;
    gte_comp_matrix_asm(actor->world_mtx, s2->hdr_e, s0);
    ang = actor->rot_y + s2->rot_y_5a;
    s2->rot_z_5c &= ANGLE_MASK;
    ik_step_pendulum_spring((IkPendulumBone *)s1, (IkPendulumMtx *)s0, IK_COAT_LEN_A, IK_COAT_GRAV_A, IK_COAT_STIFF_A, 4, 0, IK_COAT_LEN_B, 0, IK_COAT_STIFF_B, 6, 0, ang);
}

void ik_step_pendulum_spring(IkPendulumBone *bone, IkPendulumMtx *parent_mtx, s16 len_a, s16 grav_a, s16 stiff_a, s16 damp_a, s16 rest_a, s16 len_b, s16 grav_b, s16 stiff_b, s16 damp_b, s16 rest_b, s16 base_yaw) {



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

    sv.u.xy = (s32)((u16)bone->rot.u.s.x + bone->ik_rot_y) << 16;
    sv.z = (u16)bone->rot.z + bone->ik_rot_x;
    gte_rot_matrix_zyx(&sv, &m1);
    gte_rot_matrix_y(bone->rot.u.s.y, &m1);
    mat = &bone->mat;
    sv.u.xy = (u16)len_a;
    sv.z = 0;
    gte_apply_matrix_asm(&m1, &sv, &v1);
    d = len_b - len_a;
    v1.x += mat->tx;
    v2.x = v1.x + ((d * m1.m[0][1]) >> 12);
    v1.y += mat->ty;
    v2.y = v1.y + grav_b + ((d * m1.m[1][1]) >> 12);
    v1.y += grav_a;
    v1.z += mat->tz;
    v2.z = v1.z + ((d * m1.m[2][1]) >> 12);
    sv.u.s.y = len_b;
    base = F5_PTR_GET(((IkGameStatePendulum *)g_game_state)->pendulum_cfg_ptr, u8);
    gte_comp_matrix_asm(&g_player_world_mtx, base + 8, &m2);
    gte_comp_matrix_asm(&m2, base + IK_PENDULUM_LOCAL_MTX_OFS, base + IK_PENDULUM_WORLD_MTX_OFS);
    m2 = *(IkPendulumMtx *)&k_gte_identity_mtx;
    m2.tx = v1.x;
    m2.ty = v1.y;
    m2.tz = v1.z;
    mirror_calc_rel_matrix(base + IK_PENDULUM_WORLD_MTX_OFS, &m2, &m3);
    sv.u.s.x = bone->prev_tx * IK_GTE_VEC_PRESCALE;
    sv.u.s.y = bone->prev_ty * IK_GTE_VEC_PRESCALE;
    sv.z = bone->prev_tz * IK_GTE_VEC_PRESCALE;
    gte_apply_matrix_asm(parent_mtx, &sv, &v3);
    mat->tx = (v3.x >> 4) + parent_mtx->tx;
    mat->ty = (v3.y >> 4) + parent_mtx->ty;
    mat->tz = (v3.z >> 4) + parent_mtx->tz;
    m1 = *(IkPendulumMtx *)&k_gte_identity_mtx;
    gte_rot_matrix_y(-bone->rot.u.s.y, &m1);
    sv.u.s.x = ((u16)mat->tx - (u16)v1.x) * 4;
    sv.u.s.y = ((u16)mat->ty - (u16)v1.y) * 4;
    sv.z = ((u16)mat->tz - (u16)v1.z) * 4;
    gte_apply_matrix_asm(&m1, &sv, &v3);
    ang1 = ik_atan2_pitch(v3.x, v3.y);
    sv.u.s.x = ((u16)mat->tx - (u16)v2.x) * 4;
    sv.u.s.x = ((u16)mat->ty - (u16)v2.y) * 4;
    sv.z = ((u16)mat->tz - (u16)v2.z) * 4;
    gte_rot_matrix_z(-(bone->rot.z + (s16)bone->ik_rot_x), &m1);
    gte_apply_matrix_asm(&m1, &sv, &v3);
    ang2 = ik_atan2_roll(v3.z * -1, v3.y);
    {
        s32 s = gte_rsin(ang1 - rest_a);
        s32 q = (s16)bone->ik_rot_x / damp_a;
        s32 d1 = (stiff_a * s) >> FX_SHIFT;
        tmp = bone->ik_rot_x - q - d1;
    }
    bone->ik_rot_x = tmp & ANGLE_MASK;
    if (tmp & ANGLE_180) {
        bone->ik_rot_x -= ANGLE_360;
    }
    tmp = (bone->ik_rot_y - ((s16)bone->ik_rot_y / damp_b)) - ((stiff_b * gte_rsin(ang2 - rest_b)) >> FX_SHIFT);
    bone->ik_rot_y = tmp & ANGLE_MASK;
    if (tmp & ANGLE_180) {
        bone->ik_rot_y -= ANGLE_360;
    }
    bone->rot.z = ang1;
    bone->rot.u.xy = (s32)ang2 << 16;
    m1 = *(IkPendulumMtx *)&k_gte_identity_mtx;
    gte_rot_matrix_zyx(&bone->rot, mat);
    bone->rot.u.s.y = base_yaw;
    gte_rot_matrix_y(base_yaw, mat);
}

s16 ik_atan2_pitch(s16 dx, s16 dy) {
    s32 x = dx;
    s32 bit = x & S32_SIGN_BIT;
    s32 is_pos = (bit == 0);
    s32 ret = (is_pos << 11) + ANGLE_270;
    s32 y = -dy;

    if (y != 0) {
        s32 v = gte_ratan((x << FX_SHIFT) / y);
        if (y < 0) {
            if (((u32)y << 1) & 1U) {
                v = 1;
            }
            ret = v + ANGLE_180;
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

s16 ik_atan2_roll(s16 dz, s16 dy) {
    s32 x = dz;
    s32 t = (((u32)x & (S32_SIGN_BIT_U | (((u32)x << 1) & 1U))) == 0);
    s16 r = (t << 11) | ANGLE_90;
    s32 s0 = -dy;
    if (s0 != 0) {
        s32 v = gte_ratan((x << FX_SHIFT) / s0);
        r = v;
        if (s0 < 0) {
            r = -sext16(v);
        }
    }
    return r;
}

void actor_load_room_event_anim(void) {

    F5_PTR_CELL(u16) *tbl;

    if (((EvtAnimGameStateLoad *)g_game_state)->game_status_flg < 0) {
        tbl = F5_PTR_GET(k_actor_room_event_anim_scen_b, F5_PTR_CELL(u16));
    } else {
        tbl = F5_PTR_GET(k_actor_room_event_anim_scen_a, F5_PTR_CELL(u16));
    }
    if (F5_PTR_GET(tbl[((EvtAnimGameStateLoad *)g_game_state)->room_id], u16)[((EvtAnimGameStateLoad *)g_game_state)->stage_id] != INVALID_IDX_U16) {
        F5_PTR_GET(((EvtAnimGameStateLoad *)g_game_state)->stage_info, EvtAnimStageInfo)->room_anim_ptr = ((EvtAnimGameStateLoad *)g_game_state)->event_anim_buf;
        ((EvtAnimGameStateLoad *)g_game_state)->event_anim_buf = F5_PTR_ADDR(rom_load_paired_bundle(F5_PTR_GET(tbl[((EvtAnimGameStateLoad *)g_game_state)->room_id], u16)[((EvtAnimGameStateLoad *)g_game_state)->stage_id], F5_PTR(u32, ((EvtAnimGameStateLoad *)g_game_state)->event_anim_buf)));
    }
}

void actor_bind_room_event_anim(void) {

    u8 *base = F5_PTR_GET(F5_PTR_GET(((EvtAnimGameStateBind *)g_game_state)->stage_info, RoomObj)->room_anim_ptr, u8);

    if (base != NULL) {
        Pair8 *tbl = (Pair8 *)(base + *(s32 *)base);
        u8 cnt = base[7];
        u8 idx = 0;
        do {
            u32 *entry = (u32 *)(base + tbl->a);
            u32 mask = *entry;

            if (((EvtAnimGameStateBind *)g_game_state)->game_status_flg & GAME_STATUS_ALT_FLAG) {
                if (mask & S32_SIGN_BIT_U) {
                    F5_PTR_SET(((EvtAnimGameStateBind *)g_game_state)->evt_anim_tbl, void, entry + 1);
                    F5_PTR_SET(((EvtAnimGameStateBind *)g_game_state)->evt_anim_data, void, base + tbl->b);
                }
            } else {
                if (mask & 1) {
                    F5_PTR_SET(((EvtAnimGameStateBind *)g_game_state)->evt_anim_tbl, void, entry + 1);
                    F5_PTR_SET(((EvtAnimGameStateBind *)g_game_state)->evt_anim_data, void, base + tbl->b);
                }
            }
            mask >>= 1;
            while (mask != 0) {
                if (mask & 1) {
                    if (F5_PTR_GET(((EvtAnimGameStateBind *)g_game_state)->enemy_work_ptrs[idx + 1], EntObj)->flags & 1) {
                        F5_PTR_SET(F5_PTR_GET(((EvtAnimGameStateBind *)g_game_state)->enemy_work_ptrs[idx + 1], EntObj)->wpn_anim_tbl, void, entry + 1);
                        F5_PTR_SET(F5_PTR_GET(((EvtAnimGameStateBind *)g_game_state)->enemy_work_ptrs[idx + 1], EntObj)->wpn_anim_data, void, base + tbl->b);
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

void actor_set_defeated_flag(DefeatedFlagActor *actor) {

    if (((DefeatedFlagGameState *)g_game_state)->room_id >= 3) {
        bitflag_set(&g_enemy_defeated_flags_b, actor->defeated_bit_idx);
    } else if (((DefeatedFlagGameState *)g_game_state)->game_status_flg & GAME_STATUS_ALT_FLAG) {
        bitflag_set(&g_enemy_defeated_flags_b, actor->defeated_bit_idx);
    } else {
        bitflag_set(&g_enemy_defeated_flags_a, actor->defeated_bit_idx);
    }
}

SkinVec16 *skin_init_torso_limb_joints(SkinTorsoActor *actor, SkinVec16 *buf_cursor) {
    return skin_alloc_joint_blend_bufs(actor, (SkinAllocActor *)F5_PTR_GET(actor->parts_ptr, SkinTorsoPart), (SkinJointBlendBuf *)&k_skin_joint_pelvis_l_leg,
        skin_alloc_joint_blend_bufs(actor, (SkinAllocActor *)F5_PTR_GET(actor->parts_ptr, SkinTorsoPart), (SkinJointBlendBuf *)&k_skin_joint_pelvis_r_leg,
        skin_alloc_joint_blend_bufs(actor, (SkinAllocActor *)F5_PTR_GET(actor->parts_ptr, SkinTorsoPart), (SkinJointBlendBuf *)&k_skin_joint_torso_l_arm,
        skin_alloc_joint_blend_bufs(actor, (SkinAllocActor *)F5_PTR_GET(actor->parts_ptr, SkinTorsoPart), (SkinJointBlendBuf *)&k_skin_joint_torso_r_arm,
        skin_alloc_joint_blend_bufs(actor, (SkinAllocActor *)F5_PTR_GET(actor->parts_ptr, SkinTorsoPart), (SkinJointBlendBuf *)&k_skin_joint_pelvis_torso, buf_cursor)))));
}

void skin_update_and_draw_torso(SkinTorsoActor *actor) {

    u8 pad[32];
    SkinTorsoPart *parts;
    u8 *actor_mtx;
    u8 *torso_mtx;
    u8 *root_mtx;

    actor_mtx = actor->world_mtx;
    parts = F5_PTR_GET(actor->parts_ptr, SkinTorsoPart);
    gte_rot_matrix_yxz(actor->rot, actor_mtx);
    root_mtx = parts[0].world_mtx;
    gte_comp_matrix_asm(actor_mtx, parts[0].local_mtx, root_mtx);
    torso_mtx = parts[1].world_mtx;
    gte_comp_matrix_asm(root_mtx, parts[1].local_mtx, torso_mtx);
    gte_comp_matrix_asm(torso_mtx, parts[2].local_mtx, parts[2].world_mtx);
    gte_comp_matrix_asm(torso_mtx, parts[5].local_mtx, parts[5].world_mtx);
    gte_comp_matrix_asm(root_mtx, parts[9].local_mtx, parts[9].world_mtx);
    gte_comp_matrix_asm(root_mtx, parts[12].local_mtx, parts[12].world_mtx);
    skin_blend_joint_vertices((SkinBlendPartsActor *)actor, (SkinBlendModelActor *)parts, (SkinBlendBufArg *)&k_skin_joint_pelvis_torso);
    skin_blend_joint_vertices((SkinBlendPartsActor *)actor, (SkinBlendModelActor *)parts, (SkinBlendBufArg *)&k_skin_joint_torso_r_arm);
    skin_blend_joint_vertices((SkinBlendPartsActor *)actor, (SkinBlendModelActor *)parts, (SkinBlendBufArg *)&k_skin_joint_torso_l_arm);
    skin_blend_joint_vertices((SkinBlendPartsActor *)actor, (SkinBlendModelActor *)parts, (SkinBlendBufArg *)&k_skin_joint_pelvis_r_leg);
    skin_blend_joint_vertices((SkinBlendPartsActor *)actor, (SkinBlendModelActor *)parts, (SkinBlendBufArg *)&k_skin_joint_pelvis_l_leg);
    skin_submit_root_part_dl((SkinRootDlActor *)actor);
}

SkinVec16 *skin_init_single_joint_part(SkinTorsoActor *actor, SkinVec16 *buf_cursor) {
    return skin_alloc_joint_blend_bufs(actor, (SkinAllocActor *)&F5_PTR_GET(actor->parts_ptr, SkinTorsoPart)[2], (SkinJointBlendBuf *)&k_skin_joint_r_elbow, buf_cursor);
}

void skin_update_and_draw_part(SkinTorsoActor *actor) {
    SkinTorsoPart *part;

    part = &F5_PTR_GET(actor->parts_ptr, SkinTorsoPart)[2];
    skin_blend_joint_vertices((SkinBlendPartsActor *)actor, (SkinBlendModelActor *)part, (SkinBlendBufArg *)&k_skin_joint_r_elbow);
    skin_submit_scaled_part_dl((SkinScaledActor *)actor, (SkinScaledBone *)part);
}

s32 skin_init_passthrough(s32 actor_unused, s32 buf_cursor) {
    return buf_cursor;
}

void skin_draw_with_mirror_check(SkinMirrorActor *actor) {

    void *p = F5_PTR_GET(actor->parts_ptr, void);

    skin_blend_joint_vertices((SkinBlendPartsActor *)actor, (SkinBlendModelActor *)p, (SkinBlendBufArg *)&k_skin_joint_mirror_torso);
    skin_submit_scaled_part_dl((SkinScaledActor *)actor, (SkinScaledBone *)p);
    if ((((SkinGameStateMirror *)g_game_state)->game_status_flg & GAME_STATUS_MIRROR_ROOM_FLAG) &&
        (((SkinGameStateMirror *)g_game_state)->mirror_room_flg == 2 || mirror_is_point_visible(F5_PTR_GET(F5_PTR_GET(((SkinGameStateMirror *)g_game_state)->stage_info, SkinStageInfo)->trans_z, u8) + (((SkinGameStateMirror *)g_game_state)->cur_cam_idx << 5), ((SkinGameStateMirror *)g_game_state)->mirror_room_flg, actor->pos_x))) {
        SkinCamMtx saved;
        void *old_p;

        mirror_clone_actor_parts(actor);
        old_p = F5_PTR_GET(actor->parts_ptr, void);
        F5_PTR_SET(actor->parts_ptr, void, F5_PTR_GET(actor->skin_buf_ptr, void));
        skin_blend_joint_vertices((SkinBlendPartsActor *)actor, (SkinBlendModelActor *)p, (SkinBlendBufArg *)&k_skin_joint_mirror_torso);
        saved = g_cam_view_mtx;
        g_cam_view_mtx = g_cam_mirror_view_mtx;
        skin_submit_scaled_part_dl((SkinScaledActor *)actor, (SkinScaledBone *)F5_PTR_GET(actor->parts_ptr, void));
        g_cam_view_mtx = saved;
        F5_PTR_SET(actor->parts_ptr, void, old_p);
    }
}

SkinVec16 *skin_alloc_joint_blend_bufs(void *actor_unused, SkinAllocActor *part_actor, SkinJointBlendBuf *blend_buf, SkinVec16 *out_cursor) {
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

    cnt = blend_buf->count;
    F5_PTR_SET(blend_buf->pos_buf_a, SkinVec16, out_cursor);
    out_cursor += cnt;
    F5_PTR_SET(blend_buf->local_mtx, SkinVec16, out_cursor);
    out_cursor += cnt;
    F5_PTR_SET(blend_buf->trans_x, SkinVec16, out_cursor);
    out_cursor += cnt;
    F5_PTR_SET(blend_buf->trans_y, SkinVec16, out_cursor);
    out_cursor += cnt;
    mdl = F5_PTR_GET(part_actor->model, SkinSrcModel);
    if (F5_PTR_GET(mdl->morph, s32) != NULL) {
        p1 = F5_PTR_GET(mdl->morph, s32);
        p2 = p1;
        p = F5_PTR_GET(mdl->parts, SkinSrcPart);
        for (i = 0; i < mdl->count; i++) {
            sp[i] = F5_PTR_GET(p->verts, SkinSrcVtx);
            p++;
        }
        for (; i < 8; i++) {
            sp[i] = NULL;
        }
        i = *p2++;
        dst = out_cursor;
        off = &blend_buf->world_mtx;
        idxp = F5_PTR_GET(blend_buf->blend_idx_tbl, u16);
        F5_PTR_SET(blend_buf->param_c, SkinVec16, out_cursor);
        p1 += i + 1;
        i = cnt;
        out_cursor += i;
        do {
            SkinGroupPair *e2 = F5_PTR(SkinGroupPair, (u32)(((SkinGroupPair *)p2)[*idxp].vtx_idx * 4) + F5_PTR_ADDR(p1));
            SkinSrcVtx *v = &sp[e2->part_idx][e2->vtx_idx];
            idxp += 2;
            dst->x = v->x + off->x;
            dst->y = v->y + off->y;
            dst->z = v->z + off->z;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = out_cursor;
        off = &blend_buf->pos_y;
        F5_PTR_SET(blend_buf->trans_z, SkinVec16, out_cursor);
        out_cursor += i;
        idxp = F5_PTR_GET(blend_buf->blend_idx_tbl, u16);
        do {
            SkinGroupPair *e2 = F5_PTR(SkinGroupPair, (u32)(((SkinGroupPair *)p2)[*idxp].vtx_idx * 4) + F5_PTR_ADDR(p1));
            SkinSrcVtx *v = &sp[e2->part_idx][e2->vtx_idx];
            idxp += 2;
            dst->x = v->x + off->x;
            dst->y = v->y + off->y;
            dst->z = v->z + off->z;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = out_cursor;
        F5_PTR_SET(blend_buf->slot_param, SkinVec16, out_cursor);
        out_cursor += i;
        idxp = F5_PTR_GET(blend_buf->blend_idx_tbl, u16);
        do {
            SkinGroupPair *e2 = F5_PTR(SkinGroupPair, (u32)(((SkinGroupPair *)p2)[*idxp].vtx_idx * 4) + F5_PTR_ADDR(p1));
            SkinSrcVtx *v = &sp[e2->part_idx][e2->vtx_idx];
            idxp += 2;
            dst->x = off->x + (v->param_c * SKIN_NORMAL_SHIFT_SCALE);
            dst->y = off->y + (v->nrm_y * SKIN_NORMAL_SHIFT_SCALE);
            dst->z = off->z + (v->nrm_z * SKIN_NORMAL_SHIFT_SCALE);
            dst++;
        } while (--i != 0);
    }
    return out_cursor;
}

void skin_blend_joint_vertices(SkinBlendPartsActor *actor, SkinBlendModelActor *model_actor, SkinBlendBufArg *blend_cfg) {

    F5_PTR_CELL(u8) bufs[8];
    SVec3 pos0;
    SVec3 norm0;
    SVec3 pos1;
    SVec3 norm1;
    u32 *base;
    u8 *src0;
    ModelInfo *info;
    u32 *hdr;
    u32 i;

    info = F5_PTR_GET(model_actor->info, ModelInfo);
    if (F5_PTR_GET(info->hdr, u32) != NULL) {
        u32 *src_ptrs = F5_PTR_GET(info->ptrs, u32);
        base = F5_PTR_GET(info->hdr, u32);
        hdr = F5_PTR_GET(info->hdr, u32);
        i = 0;
        if (info->count != 0) {
            do {
                F5_PTR_SET(bufs[i], u8, F5_PTR(u8, *src_ptrs));
                src_ptrs += 4;
                i++;
            } while (i < info->count);
        }
        SKIN_BLEND_SCHED_GUARD(base, i)
        while (i < 8) {
            F5_PTR_SET(bufs[i], u8, NULL);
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
            ent = (BlendEntry *)F5_PTR_GET(blend_cfg->blend_idx_tbl, void);
            src0 = F5_PTR_GET(blend_cfg->hdr_g, u8);
            src2 = F5_PTR_GET(blend_cfg->trans_z, u8);
            src1 = F5_PTR_GET(blend_cfg->slot_param, u8);
            base += i + 1;
            parts = F5_PTR_GET(actor->parts, u8);
            m0 = (SkinBoneTransMtx *)(parts + blend_cfg->hdr_a * SKIN_PART_STRIDE + SKIN_PART_WORLD_MTX_OFS);
            m1 = (SkinBoneTransMtx *)(parts + blend_cfg->buf_b1 * SKIN_PART_STRIDE + SKIN_PART_WORLD_MTX_OFS);
            i = blend_cfg->hdr_b;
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
                } else if (w32 < FX_ONE) {
                    s32 iw;
                    gte_apply_matrix_sv_asm(m1, src2, &pos1);
                    gte_apply_matrix_sv_asm(m1, src1, &norm1);
                    iw = (u16)(FX_ONE - w);
                    p1x = pos1.x;
                    m1tx = m1->tx;
                    pos1.x = p1x + m1tx;
                    pos1.y += m1->ty;
                    pos1.z += m1->tz;
                    pos0.x = (pos0.x * (s32)w32 + pos1.x * iw) >> FX_SHIFT;
                    pos0.y = (pos0.y * (s32)w32 + pos1.y * iw) >> FX_SHIFT;
                    pos0.z = (pos0.z * (s32)w32 + pos1.z * iw) >> FX_SHIFT;
                    norm0.x = (norm0.x * (s32)w32 + norm1.x * iw) >> FX_SHIFT;
                    norm0.y = (norm0.y * (s32)w32 + norm1.y * iw) >> FX_SHIFT;
                    norm0.z = (norm0.z * (s32)w32 + norm1.z * iw) >> FX_SHIFT;
                }
            L_apply:
                {
                    F5_PTR_CELL(u8) *bp = bufs;
                    VtxGrp *g = F5_PTR(VtxGrp, (u32)(ent->grp_idx * 4) + F5_PTR_ADDR(hdr));
                    u16 n = g->count;
                    u16 *idxp = (u16 *)(base + g->off);
                L_inner:
                    if (n != 0) {
                        u16 bi;
                        u16 vi;
                        VtxOut *vo;
                        bi = *idxp++;
                        vi = *idxp;
                        vo = (VtxOut *)(F5_PTR_LOAD((u8 *)bp + ((u32)bi << 2), u8) + vi * SKIN_VTX_STRIDE);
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
            if ((F5_PTR_ADDR(hdr) << 1) & 1U) { u32 a = hdr[1]; p1x = ((s16 *)hdr)[6]; m1tx = ((s16 *)hdr)[4]; base[1] = a; base[2] = p1x; *base = F5_PTR_ADDR(hdr) + m1tx; }
        }
    }
}

void skin_submit_root_part_dl(SkinRootDlActor *actor) {


    s32 tmp_mtx[16];
    u8 *sub = F5_PTR_GET(actor->parts_ptr, u8);

    camutil_noop_d(sub + SKIN_SUB_LIGHT_OFS);
    gte_mul_matrix2_asm(&k_gte_identity_mtx, tmp_mtx);
    if (geom2d_point_in_quad(&actor->pos_x, F5_PTR(void, ((SkinRootDlGameState *)g_game_state)->room_light_ptr)) != 0) {
        if (!(actor->flags & SKIN_ACTOR_HIDE_FLAG)) {
            gte_mtx_to_n64_mtx(&k_gte_identity_mtx, sub + SKIN_SUB_MTX_OFS);
            t64rq_enqueue_skinned_part(sub, &actor->actor_work_buf, NULL);
        }
    }
}

void skin_submit_scaled_part_dl(SkinScaledActor *actor, SkinScaledBone *bone) {


    u8 m0[N64_MTX_BYTES];
    SkinScaledMtx m1;
    SkinScaledMtx m2;
    SkinScaledMtx m3;
    u8 pad_b0[N64_MTX_BYTES];
    SkinScaledVec v;

    if (bone->flags & 1) {
        camutil_noop_d(&F5_PTR_GET(actor->parts_ptr, SkinScaledRootPart)->world_tx);
        gte_mul_matrix2_asm(&k_gte_identity_mtx, m0);

        if (bone->flags & SKIN_BONE_SCALE_LOCAL_FLAG) {
            m1 = bone->mat;
            v.vx = bone->scale_x;
            v.vy = bone->scale_y;
            v.vz = bone->scale_z;
            gte_mtx_scale(&m1, &v);
            gte_mtx_transpose(&bone->mat, &m2);
            m2.t[0] = 0;
            m2.t[1] = 0;
            m2.t[2] = 0;
            m3 = *(SkinScaledMtx *)&k_gte_identity_mtx;
            m3.t[0] = -m1.t[0];
            m3.t[1] = -m1.t[1];
            m3.t[2] = -m1.t[2];
            gte_comp_matrix_asm(&m2, &m3, &m2);
            gte_comp_matrix_asm(&m1, &m2, &m1);
            gte_mul_matrix2_asm(&m1, m0);
        }

        if (bone->flags & SKIN_BONE_SCALE_WORLD_FLAG) {
            m1 = *(SkinScaledMtx *)&k_gte_identity_mtx;
            m1.t[0] = bone->mat.t[0];
            m1.t[1] = bone->mat.t[1];
            m1.t[2] = bone->mat.t[2];
            v.vx = bone->scale_x;
            v.vy = bone->scale_y;
            v.vz = bone->scale_z;
            gte_mtx_scale(&m1, &v);
            m2 = *(SkinScaledMtx *)&k_gte_identity_mtx;
            m2.t[0] = -m1.t[0];
            m2.t[1] = -m1.t[1];
            m2.t[2] = -m1.t[2];
            gte_comp_matrix_asm(&m1, &m2, &m1);
            gte_mul_matrix2_asm(&m1, m0);
        }

        if (geom2d_point_in_quad(&actor->pos_x, F5_PTR(void, ((SkinScaledGameState *)g_game_state)->room_light_ptr)) != 0) {
            if (!(actor->flags & SKIN_ACTOR_HIDE_FLAG)) {
                gte_mtx_to_n64_mtx(m0, &bone->light_mtx_buf);
                t64rq_enqueue_skinned_part(bone, &actor->actor_work_buf, NULL);
            }
        }
    }
    (void)pad_b0;
}
