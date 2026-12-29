/* game/world/omodel_col.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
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

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[8];
    s16 ofs_y;
    u16 r;
    u16 depth_z;
    u16 h;
    u8 pad1C[4];
} OmodelColCylinder;
typedef struct {
    s32 flags;
    u8 pad04[8];
    u8 actor_slot_id;
    u8 last_hit_actor;
    u8 pad0E[0x1A];
    s32 x;
    s32 y;
    s32 z;
    s16 old_x;
    s16 old_y;
    s16 old_z;
    u8 pad3A[0xE6];
    OmodelColCylinder col[11];
    u8 pad280[4];
    s32 count;
} OmodelActorColObj;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[0xA];
    u16 radius;
    u8 pad18[2];
    u16 half_h;
    u8 pad1C[4];
} OmodelPointColBox;
typedef struct {
    u32 flags;
    u8 pad4[0x11C];
    OmodelPointColBox boxes[11];
    u8 pad280[4];
    s32 count;
} OmodelPointColActor;
typedef struct {
    u8 pad0[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(OmodelPointColActor)) end;
    u8 pad18290[0x1AA8];
    F5_PTR_CELL(OmodelPointColActor) list[1];
} OmodelPointColGameState;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[8];
    s16 ofs_y;
    u16 radius;
    u16 pad18;
    u16 half_h;
    s16 ofs_x;
    s16 ofs_z;
} OmodelPosColCylinder;
typedef struct {
    u32 flags;
    u8 pad4[0x11C];
    OmodelPosColCylinder col;
} OmodelPosColActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[4];
    s16 local_x;
    s16 local_z;
    s16 local_y;
    u8 pad16[6];
    s16 rot_ofs_x;
    s16 rot_ofs_z;
} OmodelCylinderElem;
typedef struct {
    u32 flags;
    u8 pad4[0x62];
    s16 yaw;
    u8 pad68[8];
    s32 parent_mtx;
    u8 pad74[0xAC];
    OmodelCylinderElem arr[11];
    u8 pad280[4];
    s32 part_count;
} OmodelCylinderOwner;
typedef struct {
    u32 flags;
    u8 pad0[0xD - 4];
    u8 last_hit_actor;
    u8 pad1[0x28 - 0xE];
    u8 pos_x;
} OmodelResolveActor;
typedef struct {
    u8 pad0[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(OmodelResolveActor)) actor_list_end;
} OmodelResolveGameState;
typedef struct {
    u32 flags;
    u8 pad0[0xD - 4];
    u8 last_hit_actor;
    u16 hit_actor_mask;
    u8 pad1[0x28 - 0x10];
    u8 pos_x;
} OmodelMaskActor;
typedef struct {
    u8 pad0[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(OmodelMaskActor)) actor_list_end;
} OmodelMaskGameState;
typedef struct {
    s32 flags;
    u8 pad_0[0x11C];
    u8 col_pos[2];
    u16 col_x_lo;
    u8 pad_1[0x6];
    u16 col_z_lo;
    u16 col_half_x;
    u8 pad_2[0x74];
    u8 floor_no;
    u8 pad_3[0x9];
    s32 bg_hit_flags;
    s32 bg_hit_type;
    u16 prev_col_x;
    u16 prev_col_z;
    u8 pad_4[0xC8];
    s32 standing_omodel;
} OmodelBgColActor;
typedef struct {
    u8 pad[0x199B8];
    s32 last_bg_hit_type;
} OmodelBgColGameState;
typedef struct {
    u32 flags;
    u8 pad4[6];
    s8 hit_omodel_idx;
    u8 pad0B;
    u8 actor_slot_id;
    u8 last_hit_actor;
    u8 pad0E[0x1A];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[6];
    s16 prev_col_x;
    s16 prev_col_y;
    s16 prev_col_z;
    u8 pad40[0xE0];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u16 col_half_x;
    u16 col_half_z;
    u8 pad130[4];
    s16 col_ofs_y;
    u16 col_size_x;
    u8 pad138[2];
    u16 col_size_y;
    u8 pad13C[0x22C];
} OmodelActorVsObj;
typedef struct {
    u32 flags;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[2];
    s16 prev_y;
    u8 pad38[0xE8];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u16 rx;
    u16 rz;
    u8 pad130[4];
    s16 col_ofs_y;
    u8 pad136[4];
    u16 ry;
} OmodelBoxObj;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0xB8];
    s32 col_pos_x;
    u8 pad124[4];
    s32 col_pos_z;
    u16 col_half_x;
    u16 col_half_z;
    u8 pad130[6];
    u16 col_size_x;
} OmodelPushActor;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} OmodelPosVec3;
typedef struct {
    s32 flags;
    u8 pad04[0x364];
} OmodelClimbEntry;
typedef struct {
    u8 pad0[5];
    s8 sub_state;
    s8 phase;
    s8 step;
    u8 pad08;
    u8 col_mask_hi;
    u8 pad0A[0x1E];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    u16 yaw;
    u8 pad68[0xCE];
    u16 col_size_x;
    u8 pad138[0x6A];
    u8 floor_no;
    u8 pad1A3[0xDD];
    F5_PTR_CELL(OmodelClimbEntry) standing_omodel;
} OmodelPlayerActor;
typedef struct {
    u8 pad0[0x20F48];
    F5_PTR_CELL(OmodelClimbEntry) omodel_end;
} OmodelPlayerGameState;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVEC;
typedef struct {
    s32 x;
    union {
        s32 l;
        struct {
            s16 h;
            s16 l;
        } w;
    } y;
    s32 z;
} VEC;
typedef struct {
    u32 flags;
    u8 pad04[1];
    u8 sub_state;
    s8 phase;
    s8 step;
    u8 char_id;
    u8 col_mask_hi;
    u8 pad0A[0x1E];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    u16 yaw;
    u8 pad68[0xCE];
    u16 col_size_x;
    u8 pad138[0x6A];
    u8 floor_no;
    u8 pad1A3[0xDD];
    F5_PTR_CELL(void) standing_omodel;
    u8 pad284[0x2C];
    u16 climb_yaw;
    u8 pad2B2[0xB6];
} OmodelEnemyClimbObj;
typedef struct {
    u8 pad0[0x19A5C];
    u32 sys_flags_a;
    u8 pad19A60[0x2DC];
    F5_PTR_CELL(OmodelEnemyClimbObj) partner_actor;
    u8 pad19D40[0x7208];
    F5_PTR_CELL(OmodelEnemyClimbObj) omodel_end;
} OmodelEnemyClimbGameState;
typedef struct {
    u8 pad0[0x28];
    union {
        s32 l;
        struct {
            s16 hi;
            u16 lo;
        } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 l;
        struct {
            s16 hi;
            u16 lo;
        } h;
    } pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0xB8];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u16 col_half_x;
    u16 col_half_z;
    u8 pad130[6];
    u16 col_size_x;
} OmodelClimbContactObj;
typedef struct OmodelFindClimbObj {
    s32 flags;
    u8 pad4[0x19E];
    u8 floor_no;
    u8 pad1A3[0xDD];
    F5_PTR_CELL(struct OmodelFindClimbObj) standing_omodel;
    u8 pad284[0xE4];
} OmodelFindClimbObj;
typedef struct {
    u8 pad0[0x20F48];
    F5_PTR_CELL(OmodelFindClimbObj) omodel_end;
} OmodelFindClimbGameState;
typedef struct {
    u16 a[4];
} OmodelClampVec4;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 rz;
    s16 ox;
    s16 oz;
    u8 pad14[2];
    u16 size_x;
    u8 pad18[2];
    u16 h;
} OmodelClampBox;
typedef struct OmodelClampActor OmodelClampActor;
struct OmodelClampActor {
    u32 flags;
    u8 pad04[0x24];
    s32 px;
    u8 pad2C[4];
    s32 pz;
    u8 pad34[6];
    s16 prev_x;
    u8 pad3C[2];
    s16 prev_z;
    u8 pad40[0xE0];
    OmodelClampBox box;
    u16 col_cur_ofs_x;
    u8 pad13E[0x142];
    F5_PTR_CELL(OmodelClampActor) standing_omodel;
    u8 pad284[0xE4];
};
typedef struct {
    u8 pad0[0x20F48];
    F5_PTR_CELL(OmodelClampActor) end;
} OmodelClampGameState;
typedef struct {
    u32 flags;
    u8 pad4[0x11C];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u16 col_half_x;
    u16 col_half_z;
    u8 pad130[0xA];
    u16 col_size_y;
    u8 pad13C[0x22C];
} OmodelStandingObj;
typedef struct {
    u8 pad0[0x20F48];
    F5_PTR_CELL(OmodelStandingObj) omodel_end;
} OmodelStandingGameState;
typedef struct {
    u8 pad0[0x2C];
    s32 pos_y;
    u8 pad30[0x250];
    F5_PTR_CELL(OmodelStandingObj) standing_omodel;
} OmodelStandingActor;
typedef struct {
    s32 col_x;
    s32 col_y;
    s32 col_z;
    u16 half_x;
} OmodelStandingBounds;
typedef struct {
    u32 flags;
    u8 pad4[0x24];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0xEC];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u16 col_half_x;
    u16 col_half_z;
} OmodelPullActor;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;
typedef struct {
    u8 pad0[0x120];
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 rz;
    u8 pad130[0xA];
    u16 ry;
} BoxObj;
typedef struct {
    u8 pad[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(s32)) actor_list_end;
} OmodelPosAllGameState;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;
typedef struct {
    s32 col_x;
    s32 col_y;
    s32 col_z;
    u16 half_x;
    u16 half_z;
    u8 pad10[0xA];
    u16 half_y;
} OmodelFindBox;
typedef struct {
    u32 flags;
    u8 pad4[0x11C];
    OmodelFindBox sub;
    u8 pad13C[0x22C];
} OmodelFindObj;
typedef struct {
    u8 pad0[0x20F48];
    F5_PTR_CELL(OmodelFindObj) omodel_end;
} OmodelFindGameState;
typedef struct {
    u8 data[8];
} OmodelDebugPad8;
typedef struct {
    u8 pad0[16];
    OmodelDebugPad8 s;
    u8 pad1[16];
} OmodelDebugFrame;
typedef struct {
    u8 pad0[12];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} OmodelScrollVtx;
typedef struct {
    F5_PTR_CELL(OmodelScrollVtx) verts;
    u8 pad04[10];
    s16 vtx_count;
} OmodelInitPrim;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(OmodelInitPrim) active_prim;
    F5_PTR_CELL(OmodelInitPrim) base_prim;
} OmodelInitMeshHdr;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(OmodelInitMeshHdr) mesh_hdr;
} OmodelInitModelHdr;
typedef struct {
    u8 pad0[0x40];
    s32 tex_handle_a;
    s32 tex_handle_b;
    s32 vtx_buf;
    F5_PTR_CELL(OmodelInitModelHdr) model_hdr;
    u8 pad50[0xC];
    u16 mesh_id_a;
    u16 mesh_id_b;
    F5_PTR_CELL(void) mesh_ptr;
    s32 mesh_flags;
} OmodelInitDesc;
typedef struct {
    u8 pad0[4];
    s32 render_flags;
    u8 model_type;
    u8 pad09[0x6C - 9];
    u32 tint_color;
    u8 pad70[8];
    u8 part_work[0x40];
    s32 tex_handle_a;
    s32 tex_handle_b;
    s32 vtx_buf;
    F5_PTR_CELL(OmodelInitModelHdr) model_hdr;
    u8 padC8[0xC];
    u16 mesh_id_a;
    u16 mesh_id_b;
    F5_PTR_CELL(void) mesh_ptr;
    s32 mesh_flags;
    u8 padE0[0x290 - 0xE0];
    s32 part_tex_a;
    s32 part_tex_b;
    s32 part_vtx_buf;
    F5_PTR_CELL(OmodelInitModelHdr) part_model_hdr;
    u8 pad2A0[0xC];
    u16 part_mesh_id_a;
    u16 part_mesh_id_b;
    F5_PTR_CELL(void) part_mesh_ptr;
    s32 part_mesh_flags;
    u8 pad2B8[0x364 - 0x2B8];
    F5_PTR_CELL(s16) uv_scroll_cfg;
} OmodelSlotWork;
typedef struct {
    u8 pad0[0x18284];
    s32 vtx_pool_ptr;
    u8 pad18288[0x215F8 - 0x18288];
    u16 stage_no;
    u16 room_no;
} OmodelInitGameState;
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
    u8 pad[0x18538];
    u8 tex_anim_slot;
} OmodelTexAnimGameState;
typedef struct {
    u8 mode;
    u8 frame;
    u8 frame_div;
    u8 num_frames;
} OmodelTexAnimCtrl;
typedef struct {
    s32 flags;
    u8 tip_state;
    u8 pad_5[3];
    u8 model_type;
    u8 pad_9[0x1F];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_z;
    u8 pad_34[0xEE];
    u16 col_x_lo;
    u8 pad_124[6];
    u16 col_z_lo;
    u8 pad_12C[0x76];
    u8 floor_no;
    u8 pad_1A3[5];
    s16 water_y;
    u8 pad_1AA[0xA];
    u16 prev_col_x;
    u16 prev_col_z;
    u8 pad_1B8[0x28];
    u8 push_timer;
    u8 pad_1E1[0x187];
} OmodelUpdateObj;
typedef struct {
    u8 pad_0[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(OmodelUpdateObj)) actor_list_end;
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
    F5_PTR_CELL(OmodelUpdateObj) player_standing_omodel;
    u8 pad_19D04[0x38];
    F5_PTR_CELL(OmodelUpdateObj) enemy_ptr_list[32];
    u8 pad_19DBC[0x1A248 - 0x19DBC];
    OmodelUpdateObj omodel_array[32];
    F5_PTR_CELL(OmodelUpdateObj) omodel_end;
} OmodelUpdateGameState;
typedef struct {
    u8 pad_0[2];
    u8 count;
} OmodelRoomHdr;
typedef struct {
    u8 pad_0[0x1827C];
    F5_PTR_CELL(OmodelRoomHdr) room_hdr;
    u8 pad_18280[0x215F8 - 0x18280];
    s16 stage_no;
    s16 room_no;
    s16 cut_no;
} OmodelRenderGameState;
typedef struct {
    u8 pad_0[0x290];
    s32 cam_clip_quad;
} OmodelClipGameStateHi;
typedef struct {
    s16 scroll_speed;
    s16 scroll_flags;
} OmodelUvScrollCfg;
typedef struct {
    u8 pad_0[0xE];
    s16 vtx_count;
} OmodelRenderPrim;
typedef struct {
    u8 pad_0[8];
    F5_PTR_CELL(OmodelRenderPrim) prim;
} OmodelRenderMeshHdr;
typedef struct {
    u8 pad_0[8];
    F5_PTR_CELL(OmodelRenderMeshHdr) mesh_hdr;
} OmodelRenderModelHdr;
typedef struct {
    s32 part_flags;   /* 0x1E8 */
    u8 pad_4[0xD0 - 4];
    s32 n64_mtx;      /* 0x2B8 */
    u8 pad_D4[0x138 - 0xD4];
    u16 shatter_timer; /* 0x320 */
} OmodelRenderPart;
typedef struct {
    s32 flags;        /* 0x000 */
    u8 pad_4[4];
    u8 model_type;           /* 0x008 */
    u8 pad_9[7];
    s32 draw_flags;         /* 0x010 */
    u8 local_mtx[0x16];    /* 0x014 */
    u16 pos_x_lo;         /* 0x02A */
    u16 pad_2C;
    u16 pos_y_lo;         /* 0x02E */
    u16 pad_30;
    u16 pos_z_lo;         /* 0x032 */
    u16 prev_pos_x;         /* 0x034 */
    u16 prev_pos_y;         /* 0x036 */
    u16 prev_pos_z;         /* 0x038 */
    u16 prev_col_x;         /* 0x03A */
    u16 prev_col_y;         /* 0x03C */
    u16 prev_col_z;         /* 0x03E */
    u8 pad_40[4];
    u8 world_mtx[0x14];    /* 0x044 */
    s32 world_pos_x;         /* 0x058 */
    s32 world_pos_y;         /* 0x05C */
    u8 pad_60[4];
    u8 rot_vec[0xC];     /* 0x064 */
    s32 parent_mtx;         /* 0x070 */
    u8 pad_74[4];
    u8 part_work[0x40];    /* 0x078 */
    F5_PTR_CELL(F5_PTR_CELL(u16)) tex_palette_ptr;       /* 0x0B8 */
    u8 pad_BC[4];
    F5_PTR_CELL(u8) vtx_buf;         /* 0x0C0 */
    F5_PTR_CELL(OmodelRenderModelHdr) model_hdr;       /* 0x0C4 */
    u8 pad_C8[0x122 - 0xC8];
    u16 col_x_lo;        /* 0x122 */
    u16 pad_124;
    u16 col_y_lo;        /* 0x126 */
    u16 pad_128;
    u16 col_z_lo;        /* 0x12A */
    u8 pad_12C[0x1E8 - 0x12C];
    OmodelRenderPart part;     /* 0x1E8 */
    u8 pad_324[0x360 - 0x324];
    s32 uv_scroll_enabled;        /* 0x360 */
    F5_PTR_CELL(OmodelUvScrollCfg) uv_scroll_cfg;     /* 0x364 */
} OmodelRenderObj;
typedef struct {
    u8 pad0[0x4];
    u8 tip_state;
    u8 sub_state;
    u8 pad06[0xE];
    u8 local_mtx[0x14];
    union {
        s32 w;
        struct { s16 hi; s16 lo; } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct { s16 hi; s16 lo; } h;
    } pos_z;
    s16 prev_x;
    s16 prev_y;
    s16 prev_z;
    u8 pad3A[0x2A];
    u8 rot_x[0xBC];
    u8 col_pos_x[0x82];
    s8 floor_no;
    u8 pad1A3[0x5];
    s16 water_y;
} OmodelTipFallObj;
typedef struct {
    u8 pad[0x19AAA];
    s16 player_pos_x_lo;
    u8 pad2[6];
    s16 player_pos_z_lo;
} OmodelTipDirGameState;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x_lo;
    u8 pad1[6];
    s16 pos_z_lo;
    u8 pad2[0x30];
    u16 rot_x;
    u8 pad3[2];
    u16 rot_z;
} OmodelTipDirObj;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad1[0x32];
    u16 yaw;
    u8 pad2[0xB8];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u16 col_half_x;
    u16 col_half_z;
    u16 col_ofs_x;
    u16 col_ofs_z;
    s16 col_ofs_y;
    u16 col_size_x;
    u16 col_size_z;
    u16 col_size_y;
    s16 col_cur_ofs_x;
    s16 col_cur_ofs_z;
} OmodelBoundsObj;
typedef struct {
    u8 pad0[0xC];
    s8 nx;
    s8 ny;
    s8 nz;
    u8 padF[0x21];
} OmodelShatterVtx;
typedef struct {
    F5_PTR_CELL(OmodelShatterVtx) vtx;
    u8 pad4[0xA];
    s16 count;
} OmodelShatterMesh;
typedef struct {
    s32 count;
    u8 pad4[4];
    F5_PTR_CELL(OmodelShatterMesh) meshes;
} OmodelShatterModel;
typedef struct {
    u32 part_flags;
    u8 pad4[0x5C];
    s32 tint_color;
    u8 pad64[0x64];
    F5_PTR_CELL(OmodelShatterModel) model_hdr;
    u8 padCC[0x64];
    s16 shatter_yaw;
    s16 shatter_vel_y;
    s16 shatter_param_a;
    s16 shatter_param_b;
    u16 shatter_flags;
    u8 pad13A[2];
    s16 shatter_timer;
} OmodelShatterPart;
typedef struct {
    u8 pad0[0x66];
    u16 yaw;
    u8 pad68[0x58];
    s32 vtx_buf;
    u8 padC4[0x124];
    OmodelShatterPart part;
} OmodelShatterObj;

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
extern OmodelClipGameStateHi g_game_state_hi;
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
extern MATRIX *gte_mtx_mul_inplace(void *, MATRIX *);
extern void gte_apply_matrix_asm(MATRIX *, SVECTOR *, VECTOR *);
extern void *memcpy(void *, const void *, unsigned long);
extern void *em_mgr_alloc_mesh_vtx_buf(void *, void *);
extern s32 sca_check_object_collision(OmodelUpdateObj *, s32, s32);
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
extern F5_PTR_CELL(void) g_actor_ptr_list[];
extern u8 g_player_actor[];
extern u32 g_sca_query_hit_flags;
extern OmodelClampVec4 k_omodel_clamp_default_vec;
extern void camutil_rotate_vec_y(s16, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 sca_check_actor_collision(void *, s32, s32, s32);
extern s32 sca_query_floor_ceil_y(void *, s32, s32, s32);
OmodelFindClimbObj *col_find_climb_omodel(OmodelFindClimbObj *actor);
void col_clamp_omodel_x(OmodelClampActor *actor, OmodelClampBox *box_obj, s32 dx, s32 limit_x);
void col_clamp_omodel_z(OmodelClampActor *actor, OmodelClampBox *box_obj, s32 dz, s32 limit_z);
OmodelStandingObj *col_find_standing_omodel(OmodelStandingActor *actor, OmodelStandingBounds *bounds);
s32 col_point_vs_omodel(Vec3i *pos, BoxObj *omodel, s32 margin_xz, s32 check_y);
s32 col_pos_vs_all_actors(void *pos_ptr, s32 *self_actor);
void omodel_tex_anim_step(OmodelTexAnimCtrl *ctrl, s16 *out_uv_ofs, s32 mode);
void omodel_tex_anim_alt_noop(void *ctrl, void *out_slot, s32 mode);
void omodel_tip_fall_update(OmodelTipFallObj *omodel);
void omodel_init_tip_dir(OmodelTipDirObj *omodel);
void omodel_update_bounds(OmodelBoundsObj *omodel);

s32 col_actor_vs_actor(OmodelActorColObj *a0, OmodelActorColObj *a1) {
    OmodelColCylinder *c0;
    OmodelColCylinder *c1;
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
    c0 = a0->col;
    g_omodel_actor_hit_flag = 0;
    g_omodel_actor0_part_rem = a0->count;
outer_loop:
    if (--g_omodel_actor0_part_rem < 0) {
        goto exit_outer;
    }
    c1 = a1->col;
    r0 = c0->r;
    g_omodel_actor1_part_rem = a1->count;
inner_loop:
    if (--g_omodel_actor1_part_rem < 0) {
        goto next_outer;
    }
    rsum = r0 + c1->r;
    dx = c1->x - c0->x;
    if ((u32)(dx + rsum) <= (u32)(rsum * 2)) {
        dz = c1->z - c0->z;
        if ((u32)(dz + rsum) <= (u32)(rsum * 2)) {
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            rsum -= dist;
            if (rsum > 0) {
                hsum = c1->h + c0->h;
                dy = c1->y - c0->y;
                if (-hsum < dy && dy < hsum) {
                    dist++;
                    push_x = (dx * rsum) / dist;
                    push_z = (dz * rsum) / dist;
                    dy = (a1->old_y + c1->ofs_y) - c0->y;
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
                    c1->x += push_x;
                    c1->z += push_z;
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

    OmodelPointColGameState *g = (OmodelPointColGameState *)g_game_state;
    F5_PTR_CELL(OmodelPointColActor) *pp = g->list;

    while (pp != F5_PTR_GET(g->end, F5_PTR_CELL(OmodelPointColActor))) {
        OmodelPointColActor *ent = F5_PTR_GET(*pp, OmodelPointColActor);
        if (ent->flags & 1) {
            if (!(ent->flags & 2)) {
                OmodelPointColBox *box = ent->boxes;
                g_omodel_point_part_rem = ent->count;
loop_box:
                if (--g_omodel_point_part_rem >= 0) {
                    s32 r = radius + box->radius;
                    s32 dx = box->x - pos->x;
                    if ((u32)(dx + r) <= (u32)(r * 2)) {
                        s32 dz = box->z - pos->z;
                        if ((u32)(dz + r) <= (u32)(r * 2)) {
                            r -= gte_sqrt_u32(dx * dx + dz * dz);
                            if (r > 0) {
                                s32 h = box->half_h + half_h;
                                s32 dy = box->y - pos->y;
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

s32 col_pos_vs_actor(Vec32 *pos, OmodelPosColActor *actor_a, OmodelPosColActor *actor_b) {
    OmodelPosColCylinder *s1;
    OmodelPosColCylinder *s2;
    s32 r, dx, dz, hy, dy;

    if ((actor_a->flags | actor_b->flags) & 2) {
        return 0;
    }
    if ((actor_a->flags & actor_b->flags) & COL_FLAG_NO_ACTOR_COL) {
        return 0;
    }
    s1 = &actor_a->col;
    s2 = &actor_b->col;
    r = s1->radius + s2->radius;
    dx = actor_b->col.x - (pos->x + s1->ofs_x);
    dz = s2->z - (pos->z + s1->ofs_z);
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
    dy = s2->y - (pos->y + s1->ofs_y);
    if (dy <= -hy || dy >= hy) {
        return 0;
    }
    return 1;
}

void col_update_actor_cylinders(OmodelCylinderOwner *actor, VECTOR *base_pos) {

    SVECTOR sv;
    VECTOR v;
    MATRIX mat;
    s32 n = actor->part_count;
    OmodelCylinderElem *p = actor->arr;

    while (n != 0) {
        s16 y = actor->yaw;
        sv.vz = 0;
        sv.vx = 0;
        sv.vy = y;
        gte_rot_matrix_yxz(&sv, &mat);
        if (actor->flags & COL_FLAG_HAS_PARENT_MTX) {
            gte_mtx_mul_inplace(F5_PTR(void, actor->parent_mtx), &mat);
        }
        sv.vx = p->local_x;
        sv.vy = p->local_y;
        sv.vz = p->local_z;
        gte_apply_matrix_asm(&mat, &sv, &v);
        p->rot_ofs_x = v.vx;
        p->rot_ofs_z = v.vz;
        p->x = base_pos->vx + v.vx;
        p->y = base_pos->vy + v.vy;
        p->z = base_pos->vz + v.vz;
        p++;
        n--;
    }
}

void col_resolve_actor_all(OmodelResolveActor *actor) {

    F5_PTR_CELL(OmodelResolveActor) *p;

    col_update_actor_cylinders((OmodelCylinderOwner *)actor, (VECTOR *)&actor->pos_x);
    actor->last_hit_actor = INVALID_IDX_U8;
    for (p = (F5_PTR_CELL(OmodelResolveActor) *)g_actor_ptr_list; p != F5_PTR_GET(((OmodelResolveGameState *)g_game_state)->actor_list_end, F5_PTR_CELL(OmodelResolveActor)); p++) {
        OmodelResolveActor *o = F5_PTR_GET(*p, OmodelResolveActor);
        if (actor != o && (o->flags & 1)) {
            col_actor_vs_actor((OmodelActorColObj *)o, (OmodelActorColObj *)actor);
        }
    }
}

void col_resolve_actor_mask(OmodelMaskActor *actor) {

    F5_PTR_CELL(OmodelMaskActor) *p;
    u32 bit;
    u16 flags;

    col_update_actor_cylinders((OmodelCylinderOwner *)actor, (VECTOR *)&actor->pos_x);
    bit = S16_SIGN_BIT;
    actor->last_hit_actor = INVALID_IDX_U8;
    flags = 0;
    for (p = (F5_PTR_CELL(OmodelMaskActor) *)g_actor_ptr_list; p != F5_PTR_GET(((OmodelMaskGameState *)g_game_state)->actor_list_end, F5_PTR_CELL(OmodelMaskActor)); p++) {
        OmodelMaskActor *o = F5_PTR_GET(*p, OmodelMaskActor);
        if (actor != o && (o->flags & 1) && col_actor_vs_actor((OmodelActorColObj *)o, (OmodelActorColObj *)actor) != 0) {
            flags |= bit;
        }
        bit >>= 1;
    }
    actor->hit_actor_mask = flags;
}

void col_check_actor_bg(OmodelBgColActor *actor, s32 col_mask) {

    actor->bg_hit_flags = 0;
    if (!(actor->flags & 8) && (actor->standing_omodel == 0)) {
        actor->flags &= ~COL_FLAG_BG_HIT_CLEAR;
        actor->bg_hit_flags = sca_check_actor_collision(actor->col_pos, actor->col_half_x, 1 << actor->floor_no, col_mask | SCA_COL_FLAG_ACTOR_BG);
        actor->bg_hit_type = ((OmodelBgColGameState *)g_game_state)->last_bg_hit_type;
    }
    actor->prev_col_x = actor->col_x_lo;
    actor->prev_col_z = actor->col_z_lo;
}

static inline void add_x(OmodelActorVsObj *p, s32 dx) {
    if (((u32)dx << 1) & 1U) {
        dx = 0;
    }
    p->col_pos_x += dx;
    p->pos_x += dx;
}

static inline void add_z(OmodelActorVsObj *p, s32 dz) {
    if (((u32)dz << 1) & 1U) {
        dz = 0;
    }
    p->col_pos_z += dz;
    p->pos_z += dz;
}

s32 col_actor_vs_omodel(OmodelActorVsObj *actor, OmodelActorVsObj *omodel, s32 push_mode) {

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
    actor->hit_omodel_idx = (s8)(omodel - (OmodelActorVsObj *)g_omodel_array);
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

s32 col_omodel_vs_omodel(OmodelBoxObj *omodel_a, OmodelBoxObj *omodel_b) {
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
    dx = omodel_b->col_pos_x - omodel_a->col_pos_x;
    dz = omodel_b->col_pos_z - omodel_a->col_pos_z;
    sx = omodel_a->rx + omodel_b->rx;
    sz = omodel_a->rz + omodel_b->rz;
    if ((u32)(dx + sx) > sx * 2) {
        return 0;
    }
    if ((u32)(dz + sz) > sz * 2) {
        return 0;
    }
    dy = omodel_b->col_pos_y - omodel_a->col_pos_y;
    sy = omodel_a->ry + omodel_b->ry;
    in_y = ((u32)(dy + sy) <= sy * 2);
    if (!in_y) {
        return 0;
    }
    ytmp = omodel_b->prev_y + omodel_b->col_ofs_y;
    ytmp -= (omodel_a->prev_y + (a0_134 = omodel_a->col_ofs_y));
    prev_in_y = ((u32)(ytmp + sy) <= sy * 2);
    if ((prev_in_y ^ in_y) & in_y) {
        s32 ny = omodel_a->y + a0_134 - omodel_b->col_ofs_y;
        if (dy < 0) {
            ny--;
            ny -= sy;
        } else {
            ny++;
            ny += sy;
        }
        omodel_b->y = ny;
        if ((F5_PTR_ADDR(omodel_b) << 1) & 1U) { omodel_b->x = ytmp + a0_134 + omodel_a->x + omodel_a->y + omodel_a->z + omodel_b->x; }
        return 1;
    }
    c1 = dx * (s32)sz;
    if (c1 < 0) c1 = -c1;
    c2 = dz * (s32)sx;
    if (c2 < 0) c2 = -c2;
    if (c2 < c1) {
        old_v = omodel_b->x;
        b_v = omodel_a->x;
        if (dx < 0) {
            b_v--;
            n_v = b_v - sx;
        } else {
            b_v++;
            n_v = b_v + sx;
        }
        omodel_b->x = n_v;
        omodel_b->col_pos_x += n_v - old_v;
    } else {
        old_v = omodel_b->z;
        b_v = omodel_a->z;
        if (dz < 0) {
            b_v--;
            n_v = b_v - sz;
        } else {
            b_v++;
            n_v = b_v + sz;
        }
        omodel_b->z = n_v;
        omodel_b->col_pos_z += n_v - old_v;
    }
    return 1;
}

s32 col_check_push_contact(OmodelPushActor *actor, OmodelPushActor *omodel) {

    SVECTOR sv;
    s32 dx, dz;
    s32 wx, wz;
    s32 adx, adz;

    sv.vx = (actor->col_size_x * COL_PUSH_REACH_PCT) / COL_PCT_DENOM + COL_CONTACT_MARGIN;
    sv.vz = 0;
    camutil_rotate_vec_y(actor->yaw, &sv, &sv);
    sv.vx += actor->pos_x;
    sv.vz += actor->pos_z;
    wx = omodel->col_half_x - COL_CONTACT_MARGIN;
    wz = omodel->col_half_z - COL_CONTACT_MARGIN;
    dx = omodel->pos_x - actor->pos_x;
    dz = omodel->pos_z - actor->pos_z;
    if ((u32)(dx + wx) > (u32)(wx * 2) && (u32)(dz + wz) > (u32)(wz * 2)) {
        return 0;
    }
    adx = dx < 0 ? -dx : dx;
    adz = dz < 0 ? -dz : dz;
    if (adz < adx) {
        dx = sv.vx - omodel->col_pos_x;
        dz = actor->pos_z - omodel->col_pos_z;
        wz += actor->col_half_x;
    } else {
        dx = actor->pos_x - omodel->col_pos_x;
        dz = sv.vz - omodel->col_pos_z;
        wx += actor->col_half_x;
    }
    if ((u32)(dx + wx) > (u32)(wx * 2)) {
        return 0;
    }
    return (u32)(dz + wz) <= (u32)(wz * 2);
}

s32 col_pl_check_climb_drop(s32 char_idx) {


    SVECTOR sv;
    OmodelPosVec3 pos;
    s16 rot;
    s32 res;
    OmodelClimbEntry *om;
    OmodelClimbEntry *om2;
    s32 flg;
    s32 h;
    OmodelPlayerActor *pl = (OmodelPlayerActor *)g_player_actor;

    rot = (pl->yaw + ANGLE_45) & ~ANGLE_QUADRANT_MASK;
    if (pl->floor_no < COL_MAX_FLOOR_NO) {
        sv.vx = k_omodel_pl_climb_dist_table[char_idx];
        sv.vz = 0;
        camutil_rotate_vec_y(rot, &sv, &sv);
        pos.x = sv.vx + pl->pos_x;
        pos.y = pl->pos_y - FLOOR_HEIGHT_STEP;
        pos.z = sv.vz + pl->pos_z;
        res = sca_check_actor_collision(&pos, 0, 1 << pl->floor_no, SCA_COL_MASK_CLIMB_PL);
        om = (OmodelClimbEntry *)col_find_climb_omodel((OmodelFindClimbObj *)pl);
        if ((res & 2) || om != NULL) {
            if (pos.y >= (s16)sca_query_floor_ceil_y(&pos, pl->col_size_x, SCA_COL_MASK_CLIMB_PL, 0)) {
                if (!(g_sca_query_hit_flags & 1)) {
                    if (col_pos_vs_all_actors(&pos, (s32 *)pl) == 0) {
                        if (om != NULL) {
                            F5_PTR_SET(pl->standing_omodel, OmodelClimbEntry, om);
                        } else {
                            F5_PTR_SET(pl->standing_omodel, OmodelClimbEntry, NULL);
                        }
                        pl->sub_state = 8;
                        pl->step = 0;
                        pl->phase = 0;
                        return 1;
                    }
                }
            }
        }
    }
    sv.vx = k_omodel_pl_drop_dist_table[char_idx];
    sv.vz = 0;
    camutil_rotate_vec_y(rot, &sv, &sv);
    pos.x = sv.vx + pl->pos_x;
    pos.z = sv.vz + pl->pos_z;
    pos.y = pl->pos_y;
    h = sca_query_floor_ceil_y(&pos, pl->col_size_x, pl->col_mask_hi << 8, 0);
    pos.y = h;
    if (g_sca_query_ceil_y < pos.y) {
        pos.y = g_sca_query_ceil_y;
    }
    flg = sca_check_actor_collision(&pos, 0, 1 << pl->floor_no, pl->col_mask_hi << 8) & 4;
    if (pos.y > pl->pos_y) {
        if (flg != 0 || F5_PTR_GET(pl->standing_omodel, OmodelClimbEntry) != NULL) {
            for (om2 = (OmodelClimbEntry *)g_omodel_array; om2 < F5_PTR_GET(((OmodelPlayerGameState *)g_game_state)->omodel_end, OmodelClimbEntry); om2++) {
                if (om2->flags & 1) {
                    if (!(om2->flags & 2) && om2 != F5_PTR_GET(pl->standing_omodel, OmodelClimbEntry)) {
                        if (col_point_vs_omodel((Vec3i *)&pos, (BoxObj *)om2, pl->col_size_x, 1) != 0) {
                            return 0;
                        }
                        {
                            s16 saved_y = pos.y;
                            pos.y = pl->pos_y;
                            if (col_point_vs_omodel((Vec3i *)&pos, (BoxObj *)om2, pl->col_size_x, 1) != 0) {
                                return 0;
                            }
                            pos.y = saved_y;
                        }
                    }
                }
            }
            if (col_pos_vs_all_actors(&pos, (s32 *)pl) == 0) {
                if (F5_PTR_GET(pl->standing_omodel, OmodelClimbEntry) != NULL) {
                    F5_PTR_SET(pl->standing_omodel, OmodelClimbEntry, NULL);
                }
                pl->sub_state = 8;
                pl->phase = 2;
                pl->step = 0;
                return 1;
            }
        }
    }
    return 0;
}

s32 col_em_check_climb_drop(OmodelEnemyClimbObj *actor) {

    SVEC sv;
    VEC v;
    s16 rot;
    s32 hit;
    OmodelEnemyClimbObj *p;

    rot = (actor->yaw + ANGLE_45) & ANGLE_CARDINAL_MASK;
    if (actor->char_id < COL_PLAYER_CHAR_ID_LIMIT) {
        sv.x = k_omodel_em_climb_dist_table[actor->char_id + COL_PLAYER_CHAR_ID_LIMIT];
    } else {
        sv.x = k_omodel_em_climb_dist_table[actor->char_id - COL_NPC_CHAR_ID_BASE];
    }
    sv.z = 0;
    camutil_rotate_vec_y(rot, &sv, &sv);

    v.x = sv.x + actor->pos_x;
    v.y.l = actor->pos_y - FLOOR_HEIGHT_STEP;
    v.z = sv.z + actor->pos_z;

    if (actor->char_id == COL_CHAR_ID_PARTNER_A || actor->char_id == COL_CHAR_ID_ADA || actor->char_id == COL_CHAR_ID_SHERRY) {
        hit = sca_check_actor_collision(&v, 0, 1 << actor->floor_no, SCA_COL_MASK_PARTNER);
    } else {
        hit = sca_check_actor_collision(&v, 0, 1 << actor->floor_no, SCA_COL_MASK_ENEMY);
    }

    if ((hit & 2) && actor->floor_no < COL_MAX_FLOOR_NO && v.y.l >= (s16)sca_query_floor_ceil_y(&v, actor->col_size_x, actor->col_mask_hi << 8, 0) && !(g_sca_query_hit_flags & 1) && col_pos_vs_all_actors(&v, (s32 *)actor) == 0) {
        if ((((OmodelEnemyClimbGameState *)g_game_state)->sys_flags_a & SYS_FLAG_PARTNER_ACTIVE) && actor == F5_PTR_GET(((OmodelEnemyClimbGameState *)g_game_state)->partner_actor, OmodelEnemyClimbObj)) {
            actor->sub_state = 8;
        } else if (actor->sub_state == 4) {
            actor->sub_state = EM_SUB_CLIMB_WALK;
        } else {
            actor->sub_state = EM_SUB_CLIMB_RUN;
        }
        actor->phase = 0;
        goto ret1;
    }

    if (actor->char_id < COL_PLAYER_CHAR_ID_LIMIT) {
        sv.x = k_omodel_em_drop_dist_table[actor->char_id + COL_PLAYER_CHAR_ID_LIMIT];
    } else {
        sv.x = k_omodel_em_drop_dist_table[actor->char_id - COL_NPC_CHAR_ID_BASE];
    }
    sv.z = 0;
    camutil_rotate_vec_y(rot, &sv, &sv);

    v.x = sv.x + actor->pos_x;
    v.z = sv.z + actor->pos_z;
    v.y.l = actor->pos_y;
    v.y.l = sca_query_floor_ceil_y(&v, actor->col_size_x, actor->col_mask_hi << 8, 0);

    if (actor->char_id == COL_CHAR_ID_PARTNER_A || actor->char_id == COL_CHAR_ID_ADA || actor->char_id == COL_CHAR_ID_SHERRY) {
        hit = sca_check_actor_collision(&v, 0, 1 << actor->floor_no, SCA_COL_MASK_PARTNER);
    } else {
        hit = sca_check_actor_collision(&v, 0, 1 << actor->floor_no, SCA_COL_MASK_ENEMY);
    }

    if (v.y.l > actor->pos_y && (hit & 4)) {
        for (p = (OmodelEnemyClimbObj *)g_omodel_array; p < F5_PTR_GET(((OmodelEnemyClimbGameState *)g_game_state)->omodel_end, OmodelEnemyClimbObj); p++) {
            if (p->flags & 1) {
                if (!(p->flags & 2) && (void *)p != F5_PTR_GET(actor->standing_omodel, void)) {
                    s16 old_y;
                    if (col_point_vs_omodel((Vec3i *)&v, (BoxObj *)p, actor->col_size_x, 1) != 0) {
                        return 0;
                    }
                    old_y = v.y.w.l;
                    v.y.l = actor->pos_y;
                    if (col_point_vs_omodel((Vec3i *)&v, (BoxObj *)p, actor->col_size_x, 1) != 0) {
                        return 0;
                    }
                    v.y.l = old_y;
                }
            }
        }
        if (col_pos_vs_all_actors(&v, (s32 *)actor) == 0) {
            if ((((OmodelEnemyClimbGameState *)g_game_state)->sys_flags_a & SYS_FLAG_PARTNER_ACTIVE) && actor == F5_PTR_GET(((OmodelEnemyClimbGameState *)g_game_state)->partner_actor, OmodelEnemyClimbObj)) {
                actor->sub_state = 8;
            } else if (actor->sub_state == 4) {
                actor->sub_state = EM_SUB_DROP_WALK;
            } else {
                actor->sub_state = EM_SUB_DROP_RUN;
            }
            actor->phase = 2;
ret1:
            actor->step = 0;
            if ((F5_PTR_ADDR(actor) << 1) & 1U) {
                actor->step = 1;
            }
            actor->climb_yaw = actor->yaw;
            return 1;
        }
    }

    return 0;
}

s32 col_check_climb_contact(OmodelClimbContactObj *actor, OmodelClimbContactObj *omodel) {

    SVECTOR sv;
    s32 dx, dz;
    s32 rx, rz;
    s32 ax, az;
    s32 tx, tz;

    sv.vx = (actor->col_size_x * COL_CLIMB_REACH_PCT) / COL_PCT_DENOM + COL_CONTACT_MARGIN;
    sv.vz = 0;
    camutil_rotate_vec_y(actor->yaw, &sv, &sv);
    sv.vx += actor->pos_x.h.lo;
    sv.vz += actor->pos_z.h.lo;
    dx = omodel->pos_x.l - actor->pos_x.l;
    dz = omodel->pos_z.l - actor->pos_z.l;
    rx = omodel->col_half_x - COL_CONTACT_MARGIN;
    rz = omodel->col_half_z - COL_CONTACT_MARGIN;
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
        dx = sv.vx - omodel->col_pos_x;
        dz = actor->pos_z.l - omodel->col_pos_z;
    } else {
        dx = actor->pos_x.l - omodel->col_pos_x;
        dz = sv.vz - omodel->col_pos_z;
    }
    if ((u32)(dx + rx) > (u32)(rx * 2)) {
        return 0;
    }
    return (u32)(dz + rz) <= (u32)(rz * 2);
}

OmodelFindClimbObj *col_find_climb_omodel(OmodelFindClimbObj *actor) {

    OmodelFindClimbObj *p;

    for (p = (OmodelFindClimbObj *)g_omodel_array; p < F5_PTR_GET(((OmodelFindClimbGameState *)g_game_state)->omodel_end, OmodelFindClimbObj); p++) {
        if ((p->flags & OMODEL_FLAG_CLIMBABLE_ACT) == OMODEL_FLAG_CLIMBABLE_ACT && actor->floor_no == p->floor_no && F5_PTR_GET(actor->standing_omodel, struct OmodelFindClimbObj) != p && col_check_climb_contact((OmodelClimbContactObj *)actor, (OmodelClimbContactObj *)p) != 0) {
            return p;
        }
    }
    return (void *)0;
}

void col_clamp_on_omodel(OmodelClampActor *actor, OmodelClampActor *omodel) {

    OmodelClampVec4 arr = k_omodel_clamp_default_vec;
    s32 unused_vec[4];
    OmodelClampBox *b0;
    OmodelClampBox *b1;
    s32 dx_lim;
    s32 dz_lim;
    s32 dx;
    s32 dz;
    u32 out_flags;
    u32 prev_flags;
    OmodelClampActor *p;
    s32 px, pz;
    s32 z_overlap_flags, x_overlap_flags;

    (void)unused_vec;

    arr.a[0] += actor->box.size_x;
    if (actor->flags & COL_FLAG_NO_OMODEL_COL) {
        return;
    }
    if (omodel->flags & 2) {
        return;
    }
    b0 = &actor->box;
    F5_PTR_SET(actor->standing_omodel, OmodelClampActor, (OmodelClampActor *)col_find_standing_omodel((OmodelStandingActor *)actor, (OmodelStandingBounds *)b0));
    if (F5_PTR_GET(actor->standing_omodel, OmodelClampActor) != omodel) {
        return;
    }
    b1 = &omodel->box;
    dz_lim = -(s32)(b0->rx >> 1);
    dx_lim = dz_lim + b1->rx;
    dx = b1->x - b0->x;
    dz_lim += b1->rz;
    dz = b1->z - b0->z;
    out_flags = ((u32)(dx + dx_lim) > (u32)(dx_lim * 2));
    if ((u32)(dz + dz_lim) > (u32)(dz_lim * 2)) {
        out_flags |= 2;
    }
    {
        px = b1->x - (actor->prev_x + b0->ox);
        pz = b1->z - (actor->prev_z + b0->oz);
        prev_flags = ((u32)(px + dx_lim) > (u32)(dx_lim * 2));
        if ((u32)(pz + dz_lim) > (u32)(dz_lim * 2)) {
            prev_flags |= 2;
        }
    }
    if (out_flags & 1) {
        p = (OmodelClampActor *)g_omodel_array;
        while (p < F5_PTR_GET(((OmodelClampGameState *)g_game_state)->end, OmodelClampActor)) {
            OmodelClampBox *pb;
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
            if ((b1->y - b1->h) != (pb->y - pb->h)) {
                goto next_p_1;
            }
            {
                {
                    u16 rz1 = b1->rz;
                    u16 rz_p = pb->rz;
                    s32 l1 = (rz1 + rz_p) - b0->rx;
                    s32 z_p = pb->z;
                    s32 z1 = b1->z;
                    if ((u32)((z_p - z1) + l1) < (u32)(l1 * 2)) {
                        s32 z0 = b0->z;
                        s32 dz_p = z_p - z0;
                        l1 = rz_p;
                        if ((u32)(dz_p + l1) <= (u32)(l1 * 2)) {
                            s32 x1 = b1->x;
                            s32 x_p = pb->x;
                            s32 diff_x = (x1 - x_p) ^ dx;
                            s32 rx_sum = b1->rx + pb->rx + OMODEL_ADJ_GAP_MARGIN;
                            if ((u32)((x_p - x1) + rx_sum) <= (u32)(rx_sum * 2) && diff_x > 0) {
                                s32 l2;
                                l2 = -(s32)(b0->rz >> 1);
                                l1 = l2 + rz1;
                                l2 += rz_p;
                                z_overlap_flags = ((u32)((z1 - z0) + l1) < (u32)(l1 * 2));
                                if ((u32)(dz_p + l2) < (u32)(l2 * 2)) {
                                z_overlap_flags |= 2;
                            }
                            if (z_overlap_flags == 3) {
                                pz = actor->prev_z + b0->oz;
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
                                col_clamp_omodel_z(actor, b1, b1->z - z0, dz_lim);
                                return;
                            }
                            {
                                pz = actor->prev_z + b0->oz;
                                if ((u32)((z1 - pz) + l1) < (u32)(l1 * 2) && (u32)((pb->z - pz) + l2) < (u32)(l2 * 2)) {
                                    col_clamp_omodel_z(actor, b1, dz, dz_lim);
                                    return;
                                }
                                if ((dz ^ (z1 - pb->z)) < 0) {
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
        p = (OmodelClampActor *)g_omodel_array;
        while (p < F5_PTR_GET(((OmodelClampGameState *)g_game_state)->end, OmodelClampActor)) {
            OmodelClampBox *pb;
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
            if ((b1->y - b1->h) != (pb->y - pb->h)) {
                goto next_p_2;
            }
            {
                {
                    u16 rx1 = b1->rx;
                    u16 rx_p = pb->rx;
                    u16 rx0 = b0->rx;
                    s32 l1 = (rx1 + rx_p) - rx0;
                    s32 x_p = pb->x;
                    s32 x1 = b1->x;
                    if ((u32)((x_p - x1) + l1) < (u32)(l1 * 2)) {
                        s32 x0 = b0->x;
                        s32 dx_p = x_p - x0;
                        l1 = rx_p;
                        if ((u32)(dx_p + l1) <= (u32)(l1 * 2)) {
                            s32 z1 = b1->z;
                            s32 z_p = pb->z;
                            s32 diff_z = (z1 - z_p) ^ dz;
                            s32 rz_sum = b1->rz + pb->rz + OMODEL_ADJ_GAP_MARGIN;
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
                                px = actor->prev_x + b0->ox;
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
                                col_clamp_omodel_x(actor, pb, pb->x - x0, dx_lim);
                                return;
                            }
                            {
                                px = actor->prev_x + b0->ox;
                                if ((u32)((x1 - px) + l1) < (u32)(l1 * 2) && (u32)((pb->x - px) + l2) < (u32)(l2 * 2)) {
                                    col_clamp_omodel_x(actor, b1, dx, dx_lim);
                                    return;
                                }
                                if ((dx ^ (x1 - pb->x)) < 0) {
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
        if (dz) { s32 t0, t1; z_overlap_flags = ((OmodelClampActor *)g_omodel_array)[0].flags; t0 = ((OmodelClampActor *)g_omodel_array)[0].px; t1 = ((OmodelClampActor *)g_omodel_array)[0].pz; ((OmodelClampActor *)g_omodel_array)[0].px = (t0 ^ t1) + z_overlap_flags; } else { s32 t0, t1; x_overlap_flags = ((OmodelClampActor *)g_omodel_array)[0].flags; t0 = ((OmodelClampActor *)g_omodel_array)[0].px; t1 = ((OmodelClampActor *)g_omodel_array)[0].pz; ((OmodelClampActor *)g_omodel_array)[0].px = (t0 ^ t1) + x_overlap_flags; }
    }
    out_flags &= prev_flags ^ out_flags;
    if (out_flags & 1) {
        s32 old_x = actor->px;
        s32 base = b1->x - b0->ox;
        s32 new_x;
        if (dx >= 0) {
            new_x = base - dx_lim;
        } else {
            new_x = base + dx_lim;
        }
        actor->px = new_x;
        b0->x += new_x - old_x;
    }
    if (out_flags & 2) {
        s32 old_z = actor->pz;
        s32 base = b1->z - b0->oz;
        s32 new_z;
        if (dz >= 0) {
            new_z = base - dz_lim;
        } else {
            new_z = base + dz_lim;
        }
        actor->pz = new_z;
        b0->z += new_z - old_z;
    }
    F5_PTR_SET(actor->standing_omodel, OmodelClampActor, (OmodelClampActor *)col_find_standing_omodel((OmodelStandingActor *)actor, (OmodelStandingBounds *)b0));
}

void col_clamp_omodel_x(OmodelClampActor *actor, OmodelClampBox *box_obj, s32 dx, s32 limit_x) {
    s32 old_x;
    s32 base_x;
    s32 new_x;
    OmodelClampBox *box;

    box = &actor->box;
    old_x = actor->px;
    base_x = box_obj->x - box->ox;
    if (dx >= 0) {
        new_x = base_x - limit_x;
    } else {
        new_x = base_x + limit_x;
    }
    actor->px = new_x;
    box->x += new_x - old_x;
    F5_PTR_SET(actor->standing_omodel, OmodelClampActor, (OmodelClampActor *)col_find_standing_omodel((OmodelStandingActor *)actor, (OmodelStandingBounds *)box));
}

void col_clamp_omodel_z(OmodelClampActor *actor, OmodelClampBox *box_obj, s32 dz, s32 limit_z) {
    s32 old_z;
    s32 base_z;
    s32 new_z;
    OmodelClampBox *box;

    box = &actor->box;
    old_z = actor->pz;
    base_z = box_obj->z - box->oz;
    if (dz >= 0) {
        new_z = base_z - limit_z;
    } else {
        new_z = base_z + limit_z;
    }
    actor->pz = new_z;
    box->z += new_z - old_z;
    F5_PTR_SET(actor->standing_omodel, OmodelClampActor, (OmodelClampActor *)col_find_standing_omodel((OmodelStandingActor *)actor, (OmodelStandingBounds *)box));
}

OmodelStandingObj *col_find_standing_omodel(OmodelStandingActor *actor, OmodelStandingBounds *bounds) {

    OmodelStandingObj *p;
    s32 r, rx, flags;

    for (p = (OmodelStandingObj *)g_omodel_array; p < F5_PTR_GET(((OmodelStandingGameState *)g_game_state)->omodel_end, OmodelStandingObj); p++) {
        if ((p->flags & OMODEL_FLAG_CLIMBABLE_ACT) != OMODEL_FLAG_CLIMBABLE_ACT) {
            continue;
        }
        if (p->flags & 2) {
            continue;
        }
        if (actor->pos_y != p->col_pos_y - p->col_size_y) {
            continue;
        }
        r = -(s32)(bounds->half_x >> 1);
        rx = r + p->col_half_x;
        r += p->col_half_z;
        flags = ((u32)((p->col_pos_x - bounds->col_x) + rx) > (u32)(rx * 2));
        if ((u32)((p->col_pos_z - bounds->col_z) + r) > (u32)(r * 2)) {
            flags |= 2;
        }
        if (flags == 0) {
            return p;
        }
    }
    return F5_PTR_GET(actor->standing_omodel, OmodelStandingObj);
}

void col_pull_inside_omodel(OmodelPullActor *actor, OmodelPullActor *omodel, s32 unused_param, u32 max_step) {
    s32 dx;
    s32 dz;
    s32 r;
    s32 rx;
    s32 flags;
    u32 d;

    if ((actor->flags & COL_FLAG_NO_OMODEL_COL) || (omodel->flags & 2)) {
        return;
    }
    dx = omodel->col_pos_x - actor->col_pos_x;
    dz = omodel->col_pos_z - actor->col_pos_z;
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
        actor->pos_x -= dx;
        actor->col_pos_x -= dx;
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
        actor->pos_z -= dz;
        actor->col_pos_z -= dz;
    }
}

s32 col_point_vs_omodel(Vec3i *pos, BoxObj *omodel, s32 margin_xz, s32 check_y) {
    s32 dx = pos->x - omodel->x;
    s32 dz = pos->z - omodel->z;
    s32 rx = omodel->rx + margin_xz;
    s32 rz = omodel->rz + margin_xz;

    if ((u32)(dx + rx) > (u32)(rx * 2)) {
        return 0;
    }
    if ((u32)(dz + rz) > (u32)(rz * 2)) {
        return 0;
    }
    if (check_y != 0) {
        s32 dy = pos->y - omodel->y;
        s32 ry = omodel->ry - 1;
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

    F5_PTR_CELL(s32) *p;

    if (*self_actor & 2) {
        return 0;
    }
    for (p = (F5_PTR_CELL(s32) *)g_actor_ptr_list; p != F5_PTR_GET(((OmodelPosAllGameState *)g_game_state)->actor_list_end, F5_PTR_CELL(s32)); p++) {
        s32 *e = F5_PTR_GET(*p, s32);
        if (self_actor != e && (*e & 1) && col_pos_vs_actor((Vec32 *)pos_ptr, (OmodelPosColActor *)self_actor, (OmodelPosColActor *)e) != 0) {
            return 1;
        }
    }
    return 0;
}

OmodelFindObj *col_pos_find_omodel(Vec3 *pos, OmodelFindObj *actor) {

    OmodelFindObj *p;
    OmodelFindBox *s1;
    s32 r0;

    if (actor->flags & COL_FLAG_NO_OMODEL_COL) {
        return NULL;
    }
    s1 = &actor->sub;
    r0 = s1->half_x;
    for (p = (OmodelFindObj *)g_omodel_array; p < F5_PTR_GET(((OmodelFindGameState *)g_game_state)->omodel_end, OmodelFindObj); p++) {
        s32 px, dy, ry, dx, dz, rx, rz;
        if (p->flags & 2) {
            continue;
        }
        px = p->sub.col_x;
        dy = px - pos->y;
        ry = s1->half_y + p->sub.half_y;
        if ((u32)(dy + ry) >= (u32)(ry * 2)) {
            continue;
        }
        dx = px - pos->x;
        dz = p->sub.col_z - pos->z;
        rx = r0 + p->sub.half_x;
        rz = r0 + p->sub.half_z;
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

    OmodelSlotWork *e = &((OmodelSlotWork *)g_omodel_array)[slot_idx];
    s16 *p;
    s16 key;
    s32 tex_b;

    e->tex_handle_a = desc->tex_handle_a;
    e->tex_handle_b = desc->tex_handle_b;
    e->vtx_buf = desc->vtx_buf;
    F5_PTR_SET(e->model_hdr, OmodelInitModelHdr, F5_PTR_GET(desc->model_hdr, OmodelInitModelHdr));
    e->mesh_id_a = desc->mesh_id_a;
    e->mesh_id_b = desc->mesh_id_b;
    e->mesh_flags = desc->mesh_flags;
    F5_PTR_SET(e->mesh_ptr, void, F5_PTR_GET(desc->mesh_ptr, void));

    e->part_tex_a = desc->tex_handle_a;
    e->part_tex_b = desc->tex_handle_b;
    e->part_vtx_buf = desc->vtx_buf;
    F5_PTR_SET(e->part_model_hdr, OmodelInitModelHdr, F5_PTR_GET(desc->model_hdr, OmodelInitModelHdr));
    e->part_mesh_id_a = desc->mesh_id_a;
    e->part_mesh_id_b = desc->mesh_id_b;
    e->part_mesh_flags = desc->mesh_flags;
    F5_PTR_SET(e->part_mesh_ptr, void, F5_PTR_GET(desc->mesh_ptr, void));

    if (F5_PTR_GET(e->model_hdr, OmodelInitModelHdr) != NULL) {
        F5_PTR_SET(e->part_mesh_ptr, void, F5_PTR_GET(F5_PTR_GET(e->model_hdr, OmodelInitModelHdr)->mesh_hdr, OmodelInitMeshHdr));
        ((OmodelInitGameState *)g_game_state)->vtx_pool_ptr = F5_PTR_ADDR(em_mgr_alloc_mesh_vtx_buf(e->part_work, F5_PTR(void, ((OmodelInitGameState *)g_game_state)->vtx_pool_ptr)));
    } else {
        F5_PTR_SET(e->part_mesh_ptr, void, NULL);
    }

    {
        s32 *part_tex_a_ptr = &e->part_tex_a;
        s32 *render_flags_ptr = &e->render_flags;
        *part_tex_a_ptr = desc->tex_handle_a;
        tex_b = desc->tex_handle_b;
        *render_flags_ptr = 0;
    }
    e->tint_color = OMODEL_TINT_NEUTRAL;
    e->mesh_flags = -1;
    e->part_tex_b = tex_b;
    p = k_omodel_slot_preset_table;
    key = ((((OmodelInitGameState *)g_game_state)->stage_no + 1) << 12) + (((OmodelInitGameState *)g_game_state)->room_no * OMODEL_CUTS_PER_ROOM);
    F5_PTR_SET(e->uv_scroll_cfg, s16, NULL);
    while (p[0] != -1) {
        if (p[0] == key && slot_idx == p[1]) {
            F5_PTR_SET(e->uv_scroll_cfg, s16, &p[2]);
            e->model_type = 1;
            break;
        }
        p += 4;
    }

    if (e->model_type == 1) {
        OmodelInitMeshHdr *sub = F5_PTR_GET(F5_PTR_GET(e->model_hdr, OmodelInitModelHdr)->mesh_hdr, OmodelInitMeshHdr);
        OmodelInitPrim *s0 = F5_PTR_GET(sub->base_prim, OmodelInitPrim);
        s32 i;
        OmodelScrollVtx *vp;

        F5_PTR_SET(sub->active_prim, OmodelInitPrim, s0);
        if (e->vtx_buf != 0) {
            memcpy(F5_PTR(void, e->vtx_buf), F5_PTR_GET(s0->verts, OmodelScrollVtx), s0->vtx_count * OMODEL_VTX_STRIDE_BYTES);
        }
        i = s0->vtx_count;
        vp = F5_PTR_GET(s0->verts, OmodelScrollVtx);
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
        slot_idx = ((OmodelTexAnimGameState *)g_game_state)->tex_anim_slot;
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
    OmodelUpdateObj *hit_obj;
    OmodelUpdateObj *p;
    F5_PTR_CELL(OmodelUpdateObj) *ep;

    if (g->sys_flags_b & SYS_FLAG_B_PAUSE_OMODEL) {
        return;
    }
    hit_cnt = 0;
    hit_obj = NULL;
    g->sys_flags_a &= ~SYS_FLAG_A_PUSHING_OMODEL;
    omodel_tex_anim_update();
    omodel_debug_check_noop((s32 *)g_player_actor);

    for (p = g->omodel_array; p != F5_PTR_GET(g->omodel_end, OmodelUpdateObj); p++) {
        if (p->flags & 1) {
            if (p->model_type == 2) {
                omodel_tip_fall_update((OmodelTipFallObj *)p);
            }
            omodel_update_bounds((OmodelBoundsObj *)p);
            p->floor_no = p->pos_y / FLOOR_HEIGHT_NEG;
            if (g->player_sub_state != 1 && g->player_sub_state != PL_SUB_STATE_PUSH_ALT && g->player_sub_state != 2) {
                p->push_timer = 0;
            }
            for (ep = g->enemy_ptr_list; ep != F5_PTR_GET(g->actor_list_end, F5_PTR_CELL(OmodelUpdateObj)); ep++) {
                if (F5_PTR_GET(*ep, OmodelUpdateObj)->flags & 1) {
                    col_actor_vs_omodel((OmodelActorVsObj *)F5_PTR_GET(*ep, OmodelUpdateObj), (OmodelActorVsObj *)p, 0);
                }
            }
            if (p->flags & OMODEL_FLAG_AUTO_PUSH) {
                col_actor_vs_omodel((OmodelActorVsObj *)g->player_actor_buf, (OmodelActorVsObj *)p, 1);
            } else if (p != F5_PTR_GET(g->player_standing_omodel, OmodelUpdateObj)) {
                if (col_actor_vs_omodel((OmodelActorVsObj *)g_player_actor, (OmodelActorVsObj *)p, 2) != 0) {
                    hit_cnt++;
                    if (g->player_floor_no == p->floor_no) {
                        if (col_check_push_contact((OmodelPushActor *)g_player_actor, (OmodelPushActor *)p) != 0) {
                            hit_obj = p;
                        }
                    }
                }
            } else {
                col_clamp_on_omodel((OmodelClampActor *)g->player_actor_buf, (OmodelClampActor *)p);
            }
            if (p->model_type == 2 && p->tip_state == 0 && (sca_check_object_collision(p, SCA_COL_MASK_OMODEL, SCA_OBJ_CHECK_TIP_EDGE) & 4)) {
                omodel_init_tip_dir((OmodelTipDirObj *)p);
                p->tip_state = 1;
            }
        }
        p->water_y = 0;
    }

    if (hit_cnt == 1 && hit_obj != NULL) {
        p = hit_obj;
        if (!(p->flags & 2)) {
            if (p->flags & OMODEL_FLAG_PUSHABLE) {
                s16 sx = p->pos_x.h.lo;
                s16 sz = p->pos_z.h.lo;
                p->push_timer++;
                if (p->push_timer >= 6) {
                    OmodelUpdateObj *q;
                    col_actor_vs_omodel((OmodelActorVsObj *)g->player_actor_buf, (OmodelActorVsObj *)p, 1);
                    if (sca_check_object_collision(p, SCA_COL_MASK_OMODEL, 0) & 1) {
                        p->push_timer = 0;
                        goto restore;
                    }
                    hit_cnt = 0;
                    for (ep = g->enemy_ptr_list; ep != F5_PTR_GET(g->actor_list_end, F5_PTR_CELL(OmodelUpdateObj)); ep++) {
                        if (F5_PTR_GET(*ep, OmodelUpdateObj)->flags & 1) {
                            hit_cnt += col_actor_vs_omodel((OmodelActorVsObj *)F5_PTR_GET(*ep, OmodelUpdateObj), (OmodelActorVsObj *)p, 1);
                        }
                    }
                    for (q = g->omodel_array; q != F5_PTR_GET(g->omodel_end, OmodelUpdateObj); q++) {
                        if (p != q && (q->flags & 1)) {
                            hit_cnt += col_omodel_vs_omodel((OmodelBoxObj *)q, (OmodelBoxObj *)p);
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
                    omodel_update_bounds((OmodelBoundsObj *)p);
                    sca_check_object_collision(p, SCA_COL_MASK_OMODEL, 0);
                }
            }
        }
    }

    for (p = g->omodel_array; p != F5_PTR_GET(g->omodel_end, OmodelUpdateObj); p++) {
        if (p->flags & 1) {
            col_actor_vs_omodel((OmodelActorVsObj *)g->player_actor_buf, (OmodelActorVsObj *)p, 0);
        }
        p->prev_col_x = p->col_x_lo;
        p->prev_col_z = p->col_z_lo;
    }

    if (F5_PTR_GET(g->player_standing_omodel, OmodelUpdateObj) == NULL) {
        g->player_anim_flags &= ~PL_ANIM_FLAG_OMODEL_CLIMB;
    }
}

void omodel_render_all(void) {


    s32 light_mtx[8];
    u32 count;
    s32 stage_room;
    u32 i;
    count = F5_PTR_GET(((OmodelRenderGameState *)g_game_state)->room_hdr, OmodelRoomHdr)->count;
    stage_room = ((((OmodelRenderGameState *)g_game_state)->stage_no + 1) << 12) | (((OmodelRenderGameState *)g_game_state)->room_no << 4) | ((OmodelRenderGameState *)g_game_state)->cut_no;
    if (stage_room == ROOM_CUT_FLICKER_5076) {
        g_omodel_flicker_phase = ((u32)g_omodel_flicker_phase < 5U) ? (g_omodel_flicker_phase + 1) : 0;
    }

    i = 0;
    while (1) {
        OmodelRenderObj *obj;
        OmodelRenderPart *sub;
        if (i >= count) {
            break;
        }
        obj = &((OmodelRenderObj *)g_omodel_array)[i];
        i++;
        if (!(obj->flags & 1)) {
            continue;
        }
        if (obj->flags & OMODEL_FLAG_HIDDEN) {
            continue;
        }
        if (stage_room == ROOM_CUT_PAL_LERP_615C && g_scd_col_chg_anim_timer != 0 && i == 7) {
            u16 *p0 = F5_PTR_GET(*F5_PTR_GET(obj->tex_palette_ptr, F5_PTR_CELL(u16)), u16);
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
                c0 = *p2++;
                c1 = *p1++;
                r = (u32)(((c0 >> 11) * inv) + ((c1 >> 11) * t)) >> FX_SHIFT;
                gr = (u32)((((c0 >> 6) & BIT_MASK_5) * inv) + (((c1 >> 6) & BIT_MASK_5) * t)) >> FX_SHIFT;
                b = (u32)((((c0 >> 1) & BIT_MASK_5) * inv) + (((c1 >> 1) & BIT_MASK_5) * t)) >> FX_SHIFT;
                *p0++ = (r << 11) | (gr << 6) | (b << 1) | 1;
            }
        }

        gte_rot_matrix_yxz(obj->rot_vec, obj->local_mtx);
        gte_comp_matrix_asm(obj->parent_mtx, obj->local_mtx, obj->world_mtx);
        if (obj->model_type == 2) {
            obj->world_pos_y -= OMODEL_TIP_MODEL_Y_OFS;
        }
        camutil_calc_actor_lights(obj->part_work, &obj->world_pos_x);
        gte_mul_matrix0_asm(&g_gte_light_dir_mtx, obj->world_mtx, light_mtx);
        if (i == 2) {
            g_omodel_slot2_render_count++;
        }
        if (obj->model_type == 1) {
            g_t64rq_cur_draw_flags |= 2;
            if (F5_PTR_GET(obj->model_hdr, OmodelRenderModelHdr) != 0) {
                OmodelUvScrollCfg *s364 = F5_PTR_GET(obj->uv_scroll_cfg, OmodelUvScrollCfg);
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
                    p = (s16 *)(F5_PTR_GET(obj->vtx_buf, u8) + 8 + (scroll_flags * 2));
                    n = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(obj->model_hdr, OmodelRenderModelHdr)->mesh_hdr, OmodelRenderMeshHdr)->prim, OmodelRenderPrim)->vtx_count;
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
                        geom2d_point_in_quad(&obj->world_pos_x, F5_PTR(void, g_game_state_hi.cam_clip_quad)) != 0 || (obj->flags & OMODEL_FLAG_ALWAYS_DRAW)) {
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
            if (F5_PTR_GET(obj->model_hdr, OmodelRenderModelHdr) != 0 &&
                (geom2d_point_in_quad(&obj->world_pos_x, F5_PTR(void, g_game_state_hi.cam_clip_quad)) != 0 || (obj->flags & OMODEL_FLAG_ALWAYS_DRAW))) {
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
                    sub->shatter_timer++;
                    if (sub->shatter_timer == OMODEL_SHATTER_MAX_FRAMES) {
                        obj->flags = 0;
                    }
                }
                gte_mtx_to_n64_mtx(obj->world_mtx, &sub->n64_mtx);
                t64rq_enqueue_skinned_part(sub, obj->part_work, NULL);
                g_t64rq_cur_draw_flags &= ~T64RQ_DRAW_FLAG_CLR_MASK;
            }
        }
        obj->prev_pos_x = obj->pos_x_lo;
        obj->prev_pos_y = obj->pos_y_lo;
        obj->prev_pos_z = obj->pos_z_lo;
        obj->prev_col_x = obj->col_x_lo;
        obj->prev_col_y = obj->col_y_lo;
        obj->prev_col_z = obj->col_z_lo;
    }
}

enum OmodelTipState {
    OMODEL_TIP_IDLE          = 0,
    OMODEL_TIP_INIT          = 1,
    OMODEL_TIP_FALLING       = 2,
    OMODEL_TIP_BOUNCE_UP     = 3,
    OMODEL_TIP_BOUNCE_SETTLE = 4
};

void omodel_tip_fall_update(OmodelTipFallObj *omodel) {

    Vec3i pos;

    switch (omodel->tip_state) {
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
        omodel->tip_state = 2;
        omodel->sub_state = 0;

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
        if (++omodel->sub_state >= OMODEL_TIP_FALL_PHASE_CNT) {
            g_omodel_tip_horiz_accel = 0;
            omodel->pos_y += g_omodel_tip_fall_vel_y;
            g_omodel_tip_fall_vel_y += OMODEL_TIP_GRAVITY_Y;
            if (omodel->sub_state == OMODEL_TIP_FALL_PHASE_CNT) {
                s32 floor_y = sca_query_floor_ceil_y(omodel->col_pos_x, OMODEL_TIP_FLOOR_RADIUS, SCA_COL_MASK_OMODEL, 0);
                g_omodel_tip_floor_y = floor_y;
                omodel->prev_x = omodel->pos_x.h.lo;
                omodel->prev_z = omodel->pos_z.h.lo;
                omodel->floor_no = (s16)floor_y / FLOOR_HEIGHT_NEG;
            }
            if (g_omodel_tip_landed_flag == 0) {
                if (omodel->water_y != 0) {
                    if (omodel->water_y < omodel->pos_y) {
                        g_omodel_tip_landed_flag = 1;
                        pos.y = omodel->pos_y;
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
            if (g_omodel_tip_floor_y < omodel->pos_y) {
                omodel->pos_y = g_omodel_tip_floor_y;
                omodel->tip_state = 3;
            }
        } else {
            omodel->pos_y += (s16)(g_omodel_tip_horiz_speed / 3);
        }
        break;

    case OMODEL_TIP_BOUNCE_UP:
        omodel->pos_y -= OMODEL_TIP_BOUNCE_Y;
        omodel->pos_x.w += g_omodel_tip_dir_x * OMODEL_TIP_BOUNCE_XZ;
        omodel->pos_z.w += g_omodel_tip_dir_z * OMODEL_TIP_BOUNCE_XZ;
        g_omodel_tip_rot_delta.x = -(g_omodel_tip_dir_z * OMODEL_TIP_BOUNCE_ROT);
        g_omodel_tip_rot_delta.z = g_omodel_tip_dir_x * OMODEL_TIP_BOUNCE_ROT;
        omodel->tip_state++;
        break;

    case OMODEL_TIP_BOUNCE_SETTLE:
        omodel->pos_y += OMODEL_TIP_BOUNCE_Y;
        omodel->pos_x.w += g_omodel_tip_dir_x * OMODEL_TIP_BOUNCE_XZ;
        omodel->pos_z.w += g_omodel_tip_dir_z * OMODEL_TIP_BOUNCE_XZ;
        g_omodel_tip_rot_delta.x = g_omodel_tip_dir_z * OMODEL_TIP_BOUNCE_ROT;
        g_omodel_tip_rot_delta.z = -(g_omodel_tip_dir_x * OMODEL_TIP_BOUNCE_ROT);
        omodel->tip_state = 0;
        break;
    }
    camutil_extract_euler_angles(&omodel->pos_x.w, omodel->rot_x, omodel->local_mtx, &g_omodel_tip_rot_delta);
}

void omodel_init_tip_dir(OmodelTipDirObj *omodel) {

    s16 dx = omodel->pos_x_lo - ((OmodelTipDirGameState *)g_game_state)->player_pos_x_lo;
    s16 dy = omodel->pos_z_lo - ((OmodelTipDirGameState *)g_game_state)->player_pos_z_lo;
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

void omodel_update_bounds(OmodelBoundsObj *omodel) {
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

void omodel_start_shatter(OmodelShatterObj *omodel) {
    OmodelShatterPart *sub;
    OmodelShatterModel *mdl;
    OmodelShatterMesh *mesh;
    OmodelShatterVtx *vtx;
    s32 i;
    s32 j;
    s32 r;
    s32 val;
    u16 tmp;

    omodel->part.part_flags |= OMODEL_SHATTER_PART_FLAGS;
    tmp = omodel->yaw;
    sub = &omodel->part;
    sub->shatter_param_a = 0;
    sub->shatter_param_b = 0;
    sub->shatter_timer = 0;
    sub->tint_color = OMODEL_SHATTER_TINT_COLOR;
    do { do { sub->shatter_yaw = tmp + ANGLE_180; } while (0); } while (0);
    sub->shatter_flags = OMODEL_SHATTER_INIT_FLAGS;
    sub->shatter_vel_y = OMODEL_SHATTER_INIT_VEL_Y;
    mdl = F5_PTR_GET(sub->model_hdr, OmodelShatterModel);
    mesh = F5_PTR_GET(mdl->meshes, OmodelShatterMesh);
    if (omodel->vtx_buf == 0 || mesh == NULL) {
        if (mesh != NULL) {
            F5_PTR_SET(mdl->meshes, OmodelShatterMesh, NULL);
        }
    } else {
        i = mdl->count;
        for (;;) {
            i--;
            if (i == -1) {
                return;
            }
            vtx = F5_PTR_GET(mesh->vtx, OmodelShatterVtx);
            j = mesh->count;
            for (;;) {
                if (j == 0) {
                    goto next_mesh;
                }
                r = g_lcg_rng_seed * OMODEL_LCG_MUL + OMODEL_LCG_ADD;
                g_lcg_rng_seed = r;
                val = vtx->nx + ((r >> 16) & BIT_MASK_4) - 8;
                if (val >= OMODEL_SHATTER_NORM_LIMIT) val = OMODEL_SHATTER_NORM_LIMIT;
                else if (val < -OMODEL_SHATTER_NORM_LIMIT) val = -OMODEL_SHATTER_NORM_LIMIT;
                vtx->nx = val;

                r = g_lcg_rng_seed * OMODEL_LCG_MUL + OMODEL_LCG_ADD;
                g_lcg_rng_seed = r;
                val = vtx->ny + ((r >> 16) & BIT_MASK_4) - 8;
                if (val >= OMODEL_SHATTER_NORM_LIMIT) val = OMODEL_SHATTER_NORM_LIMIT;
                else if (val < -OMODEL_SHATTER_NORM_LIMIT) val = -OMODEL_SHATTER_NORM_LIMIT;
                vtx->ny = val;

                r = g_lcg_rng_seed * OMODEL_LCG_MUL + OMODEL_LCG_ADD;
                g_lcg_rng_seed = r;
                val = vtx->nz + ((r >> 16) & BIT_MASK_4) - 8;
                if (val >= OMODEL_SHATTER_NORM_LIMIT) val = OMODEL_SHATTER_NORM_LIMIT;
                else if (val < -OMODEL_SHATTER_NORM_LIMIT) val = -OMODEL_SHATTER_NORM_LIMIT;
                vtx->nz = val;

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
