/* game/world/sca_collision.c (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
enum ScaColShape {
    SCA_COL_SHAPE_BOX       = 0,
    SCA_COL_SHAPE_DIAG_SW   = 1,
    SCA_COL_SHAPE_DIAG_SE   = 2,
    SCA_COL_SHAPE_DIAG_NW   = 3,
    SCA_COL_SHAPE_DIAG_NE   = 4,
    SCA_COL_SHAPE_RHOMBUS   = 5,
    SCA_COL_SHAPE_CIRCLE    = 6,
    SCA_COL_SHAPE_CAPSULE_X = 7,
    SCA_COL_SHAPE_CAPSULE_Z = 8,
    SCA_COL_SHAPE_LEDGE     = 9,
    SCA_COL_SHAPE_DROP      = 10,
    SCA_COL_SHAPE_SLOPE     = 11,
    SCA_COL_SHAPE_STAIRS    = 12,
    SCA_COL_SHAPE_CURVE     = 13
};

enum ScaPushoutAxisFlags {
    SCA_PUSHOUT_AXIS_X_OPPOSE  = 1,
    SCA_PUSHOUT_AXIS_Z_OPPOSE  = 2,
    SCA_PUSHOUT_AXIS_XZ_OPPOSE = 3
};

enum ScaRhombusQuad {
    SCA_QUAD_POS_X_POS_Z = 0,
    SCA_QUAD_NEG_X_POS_Z = 1,
    SCA_QUAD_POS_X_NEG_Z = 2,
    SCA_QUAD_NEG_X_NEG_Z = 3
};

enum ScaCapsuleRegion {
    SCA_CAPSULE_REGION_MAX_CAP = 0,
    SCA_CAPSULE_REGION_MIDDLE  = 2,
    SCA_CAPSULE_REGION_MIN_CAP = 3
};

enum ScaRampDir {
    SCA_RAMP_DIR_NEG_X = 0,
    SCA_RAMP_DIR_POS_X = 1,
    SCA_RAMP_DIR_NEG_Z = 2,
    SCA_RAMP_DIR_POS_Z = 3
};

enum ScaDominantFace {
    SCA_DOM_FACE_POS_Y = 0,
    SCA_DOM_FACE_NEG_Y = 1,
    SCA_DOM_FACE_POS_X = 2,
    SCA_DOM_FACE_NEG_X = 3,
    SCA_DOM_FACE_POS_Z = 4,
    SCA_DOM_FACE_NEG_Z = 5
};

enum ScaDominantAxis {
    SCA_DOM_AXIS_Y = 0,
    SCA_DOM_AXIS_X = 1,
    SCA_DOM_AXIS_Z = 2
};

enum ScaRectSide {
    SCA_RECT_SIDE_POS_X = 0,
    SCA_RECT_SIDE_NEG_Z = 1,
    SCA_RECT_SIDE_NEG_X = 2,
    SCA_RECT_SIDE_POS_Z = 3
};

#include "types.h"
#include "re2_constants.h"

#define SCA_QUADRANT_X_SHIFT      31
#define SCA_QUADRANT_Z_SHIFT      30
#define SCA_ACTOR_BE_FLG_PUSHED   0x4000
#define SCA_HIT_BIT_STAIRS        0x10
#define SCA_ATTR_OBJ_SOLID        0x4000
#define SCA_PUSHOUT_MAX_STEP      400
#define SCA_PUSHOUT_MAX_STEP_EXCL 0x191
#define SCA_PUSHOUT_ABORT_STEP    800
#define SCA_DIAG_GRID_DIV         18
#define SCA_FLOOR_STEP_Y          0x708
#define SCA_FLOOR_HALF_Y          900
#define SCA_FLOOR_FINE_STEP_Y     0x64
#define SCA_FLOOR_FINE_SHIFT      11
#define SCA_SLOPE_AXIS_Z_FLAG     0x20
#define SCA_RAMP_DIR_MASK         0x30
#define SCA_STAIR_MARGIN_IN       250
#define SCA_STAIR_SPAN_IN         500
#define SCA_STAIR_MARGIN_OUT      650
#define SCA_STAIR_SPAN_OUT        1300
#define SCA_STAIR_GAME_FLG_ACTIVE 0x40
#define SCA_STAIR_STEP_RUN        540
#define SCA_STAIR_STEP_RISE       450
#define SCA_CURVE_RAMP_SCALE      160
#define SCA_DOMINANT_AXIS_THRESH  0x4000
#define SCA_COLLECT_MAX_ENTRIES   0x20
#define SCA_ATTR_MASK_HI_SHIFT    16
#define SCA_STAIR_EVENT_RTN1      26
#define SCA_CURVE_MIN_PUSH_DIFF   11

/* Unreachable-branch register-pressure hint matching GCC 2.8.1 allocation */
#define SCA_REGALLOC_HINT_PUSHOUT(vx2, vx1, vv200, vv28, vd) do { *(s32 *)256 = (vx2); *(s32 *)260 = (vx2); *(s32 *)264 = (vx2); *(s32 *)268 = (vx2); *(s32 *)512 = (vx1); *(s32 *)516 = (vx1); *(s32 *)520 = (vx1); *(u32 *)768 = (vv200); *(u32 *)772 = (vv200); *(u32 *)776 = (vv200); *(u32 *)780 = (vv200); *(u32 *)784 = (vv200); *(u32 *)788 = (vv200); *(u32 *)792 = (vv200); *(u32 *)796 = (vv200); *(u32 *)800 = (vv200); *(s32 *)1024 = (vv28); *(s32 *)1028 = (vv28); *(s32 *)1032 = (vv28); *(s32 *)1036 = (vv28); *(s32 *)1040 = (vv28); *(s32 *)1044 = (vv28); *(s32 *)1048 = (vv28); *(s32 *)1052 = (vv28); *(s32 *)1280 = (vd); } while (0)

typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
    u16 type;
    u16 mask;
    u32 flags;
} ScaCollEntry;
typedef struct {
    u8 pad0[0x20];
    F5_PTR_CELL(ScaCollEntry) coll;
} ScaRoomCollHdr;
typedef struct {
    u32 be_flag;
    u8 pad04[0x24];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0xB8];
    s32 col_x;
    s32 col_y;
    s32 col_z;
    u16 col_rx;
    u16 col_rz;
    u8 pad130[0xD0];
    u16 hit_pos_x;
    u16 hit_pos_y;
    u16 hit_pos_z;
} ScaCheckActor;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(ScaRoomCollHdr) room;
    u8 pad18280[0x8];
    F5_PTR_CELL(ScaCheckActor) actor;
    u8 pad1828C[0x172C];
    F5_PTR_CELL(ScaCollEntry) hit_list[64];
} ScaCheckGameView;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} ScaCheckPos3;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
    u16 attr;
    u16 floor_info;
    u32 floor_mask;
} ColBox;
typedef struct {
    s16 cx;
    s16 cz;
    u32 count;
} ColHdr;
typedef struct {
    u8 pad0[0x20];
    F5_PTR_CELL(ColBox) boxes;
} RoomData;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(RoomData) room;
} ScaObjColGameView;
typedef struct {
    u32 flags;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0xF8];
    u16 rx;
    u16 rz;
    u8 pad130[0xC];
    s16 ox;
    s16 oz;
    u8 pad140[0x62];
    u8 floor;
} ScaObjColActor;
typedef struct {
    u8 pad0[0x120];
    s32 col_x;
    s32 col_y;
    s32 col_z;
    u16 col_rx;
    u16 col_rz;
    u8 pad130[0x1B4 - 0x130];
    s16 prev_x;
    s16 prev_z;
} ScaBoxPushActor;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} ScaPushBox;
typedef struct {
    u8 pad0[0x120];
    s32 col_x;
    s32 col_y;
    s32 col_z;
    u8 pad12C[0x88];
    s16 prev_x;
    s16 prev_z;
} ScaClampActor;
typedef struct {
    u8 pad0[0x120];
    s32 col_x;
    s32 col_y;
    s32 col_z;
    u8 pad12C[0x88];
    s16 prev_x;
    s16 prev_z;
} ScaDiagActor;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} ScaDiagRect;
typedef struct {
    u8 pad0[0x120];
    s32 col_x;
    s32 col_y;
    s32 col_z;
    u8 pad12C[0x88];
    u16 prev_x;
    u16 prev_z;
} ScaDiagSeActor;
typedef struct {
    u16 x;
    u16 z;
    u16 w;
    u16 d;
} ScaDiagBox;
typedef struct {
    u8 pad0[0x120];
    s32 col_x;
    s32 col_y;
    s32 col_z;
    u8 pad12C[0x88];
    s16 prev_x;
    s16 prev_z;
} ScaDiagNeActor;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} ScaDiagNeRect;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} ScaPoint3;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} ScaBox2d;
typedef struct {
    u8 pad00[0x120];
    s32 x;
    s32 y;
    s32 z;
    u8 pad12C[0x10];
    s16 dx;
    s16 dz;
    u8 pad140[0x74];
    s16 old_x;
    s16 old_z;
} Actor;
typedef struct {
    u16 x;
    u16 z;
    u16 w;
    u16 d;
} ScaRhombusBox;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pos3;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 d;
} ScaRhombusTestBox;
typedef struct {
    u8 pad0[0x120];
    s32 col_x;
    s32 col_y;
    s32 col_z;
} ScaCirclePushActor;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
} ScaCircleEntry;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} ScaCircleTestPos;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
} ScaCircleTestEntry;
typedef struct { u16 x; u16 z; u16 w; u16 h; } ScaCapsuleXRect;
typedef struct { u8 pad0[0x120]; s32 col_x; } ScaCapsuleXActor;
typedef struct { u16 x; u16 z; u16 w; u16 h; } ScaCapsuleXTestRect;
typedef struct { s32 x; } ScaCapsuleXTestPos;
typedef struct { u16 x; u16 z; u16 w; u16 h; } ScaCapsuleZRect;
typedef struct { u8 pad0[0x128]; s32 col_z; } ScaCapsuleZActor;
typedef struct {
    u16 x;
    u16 z;
    u16 w;
    u16 h;
} Rect4;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} ScaCapsuleZTestPos;
typedef struct {
    u8 pad0[0x2C];
    s32 pos_y;
    u8 pad30[0xF0];
    s32 col_x;
    u8 pad124[4];
    s32 col_z;
    u8 pad12C[0x12];
    s16 col_ofs_z;
    u8 pad140[0x62];
    s8 floor_idx;
    u8 pad1A3[0x11];
    s16 prev_x;
    s16 prev_z;
} ScaSlopeActor;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
    u16 attr;
    u16 floor_info;
} ScaSlopeColBox;
typedef struct {
    u32 flags;
    u8 r_no_0;
    u8 r_no_1;
    u8 r_no_2;
    u8 pad07[0x119];
    s32 col_x;
    s32 col_y;
    s32 col_z;
    u8 pad12C[0xC8];
    s16 stair_yaw;
    s16 stair_steps;
    u8 pad1F8[0xE];
    u8 stair_dir;
} ScaStairActor;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
    u16 attr;
    u16 floor_info;
} ScaStairBox;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_flags;
} ScaStairGameView;
typedef struct {
    u8 pad0[0x2C];
    s32 pos_y;
    u8 pad30[0xF8];
    s32 col_z;
    u8 pad12C[0x12];
    s16 col_ofs_z;
} ScaCurveActor;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} ScaCurveBox;
typedef struct {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
    u16 pad8;
    u16 flags;
} ScaSlopeHeightRect;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 d;
    u16 attr;
    u16 flags;
} ScaStairHeightBox;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
    u16 attr;
    u16 floor;
    u32 mask;
} ScaEntry;
typedef struct {
    s16 cx;
    s16 cz;
    s32 count;
    s32 base_y;
    s32 padC;
} ScaHead;
typedef struct {
    u8 pad0[0x20];
    F5_PTR_CELL(ScaHead) sca_entries;
} StagePtr;
typedef struct {
    u32 flags;
    u8 pad4[0x24];
    Vec3i pos;
    u8 pad34[0xF0];
    s32 col_y;
    u8 pad128[0x12];
    u16 col_radius;
    u8 pad13C[0x22C];
} ScaOmodelObj;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(StagePtr) room_data;
    u8 pad18280[0x8CC8];
    F5_PTR_CELL(ScaOmodelObj) omodel_tail;
} ScaFloorQueryGameView;
typedef struct {
    u8 pad0[0xF48];
    F5_PTR_CELL(ScaOmodelObj) omodel_tail;
} ScaFloorQuerySaveHiView;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} ScaEdgeBox2d;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} ScaHitFaceBox;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} ScaAxisVec3s;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} ScaFaceVec3s;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} ScaSideCoordBox;
typedef struct {
    u8 b[8];
} Unaligned8;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 d;
} RectLike;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 d;
    u16 flags;
    u16 y_info;
    s32 mask;
} ColEntry;
typedef struct {
    u32 origin_xz;
    u32 count;
    u32 base_y;
    u32 flags;
} ColHeader;
typedef struct {
    u8 pad00[0x20];
    F5_PTR_CELL(ColEntry) sca_entries;
} ScaLosRoomData;
typedef struct {
    u8 pad00[0x1827C];
    F5_PTR_CELL(ScaLosRoomData) room_data;
} ScaLosGameView;
typedef struct {
    u8 pad0[4];
    s32 count;
    u16 attr;
    u16 floor_info;
    s32 floor_mask;
} CollElem;
typedef struct {
    u8 pad0[0x20];
    F5_PTR_CELL(CollElem) sca_entries;
} ScaCollectRoomData;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(ScaCollectRoomData) room_data;
    u8 pad18280[0x1738];
    F5_PTR_CELL(CollElem) hit_entries[33];
} ScaCollectGameView;

typedef s32 (*ScaPushoutHandlerFn)(ScaCheckActor *, s32, ScaCollEntry *);

extern F5_FPTR_CELL(ScaPushoutHandlerFn) k_sca_pushout_handler_table[];
extern F5_PTR_CELL(ScaCollEntry) g_sca_last_hit_col_ptr[1];
extern s16 g_sca_actor_hit_bits[1];
extern F5_PTR_CELL(F5_PTR_CELL(ScaCollEntry)) g_sca_hit_list_cursor;
extern s32 g_sca_saved_actor_x;
extern s32 g_sca_saved_actor_z;
extern s16 g_sca_object_hit_bits[];
extern ScaOmodelObj g_omodel_array[];
extern ScaFloorQuerySaveHiView g_game_state_save_hi;
extern s32 g_sca_query_floor_y;
extern s32 g_sca_query_hit_flags;
extern s32 g_sca_query_ceil_y;
extern s32 g_sca_query_slope_floor_y;
extern s16 g_sca_min_floor_ceil_y;
extern ScaAxisVec3s k_sca_axis_neg_unit_vec;
extern ScaFaceVec3s k_sca_axis_pos_unit_vec;
extern Unaligned8 k_sca_box_clamp_offset_vec;
extern u8 k_sca_los_solid_shape_flags[];
extern u32 g_sca_raycast_los_mask;
extern u8 g_game_state[];
extern Rect4 g_sca_capsule_circle_tmp;

extern s32 gte_rcos(s16);
extern s32 gte_rsin(s16);
extern s32 gte_ratan2(s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void camutil_rotate_vec_y_mtx(s32, void *, void *, void *);
extern s32 col_point_vs_omodel(Vec3i *, ScaOmodelObj *, s32, s32);
extern void omodel_update_bounds(ScaOmodelObj *);
s32 sca_pushout_box(ScaBoxPushActor *actor, s32 radius, ScaPushBox *box);
s32 sca_apply_pushout_clamp(ScaClampActor *actor, s32 prev_pos_ptr, s32 push_x, s32 push_z);
s32 sca_test_diag_sw(ScaCheckPos3 *pos, s32 radius, ScaPushBox *box);
s32 sca_test_diag_se(ScaCheckPos3 *pos, s32 radius, ScaPushBox *box);
s32 sca_test_diag_nw(ScaCheckPos3 *pos, s32 radius, ScaPushBox *box);
s32 sca_test_diag_ne(ScaPoint3 *pos, s32 radius, ScaBox2d *box);
s32 sca_test_rhombus(Pos3 *pos, s32 radius, ScaRhombusTestBox *box);
s32 sca_test_circle(ScaCircleTestPos *pos, s32 radius, ScaCircleTestEntry *circle);
s32 sca_get_slope_height(s32 pos_x, s32 pos_z, s32 slope_y, ScaSlopeHeightRect *slope);
u16 sca_get_rect_quadrant_side(s32 pt_x, s32 pt_z, s32 rect_x, s32 rect_z, s32 rect_w, s32 rect_h);
u32 sca_get_dominant_axis(void *rot_mtx);
u32 sca_get_dominant_face(void *rot_mtx);
s32 sca_clamp_2d_to_rect_edge(s32 pt_u, s32 pt_v, s32 rect_u, s32 rect_v, s32 rect_w, s32 rect_h, s32 *out_u, s32 *out_v);
s32 sca_get_entry_top_y(ScaCollEntry *entry);
s32 sca_get_entry_bottom_y(ScaCollEntry *entry);

s32 sca_calc_quadrant_mask(s32 pos_x, s32 pos_z, s32 center_x, s32 center_z) {
    return (1 << ((u32) (pos_x - center_x) >> SCA_QUADRANT_X_SHIFT)) << (((u32) (pos_z - center_z) >> SCA_QUADRANT_Z_SHIFT) & 2);
}

s16 sca_check_actor_collision(ScaCheckPos3 *pos, s32 radius, s32 floor_mask, u32 attr_mask) {
    ScaCollEntry *p;
    ScaCollEntry *end;
    ScaCheckActor *actor;
    s32 px, pz;
    u32 lo_mask;
    s32 area_mask;
    ScaCheckGameView *sys;

    sys = (ScaCheckGameView *)g_game_state;
    F5_PTR_SET(g_sca_hit_list_cursor, F5_PTR_CELL(ScaCollEntry), sys->hit_list);
    F5_PTR_STORE(F5_PTR_GET(g_sca_hit_list_cursor, F5_PTR_CELL(ScaCollEntry)), ScaCollEntry, NULL);
    px = pos->x;
    pz = pos->z;
    p = F5_PTR_GET(F5_PTR_GET(sys->room, ScaRoomCollHdr)->coll, ScaCollEntry);
    end = p + ((ColHdr *)p)->count;
    actor = F5_PTR_GET(sys->actor, ScaCheckActor);
    lo_mask = attr_mask & HALFWORD_MASK;
    attr_mask >>= SCA_ATTR_MASK_HI_SHIFT;
    area_mask = sca_calc_quadrant_mask(px, pz, p->x, p->z);
    px += radius;
    pz += radius;
    if ((F5_PTR_ADDR(pos) << 1) & 1U) { g_sca_actor_hit_bits[0] = 1; }
    g_sca_actor_hit_bits[0] = 0;

    goto loop_next;
loop_body:
        if (p->mask & area_mask) {
            if (radius & 1) {
                s32 ang = gte_ratan2((p->z + (p->h >> 1)) - pz, (p->x + (p->w >> 1)) - px) - actor->rot_y;
                s16 a12 = ang & ANGLE_MASK;
                s16 a = a12;
                u16 r1, r0;
                if ((ang & ANGLE_270) == ANGLE_270) {
                    a = ANGLE_360 - a12;
                } else if (ang & ANGLE_180) {
                    a = a12 - ANGLE_180;
                } else if (ang & ANGLE_90) {
                    a = ANGLE_180 - a12;
                }
                r1 = actor->col_rz;
                r0 = actor->col_rx;
                if (r1 < r0) {
                    radius = r1 + (((r0 - r1) * gte_rcos(a)) >> FX_SHIFT);
                } else {
                    radius = r0 + (((r1 - r0) * gte_rsin(a)) >> FX_SHIFT);
                }
                px = pos->x + radius;
                pz = pos->z + radius;
            }
            if (((u32)(px - p->x) < (u32)(p->w + radius * 2)) &&
                ((u32)(pz - p->z) < (u32)(p->h + radius * 2))) {
                u16 t = p->type;
                if ((t & lo_mask) && !(t & attr_mask) && (p->flags & floor_mask)) {
                    F5_PTR_STORE(F5_PTR_GET(g_sca_hit_list_cursor, F5_PTR_CELL(ScaCollEntry)), ScaCollEntry, p);
                    F5_PTR_POSTINC(g_sca_hit_list_cursor, F5_PTR_CELL(ScaCollEntry));
                    F5_PTR_STORE(F5_PTR_GET(g_sca_hit_list_cursor, F5_PTR_CELL(ScaCollEntry)), ScaCollEntry, NULL);
                    if (attr_mask != 0) {
                        g_sca_saved_actor_x = actor->col_x;
                        g_sca_saved_actor_z = actor->col_z;
                        if (F5_FPTR_GET(k_sca_pushout_handler_table[p->type & BIT_MASK_4], ScaPushoutHandlerFn)(actor, radius, p) != 0) {
                            s32 x1, x2, d, v28;
                            u32 v200;
                            x1 = actor->col_x;
                            x2 = g_sca_saved_actor_x;
                            d = x1 - x2;
                            px += d;
                            v28 = actor->pos_x;
                            v28 += d;
                            actor->pos_x = v28;
                            v200 = actor->hit_pos_x;
                            v200 += d;
                            actor->hit_pos_x = v200;
                            x1 = actor->col_z;
                            x2 = g_sca_saved_actor_z;
                            d = x1 - x2;
                            pz += d;
                            g_sca_actor_hit_bits[0] |= 1;
                            x2 = actor->pos_z;
                            x2 += d;
                            actor->pos_z = x2;
                            x1 = actor->hit_pos_z;
                            x1 += d;
                            actor->hit_pos_z = x1;
                            if (d != 0) {
                                if (((u32)floor_mask << 1) & 1U) { SCA_REGALLOC_HINT_PUSHOUT(x2, x1, v200, v28, d); }
                                actor->be_flag |= SCA_ACTOR_BE_FLG_PUSHED;
                            }
                        }
                    } else {
                        s32 ret;
                        switch (p->type & BIT_MASK_4) {
                        case SCA_COL_SHAPE_BOX:
                        case SCA_COL_SHAPE_CAPSULE_X:
                        case SCA_COL_SHAPE_CAPSULE_Z:
                            g_sca_actor_hit_bits[0] |= 1;
                            break;
                        case SCA_COL_SHAPE_DIAG_SW:
                            ret = sca_test_diag_sw((ScaCheckPos3 *)&actor->col_x, radius, (ScaPushBox *)p);
                        or_ret:
                            {
                                u32 v = (u16)g_sca_actor_hit_bits[0];
                                if ((F5_PTR_ADDR(actor) << 1) & 1U) { actor->pos_x = 0; }
                                v |= ret;
                                if ((F5_PTR_ADDR(pos) << 1) & 1U) { actor->pos_z = 0; }
                                g_sca_actor_hit_bits[0] = v;
                            }
                            break;
                        case SCA_COL_SHAPE_DIAG_SE:
                            ret = sca_test_diag_se((ScaCheckPos3 *)&actor->col_x, radius, (ScaPushBox *)p);
                            goto or_ret;
                        case SCA_COL_SHAPE_DIAG_NW:
                            ret = sca_test_diag_nw((ScaCheckPos3 *)&actor->col_x, radius, (ScaPushBox *)p);
                            goto or_ret;
                        case SCA_COL_SHAPE_DIAG_NE:
                            ret = sca_test_diag_ne((ScaPoint3 *)&actor->col_x, radius, (ScaBox2d *)p);
                            goto or_ret;
                        case SCA_COL_SHAPE_RHOMBUS:
                            ret = sca_test_rhombus((Pos3 *)&actor->col_x, radius, (ScaRhombusTestBox *)p);
                            goto or_ret;
                        case SCA_COL_SHAPE_CIRCLE:
                            ret = sca_test_circle((ScaCircleTestPos *)&actor->col_x, radius, (ScaCircleTestEntry *)p);
                            goto or_ret;
                        case SCA_COL_SHAPE_LEDGE:
                            g_sca_actor_hit_bits[0] |= 3;
                            break;
                        case SCA_COL_SHAPE_DROP:
                            g_sca_actor_hit_bits[0] |= 4;
                            break;
                        case SCA_COL_SHAPE_SLOPE:
                            g_sca_actor_hit_bits[0] |= 8;
                            break;
                        case SCA_COL_SHAPE_STAIRS:
                            g_sca_actor_hit_bits[0] |= SCA_HIT_BIT_STAIRS;
                            F5_PTR_SET(g_sca_last_hit_col_ptr[0], ScaCollEntry, p);
                            break;
                        }
                    }
                }
            }
        }
    loop_next:
    if (++p != end) {
        goto loop_body;
    }
    return g_sca_actor_hit_bits[0];
}

s32 sca_check_object_collision(ScaObjColActor *actor, s32 radius, u32 excl_attr_mask) {
    s32 px;
    s32 pz;
    ColBox *p;
    ColBox *end;
    u32 mask;
    u32 fbit;
    s32 w2;
    s32 h2;

    if (actor->flags & 8) {
        return 0;
    }
    px = actor->x + actor->ox;
    pz = actor->z + actor->oz;
    p = F5_PTR_GET(F5_PTR_GET(((ScaObjColGameView *)g_game_state)->room, RoomData)->boxes, ColBox);
    end = p + ((ColHdr *)p)->count;
    mask = sca_calc_quadrant_mask(px, pz, ((ColHdr *)p)->cx, ((ColHdr *)p)->cz);
    {
        u8 fl = actor->floor;
        g_sca_object_hit_bits[0] = 0;
        w2 = actor->rx;
        h2 = actor->rz;
        px += w2;
        pz += h2;
        w2 <<= 1;
        h2 <<= 1;
        fbit = 1 << fl;
    }
    goto loop_cond;
loop_body:
    if ((p->floor_info & mask) &&
        (u32)(px - p->x) < (u32)(p->w + w2) &&
        (u32)(pz - p->z) < (u32)(p->h + h2)) {
        u16 attr = p->attr;
        if ((attr & SCA_ATTR_OBJ_SOLID) && !(attr & excl_attr_mask) && (p->floor_mask & fbit)) {
            if ((attr & BIT_MASK_4) != SCA_COL_SHAPE_DROP) {
                if (excl_attr_mask != 0) {
                    s32 hz = h2 >> 1;
                    sca_pushout_box((ScaBoxPushActor *)actor, hz, (ScaPushBox *)p);
                    px = (actor->x + actor->ox) + (w2 >> 1);
                    pz = (actor->z + actor->oz) + hz;
                }
                g_sca_object_hit_bits[0] |= 1;
            } else {
                g_sca_object_hit_bits[0] |= 4;
            }
        }
    }
loop_cond:
    if (++p != end) {
        goto loop_body;
    }
    if ((F5_PTR_ADDR(actor) << 1) & 1U) {
        mask = (u32)actor->y;
        actor->x = (s32)(F5_PTR_ADDR(end) + F5_PTR_ADDR(end + 1) + F5_PTR_ADDR(end + 2) + fbit + (fbit ^ 1) + mask);
    }
    return g_sca_object_hit_bits[0];
}

s32 sca_resolve_box_overlap(ScaBoxPushActor *actor, s32 radius, ScaPushBox *box) {
    s16 box_x;
    s16 box_z;
    s32 actor_z;
    s32 actor_x;
    s32 neg_push_x;
    s32 neg_push_z;
    s32 push_x;
    s32 push_z;
    u16 radius_x;

    box_x = box->x;
    radius_x = actor->col_rx;
    actor_x = actor->col_x;
    push_x = ((box->w + box_x + radius_x) - actor_x) + 1;
    neg_push_x = ((box_x - radius_x) - actor_x) - 1;
    if (-neg_push_x < push_x) {
        push_x = neg_push_x;
    }
    box_z = box->z;
    actor_z = actor->col_z;
    push_z = ((box->h + box_z + radius) - actor_z) + 1;
    neg_push_z = ((box_z - radius) - actor_z) - 1;
    if (-neg_push_z < push_z) {
        push_z = neg_push_z;
    }
    sca_apply_pushout_clamp((ScaClampActor *)actor, (s32)F5_PTR_ADDR(&actor->prev_x), push_x, push_z);
}

s32 sca_pushout_box(ScaBoxPushActor *actor, s32 radius, ScaPushBox *box) {
    u32 w = actor->col_rx * 2 + box->w;
    u32 h = actor->col_rz * 2 + box->h;
    u32 dx;
    u32 dz;
    u32 flg;
    s32 d;

    dx = (actor->prev_x + actor->col_rx) - box->x;
    flg = (dx >= w) << 1;
    dz = (actor->prev_z + actor->col_rz) - box->z;
    flg |= (dz >= h);
    if (dx == (u32)-1 || dx == w + 1) {
        flg = 2;
    }
    if (dz == (u32)-1 || dz == (box->h + actor->col_rz * 2 + 1)) {
        flg = 1;
    }
    if (flg == 0) {
        return sca_resolve_box_overlap(actor, radius, box);
    }
    if (flg & 2) {
        s32 c;
        d = actor->col_x - actor->prev_x;
        w = actor->col_rx + (box->w >> 1) + 1;
        c = box->x + (box->w >> 1);
        actor->col_x = (d >= 0) ? (c - (s32)w) : (c + (s32)w);
    }
    if (flg & 1) {
        s32 c;
        d = actor->col_z - actor->prev_z;
        h = actor->col_rz + (box->h >> 1) + 1;
        c = box->z + (box->h >> 1);
        actor->col_z = (d >= 0) ? (c - (s32)h) : (c + (s32)h);
    }
    return 1;
}

s32 sca_apply_pushout_clamp(ScaClampActor *actor, s32 prev_pos_ptr, s32 push_x, s32 push_z) {
    u32 flags;
    s32 a, b;

    flags = (u32)(push_x ^ (actor->col_x - actor->prev_x)) >> 31;
    flags |= ((u32)(push_z ^ (actor->col_z - actor->prev_z)) >> 30) & 2;
    switch (flags) {
    case SCA_PUSHOUT_AXIS_X_OPPOSE:
        if (push_x < 0) a = -push_x; else a = push_x;
        if (a <= SCA_PUSHOUT_MAX_STEP) {
            actor->col_x += push_x;
            return 1;
        }
        goto case3;
    case SCA_PUSHOUT_AXIS_Z_OPPOSE:
        if (push_z < 0) a = -push_z; else a = push_z;
        if (a <= SCA_PUSHOUT_MAX_STEP) {
            actor->col_z += push_z;
            return 1;
        }
    case SCA_PUSHOUT_AXIS_XZ_OPPOSE:
    case3:
        if (push_x < 0) a = -push_x; else a = push_x;
        if (push_z < 0) b = -push_z; else b = push_z;
        if (a < b) {
            if (push_x < 0) a = -push_x; else a = push_x;
            if (a > SCA_PUSHOUT_ABORT_STEP) {
                goto reset;
            }
            actor->col_x += push_x;
        } else {
            if (push_z < 0) a = -push_z; else a = push_z;
            if (a > SCA_PUSHOUT_ABORT_STEP) {
                goto reset;
            }
            actor->col_z += push_z;
        }
        return 1;
    default:
        if (push_x < 0) a = -push_x; else a = push_x;
        if (push_z < 0) b = -push_z; else b = push_z;
        if (a < b) {
            actor->col_x += push_x;
        } else {
            actor->col_z += push_z;
        }
        return 1;
    }
reset:
    actor->col_x = actor->prev_x;
    actor->col_z = actor->prev_z;
    return 1;
}

s32 sca_pushout_diag_sw(ScaDiagActor *actor, s32 radius, ScaDiagRect *box) {
    s32 r2 = radius * 2;
    s32 num = (-r2 - box->h) * (actor->col_x - (box->x - radius));
    s32 line_z = num / (box->w + r2);
    s32 rel_z = actor->col_z - (box->h + box->z);
    if (line_z < rel_z) {
        s32 x0_18 = (s16)(box->x / SCA_DIAG_GRID_DIV);
        s32 z1_18 = (box->h + box->z) / SCA_DIAG_GRID_DIV;
        s32 x1_18 = (box->w + box->x) / SCA_DIAG_GRID_DIV;
        s32 z0_18 = (s16)(box->z / SCA_DIAG_GRID_DIV);
        s32 dz18 = z0_18 - z1_18;
        s32 ox_18 = (s16)(actor->prev_x / SCA_DIAG_GRID_DIV);
        s32 dx18 = x1_18 - x0_18;
        s32 oz_18 = (s16)(actor->prev_z / SCA_DIAG_GRID_DIV);

        if (((dz18 * ox_18 - dx18 * oz_18) - x0_18 * z0_18 + x1_18 * z1_18) < 0) {
            if ((u32)(actor->col_x - box->x) < (u32)(box->w + radius) && (u32)(actor->col_z - box->z) < (u32)(box->h + radius)) {
                return sca_pushout_box((ScaBoxPushActor *)actor, radius, (ScaPushBox *)box);
            }
            return 1;
        } else {
            s32 dx, push_x, push_z, ax;
            num = rel_z - line_z;
            dx = ((box->w + radius) * num) / (box->h + radius);
            push_x = (dx * num * num) / (dx * dx + num * num);
            push_z = (dx * dx * num) / (dx * dx + num * num);
            ax = push_x < 0 ? -push_x : push_x;
            if (ax <= SCA_PUSHOUT_MAX_STEP) {
                s32 az = push_z < 0 ? -push_z : push_z;
                if (az <= SCA_PUSHOUT_MAX_STEP) {
                    s32 side = ((actor->col_x / SCA_DIAG_GRID_DIV) - x0_18) * dz18 - ((actor->col_z / SCA_DIAG_GRID_DIV) - z1_18) * dx18;
                    actor->col_x -= push_x;
                    actor->col_z -= push_z;
                    if (side >= 0) {
                        return 1;
                    }
                }
            }
            actor->col_x = actor->prev_x;
            actor->col_z = actor->prev_z;
            return 1;
        }
    }
    return 0;
}

s32 sca_test_diag_sw(ScaCheckPos3 *pos, s32 radius, ScaPushBox *box) {
    s32 diam;
    u16 box_h;

    diam = radius * 2;
    box_h = box->h;
    return ((s32) ((pos->x - (box->x - radius)) * (-(s32) box_h - diam)) / (s32) (box->w + diam)) < (pos->z - (box->z + box_h + radius));
}

s32 sca_pushout_diag_se(ScaDiagSeActor *actor, s32 radius, ScaDiagBox *box) {
    s16 z1 = box->d + box->z;
    s16 z0 = box->z;
    s16 x0 = box->x;
    s32 px = actor->col_x;
    s32 num_z;
    s32 dz;
    s16 x1;
    s32 dx;
    s32 proj;
    s32 pz;
    s32 num_z2;
    s32 num;

    proj = (num = (dz = z1 - (num_z = z0 - radius)) * (px - x0)) / (dx = ((x1 = box->w + box->x) + radius) - x0);
    if (((u32)num << 1) & 1U) { s32 a = (num^1)*(num+3); s32 b = (num^2)*(num+5); s32 c = (num^4)*(num+7); return (a^b) + (b^c) + (a*c) + num; }
    pz = actor->col_z;
    num_z2 = pz - num_z;
    if (((u32)num_z << 1) & 1U) return sca_pushout_box((ScaBoxPushActor *)(unsigned long)x0, num_z, NULL);
    if (proj < num_z2) {
        s32 sx0 = (s16)(x0 / SCA_DIAG_GRID_DIV);
        s32 sz0 = (s16)(z0 / SCA_DIAG_GRID_DIV);
        s32 sx1 = (s16)(x1 / SCA_DIAG_GRID_DIV);
        s32 sz1 = (s16)(z1 / SCA_DIAG_GRID_DIV);
        s32 sdz;
        s32 sdx;
        if (((((sdz = sz1 - sz0) * (s16)((s16)actor->prev_x / SCA_DIAG_GRID_DIV)) - ((sdx = sx1 - sx0) * (s16)((s16)actor->prev_z / SCA_DIAG_GRID_DIV))) - (sx0 * sz1)) + (sx1 * sz0) < 0) {
            if (((u32)(px - (x0 - radius)) < (u32)(box->w + radius)) && ((u32)(pz - z0) < (u32)(box->d + radius))) {
                if ((F5_PTR_ADDR(actor) << 1) & 1U) { s32 t = (s32)F5_PTR_ADDR(actor); t = (t ^ 1) + 3; if (t == 0) return t; }
                return sca_pushout_box((ScaBoxPushActor *)actor, radius, (ScaPushBox *)box);
            }
            return 1;
        }
        {
            s32 diff, d2, off_x, off_z, abs_x;
            diff = num_z2 - proj;
            if (((u32)diff << 1) & 1U) { s32 d0 = diff ^ 1; s32 d1 = diff ^ 2; s32 d2 = diff ^ 3; s32 d3 = diff ^ 4; return (d0 + d1) ^ (d2 + d3) ^ diff; }
            d2 = (dx * diff) / dz;
            off_x = (d2 * diff * diff) / ((d2 * d2) + (diff * diff));
            off_z = (d2 * d2 * diff) / ((d2 * d2) + (diff * diff));
            abs_x = off_x < 0 ? -off_x : off_x;
            if (abs_x <= SCA_PUSHOUT_MAX_STEP) {
                s32 abs_z = off_z < 0 ? -off_z : off_z;
                if (abs_z <= SCA_PUSHOUT_MAX_STEP) {
                    s32 cross = ((px / SCA_DIAG_GRID_DIV) - sx0) * sdz - ((pz / SCA_DIAG_GRID_DIV) - sz0) * sdx;
                    actor->col_x = px + off_x;
                    actor->col_z -= off_z;
                    if (cross >= 0) {
                        return 1;
                    }
                }
            }
        }
        actor->col_x = (s16)actor->prev_x;
        actor->col_z = (s16)actor->prev_z;
        return 1;
    }
    return 0;
}

s32 sca_test_diag_se(ScaCheckPos3 *pos, s32 radius, ScaPushBox *box) {
    s32 diam;
    u16 box_w;
    u16 box_h;

    diam = radius * 2;
    box_w = box->w;
    box_h = box->h;
    return ((s32) ((pos->x - (box->x + box_w + radius)) * -(box_h + diam)) / (s32) -(box_w + diam)) < (pos->z - (box->z + box_h + radius));
}

s32 sca_pushout_diag_nw(ScaDiagActor *actor, s32 radius, ScaDiagBox *box) {
    s16 z1 = box->d + box->z;
    s16 z0 = box->z;
    s16 x0 = box->x;
    s32 px = actor->col_x;
    s32 num_x;
    s32 dz;
    s16 x1;
    s32 dx;
    s32 proj;
    s32 pz;
    s32 num_z;
    s32 num;

    proj = (num = (dz = (z1 + radius) - z0) * (px - (num_x = x0 - radius))) / (dx = (x1 = box->w + x0) - num_x);
    if (((u32)num << 1) & 1U) { s32 a = (num^1)*(num+3); s32 b = (num^2)*(num+5); s32 c = (num^4)*(num+7); return (a^b) + (b^c) + (a*c) + num; }
    pz = actor->col_z;
    num_z = pz - z0;
    
    if (num_z < proj) {
        s32 sx0 = (s16)(x0 / SCA_DIAG_GRID_DIV);
        s32 sz0 = (s16)(z0 / SCA_DIAG_GRID_DIV);
        s32 sx1 = (s16)(x1 / SCA_DIAG_GRID_DIV);
        s32 sz1 = (s16)(z1 / SCA_DIAG_GRID_DIV);
        s32 sdz;
        s32 sdx;
        if (((((sdz = sz1 - sz0) * (s16)(actor->prev_x / SCA_DIAG_GRID_DIV)) - ((sdx = sx1 - sx0) * (s16)(actor->prev_z / SCA_DIAG_GRID_DIV))) - (sx0 * sz1)) + (sx1 * sz0) > 0) {
            if (((u32)(px - x0) < (u32)(box->w + radius)) && ((u32)(pz - (z0 - radius)) < (u32)(box->d + radius))) {
                return sca_pushout_box((ScaBoxPushActor *)actor, radius, (ScaPushBox *)box);
            }
            return 1;
        }
        {
            s32 diff, d2, off_x, off_z, abs_x;
            diff = num_z - proj;
            d2 = (dx * diff) / dz;
            if (((u32)diff << 1) & 1U) { s32 d0 = diff ^ 1; s32 d1 = diff ^ 2; s32 d2 = diff ^ 3; s32 d3 = diff ^ 4; return (d0 + d1) ^ (d2 + d3) ^ diff; }
            off_x = (d2 * diff * diff) / ((d2 * d2) + (diff * diff));
            off_z = (d2 * d2 * diff) / ((d2 * d2) + (diff * diff));
            abs_x = off_x < 0 ? -off_x : off_x;
            if (abs_x <= SCA_PUSHOUT_MAX_STEP) {
                s32 abs_z = off_z < 0 ? -off_z : off_z;
                if (abs_z <= SCA_PUSHOUT_MAX_STEP) {
                    s32 cross = ((px / SCA_DIAG_GRID_DIV) - sx0) * sdz - ((pz / SCA_DIAG_GRID_DIV) - sz0) * sdx;
                    actor->col_x = px + off_x;
                    actor->col_z -= off_z;
                    if (cross <= 0) {
                        return 1;
                    }
                }
            }
        }
        actor->col_x = actor->prev_x;
        actor->col_z = actor->prev_z;
        return 1;
    }
    return 0;
}

s32 sca_test_diag_nw(ScaCheckPos3 *pos, s32 radius, ScaPushBox *box) {
    return (pos->z - (box->z - radius)) < ((s32) ((pos->x - (box->x - radius)) * (box->h + (radius * 2))) / (s32) (box->w + (radius * 2)));
}

s32 sca_pushout_diag_ne(ScaDiagNeActor *actor, s32 radius, ScaDiagNeRect *box) {
    s16 z2 = box->h + box->z;
    s16 z1 = box->z;
    s16 x1 = box->x;
    s32 z2_pad;
    s16 x2;
    s32 dx_span;
    s32 line_z;
    s32 diff_z;
    s32 num;

    line_z = (num = (z1 - (z2_pad = z2 + radius)) * (actor->col_x - x1)) / (dx_span = ((x2 = box->w + x1) + radius) - x1);
    if (((u32)num << 1) & 1U) { s32 c0 = num + 1; s32 c1 = num + 2; return c0 + c1 + num; }
    diff_z = actor->col_z - z2_pad;
    if (diff_z < line_z) {
        s32 rx1 = (s16)(x1 / SCA_DIAG_GRID_DIV);
        s32 rz2 = (s16)(z2 / SCA_DIAG_GRID_DIV);
        s32 rx2 = (s16)(x2 / SCA_DIAG_GRID_DIV);
        s32 rz1 = (s16)(z1 / SCA_DIAG_GRID_DIV);
        s32 dx_r;
        s32 dz_r;
        if (((((dz_r = rz1 - rz2) * (s16)(actor->prev_x / SCA_DIAG_GRID_DIV)) - ((dx_r = rx2 - rx1) * (s16)(actor->prev_z / SCA_DIAG_GRID_DIV))) - (rx1 * rz1)) + (rx2 * rz2) > 0) {
            if (((u32)(actor->col_x - (x1 - radius)) < (u32)(box->w + radius)) &&
                ((u32)(actor->col_z - (z1 - radius)) < (u32)(box->h + radius))) {
                return sca_pushout_box((ScaBoxPushActor *)actor, radius, (ScaPushBox *)box);
            }
            return 1;
        }
        {
            s32 dz;
            s32 dx;
            s32 adj_x;
            s32 adj_z;
            s32 ax;
            dz = diff_z - line_z;
            if (((u32)dz << 1) & 1U) { s32 t = dz; t = (t ^ 1) + 3; t = (t ^ 2) + 3; t = (t ^ 3) + 3; t = (t ^ 4) + 3; return t + dx_span; }
            dx = (dx_span * dz) / (z2_pad - z1);
            adj_x = (dx * dz * dz) / ((dx * dx) + (dz * dz));
            adj_z = (dx * dx * dz) / ((dx * dx) + (dz * dz));
            ax = adj_x < 0 ? -adj_x : adj_x;
            if (ax <= SCA_PUSHOUT_MAX_STEP) {
                s32 az = adj_z < 0 ? -adj_z : adj_z;
                if (az <= SCA_PUSHOUT_MAX_STEP) {
                    s32 cross = ((actor->col_x / SCA_DIAG_GRID_DIV) - rx1) * dz_r - ((actor->col_z / SCA_DIAG_GRID_DIV) - rz2) * dx_r;
                    actor->col_x -= adj_x;
                    actor->col_z -= adj_z;
                    if (cross <= 0) {
                        return 1;
                    }
                }
            }
        }
        actor->col_x = actor->prev_x;
        actor->col_z = actor->prev_z;
        return 1;
    }
    return 0;
}

s32 sca_test_diag_ne(ScaPoint3 *pos, s32 radius, ScaBox2d *box) {
    return (pos->z - (box->z - radius)) < (((pos->x - (box->x + box->w + radius)) * (-box->h - radius * 2)) / (box->w + radius * 2));
}

s32 sca_pushout_rhombus(Actor *actor, s32 radius, ScaRhombusBox *box) {
    s32 az;
    s32 ax;
    u16 w;
    u16 x1;
    u16 d;
    u16 z1;
    s16 x2;
    s16 z2;
    s16 cx;
    s16 cz;
    s32 p1x, p1z, p2x, p2z, ox, oz, d_var, k;
    s32 quad;
    w = box->w;
    x1 = box->x;
    d = box->d;
    z1 = box->z;
    az = actor->z;
    ax = actor->x;
    x2 = w + x1;
    do { z2 = d + z1; } while (0);
    cx = x1 + (w >> 1);
    cz = z1 + (d >> 1);
    quad = (((u32)(az - cz) >> 30) & 2) | ((u32)(ax - cx) >> 31);

    switch (quad) {
    case SCA_QUAD_POS_X_POS_Z:
        {
            s32 z2a = z2 + radius;
            s32 dx_e;
            s32 dz_p;
            d_var = (cz - z2a) * ((ax + actor->dx) - cx);
            dx_e = (x2 + radius) - cx;
            d_var /= dx_e;
            dz_p = (az + actor->dz) - z2a;
            if (dz_p < d_var) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / (z2a - cz);
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < SCA_PUSHOUT_MAX_STEP_EXCL) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < SCA_PUSHOUT_MAX_STEP_EXCL) {
                        s32 nz;
                        actor->x = ax - ox;
                        p1x = (s16)(cx / SCA_DIAG_GRID_DIV);
                        p1z = (s16)(z2 / SCA_DIAG_GRID_DIV);
                        p2x = (s16)(x2 / SCA_DIAG_GRID_DIV);
                        p2z = (s16)(cz / SCA_DIAG_GRID_DIV);
                        nz = actor->z - oz;
                        actor->z = nz;
                        if (((((actor->x + actor->dx) / SCA_DIAG_GRID_DIV) - p1x) * (p2z - p1z)) -
                            ((((nz + actor->dz) / SCA_DIAG_GRID_DIV) - p1z) * (p2x - p1x)) <= 0) {
                            return 1;
                        }
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }

    case SCA_QUAD_NEG_X_POS_Z:
        {
            s32 dz_e = (z2 + radius) - cz;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + actor->dx) - ((s16)x1 - radius));
            dx_e = cx - ((s16)x1 - radius);
            d_var /= dx_e;
            dz_p = (az + actor->dz) - cz;
            if (dz_p < d_var) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / dz_e;
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < SCA_PUSHOUT_MAX_STEP_EXCL) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < SCA_PUSHOUT_MAX_STEP_EXCL) {
                                                s32 nz;
                        actor->x = ax + ox;
                        nz = actor->z - oz;
                        actor->z = nz;
                        p1z = (s16)(cz / SCA_DIAG_GRID_DIV);
                        p2x = (s16)(cx / SCA_DIAG_GRID_DIV);
                        { s32 bx = (s16)box->x; p2z = (s16)(z2 / SCA_DIAG_GRID_DIV); p1x = (s16)(bx / SCA_DIAG_GRID_DIV); }
                        if (((((actor->x + actor->dx) / SCA_DIAG_GRID_DIV) - p1x) * (p2z - p1z)) -
                            ((((nz + actor->dz) / SCA_DIAG_GRID_DIV) - p1z) * (p2x - p1x)) <= 0) {
                            return 1;
                        }
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }

    case SCA_QUAD_POS_X_NEG_Z:
        {
            s32 z1a = (s16)z1 - radius;
            s32 dz_e = cz - z1a;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + actor->dx) - cx);
            dx_e = (x2 + radius) - cx;
            d_var /= dx_e;
            dz_p = (az + actor->dz) - z1a;
            if (d_var < dz_p) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / dz_e;
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < SCA_PUSHOUT_MAX_STEP_EXCL) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < SCA_PUSHOUT_MAX_STEP_EXCL) {
                        s32 nz;
                        actor->x = ax + ox;
                        nz = actor->z - oz;
                        actor->z = nz;
                        p1x = (s16)(cx / SCA_DIAG_GRID_DIV);
                        p2x = (s16)(x2 / SCA_DIAG_GRID_DIV);
                        { s32 bz = (s16)box->z; p2z = (s16)(cz / SCA_DIAG_GRID_DIV); p1z = (s16)(bz / SCA_DIAG_GRID_DIV); }
                        if (((((actor->x + actor->dx) / SCA_DIAG_GRID_DIV) - p1x) * (p2z - p1z)) -
                            ((((nz + actor->dz) / SCA_DIAG_GRID_DIV) - p1z) * (p2x - p1x)) < 0) {
                            goto revert;
                        }
                        return 1;
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }

    case SCA_QUAD_NEG_X_NEG_Z:
        {
            s32 z1a = (s16)z1 - radius;
            s32 dz_e = z1a - cz;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + actor->dx) - ((s16)x1 - radius));
            dx_e = cx - ((s16)x1 - radius);
            d_var /= dx_e;
            dz_p = (az + actor->dz) - cz;
            if (d_var < dz_p) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / (cz - z1a);
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < SCA_PUSHOUT_MAX_STEP_EXCL) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < SCA_PUSHOUT_MAX_STEP_EXCL) {
                        s32 nz;
                        actor->x = ax - ox;
                        nz = actor->z - oz;
                        actor->z = nz;
                        p1z = (s16)(cz / SCA_DIAG_GRID_DIV);
                        p1x = (s16)((s16)box->x / SCA_DIAG_GRID_DIV);
                        p2x = (s16)(cx / SCA_DIAG_GRID_DIV);
                        p2z = (s16)((s16)box->z / SCA_DIAG_GRID_DIV);
                        if (((((actor->x + actor->dx) / SCA_DIAG_GRID_DIV) - p1x) * (p2z - p1z)) -
                            ((((nz + actor->dz) / SCA_DIAG_GRID_DIV) - p1z) * (p2x - p1x)) < 0) {
                            goto revert;
                        }
                        return 1;
                    }
                }
                }
                goto revert;
            }
            goto ret0;
        }
    }

revert:
    actor->x = actor->old_x;
    actor->z = actor->old_z;
    return 1;

ret0:

    return 0;
}

s32 sca_test_rhombus(Pos3 *pos, s32 radius, ScaRhombusTestBox *box) {
    s16 x1;
    s16 z1;
    s16 cx;
    s16 cz;
    s32 dx;
    s32 dz;
    s32 q;
    s32 y;

    x1 = box->w + box->x;
    z1 = box->d + box->z;
    cx = box->x + (box->w >> 1);
    cz = box->z + (box->d >> 1);
    dz = pos->z - cz;
    q = ((u32)dz >> 30) & 2;
    dx = pos->x - cx;

    switch ((s32)(q | ((u32)dx >> 31))) {
        case SCA_QUAD_POS_X_POS_Z:
            y = (cz - (z1 + radius)) * dx;
            y /= ((x1 + radius) - cx);
            if (pos->z - (z1 + radius) < y) {
                return 1;
            }
            break;
        case SCA_QUAD_NEG_X_POS_Z:
            y = ((z1 + radius) - cz) * (pos->x - (box->x - radius));
            y /= (cx - (box->x - radius));
            if (dz < y) {
                return 1;
            }
            break;
        case SCA_QUAD_POS_X_NEG_Z:
            y = (cz - (box->z - radius)) * dx;
            y /= ((x1 + radius) - cx);
            if (y < pos->z - (box->z - radius)) {
                return 1;
            }
            break;
        case SCA_QUAD_NEG_X_NEG_Z:
            y = ((box->z - radius) - cz) * (pos->x - (box->x - radius));
            y /= (cx - (box->x - radius));
            if (y < dz) {
                return 1;
            }
            break;
    }
    return 0;
}

s32 sca_pushout_circle(ScaCirclePushActor *actor, s32 radius, ScaCircleEntry *circle) {
    u32 half = circle->w >> 1;
    s32 dx = actor->col_x - (circle->x + half);
    s32 dz = actor->col_z - (circle->z + half);
    s32 rad = half + radius;
    s32 dist = gte_sqrt_u32(dx * dx + dz * dz);

    rad -= dist;
    if (rad <= 0) {
        return 0;
    }
    actor->col_x += ((dx + 8) * rad) / dist;
    actor->col_z += ((dz + 8) * rad) / dist;
    return 1;
}

s32 sca_test_circle(ScaCircleTestPos *pos, s32 radius, ScaCircleTestEntry *circle) {
    s32 r = circle->w >> 1;
    s32 dx = pos->x - (circle->x + r);
    s32 dy = pos->z - (circle->z + r);
    s32 lim = r + radius;

    return (lim - gte_sqrt_u32(dx * dx + dy * dy)) > 0;
}

void sca_pushout_capsule_x(ScaCapsuleXActor *actor, s32 radius, ScaCapsuleXRect *capsule) {
    u32 code;
    u16 h = capsule->h;
    code = ((u32)(actor->col_x - (s16)((capsule->w + capsule->x) - (h >> 1))) >> 30) & 2;
    code |= (u32)(actor->col_x - (s16)(capsule->x + (h >> 1))) >> 31;
    switch (code) {
    case SCA_CAPSULE_REGION_MAX_CAP:
        g_sca_capsule_circle_tmp.w = h;
        g_sca_capsule_circle_tmp.x = capsule->w + capsule->x - capsule->h;
        g_sca_capsule_circle_tmp.h = capsule->h;
        g_sca_capsule_circle_tmp.z = capsule->z;
        sca_pushout_circle((ScaCirclePushActor *)actor, radius, (ScaCircleEntry *)&g_sca_capsule_circle_tmp);
        break;
    case SCA_CAPSULE_REGION_MIDDLE:
        sca_pushout_box((ScaBoxPushActor *)actor, radius, (ScaPushBox *)capsule);
        break;
    case SCA_CAPSULE_REGION_MIN_CAP:
        g_sca_capsule_circle_tmp.w = h;
        g_sca_capsule_circle_tmp.x = capsule->x;
        g_sca_capsule_circle_tmp.h = capsule->h;
        g_sca_capsule_circle_tmp.z = capsule->z;
        sca_pushout_circle((ScaCirclePushActor *)actor, radius, (ScaCircleEntry *)&g_sca_capsule_circle_tmp);
        break;
    }
}

s32 sca_test_capsule_x(ScaCapsuleXTestPos *pos, s32 radius, ScaCapsuleXTestRect *capsule) {
    u32 code;
    u16 h = capsule->h;
    code = ((u32)(pos->x - (s16)((capsule->w + capsule->x) - (h >> 1))) >> 30) & 2;
    code |= (u32)(pos->x - (s16)(capsule->x + (h >> 1))) >> 31;
    switch (code) {
    case SCA_CAPSULE_REGION_MAX_CAP:
        g_sca_capsule_circle_tmp.w = h;
        g_sca_capsule_circle_tmp.x = capsule->w + capsule->x - capsule->h;
        g_sca_capsule_circle_tmp.h = capsule->h;
        g_sca_capsule_circle_tmp.z = capsule->z;
        return sca_test_circle((ScaCircleTestPos *)pos, radius, (ScaCircleTestEntry *)&g_sca_capsule_circle_tmp);
    case SCA_CAPSULE_REGION_MIDDLE:
        return 1;
    case SCA_CAPSULE_REGION_MIN_CAP:
        g_sca_capsule_circle_tmp.w = h;
        g_sca_capsule_circle_tmp.x = capsule->x;
        g_sca_capsule_circle_tmp.h = capsule->h;
        g_sca_capsule_circle_tmp.z = capsule->z;
        return sca_test_circle((ScaCircleTestPos *)pos, radius, (ScaCircleTestEntry *)&g_sca_capsule_circle_tmp);
    }
}

void sca_pushout_capsule_z(ScaCapsuleZActor *actor, s32 radius, ScaCapsuleZRect *capsule) {
    u32 code;
    u16 w = capsule->w;
    code = ((u32)(actor->col_z - (s16)((capsule->h + capsule->z) - (w >> 1))) >> 30) & 2;
    code |= (u32)(actor->col_z - (s16)(capsule->z + (w >> 1))) >> 31;
    switch (code) {
    case SCA_CAPSULE_REGION_MAX_CAP:
        g_sca_capsule_circle_tmp.h = w;
        g_sca_capsule_circle_tmp.z = capsule->h + capsule->z - capsule->w;
        g_sca_capsule_circle_tmp.w = capsule->w;
        g_sca_capsule_circle_tmp.x = capsule->x;
        sca_pushout_circle((ScaCirclePushActor *)actor, radius, (ScaCircleEntry *)&g_sca_capsule_circle_tmp);
        break;
    case SCA_CAPSULE_REGION_MIDDLE:
        sca_pushout_box((ScaBoxPushActor *)actor, radius, (ScaPushBox *)capsule);
        break;
    case SCA_CAPSULE_REGION_MIN_CAP:
        g_sca_capsule_circle_tmp.h = w;
        g_sca_capsule_circle_tmp.z = capsule->z;
        g_sca_capsule_circle_tmp.w = capsule->w;
        g_sca_capsule_circle_tmp.x = capsule->x;
        sca_pushout_circle((ScaCirclePushActor *)actor, radius, (ScaCircleEntry *)&g_sca_capsule_circle_tmp);
        break;
    }
}

s32 sca_test_capsule_z(ScaCapsuleZTestPos *pos, s32 radius, Rect4 *capsule) {
    u32 code;

    code = ((u32)(pos->z - (s16)(capsule->h + capsule->z - (capsule->w >> 1))) >> 30) & 2;
    code |= (u32)(pos->z - (s16)(capsule->z + (capsule->w >> 1))) >> 31;

    switch (code) {
    case SCA_CAPSULE_REGION_MAX_CAP:
        g_sca_capsule_circle_tmp.h = capsule->w;
        g_sca_capsule_circle_tmp.z = (capsule->h + capsule->z) - capsule->w;
        g_sca_capsule_circle_tmp.w = capsule->w;
        g_sca_capsule_circle_tmp.x = capsule->x;
        return sca_test_circle((ScaCircleTestPos *)pos, radius, (ScaCircleTestEntry *)&g_sca_capsule_circle_tmp);
    case SCA_CAPSULE_REGION_MIDDLE:
        return 1;
    case SCA_CAPSULE_REGION_MIN_CAP:
        g_sca_capsule_circle_tmp.h = capsule->w;
        g_sca_capsule_circle_tmp.z = capsule->z;
        g_sca_capsule_circle_tmp.w = capsule->w;
        g_sca_capsule_circle_tmp.x = capsule->x;
        return sca_test_circle((ScaCircleTestPos *)pos, radius, (ScaCircleTestEntry *)&g_sca_capsule_circle_tmp);
    }
}

s32 sca_pushout_slope(ScaSlopeActor *actor, s32 radius, ScaSlopeColBox *slope) {
    s32 y;
    s32 pos_y_cur;

    sca_get_slope_height(actor->col_x, actor->col_z, radius, (ScaSlopeHeightRect *)slope);
    pos_y_cur = actor->pos_y;
    if (slope->floor_info & SCA_SLOPE_AXIS_Z_FLAG) {
        if (actor->prev_x < slope->x - radius || actor->prev_x > slope->x + slope->w + radius) {
            return sca_pushout_box((ScaBoxPushActor *)actor, radius, (ScaPushBox *)slope);
        }
        if (actor->col_z < slope->z || actor->col_z > slope->z + slope->h) {
            actor->floor_idx = (pos_y_cur - SCA_FLOOR_HALF_Y) / -SCA_FLOOR_STEP_Y;
            actor->pos_y = -((u8)actor->floor_idx * SCA_FLOOR_STEP_Y);
            return 1;
        }
    } else {
        if (actor->prev_z + actor->col_ofs_z < slope->z - radius || actor->prev_z + actor->col_ofs_z > slope->z + slope->h + radius) {
            return sca_pushout_box((ScaBoxPushActor *)actor, radius, (ScaPushBox *)slope);
        }
        if (actor->col_x < slope->x || actor->col_x > slope->x + slope->w) {
            actor->floor_idx = (pos_y_cur - SCA_FLOOR_HALF_Y) / -SCA_FLOOR_STEP_Y;
            actor->pos_y = -((u8)actor->floor_idx * SCA_FLOOR_STEP_Y);
            return 1;
        }
    }
    y = sca_get_slope_height(actor->col_x, actor->col_z, radius, (ScaSlopeHeightRect *)slope) - ((slope->floor_info >> 6) & BIT_MASK_5) * SCA_FLOOR_STEP_Y;
    actor->pos_y = y;
    actor->floor_idx = y / -SCA_FLOOR_STEP_Y;
    return 1;
}

s32 sca_trigger_stairs(ScaStairActor *actor, s32 radius, ScaStairBox *stairs) {
    u32 kind = stairs->floor_info >> 4;
    s32 h;
    s32 steps;

    if (kind & 2) {
        { s32 t = stairs->x + SCA_STAIR_MARGIN_IN; if ((u32)(actor->col_x - t) > (u32)(stairs->w - SCA_STAIR_SPAN_IN)) return 0; }
        { s32 t = stairs->z - SCA_STAIR_MARGIN_OUT; if ((u32)(actor->col_z - t) > (u32)(stairs->h + SCA_STAIR_SPAN_OUT)) return 0; }
    } else {
        { s32 t = stairs->z + SCA_STAIR_MARGIN_IN; if ((u32)(actor->col_z - t) > (u32)(stairs->h - SCA_STAIR_SPAN_IN)) return 0; }
        { s32 t = stairs->x - SCA_STAIR_MARGIN_OUT; if ((u32)(actor->col_x - t) > (u32)(stairs->w + SCA_STAIR_SPAN_OUT)) return 0; }
    }
    h = sca_get_entry_top_y((ScaCollEntry *)stairs) - sca_get_entry_bottom_y((ScaCollEntry *)stairs);
    steps = h / -SCA_FLOOR_STEP_Y;
    actor->r_no_1 = 7;
    if (actor->r_no_0 == 4) {
        actor->r_no_1 = SCA_STAIR_EVENT_RTN1;
    }
    actor->stair_steps = steps - 1;
    actor->r_no_2 = 0;
    actor->stair_dir = 0;
    if (kind & 2) {
        if (actor->col_z - stairs->z < (s32)(stairs->h >> 1)) {
            actor->stair_yaw = ANGLE_270;
            if (kind & 1) {
                actor->stair_dir = 1;
            }
            actor->col_z = stairs->z - radius;
        } else {
            actor->stair_yaw = ANGLE_90;
            if (!(kind & 1)) {
                actor->stair_dir = 1;
            }
            actor->col_z = stairs->z + stairs->h + radius;
        }
    } else {
        if (actor->col_x - stairs->x < (s32)(stairs->w >> 1)) {
            actor->stair_yaw = 0;
            if (kind & 1) {
                actor->stair_dir = 1;
            }
            actor->col_x = stairs->x - radius;
        } else {
            actor->stair_yaw = ANGLE_180;
            if (!(kind & 1)) {
                actor->stair_dir = 1;
            }
            actor->col_x = stairs->x + stairs->w + radius;
        }
    }
    actor->flags |= 8;
    ((ScaStairGameView *)g_game_state)->game_flags |= SCA_STAIR_GAME_FLG_ACTIVE;
    return 1;
}

s32 sca_pushout_curve_ramp(ScaCurveActor *actor, s32 radius, ScaCurveBox *curve) {
    s32 r;
    s32 d;
    s32 dx;
    s32 dy;
    s32 dist;
    s32 adiff;

    if ((F5_PTR_ADDR(actor) << 1) & 1U) {
        actor->pos_y = radius;
    }
    r = curve->h >> 1;
    d = (curve->z + r) - actor->col_z;
    if (d < 0) {
        d = -d;
    }
    if (r / 2 < d) {
        actor->pos_y += ((d * 2 - r) * SCA_CURVE_RAMP_SCALE) / r;
    }
    dx = (actor->col_z + actor->col_ofs_z) - (curve->z + r);
    dy = actor->pos_y - (sca_get_entry_bottom_y((ScaCollEntry *)curve) - r);
    dist = gte_sqrt_u32(dx * dx + dy * dy);
    r -= dist;
    adiff = r;
    if (r < 0) {
        adiff = -r;
    }
    if (adiff >= SCA_CURVE_MIN_PUSH_DIFF) {
        dist++;
        radius = dx * r;
        actor->col_z += radius / dist;
        radius = dy * r;
        actor->pos_y += radius / dist;
    }
    return 1;
}

s32 sca_get_slope_height(s32 pos_x, s32 pos_z, s32 slope_y, ScaSlopeHeightRect *slope) {
    switch ((slope->flags & SCA_RAMP_DIR_MASK) >> 4) {
    case SCA_RAMP_DIR_NEG_X:
        slope_y = -((pos_x - (slope->x + slope->w)) * SCA_FLOOR_STEP_Y) / slope->w;
        break;
    case SCA_RAMP_DIR_POS_X:
        slope_y = -((slope->x - pos_x) * SCA_FLOOR_STEP_Y) / slope->w;
        break;
    case SCA_RAMP_DIR_NEG_Z:
        slope_y = -((pos_z - (slope->y + slope->h)) * SCA_FLOOR_STEP_Y) / slope->h;
        break;
    case SCA_RAMP_DIR_POS_Z:
        slope_y = -((slope->y - pos_z) * SCA_FLOOR_STEP_Y) / slope->h;
        break;
    }
    if (slope_y > SCA_FLOOR_STEP_Y) {
        slope_y = SCA_FLOOR_STEP_Y;
    }
    if (slope_y < 0) {
        slope_y = 0;
    }
    return slope_y;
}

s32 sca_get_stairs_height(Pos3 *pos, s32 floor_y, s32 ceil_y, ScaStairHeightBox *stairs) {
    s32 ret;

    switch ((stairs->flags & SCA_RAMP_DIR_MASK) >> 4) {
        case SCA_RAMP_DIR_NEG_X:
            ret = (((stairs->x + stairs->w) - pos->x) / SCA_STAIR_STEP_RUN) * SCA_STAIR_STEP_RISE;
            break;
        case SCA_RAMP_DIR_POS_X:
            ret = ((pos->x - stairs->x) / SCA_STAIR_STEP_RUN) * SCA_STAIR_STEP_RISE;
            break;
        case SCA_RAMP_DIR_NEG_Z:
            ret = (((stairs->z + stairs->d) - pos->z) / SCA_STAIR_STEP_RUN) * SCA_STAIR_STEP_RISE;
            break;
        case SCA_RAMP_DIR_POS_Z:
            ret = ((pos->z - stairs->z) / SCA_STAIR_STEP_RUN) * SCA_STAIR_STEP_RISE;
            break;
    }
    if (floor_y - ceil_y < ret) {
        ret = floor_y - ceil_y;
    }
    if (ret < 0) {
        ret = 0;
    }
    return ret;
}

s32 sca_get_curve_height(ScaCheckPos3 *pos, s32 floor_y, s32 ceil_y, ScaPushBox *curve) {
    s32 radius_sq;
    s32 dz;
    u32 half_h;

    half_h = (u16) curve->h >> 1;
    radius_sq = half_h * half_h;
    dz = (curve->z + half_h) - pos->z;
    return (floor_y - half_h) + gte_sqrt_u32(radius_sq - (dz * dz));
}

s16 sca_query_floor_ceil_y(Vec3i *pos, s32 radius, s32 attr_mask, s32 skip_omodel) {
    ScaEntry *end;
    s32 area;
    s32 px = pos->x;
    s32 pz = pos->z;
    ScaHead *head = F5_PTR_GET(F5_PTR_GET(((ScaFloorQueryGameView *)g_game_state)->room_data, StagePtr)->sca_entries, ScaHead);
    ScaEntry *sca = (ScaEntry *)head;

    end = sca + head->count;
    area = sca_calc_quadrant_mask(px, pz, head->cx, head->cz);
    px += radius;
    pz += radius;
    g_sca_query_floor_y = head->base_y;
    g_sca_query_slope_floor_y = head->base_y;
    g_sca_query_hit_flags = 0;
    g_sca_min_floor_ceil_y = 0;
    g_sca_query_ceil_y = 0;

    if (pos->y > 0) {
        g_sca_query_hit_flags = 1;
    }

    if (skip_omodel == 0) {
        ScaOmodelObj *obj;
        for (obj = g_omodel_array; obj != F5_PTR_GET(((ScaFloorQueryGameView *)g_game_state)->omodel_tail, ScaOmodelObj); obj++) {
                do { if ((obj->flags & 1) && pos != &obj->pos) {
                    omodel_update_bounds(obj);
                    if (col_point_vs_omodel(pos, obj, radius, 0) != 0) {
                        s32 cy;
                        if ((obj->col_y - obj->col_radius) < pos->y) {
                            goto check_bot;
                        }
                        cy = obj->col_y - obj->col_radius;
                        goto set_min;
check_bot:
                        if ((obj->col_y + obj->col_radius) >= pos->y) {
                            if ((F5_PTR_ADDR(obj) << 1) & 1U) { obj->col_y = 0; }
                            cy = obj->col_y - obj->col_radius;
                            do { g_sca_query_hit_flags |= 1;
                            if (cy < g_sca_query_ceil_y) {
                                g_sca_query_ceil_y = cy;
                            } } while (0);
                            cy = pos->y - 1;
set_min:
                            do { if (cy < g_sca_min_floor_ceil_y) {
                                g_sca_min_floor_ceil_y = cy;
                            } } while (0);
                        }
                    }
                }
                } while (0);
        }
    }

    goto next_sca;
    do {
        s32 d = radius * 2;
        if ((sca->floor & area) &&
            (u32)(px - sca->x) < (u32)(sca->w + d) &&
            (u32)(pz - sca->z) < (u32)(sca->h + d)) {
            u16 attr = sca->attr;
            if ((attr & attr_mask) && (attr & BIT_MASK_4) != SCA_COL_SHAPE_DROP) {
                s32 m = sca->mask;
                s32 flr = 0;
                s32 ceil_y;

                while (!(m & 1)) {
                    m >>= 1;
                    flr -= SCA_FLOOR_STEP_Y;
                }
                ceil_y = -(((sca->floor >> 6) & BIT_MASK_5) * SCA_FLOOR_STEP_Y);
                switch (sca->attr & BIT_MASK_4) {
                    case SCA_COL_SHAPE_BOX:
                        if ((F5_PTR_ADDR(pos) << 1) & 1U) { g_sca_query_floor_y = m; }
                        goto def_y;
                    case SCA_COL_SHAPE_DIAG_SW:
                        if (!sca_test_diag_sw((ScaCheckPos3 *)pos, radius, (ScaPushBox *)sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_DIAG_SE:
                        if (!sca_test_diag_se((ScaCheckPos3 *)pos, radius, (ScaPushBox *)sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_DIAG_NW:
                        if (!sca_test_diag_nw((ScaCheckPos3 *)pos, radius, (ScaPushBox *)sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_DIAG_NE:
                        if (!sca_test_diag_ne((ScaPoint3 *)pos, radius, (ScaBox2d *)sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_RHOMBUS:
                        if (!sca_test_rhombus((Pos3 *)pos, radius, (ScaRhombusTestBox *)sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_CIRCLE:
                        if (!sca_test_circle((ScaCircleTestPos *)pos, radius, (ScaCircleTestEntry *)sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_CAPSULE_X:
                        if (!sca_test_capsule_x((ScaCapsuleXTestPos *)pos, radius, (ScaCapsuleXTestRect *)sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_CAPSULE_Z:
                        if (!sca_test_capsule_z((ScaCapsuleZTestPos *)pos, radius, (Rect4 *)sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_DROP:
                        goto next_sca;
                    case SCA_COL_SHAPE_SLOPE:
                        ceil_y += sca_get_slope_height(pos->x, pos->z, radius, (ScaSlopeHeightRect *)sca);
                        goto apply_y;
                    case SCA_COL_SHAPE_STAIRS:
                        ceil_y += sca_get_stairs_height((Pos3 *)pos, flr, ceil_y, (ScaStairHeightBox *)sca);
                        goto apply_y;
                    case SCA_COL_SHAPE_CURVE:
                        ceil_y = sca_get_curve_height((ScaCheckPos3 *)pos, flr, ceil_y, (ScaPushBox *)sca);
                        goto apply_y;
                    default:
def_y:
                        ceil_y -= ((sca->floor >> SCA_FLOOR_FINE_SHIFT) * SCA_FLOOR_FINE_STEP_Y);
apply_y:
                        if (flr >= pos->y) {
                            if (ceil_y < pos->y) {
                                g_sca_query_hit_flags |= 1;
                                if (ceil_y < g_sca_query_ceil_y) {
                                    g_sca_query_ceil_y = ceil_y;
                                }
                            } else {
                                if (ceil_y < g_sca_min_floor_ceil_y) {
                                    g_sca_min_floor_ceil_y = ceil_y;
                                }
                                if (pos->y < ceil_y) {
                                    goto next_sca;
                                }
                            }
                        }
                        if (pos->y < flr) {
                            g_sca_query_hit_flags |= 2;
                            if (g_sca_query_slope_floor_y < flr) {
                                g_sca_query_slope_floor_y = flr;
                            }
                        } else if (g_sca_query_floor_y < flr) {
                            g_sca_query_floor_y = flr;
                        }
                        break;
                }
            }
        }
next_sca:
        sca++;
    } while (sca != end);
    return g_sca_min_floor_ceil_y;
}

s32 sca_get_box_edge_dir(ScaPoint3 *pos, ScaEdgeBox2d *box) {
    s32 diag_z;
    s32 res;

    diag_z = (box->h * (pos->x - box->x)) / box->w;
    res = 0;
    if (diag_z < (pos->z - box->z)) {
        res = 2;
        if (-diag_z < (pos->z - (box->z + box->h))) {
            res = 3;
        }
    } else if (-diag_z > (pos->z - (box->z + box->h))) {
        res = 1;
    }
    return res;
}

s32 sca_get_box_hit_face(Vec32 *pos, ScaHitFaceBox *box, void *rot_mtx, s32 use_signed_face) {

    s32 x, z, y, dy;
    u32 w, h;

    x = box->x;
    y = sca_get_entry_top_y((ScaCollEntry *)box);
    z = box->z;
    w = box->w;
    dy = sca_get_entry_bottom_y((ScaCollEntry *)box) - y;
    h = box->h;

    if (use_signed_face != 0) {
        switch (sca_get_dominant_face(rot_mtx)) {
        case SCA_DOM_FACE_POS_Y:
            return sca_get_rect_quadrant_side(pos->x, pos->z, x, z, w, h);
        case SCA_DOM_FACE_NEG_Y:
            return -sca_get_rect_quadrant_side(pos->x, pos->z, x, z, w, h) & 3;
        case SCA_DOM_FACE_POS_X:
            return sca_get_rect_quadrant_side(pos->z, pos->y, z, y, h, dy);
        case SCA_DOM_FACE_NEG_X:
            return -sca_get_rect_quadrant_side(pos->z, pos->y, z, y, h, dy) & 3;
        case SCA_DOM_FACE_POS_Z:
            return sca_get_rect_quadrant_side(pos->y, pos->x, y, x, dy, w);
        case SCA_DOM_FACE_NEG_Z:
            return -sca_get_rect_quadrant_side(pos->y, pos->x, y, x, dy, w) & 3;
        }
    } else {
        switch (sca_get_dominant_axis(rot_mtx)) {
        case SCA_DOM_AXIS_Y:
            return sca_get_rect_quadrant_side(pos->x, pos->z, x, z, w, h);
        case SCA_DOM_AXIS_X:
            return sca_get_rect_quadrant_side(pos->z, pos->y, z, y, h, dy);
        case SCA_DOM_AXIS_Z:
            return sca_get_rect_quadrant_side(pos->y, pos->x, y, x, dy, w);
        }
    }
}

u16 sca_get_rect_quadrant_side(s32 pt_x, s32 pt_z, s32 rect_x, s32 rect_z, s32 rect_w, s32 rect_h) {
    s32 diag_z;
    s32 side;

    diag_z = (s32)(rect_h * (pt_x - rect_x)) / rect_w;
    side = 0;
    if (diag_z < (pt_z - rect_z)) {
        side = 2;
        if (-diag_z < (pt_z - (rect_z + rect_h))) {
            side = 3;
        }
    } else if (-diag_z > (pt_z - (rect_z + rect_h))) {
        side = 1;
    }
    return side;
}

u32 sca_get_dominant_axis(void *rot_mtx) {
    ScaAxisVec3s unit_vec = k_sca_axis_neg_unit_vec;
    s32 res = 0;
    s32 v;

    camutil_rotate_vec_y_mtx(0, rot_mtx, &unit_vec, &unit_vec);
    v = unit_vec.x;
    if (v < 0) {
        v = -v;
    }
    if (v > SCA_DOMINANT_AXIS_THRESH) {
        res = 1;
    }
    v = unit_vec.z;
    if (v < 0) {
        v = -v;
    }
    if (v > SCA_DOMINANT_AXIS_THRESH) {
        res = 2;
    }
    return res;
}

u32 sca_get_dominant_face(void *rot_mtx) {
    ScaFaceVec3s v = k_sca_axis_pos_unit_vec;
    s32 res;

    camutil_rotate_vec_y_mtx(0, rot_mtx, &v, &v);
    res = 0;
    if (v.y < -SCA_DOMINANT_AXIS_THRESH) {
        res = 1;
    }
    if (v.x > SCA_DOMINANT_AXIS_THRESH) {
        res = 2;
    }
    if (v.x < -SCA_DOMINANT_AXIS_THRESH) {
        res = 3;
    }
    if (v.z > SCA_DOMINANT_AXIS_THRESH) {
        res = 4;
    }
    if (v.z < -SCA_DOMINANT_AXIS_THRESH) {
        res = 5;
    }
    return res;
}

s32 sca_get_box_side_coord(s32 side, ScaSideCoordBox *box) {
    switch (side) {
    case SCA_RECT_SIDE_POS_X:
        return box->x + box->w;
    case SCA_RECT_SIDE_NEG_Z:
        return box->z;
    case SCA_RECT_SIDE_NEG_X:
        return box->x;
    case SCA_RECT_SIDE_POS_Z:
        return box->z + box->h;
    }
}

void sca_clamp_pos_to_box_surface(s32 *in_pos, RectLike *box, void *rot_mtx, s32 *out_pos) {
    Unaligned8 local = k_sca_box_clamp_offset_vec;
    s32 x = box->x;
    s32 y = sca_get_entry_top_y((ScaCollEntry *)box);
    s32 z = box->z;
    s32 w = box->w;
    s32 h = sca_get_entry_bottom_y((ScaCollEntry *)box) - y;
    s32 d = box->d;

    switch (sca_get_dominant_axis(rot_mtx)) {
    case SCA_DOM_AXIS_Y:
        sca_clamp_2d_to_rect_edge(in_pos[0], in_pos[2], x, z, w, d, &out_pos[0], &out_pos[2]);
        break;
    case SCA_DOM_AXIS_X:
        sca_clamp_2d_to_rect_edge(in_pos[1], in_pos[2], y, z, h, d, &out_pos[1], &out_pos[2]);
        break;
    case SCA_DOM_AXIS_Z:
        sca_clamp_2d_to_rect_edge(in_pos[0], in_pos[1], x, y, w, h, &out_pos[0], &out_pos[1]);
        break;
    }
}

s32 sca_clamp_2d_to_rect_edge(s32 pt_u, s32 pt_v, s32 rect_u, s32 rect_v, s32 rect_w, s32 rect_h, s32 *out_u, s32 *out_v) {
    s32 diag_v;
    s32 side;

    diag_v = (rect_h * (pt_u - rect_u)) / rect_w;
    side = 0;
    if (diag_v < (pt_v - rect_v)) {
        side = 2;
        if (-diag_v < (pt_v - (rect_v + rect_h))) {
            side = 3;
        }
    } else if (-diag_v > (pt_v - (rect_v + rect_h))) {
        side = 1;
    }
    switch (side) {
    case SCA_RECT_SIDE_POS_X:
        *out_u = rect_u + rect_w;
        break;
    case SCA_RECT_SIDE_NEG_Z:
        *out_v = rect_v;
        break;
    case SCA_RECT_SIDE_NEG_X:
        *out_u = rect_u;
        break;
    case SCA_RECT_SIDE_POS_Z:
        *out_v = rect_v + rect_h;
        break;
    }
}

#define DIAG1(w, d, x1, y1, x2, y2, a0x, a0y, a1x, a1y, dx, dy) { \
    s32 va, vb, p1, p2, p3, p4, p5, p6, p7, p8; \
    va = (a0y) - (y1); va |= (((u32)va << 5) & 1U); p1 = (w) * va; \
    va = (a0x) - (x1); p2 = (d) * va; \
    vb = (a1y) - (y1); p3 = (w) * vb; \
    vb = (a1x) - (x1); p4 = (d) * vb; \
    va = (y1) - (a0y); p5 = (dx) * va; \
    va = (x1) - (a0x); p6 = (dy) * va; \
    vb = (y2) - (a0y); p7 = (dx) * vb; \
    vb = (x2) - (a0x); p8 = (dy) * vb; \
    vb = p1 - p2; \
    va = p3 - p4; \
    e = vb ^ va; \
    va = p5 - p6; \
    vb = p7 - p8; \
    va = va ^ vb; \
    e = e & va; \
}
#define DIAG2(w, d, x1, y1, x2, y2, a0x, a0y, a1x, a1y, dx, dy, lbl) { \
    s32 va, vb, p1, p2, p3, p4, p5, p6, p7, p8; \
    if (((u32)(x1) << 1) & 1U) { e = 0; } \
    va = (y2) - (a0y); p1 = (w) * va; \
    va = (a0x) - (x1); p2 = (d) * va; \
    va = (y2) - (a1y); p3 = (w) * va; \
    vb = (a1x) - (x1); p4 = (d) * vb; \
    va = (y2) - (a0y); p5 = (dx) * va; \
    va = (x1) - (a0x); p6 = (dy) * va; \
    vb = (y1) - (a0y); p7 = (dx) * vb; \
    vb = (x2) - (a0x); p8 = (dy) * vb; \
    vb = p1 - p2; \
    va = p3 - p4; \
    e = vb ^ va; \
    va = p5 - p6; \
    vb = p7 - p8; \
    va = va ^ vb; \
    e = e & va; \
}
s32 sca_raycast_los(VECTOR *start_pos, VECTOR *end_pos, s32 attr_mask, s32 check_3d) {
    ColEntry *p = F5_PTR_GET(F5_PTR_GET(((ScaLosGameView *)g_game_state)->room_data, ScaLosRoomData)->sca_entries, ColEntry);
    ColEntry *end = p + ((ColHeader *)p)->count;
    s32 e;

loop:
    p++;
    if (p == end) {
        goto ret0;
    }
    if ((p->flags & attr_mask) == 0) {
        goto loop;
    }
    if (k_sca_los_solid_shape_flags[p->flags & BIT_MASK_4] != 0) {
        goto loop;
    }

    g_sca_raycast_los_mask = 3;

    if ((u32)(start_pos->vx - p->x) < p->w && (u32)(start_pos->vz - p->z) < p->d) {
        g_sca_raycast_los_mask = 2;
    } else if ((u32)(end_pos->vx - p->x) < p->w && (u32)(end_pos->vz - p->z) < p->d) {
        g_sca_raycast_los_mask ^= 1;
    } else {
        s32 pz = p->z;
        s32 a0z = start_pos->vz;
        s32 pw = p->w;
        s32 px = p->x;
        s32 a0x = start_pos->vx;
        s32 pd = p->d;
        s32 a1z = end_pos->vz;
        s32 a1x = end_pos->vx;
        s32 dx = a0x - a1x;
        s32 dz = a0z - a1z;
        s32 pz2 = pz + pd;
        s32 px2 = px + pw;
        DIAG1(pw, pd, px, pz, px2, pz2, a0x, a0z, a1x, a1z, dx, dz);
        if (e >= 0) {
            DIAG2(pw, pd, px, pz, px2, pz2, a0x, a0z, a1x, a1z, dx, dz, w_xz);
            if (e >= 0) {
                goto loop;
            }
        }
    }

    if (check_3d == 0) {
        return 1;
    }

    {
        s32 mask = p->mask;
        s32 y_hi = 0;
        s32 y_lo;
        u16 yi;

        while (!(mask & 1)) {
            mask >>= 1;
            y_hi -= SCA_FLOOR_STEP_Y;
        }
        yi = p->y_info;
        {
            s32 y_step = ((yi >> 6) & BIT_MASK_5) * SCA_FLOOR_STEP_Y;
            y_lo = -((yi >> SCA_FLOOR_FINE_SHIFT) * SCA_FLOOR_FINE_STEP_Y) - y_step;
        }

        if ((u32)(start_pos->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(start_pos->vz - p->z) < p->d) {
            goto yz_hit;
        }
        if ((F5_PTR_ADDR(end) << 1) & 1U) { e = 0; goto yz_a1; }
        if ((F5_PTR_ADDR(end) << 2) & 1U) { e = 1; goto yz_a1; }
    yz_a1:
        if ((u32)(end_pos->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(end_pos->vz - p->z) < p->d) {
        yz_hit:
            g_sca_raycast_los_mask ^= 2;
            goto check_xy;
        }
        {
            s32 a0y = start_pos->vy;
            s32 pd = p->d;
            s32 pz = p->z;
            s32 a0z = start_pos->vz;
            s32 dy = y_hi - y_lo;
            s32 a1y = end_pos->vy;
            s32 a1z = end_pos->vz;
            s32 dz = a0z - a1z;
            s32 dya = a0y - a1y;
            s32 pz2 = pz + pd;
            DIAG1(pd, dy, pz, y_lo, pz2, y_hi, a0z, a0y, a1z, a1y, dz, dya);
            if (e >= 0) {
                DIAG2(pd, dy, pz, y_lo, pz2, y_hi, a0z, a0y, a1z, a1y, dz, dya, w_yz);
                if (e >= 0) {
                    goto loop;
                }
            }
        }

    check_xy:
        if ((u32)(start_pos->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(start_pos->vx - p->x) < p->w) {
            goto xy_hit;
        }
        if ((F5_PTR_ADDR(end) << 3) & 1U) { e = 0; goto xy_a1; }
        if ((F5_PTR_ADDR(end) << 4) & 1U) { e = 1; goto xy_a1; }
    xy_a1:
        if ((u32)(end_pos->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(end_pos->vx - p->x) < p->w) {
        xy_hit:
            if (g_sca_raycast_los_mask == 0) {
                goto loop;
            }
            return 1;
        }
        {
            s32 a0y = start_pos->vy;
            s32 pw = p->w;
            s32 px = p->x;
            s32 a0x = start_pos->vx;
            s32 dy = y_hi - y_lo;
            s32 a1y = end_pos->vy;
            s32 a1x = end_pos->vx;
            s32 dx = a0x - a1x;
            s32 dya = a0y - a1y;
            s32 px2 = px + pw;
            DIAG1(pw, dy, px, y_lo, px2, y_hi, a0x, a0y, a1x, a1y, dx, dya);
            if (e >= 0) {
                DIAG2(pw, dy, px, y_lo, px2, y_hi, a0x, a0y, a1x, a1y, dx, dya, w_xy);
                if (e < 0) {
                    goto ret1;
                }
                goto loop;
            }
        }
        goto ret1;
    }
ret0:
    return 0;
ret1:
    return 1;
}

s32 sca_get_entry_top_y(ScaCollEntry *entry) {
    u16 floor_info;
    s32 v1;

    floor_info = entry->mask;
    v1 = ((floor_info >> 6) & BIT_MASK_5) * SCA_FLOOR_STEP_Y;
    return -((floor_info >> SCA_FLOOR_FINE_SHIFT) * SCA_FLOOR_FINE_STEP_Y) - v1;
}

s32 sca_get_entry_bottom_y(ScaCollEntry *entry) {
    s32 bottom_y;
    s32 floor_bits;

    floor_bits = (s32)entry->flags;
    bottom_y = 0;
    if (!(floor_bits & 1)) {
        do {
            floor_bits = floor_bits >> 1;
            bottom_y -= SCA_FLOOR_STEP_Y;
        } while (!(floor_bits & 1));
    }
    return bottom_y;
}

void sca_collect_entries(s32 area_mask, s32 attr_mask, s32 floor_mask) {
    ScaCollectGameView *g = (ScaCollectGameView *)g_game_state;
    F5_PTR_CELL(CollElem) *dst = g->hit_entries;
    CollElem *p;
    CollElem *end;
    s32 cnt;

    F5_PTR_SET(*dst, CollElem, NULL);
    p = F5_PTR_GET(F5_PTR_GET(g->room_data, ScaCollectRoomData)->sca_entries, CollElem);
    cnt = 0;
    end = p + p->count;
    goto next;
loop:
    if ((p->floor_info & area_mask) && (p->attr & attr_mask) && (p->floor_mask & floor_mask)) {
        F5_PTR_SET(*dst++, CollElem, p);
        cnt++;
        F5_PTR_SET(*dst, CollElem, NULL);
        if (cnt == SCA_COLLECT_MAX_ENTRIES) {
            return;
        }
    }
next:
    p++;
    if (p != end) {
        goto loop;
    }
}
