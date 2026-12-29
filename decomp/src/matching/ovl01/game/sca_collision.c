/* Merged Pure-C TU: ovl01/game/ovl01_mod_083 (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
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
    ScaCollEntry *coll;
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
    ScaRoomCollHdr *room;
    u8 pad18280[0x8];
    ScaCheckActor *actor;
    u8 pad1828C[0x172C];
    ScaCollEntry *hit_list[64];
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
    ColBox *boxes;
} RoomData;
typedef struct {
    u8 pad0[0x1827C];
    RoomData *room;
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
    ScaHead *sca_entries;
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
    StagePtr *room_data;
    u8 pad18280[0x8CC8];
    ScaOmodelObj *omodel_tail;
} ScaFloorQueryGameView;
typedef struct {
    u8 pad0[0xF48];
    ScaOmodelObj *omodel_tail;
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
    ColEntry *sca_entries;
} ScaLosRoomData;
typedef struct {
    u8 pad00[0x1827C];
    ScaLosRoomData *room_data;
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
    CollElem *sca_entries;
} ScaCollectRoomData;
typedef struct {
    u8 pad0[0x1827C];
    ScaCollectRoomData *room_data;
    u8 pad18280[0x1738];
    CollElem *hit_entries[33];
} ScaCollectGameView;

extern s32 (*k_sca_pushout_handler_table[])(ScaCheckActor *, s32, ScaCollEntry *);
extern ScaCollEntry *g_sca_last_hit_col_ptr[1];
extern s16 g_sca_actor_hit_bits[1];
extern ScaCollEntry **g_sca_hit_list_cursor;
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

extern s32 gte_rcos(s16);
extern s32 gte_rsin(s16);
extern s32 gte_ratan2(s32, s32);
extern s32 col_point_vs_omodel(Vec3i *, ScaOmodelObj *, s32, s32);
extern void omodel_update_bounds(ScaOmodelObj *);
s32 sca_pushout_box(ScaBoxPushActor *arg0, s32 arg1, ScaPushBox *arg2);
s32 sca_apply_pushout_clamp(ScaClampActor *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 sca_test_diag_sw(void *arg0, s32 arg1, void *arg2);
s32 sca_test_diag_se(void *arg0, s32 arg1, void *arg2);
s32 sca_test_diag_nw(void *arg0, s32 arg1, void *arg2);
s32 sca_test_diag_ne(ScaPoint3 *arg0, s32 arg1, ScaBox2d *arg2);
s32 sca_test_rhombus(Pos3 *arg0, s32 arg1, ScaRhombusTestBox *arg2);
s32 sca_test_circle(ScaCircleTestPos *arg0, s32 arg1, ScaCircleTestEntry *arg2);
s32 sca_get_slope_height(s32 arg0, s32 arg1, s32 arg2, ScaSlopeHeightRect *arg3);
u16 sca_get_rect_quadrant_side(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
u32 sca_get_dominant_axis(s32 arg0);
u32 sca_get_dominant_face(s32 arg0);
s32 sca_clamp_2d_to_rect_edge(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6, s32 *arg7);
s32 sca_get_entry_top_y(void *arg0);
s32 sca_get_entry_bottom_y(void *arg0);

s32 sca_calc_quadrant_mask(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return (1 << ((u32) (arg0 - arg2) >> 0x1F)) << (((u32) (arg1 - arg3) >> 0x1E) & 2);
}

s16 sca_check_actor_collision(ScaCheckPos3 *arg0, s32 arg1, s32 arg2, u32 arg3) {
    extern ScaCheckGameView g_game_state;

    ScaCollEntry *p;
    ScaCollEntry *end;
    ScaCheckActor *actor;
    s32 px, pz;
    u32 lo_mask;
    s32 area_mask;
    ScaCheckGameView *sys;

    sys = &g_game_state;
    g_sca_hit_list_cursor = sys->hit_list;
    *g_sca_hit_list_cursor = NULL;
    px = arg0->x;
    pz = arg0->z;
    p = sys->room->coll;
    end = p + ((ColHdr *)p)->count;
    actor = sys->actor;
    lo_mask = arg3 & 0xFFFF;
    arg3 >>= 16;
    area_mask = sca_calc_quadrant_mask(px, pz, p->x, p->z);
    px += arg1;
    pz += arg1;
    if (((u32)arg0 << 1) & 1U) { g_sca_actor_hit_bits[0] = 1; }
    g_sca_actor_hit_bits[0] = 0;

    goto loop_next;
loop_body:
        if (p->mask & area_mask) {
            if (arg1 & 1) {
                s32 ang = gte_ratan2((p->z + (p->h >> 1)) - pz, (p->x + (p->w >> 1)) - px) - actor->rot_y;
                s16 a12 = ang & 0xFFF;
                s16 a = a12;
                u16 r1, r0;
                if ((ang & 0xC00) == 0xC00) {
                    a = 0x1000 - a12;
                } else if (ang & 0x800) {
                    a = a12 - 0x800;
                } else if (ang & 0x400) {
                    a = 0x800 - a12;
                }
                r1 = actor->col_rz;
                r0 = actor->col_rx;
                if (r1 < r0) {
                    arg1 = r1 + (((r0 - r1) * gte_rcos(a)) >> 12);
                } else {
                    arg1 = r0 + (((r1 - r0) * gte_rsin(a)) >> 12);
                }
                px = arg0->x + arg1;
                pz = arg0->z + arg1;
            }
            if (((u32)(px - p->x) < (u32)(p->w + arg1 * 2)) &&
                ((u32)(pz - p->z) < (u32)(p->h + arg1 * 2))) {
                u16 t = p->type;
                if ((t & lo_mask) && !(t & arg3) && (p->flags & arg2)) {
                    *g_sca_hit_list_cursor = p;
                    g_sca_hit_list_cursor++;
                    *g_sca_hit_list_cursor = NULL;
                    if (arg3 != 0) {
                        g_sca_saved_actor_x = actor->col_x;
                        g_sca_saved_actor_z = actor->col_z;
                        if (k_sca_pushout_handler_table[p->type & 0xF](actor, arg1, p) != 0) {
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
                                if (((u32)arg2 << 1) & 1U) { *(s32 *)256 = x2; *(s32 *)260 = x2; *(s32 *)264 = x2; *(s32 *)268 = x2; *(s32 *)512 = x1; *(s32 *)516 = x1; *(s32 *)520 = x1; *(u32 *)768 = v200; *(u32 *)772 = v200; *(u32 *)776 = v200; *(u32 *)780 = v200; *(u32 *)784 = v200; *(u32 *)788 = v200; *(u32 *)792 = v200; *(u32 *)796 = v200; *(u32 *)800 = v200; *(s32 *)1024 = v28; *(s32 *)1028 = v28; *(s32 *)1032 = v28; *(s32 *)1036 = v28; *(s32 *)1040 = v28; *(s32 *)1044 = v28; *(s32 *)1048 = v28; *(s32 *)1052 = v28; *(s32 *)1280 = d; }
                                actor->be_flag |= 0x4000;
                            }
                        }
                    } else {
                        s32 ret;
                        switch (p->type & 0xF) {
                        case SCA_COL_SHAPE_BOX:
                        case SCA_COL_SHAPE_CAPSULE_X:
                        case SCA_COL_SHAPE_CAPSULE_Z:
                            g_sca_actor_hit_bits[0] |= 1;
                            break;
                        case SCA_COL_SHAPE_DIAG_SW:
                            ret = sca_test_diag_sw(&actor->col_x, arg1, p);
                        or_ret:
                            {
                                u32 v = (u16)g_sca_actor_hit_bits[0];
                                if (((u32)actor << 1) & 1U) { actor->pos_x = 0; }
                                v |= ret;
                                if (((u32)arg0 << 1) & 1U) { actor->pos_z = 0; }
                                g_sca_actor_hit_bits[0] = v;
                            }
                            break;
                        case SCA_COL_SHAPE_DIAG_SE:
                            ret = sca_test_diag_se(&actor->col_x, arg1, p);
                            goto or_ret;
                        case SCA_COL_SHAPE_DIAG_NW:
                            ret = sca_test_diag_nw(&actor->col_x, arg1, p);
                            goto or_ret;
                        case SCA_COL_SHAPE_DIAG_NE:
                            ret = sca_test_diag_ne(&actor->col_x, arg1, p);
                            goto or_ret;
                        case SCA_COL_SHAPE_RHOMBUS:
                            ret = sca_test_rhombus(&actor->col_x, arg1, p);
                            goto or_ret;
                        case SCA_COL_SHAPE_CIRCLE:
                            ret = sca_test_circle(&actor->col_x, arg1, p);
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
                            g_sca_actor_hit_bits[0] |= 0x10;
                            g_sca_last_hit_col_ptr[0] = p;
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

s32 sca_check_object_collision(ScaObjColActor *arg0, s32 arg1, u32 arg2) {
    extern ScaObjColGameView g_game_state;

    s32 px;
    s32 pz;
    ColBox *p;
    ColBox *end;
    u32 mask;
    u32 fbit;
    s32 w2;
    s32 h2;

    if (arg0->flags & 8) {
        return 0;
    }
    px = arg0->x + arg0->ox;
    pz = arg0->z + arg0->oz;
    p = g_game_state.room->boxes;
    end = p + ((ColHdr *)p)->count;
    mask = sca_calc_quadrant_mask(px, pz, ((ColHdr *)p)->cx, ((ColHdr *)p)->cz);
    {
        u8 fl = arg0->floor;
        g_sca_object_hit_bits[0] = 0;
        w2 = arg0->rx;
        h2 = arg0->rz;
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
        if ((attr & 0x4000) && !(attr & arg2) && (p->floor_mask & fbit)) {
            if ((attr & 0xF) != 10) {
                if (arg2 != 0) {
                    s32 hz = h2 >> 1;
                    sca_pushout_box(arg0, hz, p);
                    px = (arg0->x + arg0->ox) + (w2 >> 1);
                    pz = (arg0->z + arg0->oz) + hz;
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
    if (((u32)arg0 << 1) & 1U) {
        mask = (u32)arg0->y;
        arg0->x = (s32)((u32)end + (u32)(end + 1) + (u32)(end + 2) + fbit + (fbit ^ 1) + mask);
    }
    return g_sca_object_hit_bits[0];
}

s32 sca_resolve_box_overlap(void *arg0, s32 arg1, void *arg2) {
    s16 temp_v1;
    s16 temp_v1_3;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_a2;
    s32 var_a3;
    u16 temp_a0;

    temp_v1 = (*(s16 *)(arg2));
    temp_a0 = (*(u16 *)((s8 *)(arg0) + (0x12C)));
    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x120)));
    var_a2 = (((*(u16 *)((s8 *)(arg2) + (4))) + temp_v1 + temp_a0) - temp_a1) + 1;
    temp_v1_2 = ((temp_v1 - temp_a0) - temp_a1) - 1;
    if (-temp_v1_2 < var_a2) {
        var_a2 = temp_v1_2;
    }
    temp_v1_3 = (*(s16 *)((s8 *)(arg2) + (2)));
    temp_a0_2 = (*(s32 *)((s8 *)(arg0) + (0x128)));
    var_a3 = (((*(u16 *)((s8 *)(arg2) + (6))) + temp_v1_3 + arg1) - temp_a0_2) + 1;
    temp_v1_4 = ((temp_v1_3 - arg1) - temp_a0_2) - 1;
    if (-temp_v1_4 < var_a3) {
        var_a3 = temp_v1_4;
    }
    sca_apply_pushout_clamp(arg0, (unsigned char *)(arg0) + 0x1B4, var_a2, var_a3);
}

s32 sca_pushout_box(ScaBoxPushActor *arg0, s32 arg1, ScaPushBox *arg2) {
    u32 w = arg0->col_rx * 2 + arg2->w;
    u32 h = arg0->col_rz * 2 + arg2->h;
    u32 dx;
    u32 dz;
    u32 flg;
    s32 d;

    dx = (arg0->prev_x + arg0->col_rx) - arg2->x;
    flg = (dx >= w) << 1;
    dz = (arg0->prev_z + arg0->col_rz) - arg2->z;
    flg |= (dz >= h);
    if (dx == (u32)-1 || dx == w + 1) {
        flg = 2;
    }
    if (dz == (u32)-1 || dz == (arg2->h + arg0->col_rz * 2 + 1)) {
        flg = 1;
    }
    if (flg == 0) {
        return sca_resolve_box_overlap(arg0, arg1, arg2);
    }
    if (flg & 2) {
        s32 c;
        d = arg0->col_x - arg0->prev_x;
        w = arg0->col_rx + (arg2->w >> 1) + 1;
        c = arg2->x + (arg2->w >> 1);
        arg0->col_x = (d >= 0) ? (c - (s32)w) : (c + (s32)w);
    }
    if (flg & 1) {
        s32 c;
        d = arg0->col_z - arg0->prev_z;
        h = arg0->col_rz + (arg2->h >> 1) + 1;
        c = arg2->z + (arg2->h >> 1);
        arg0->col_z = (d >= 0) ? (c - (s32)h) : (c + (s32)h);
    }
    return 1;
}

s32 sca_apply_pushout_clamp(ScaClampActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 flags;
    s32 a, b;

    flags = (u32)(arg2 ^ (arg0->col_x - arg0->prev_x)) >> 31;
    flags |= ((u32)(arg3 ^ (arg0->col_z - arg0->prev_z)) >> 30) & 2;
    switch (flags) {
    case SCA_PUSHOUT_AXIS_X_OPPOSE:
        if (arg2 < 0) a = -arg2; else a = arg2;
        if (a <= 400) {
            arg0->col_x += arg2;
            return 1;
        }
        goto case3;
    case SCA_PUSHOUT_AXIS_Z_OPPOSE:
        if (arg3 < 0) a = -arg3; else a = arg3;
        if (a <= 400) {
            arg0->col_z += arg3;
            return 1;
        }
    case SCA_PUSHOUT_AXIS_XZ_OPPOSE:
    case3:
        if (arg2 < 0) a = -arg2; else a = arg2;
        if (arg3 < 0) b = -arg3; else b = arg3;
        if (a < b) {
            if (arg2 < 0) a = -arg2; else a = arg2;
            if (a > 800) {
                goto reset;
            }
            arg0->col_x += arg2;
        } else {
            if (arg3 < 0) a = -arg3; else a = arg3;
            if (a > 800) {
                goto reset;
            }
            arg0->col_z += arg3;
        }
        return 1;
    default:
        if (arg2 < 0) a = -arg2; else a = arg2;
        if (arg3 < 0) b = -arg3; else b = arg3;
        if (a < b) {
            arg0->col_x += arg2;
        } else {
            arg0->col_z += arg3;
        }
        return 1;
    }
reset:
    arg0->col_x = arg0->prev_x;
    arg0->col_z = arg0->prev_z;
    return 1;
}

s32 sca_pushout_diag_sw(ScaDiagActor *arg0, s32 arg1, ScaDiagRect *arg2) {
    s32 r2 = arg1 * 2;
    s32 num = (-r2 - arg2->h) * (arg0->col_x - (arg2->x - arg1));
    s32 line_z = num / (arg2->w + r2);
    s32 rel_z = arg0->col_z - (arg2->h + arg2->z);
    if (line_z < rel_z) {
        s32 x0_18 = (s16)(arg2->x / 18);
        s32 z1_18 = (arg2->h + arg2->z) / 18;
        s32 x1_18 = (arg2->w + arg2->x) / 18;
        s32 z0_18 = (s16)(arg2->z / 18);
        s32 dz18 = z0_18 - z1_18;
        s32 ox_18 = (s16)(arg0->prev_x / 18);
        s32 dx18 = x1_18 - x0_18;
        s32 oz_18 = (s16)(arg0->prev_z / 18);

        if (((dz18 * ox_18 - dx18 * oz_18) - x0_18 * z0_18 + x1_18 * z1_18) < 0) {
            if ((u32)(arg0->col_x - arg2->x) < (u32)(arg2->w + arg1) && (u32)(arg0->col_z - arg2->z) < (u32)(arg2->h + arg1)) {
                return sca_pushout_box(arg0, arg1, arg2);
            }
            return 1;
        } else {
            s32 dx, push_x, push_z, ax;
            num = rel_z - line_z;
            dx = ((arg2->w + arg1) * num) / (arg2->h + arg1);
            push_x = (dx * num * num) / (dx * dx + num * num);
            push_z = (dx * dx * num) / (dx * dx + num * num);
            ax = push_x < 0 ? -push_x : push_x;
            if (ax <= 400) {
                s32 az = push_z < 0 ? -push_z : push_z;
                if (az <= 400) {
                    s32 side = ((arg0->col_x / 18) - x0_18) * dz18 - ((arg0->col_z / 18) - z1_18) * dx18;
                    arg0->col_x -= push_x;
                    arg0->col_z -= push_z;
                    if (side >= 0) {
                        return 1;
                    }
                }
            }
            arg0->col_x = arg0->prev_x;
            arg0->col_z = arg0->prev_z;
            return 1;
        }
    }
    return 0;
}

s32 sca_test_diag_sw(void *arg0, s32 arg1, void *arg2) {
    s32 temp_t0;
    u16 temp_t1;

    temp_t0 = arg1 * 2;
    temp_t1 = (*(u16 *)((s8 *)(arg2) + (6)));
    return ((s32) (((*(s32 *)(arg0)) - ((*(s16 *)(arg2)) - arg1)) * (-(s32) temp_t1 - temp_t0)) / (s32) ((*(u16 *)((s8 *)(arg2) + (4))) + temp_t0)) < ((*(s32 *)((s8 *)(arg0) + (8))) - ((*(s16 *)((s8 *)(arg2) + (2))) + temp_t1 + arg1));
}

s32 sca_pushout_diag_se(ScaDiagSeActor *arg0, s32 arg1, ScaDiagBox *arg2) {
    s16 z1 = arg2->d + arg2->z;
    s16 z0 = arg2->z;
    s16 x0 = arg2->x;
    s32 px = arg0->col_x;
    s32 num_z;
    s32 dz;
    s16 x1;
    s32 dx;
    s32 proj;
    s32 pz;
    s32 num_z2;
    s32 num;

    proj = (num = (dz = z1 - (num_z = z0 - arg1)) * (px - x0)) / (dx = ((x1 = arg2->w + arg2->x) + arg1) - x0);
    if (((u32)num << 1) & 1U) { s32 a = (num^1)*(num+3); s32 b = (num^2)*(num+5); s32 c = (num^4)*(num+7); return (a^b) + (b^c) + (a*c) + num; }
    pz = arg0->col_z;
    num_z2 = pz - num_z;
    if (((u32)num_z << 1) & 1U) return sca_pushout_box((ScaDiagSeActor *)x0, num_z, NULL);
    if (proj < num_z2) {
        s32 sx0 = (s16)(x0 / 18);
        s32 sz0 = (s16)(z0 / 18);
        s32 sx1 = (s16)(x1 / 18);
        s32 sz1 = (s16)(z1 / 18);
        s32 sdz;
        s32 sdx;
        if (((((sdz = sz1 - sz0) * (s16)((s16)arg0->prev_x / 18)) - ((sdx = sx1 - sx0) * (s16)((s16)arg0->prev_z / 18))) - (sx0 * sz1)) + (sx1 * sz0) < 0) {
            if (((u32)(px - (x0 - arg1)) < (u32)(arg2->w + arg1)) && ((u32)(pz - z0) < (u32)(arg2->d + arg1))) {
                if (((u32)arg0 << 1) & 1U) { s32 t = (s32)arg0; t = (t ^ 1) + 3; if (t == 0) return t; }
                return sca_pushout_box(arg0, arg1, arg2);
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
            if (abs_x <= 400) {
                s32 abs_z = off_z < 0 ? -off_z : off_z;
                if (abs_z <= 400) {
                    s32 cross = ((px / 18) - sx0) * sdz - ((pz / 18) - sz0) * sdx;
                    arg0->col_x = px + off_x;
                    arg0->col_z -= off_z;
                    if (cross >= 0) {
                        return 1;
                    }
                }
            }
        }
        arg0->col_x = (s16)arg0->prev_x;
        arg0->col_z = (s16)arg0->prev_z;
        return 1;
    }
    return 0;
}

s32 sca_test_diag_se(void *arg0, s32 arg1, void *arg2) {
    s32 temp_t0;
    u16 temp_a3;
    u16 temp_t1;

    temp_t0 = arg1 * 2;
    temp_a3 = (*(u16 *)((s8 *)(arg2) + (4)));
    temp_t1 = (*(u16 *)((s8 *)(arg2) + (6)));
    return ((s32) (((*(s32 *)(arg0)) - ((*(s16 *)(arg2)) + temp_a3 + arg1)) * -(temp_t1 + temp_t0)) / (s32) -(temp_a3 + temp_t0)) < ((*(s32 *)((s8 *)(arg0) + (8))) - ((*(s16 *)((s8 *)(arg2) + (2))) + temp_t1 + arg1));
}

s32 sca_pushout_diag_nw(ScaDiagActor *arg0, s32 arg1, ScaDiagBox *arg2) {
    s16 z1 = arg2->d + arg2->z;
    s16 z0 = arg2->z;
    s16 x0 = arg2->x;
    s32 px = arg0->col_x;
    s32 num_x;
    s32 dz;
    s16 x1;
    s32 dx;
    s32 proj;
    s32 pz;
    s32 num_z;
    s32 num;

    proj = (num = (dz = (z1 + arg1) - z0) * (px - (num_x = x0 - arg1))) / (dx = (x1 = arg2->w + x0) - num_x);
    if (((u32)num << 1) & 1U) { s32 a = (num^1)*(num+3); s32 b = (num^2)*(num+5); s32 c = (num^4)*(num+7); return (a^b) + (b^c) + (a*c) + num; }
    pz = arg0->col_z;
    num_z = pz - z0;
    
    if (num_z < proj) {
        s32 sx0 = (s16)(x0 / 18);
        s32 sz0 = (s16)(z0 / 18);
        s32 sx1 = (s16)(x1 / 18);
        s32 sz1 = (s16)(z1 / 18);
        s32 sdz;
        s32 sdx;
        if (((((sdz = sz1 - sz0) * (s16)(arg0->prev_x / 18)) - ((sdx = sx1 - sx0) * (s16)(arg0->prev_z / 18))) - (sx0 * sz1)) + (sx1 * sz0) > 0) {
            if (((u32)(px - x0) < (u32)(arg2->w + arg1)) && ((u32)(pz - (z0 - arg1)) < (u32)(arg2->d + arg1))) {
                return sca_pushout_box(arg0, arg1, arg2);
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
            if (abs_x <= 400) {
                s32 abs_z = off_z < 0 ? -off_z : off_z;
                if (abs_z <= 400) {
                    s32 cross = ((px / 18) - sx0) * sdz - ((pz / 18) - sz0) * sdx;
                    arg0->col_x = px + off_x;
                    arg0->col_z -= off_z;
                    if (cross <= 0) {
                        return 1;
                    }
                }
            }
        }
        arg0->col_x = arg0->prev_x;
        arg0->col_z = arg0->prev_z;
        return 1;
    }
    return 0;
}

s32 sca_test_diag_nw(void *arg0, s32 arg1, void *arg2) {
    return ((*(s32 *)((s8 *)(arg0) + (8))) - ((*(s16 *)((s8 *)(arg2) + (2))) - arg1)) < ((s32) (((*(s32 *)(arg0)) - ((*(s16 *)(arg2)) - arg1)) * ((*(u16 *)((s8 *)(arg2) + (6))) + (arg1 * 2))) / (s32) ((*(u16 *)((s8 *)(arg2) + (4))) + (arg1 * 2)));
}

s32 sca_pushout_diag_ne(ScaDiagNeActor *arg0, s32 arg1, ScaDiagNeRect *arg2) {
    s16 z2 = arg2->h + arg2->z;
    s16 z1 = arg2->z;
    s16 x1 = arg2->x;
    s32 z2_pad;
    s16 x2;
    s32 dx_span;
    s32 line_z;
    s32 diff_z;
    s32 num;

    line_z = (num = (z1 - (z2_pad = z2 + arg1)) * (arg0->col_x - x1)) / (dx_span = ((x2 = arg2->w + x1) + arg1) - x1);
    if (((u32)num << 1) & 1U) { s32 c0 = num + 1; s32 c1 = num + 2; return c0 + c1 + num; }
    diff_z = arg0->col_z - z2_pad;
    if (diff_z < line_z) {
        s32 rx1 = (s16)(x1 / 18);
        s32 rz2 = (s16)(z2 / 18);
        s32 rx2 = (s16)(x2 / 18);
        s32 rz1 = (s16)(z1 / 18);
        s32 dx_r;
        s32 dz_r;
        if (((((dz_r = rz1 - rz2) * (s16)(arg0->prev_x / 18)) - ((dx_r = rx2 - rx1) * (s16)(arg0->prev_z / 18))) - (rx1 * rz1)) + (rx2 * rz2) > 0) {
            if (((u32)(arg0->col_x - (x1 - arg1)) < (u32)(arg2->w + arg1)) &&
                ((u32)(arg0->col_z - (z1 - arg1)) < (u32)(arg2->h + arg1))) {
                return sca_pushout_box(arg0, arg1, arg2);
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
            if (ax <= 400) {
                s32 az = adj_z < 0 ? -adj_z : adj_z;
                if (az <= 400) {
                    s32 cross = ((arg0->col_x / 18) - rx1) * dz_r - ((arg0->col_z / 18) - rz2) * dx_r;
                    arg0->col_x -= adj_x;
                    arg0->col_z -= adj_z;
                    if (cross <= 0) {
                        return 1;
                    }
                }
            }
        }
        arg0->col_x = arg0->prev_x;
        arg0->col_z = arg0->prev_z;
        return 1;
    }
    return 0;
}

s32 sca_test_diag_ne(ScaPoint3 *arg0, s32 arg1, ScaBox2d *arg2) {
    return (arg0->z - (arg2->z - arg1)) < (((arg0->x - (arg2->x + arg2->w + arg1)) * (-arg2->h - arg1 * 2)) / (arg2->w + arg1 * 2));
}

s32 sca_pushout_rhombus(Actor *arg0, s32 arg1, ScaRhombusBox *arg2) {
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
    w = arg2->w;
    x1 = arg2->x;
    d = arg2->d;
    z1 = arg2->z;
    az = arg0->z;
    ax = arg0->x;
    x2 = w + x1;
    do { z2 = d + z1; } while (0);
    cx = x1 + (w >> 1);
    cz = z1 + (d >> 1);
    quad = (((u32)(az - cz) >> 30) & 2) | ((u32)(ax - cx) >> 31);

    switch (quad) {
    case SCA_QUAD_POS_X_POS_Z:
        {
            s32 z2a = z2 + arg1;
            s32 dx_e;
            s32 dz_p;
            d_var = (cz - z2a) * ((ax + arg0->dx) - cx);
            dx_e = (x2 + arg1) - cx;
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - z2a;
            if (dz_p < d_var) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / (z2a - cz);
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                        s32 nz;
                        arg0->x = ax - ox;
                        p1x = (s16)(cx / 18);
                        p1z = (s16)(z2 / 18);
                        p2x = (s16)(x2 / 18);
                        p2z = (s16)(cz / 18);
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) <= 0) {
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
            s32 dz_e = (z2 + arg1) - cz;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + arg0->dx) - ((s16)x1 - arg1));
            dx_e = cx - ((s16)x1 - arg1);
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - cz;
            if (dz_p < d_var) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / dz_e;
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                                                s32 nz;
                        arg0->x = ax + ox;
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        p1z = (s16)(cz / 18);
                        p2x = (s16)(cx / 18);
                        { s32 bx = (s16)arg2->x; p2z = (s16)(z2 / 18); p1x = (s16)(bx / 18); }
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) <= 0) {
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
            s32 z1a = (s16)z1 - arg1;
            s32 dz_e = cz - z1a;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + arg0->dx) - cx);
            dx_e = (x2 + arg1) - cx;
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - z1a;
            if (d_var < dz_p) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / dz_e;
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                        s32 nz;
                        arg0->x = ax + ox;
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        p1x = (s16)(cx / 18);
                        p2x = (s16)(x2 / 18);
                        { s32 bz = (s16)arg2->z; p2z = (s16)(cz / 18); p1z = (s16)(bz / 18); }
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) < 0) {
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
            s32 z1a = (s16)z1 - arg1;
            s32 dz_e = z1a - cz;
            s32 dx_e;
            s32 dz_p;
            d_var = dz_e * ((ax + arg0->dx) - ((s16)x1 - arg1));
            dx_e = cx - ((s16)x1 - arg1);
            d_var /= dx_e;
            dz_p = (az + arg0->dz) - cz;
            if (d_var < dz_p) {
                d_var = dz_p - d_var;
                {
                s32 abs_x;
                k = (dx_e * d_var) / (cz - z1a);
                ox = (k * d_var * d_var) / ((k * k) + (d_var * d_var));
                oz = (k * k * d_var) / ((k * k) + (d_var * d_var));
                abs_x = (ox < 0) ? -ox : ox;
                if (abs_x < 0x191) {
                    s32 abs_z = (oz < 0) ? -oz : oz;
                    if (abs_z < 0x191) {
                        s32 nz;
                        arg0->x = ax - ox;
                        nz = arg0->z - oz;
                        arg0->z = nz;
                        p1z = (s16)(cz / 18);
                        p1x = (s16)((s16)arg2->x / 18);
                        p2x = (s16)(cx / 18);
                        p2z = (s16)((s16)arg2->z / 18);
                        if (((((arg0->x + arg0->dx) / 18) - p1x) * (p2z - p1z)) -
                            ((((nz + arg0->dz) / 18) - p1z) * (p2x - p1x)) < 0) {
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
    arg0->x = arg0->old_x;
    arg0->z = arg0->old_z;
    return 1;

ret0:

    return 0;
}

s32 sca_test_rhombus(Pos3 *arg0, s32 arg1, ScaRhombusTestBox *arg2) {
    s16 x1;
    s16 z1;
    s16 cx;
    s16 cz;
    s32 dx;
    s32 dz;
    s32 q;
    s32 y;

    x1 = arg2->w + arg2->x;
    z1 = arg2->d + arg2->z;
    cx = arg2->x + (arg2->w >> 1);
    cz = arg2->z + (arg2->d >> 1);
    dz = arg0->z - cz;
    q = ((u32)dz >> 30) & 2;
    dx = arg0->x - cx;

    switch ((s32)(q | ((u32)dx >> 31))) {
        case SCA_QUAD_POS_X_POS_Z:
            y = (cz - (z1 + arg1)) * dx;
            y /= ((x1 + arg1) - cx);
            if (arg0->z - (z1 + arg1) < y) {
                return 1;
            }
            break;
        case SCA_QUAD_NEG_X_POS_Z:
            y = ((z1 + arg1) - cz) * (arg0->x - (arg2->x - arg1));
            y /= (cx - (arg2->x - arg1));
            if (dz < y) {
                return 1;
            }
            break;
        case SCA_QUAD_POS_X_NEG_Z:
            y = (cz - (arg2->z - arg1)) * dx;
            y /= ((x1 + arg1) - cx);
            if (y < arg0->z - (arg2->z - arg1)) {
                return 1;
            }
            break;
        case SCA_QUAD_NEG_X_NEG_Z:
            y = ((arg2->z - arg1) - cz) * (arg0->x - (arg2->x - arg1));
            y /= (cx - (arg2->x - arg1));
            if (y < dz) {
                return 1;
            }
            break;
    }
    return 0;
}

s32 sca_pushout_circle(ScaCirclePushActor *arg0, s32 arg1, ScaCircleEntry *arg2) {
    extern s32 gte_sqrt_u32(s32);

    u32 half = arg2->w >> 1;
    s32 dx = arg0->col_x - (arg2->x + half);
    s32 dz = arg0->col_z - (arg2->z + half);
    s32 rad = half + arg1;
    s32 dist = gte_sqrt_u32(dx * dx + dz * dz);

    rad -= dist;
    if (rad <= 0) {
        return 0;
    }
    arg0->col_x += ((dx + 8) * rad) / dist;
    arg0->col_z += ((dz + 8) * rad) / dist;
    return 1;
}

s32 sca_test_circle(ScaCircleTestPos *arg0, s32 arg1, ScaCircleTestEntry *arg2) {
    extern s32 gte_sqrt_u32(s32);

    s32 r = arg2->w >> 1;
    s32 dx = arg0->x - (arg2->x + r);
    s32 dy = arg0->z - (arg2->z + r);
    s32 lim = r + arg1;

    return (lim - gte_sqrt_u32(dx * dx + dy * dy)) > 0;
}

void sca_pushout_capsule_x(ScaCapsuleXActor *arg0, s32 arg1, ScaCapsuleXRect *arg2) {
    extern ScaCapsuleXRect g_sca_capsule_circle_tmp;

    u32 code;
    u16 h = arg2->h;
    code = ((u32)(arg0->col_x - (s16)((arg2->w + arg2->x) - (h >> 1))) >> 30) & 2;
    code |= (u32)(arg0->col_x - (s16)(arg2->x + (h >> 1))) >> 31;
    switch (code) {
    case SCA_CAPSULE_REGION_MAX_CAP:
        g_sca_capsule_circle_tmp.w = h;
        g_sca_capsule_circle_tmp.x = arg2->w + arg2->x - arg2->h;
        g_sca_capsule_circle_tmp.h = arg2->h;
        g_sca_capsule_circle_tmp.z = arg2->z;
        sca_pushout_circle(arg0, arg1, &g_sca_capsule_circle_tmp);
        break;
    case SCA_CAPSULE_REGION_MIDDLE:
        sca_pushout_box(arg0, arg1, arg2);
        break;
    case SCA_CAPSULE_REGION_MIN_CAP:
        g_sca_capsule_circle_tmp.w = h;
        g_sca_capsule_circle_tmp.x = arg2->x;
        g_sca_capsule_circle_tmp.h = arg2->h;
        g_sca_capsule_circle_tmp.z = arg2->z;
        sca_pushout_circle(arg0, arg1, &g_sca_capsule_circle_tmp);
        break;
    }
}

s32 sca_test_capsule_x(ScaCapsuleXTestPos *arg0, s32 arg1, ScaCapsuleXTestRect *arg2) {
    extern ScaCapsuleXTestRect g_sca_capsule_circle_tmp;

    u32 code;
    u16 h = arg2->h;
    code = ((u32)(arg0->x - (s16)((arg2->w + arg2->x) - (h >> 1))) >> 30) & 2;
    code |= (u32)(arg0->x - (s16)(arg2->x + (h >> 1))) >> 31;
    switch (code) {
    case SCA_CAPSULE_REGION_MAX_CAP:
        g_sca_capsule_circle_tmp.w = h;
        g_sca_capsule_circle_tmp.x = arg2->w + arg2->x - arg2->h;
        g_sca_capsule_circle_tmp.h = arg2->h;
        g_sca_capsule_circle_tmp.z = arg2->z;
        return sca_test_circle(arg0, arg1, &g_sca_capsule_circle_tmp);
    case SCA_CAPSULE_REGION_MIDDLE:
        return 1;
    case SCA_CAPSULE_REGION_MIN_CAP:
        g_sca_capsule_circle_tmp.w = h;
        g_sca_capsule_circle_tmp.x = arg2->x;
        g_sca_capsule_circle_tmp.h = arg2->h;
        g_sca_capsule_circle_tmp.z = arg2->z;
        return sca_test_circle(arg0, arg1, &g_sca_capsule_circle_tmp);
    }
}

void sca_pushout_capsule_z(ScaCapsuleZActor *arg0, s32 arg1, ScaCapsuleZRect *arg2) {
    extern ScaCapsuleZRect g_sca_capsule_circle_tmp;

    u32 code;
    u16 w = arg2->w;
    code = ((u32)(arg0->col_z - (s16)((arg2->h + arg2->z) - (w >> 1))) >> 30) & 2;
    code |= (u32)(arg0->col_z - (s16)(arg2->z + (w >> 1))) >> 31;
    switch (code) {
    case SCA_CAPSULE_REGION_MAX_CAP:
        g_sca_capsule_circle_tmp.h = w;
        g_sca_capsule_circle_tmp.z = arg2->h + arg2->z - arg2->w;
        g_sca_capsule_circle_tmp.w = arg2->w;
        g_sca_capsule_circle_tmp.x = arg2->x;
        sca_pushout_circle(arg0, arg1, &g_sca_capsule_circle_tmp);
        break;
    case SCA_CAPSULE_REGION_MIDDLE:
        sca_pushout_box(arg0, arg1, arg2);
        break;
    case SCA_CAPSULE_REGION_MIN_CAP:
        g_sca_capsule_circle_tmp.h = w;
        g_sca_capsule_circle_tmp.z = arg2->z;
        g_sca_capsule_circle_tmp.w = arg2->w;
        g_sca_capsule_circle_tmp.x = arg2->x;
        sca_pushout_circle(arg0, arg1, &g_sca_capsule_circle_tmp);
        break;
    }
}

s32 sca_test_capsule_z(ScaCapsuleZTestPos *arg0, s32 arg1, Rect4 *arg2) {
    extern Rect4 g_sca_capsule_circle_tmp;

    u32 code;

    code = ((u32)(arg0->z - (s16)(arg2->h + arg2->z - (arg2->w >> 1))) >> 30) & 2;
    code |= (u32)(arg0->z - (s16)(arg2->z + (arg2->w >> 1))) >> 31;

    switch (code) {
    case SCA_CAPSULE_REGION_MAX_CAP:
        g_sca_capsule_circle_tmp.h = arg2->w;
        g_sca_capsule_circle_tmp.z = (arg2->h + arg2->z) - arg2->w;
        g_sca_capsule_circle_tmp.w = arg2->w;
        g_sca_capsule_circle_tmp.x = arg2->x;
        return sca_test_circle(arg0, arg1, &g_sca_capsule_circle_tmp);
    case SCA_CAPSULE_REGION_MIDDLE:
        return 1;
    case SCA_CAPSULE_REGION_MIN_CAP:
        g_sca_capsule_circle_tmp.h = arg2->w;
        g_sca_capsule_circle_tmp.z = arg2->z;
        g_sca_capsule_circle_tmp.w = arg2->w;
        g_sca_capsule_circle_tmp.x = arg2->x;
        return sca_test_circle(arg0, arg1, &g_sca_capsule_circle_tmp);
    }
}

s32 sca_pushout_slope(ScaSlopeActor *arg0, s32 arg1, ScaSlopeColBox *arg2) {
    s32 y;
    s32 pos_y_cur;

    sca_get_slope_height(arg0->col_x, arg0->col_z, arg1, arg2);
    pos_y_cur = arg0->pos_y;
    if (arg2->floor_info & 0x20) {
        if (arg0->prev_x < arg2->x - arg1 || arg0->prev_x > arg2->x + arg2->w + arg1) {
            return sca_pushout_box(arg0, arg1, arg2);
        }
        if (arg0->col_z < arg2->z || arg0->col_z > arg2->z + arg2->h) {
            arg0->floor_idx = (pos_y_cur - 900) / -1800;
            arg0->pos_y = -((u8)arg0->floor_idx * 1800);
            return 1;
        }
    } else {
        if (arg0->prev_z + arg0->col_ofs_z < arg2->z - arg1 || arg0->prev_z + arg0->col_ofs_z > arg2->z + arg2->h + arg1) {
            return sca_pushout_box(arg0, arg1, arg2);
        }
        if (arg0->col_x < arg2->x || arg0->col_x > arg2->x + arg2->w) {
            arg0->floor_idx = (pos_y_cur - 900) / -1800;
            arg0->pos_y = -((u8)arg0->floor_idx * 1800);
            return 1;
        }
    }
    y = sca_get_slope_height(arg0->col_x, arg0->col_z, arg1, arg2) - ((arg2->floor_info >> 6) & 0x1F) * 1800;
    arg0->pos_y = y;
    arg0->floor_idx = y / -1800;
    return 1;
}

s32 sca_trigger_stairs(ScaStairActor *arg0, s32 arg1, ScaStairBox *arg2) {
    extern ScaStairGameView g_game_state;

    u32 kind = arg2->floor_info >> 4;
    s32 h;
    s32 steps;

    if (kind & 2) {
        { s32 t = arg2->x + 250; if ((u32)(arg0->col_x - t) > (u32)(arg2->w - 500)) return 0; }
        { s32 t = arg2->z - 650; if ((u32)(arg0->col_z - t) > (u32)(arg2->h + 1300)) return 0; }
    } else {
        { s32 t = arg2->z + 250; if ((u32)(arg0->col_z - t) > (u32)(arg2->h - 500)) return 0; }
        { s32 t = arg2->x - 650; if ((u32)(arg0->col_x - t) > (u32)(arg2->w + 1300)) return 0; }
    }
    h = sca_get_entry_top_y(arg2) - sca_get_entry_bottom_y(arg2);
    steps = h / -1800;
    arg0->r_no_1 = 7;
    if (arg0->r_no_0 == 4) {
        arg0->r_no_1 = 26;
    }
    arg0->stair_steps = steps - 1;
    arg0->r_no_2 = 0;
    arg0->stair_dir = 0;
    if (kind & 2) {
        if (arg0->col_z - arg2->z < (s32)(arg2->h >> 1)) {
            arg0->stair_yaw = 0xC00;
            if (kind & 1) {
                arg0->stair_dir = 1;
            }
            arg0->col_z = arg2->z - arg1;
        } else {
            arg0->stair_yaw = 0x400;
            if (!(kind & 1)) {
                arg0->stair_dir = 1;
            }
            arg0->col_z = arg2->z + arg2->h + arg1;
        }
    } else {
        if (arg0->col_x - arg2->x < (s32)(arg2->w >> 1)) {
            arg0->stair_yaw = 0;
            if (kind & 1) {
                arg0->stair_dir = 1;
            }
            arg0->col_x = arg2->x - arg1;
        } else {
            arg0->stair_yaw = 0x800;
            if (!(kind & 1)) {
                arg0->stair_dir = 1;
            }
            arg0->col_x = arg2->x + arg2->w + arg1;
        }
    }
    arg0->flags |= 8;
    g_game_state.game_flags |= 0x40;
    return 1;
}

s32 sca_pushout_curve_ramp(ScaCurveActor *arg0, s32 arg1, ScaCurveBox *arg2) {
    extern s32 gte_sqrt_u32(s32);

    s32 r;
    s32 d;
    s32 dx;
    s32 dy;
    s32 dist;
    s32 adiff;

    if (((u32)arg0 << 1) & 1U) {
        arg0->pos_y = arg1;
    }
    r = arg2->h >> 1;
    d = (arg2->z + r) - arg0->col_z;
    if (d < 0) {
        d = -d;
    }
    if (r / 2 < d) {
        arg0->pos_y += ((d * 2 - r) * 160) / r;
    }
    dx = (arg0->col_z + arg0->col_ofs_z) - (arg2->z + r);
    dy = arg0->pos_y - (sca_get_entry_bottom_y(arg2) - r);
    dist = gte_sqrt_u32(dx * dx + dy * dy);
    r -= dist;
    adiff = r;
    if (r < 0) {
        adiff = -r;
    }
    if (adiff >= 11) {
        dist++;
        arg1 = dx * r;
        arg0->col_z += arg1 / dist;
        arg1 = dy * r;
        arg0->pos_y += arg1 / dist;
    }
    return 1;
}

s32 sca_get_slope_height(s32 arg0, s32 arg1, s32 arg2, ScaSlopeHeightRect *arg3) {
    switch ((arg3->flags & 0x30) >> 4) {
    case SCA_RAMP_DIR_NEG_X:
        arg2 = -((arg0 - (arg3->x + arg3->w)) * 1800) / arg3->w;
        break;
    case SCA_RAMP_DIR_POS_X:
        arg2 = -((arg3->x - arg0) * 1800) / arg3->w;
        break;
    case SCA_RAMP_DIR_NEG_Z:
        arg2 = -((arg1 - (arg3->y + arg3->h)) * 1800) / arg3->h;
        break;
    case SCA_RAMP_DIR_POS_Z:
        arg2 = -((arg3->y - arg1) * 1800) / arg3->h;
        break;
    }
    if (arg2 > 1800) {
        arg2 = 1800;
    }
    if (arg2 < 0) {
        arg2 = 0;
    }
    return arg2;
}

s32 sca_get_stairs_height(Pos3 *arg0, s32 arg1, s32 arg2, ScaStairHeightBox *arg3) {
    s32 ret;

    switch ((arg3->flags & 0x30) >> 4) {
        case SCA_RAMP_DIR_NEG_X:
            ret = (((arg3->x + arg3->w) - arg0->x) / 540) * 450;
            break;
        case SCA_RAMP_DIR_POS_X:
            ret = ((arg0->x - arg3->x) / 540) * 450;
            break;
        case SCA_RAMP_DIR_NEG_Z:
            ret = (((arg3->z + arg3->d) - arg0->z) / 540) * 450;
            break;
        case SCA_RAMP_DIR_POS_Z:
            ret = ((arg0->z - arg3->z) / 540) * 450;
            break;
    }
    if (arg1 - arg2 < ret) {
        ret = arg1 - arg2;
    }
    if (ret < 0) {
        ret = 0;
    }
    return ret;
}

s32 sca_get_curve_height(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    extern s32 gte_sqrt_u32();

    s32 temp_lo;
    s32 temp_v0;
    u32 temp_s0;

    temp_s0 = (u16) (*(u16 *)((s8 *)(arg3) + (6))) >> 1;
    temp_lo = temp_s0 * temp_s0;
    temp_v0 = ((*(s16 *)((s8 *)(arg3) + (2))) + temp_s0) - (*(s32 *)((s8 *)(arg0) + (8)));
    return (arg1 - temp_s0) + gte_sqrt_u32(temp_lo - (temp_v0 * temp_v0), temp_lo);
}

s16 sca_query_floor_ceil_y(Vec3i *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern ScaFloorQueryGameView g_game_state;

    ScaEntry *end;
    s32 area;
    s32 px = arg0->x;
    s32 pz = arg0->z;
    ScaHead *head = g_game_state.room_data->sca_entries;
    ScaEntry *sca = (ScaEntry *)head;

    end = sca + head->count;
    area = sca_calc_quadrant_mask(px, pz, head->cx, head->cz);
    px += arg1;
    pz += arg1;
    g_sca_query_floor_y = head->base_y;
    g_sca_query_slope_floor_y = head->base_y;
    g_sca_query_hit_flags = 0;
    g_sca_min_floor_ceil_y = 0;
    g_sca_query_ceil_y = 0;

    if (arg0->y > 0) {
        g_sca_query_hit_flags = 1;
    }

    if (arg3 == 0) {
        ScaOmodelObj *obj;
        for (obj = g_omodel_array; obj != g_game_state.omodel_tail; obj++) {
                do { if ((obj->flags & 1) && arg0 != &obj->pos) {
                    omodel_update_bounds(obj);
                    if (col_point_vs_omodel(arg0, obj, arg1, 0) != 0) {
                        s32 cy;
                        if ((obj->col_y - obj->col_radius) < arg0->y) {
                            goto check_bot;
                        }
                        cy = obj->col_y - obj->col_radius;
                        goto set_min;
check_bot:
                        if ((obj->col_y + obj->col_radius) >= arg0->y) {
                            if (((u32)obj << 1) & 1U) { obj->col_y = 0; }
                            cy = obj->col_y - obj->col_radius;
                            do { g_sca_query_hit_flags |= 1;
                            if (cy < g_sca_query_ceil_y) {
                                g_sca_query_ceil_y = cy;
                            } } while (0);
                            cy = arg0->y - 1;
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
        s32 d = arg1 * 2;
        if ((sca->floor & area) &&
            (u32)(px - sca->x) < (u32)(sca->w + d) &&
            (u32)(pz - sca->z) < (u32)(sca->h + d)) {
            u16 attr = sca->attr;
            if ((attr & arg2) && (attr & 0xF) != 0xA) {
                s32 m = sca->mask;
                s32 flr = 0;
                s32 ceil_y;

                while (!(m & 1)) {
                    m >>= 1;
                    flr -= 0x708;
                }
                ceil_y = -(((sca->floor >> 6) & 0x1F) * 0x708);
                switch (sca->attr & 0xF) {
                    case SCA_COL_SHAPE_BOX:
                        if (((u32)arg0 << 1) & 1U) { g_sca_query_floor_y = m; }
                        goto def_y;
                    case SCA_COL_SHAPE_DIAG_SW:
                        if (!sca_test_diag_sw(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_DIAG_SE:
                        if (!sca_test_diag_se(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_DIAG_NW:
                        if (!sca_test_diag_nw(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_DIAG_NE:
                        if (!sca_test_diag_ne(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_RHOMBUS:
                        if (!sca_test_rhombus(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_CIRCLE:
                        if (!sca_test_circle(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_CAPSULE_X:
                        if (!sca_test_capsule_x(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_CAPSULE_Z:
                        if (!sca_test_capsule_z(arg0, arg1, sca)) goto next_sca;
                        goto def_y;
                    case SCA_COL_SHAPE_DROP:
                        goto next_sca;
                    case SCA_COL_SHAPE_SLOPE:
                        ceil_y += sca_get_slope_height(arg0->x, arg0->z, arg1, sca);
                        goto apply_y;
                    case SCA_COL_SHAPE_STAIRS:
                        ceil_y += sca_get_stairs_height(arg0, flr, ceil_y, sca);
                        goto apply_y;
                    case SCA_COL_SHAPE_CURVE:
                        ceil_y = sca_get_curve_height(arg0, flr, ceil_y, sca);
                        goto apply_y;
                    default:
def_y:
                        ceil_y -= ((sca->floor >> 11) * 0x64);
apply_y:
                        if (flr >= arg0->y) {
                            if (ceil_y < arg0->y) {
                                g_sca_query_hit_flags |= 1;
                                if (ceil_y < g_sca_query_ceil_y) {
                                    g_sca_query_ceil_y = ceil_y;
                                }
                            } else {
                                if (ceil_y < g_sca_min_floor_ceil_y) {
                                    g_sca_min_floor_ceil_y = ceil_y;
                                }
                                if (arg0->y < ceil_y) {
                                    goto next_sca;
                                }
                            }
                        }
                        if (arg0->y < flr) {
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

s32 sca_get_box_edge_dir(ScaPoint3 *arg0, ScaEdgeBox2d *arg1) {
    s32 temp_lo;
    s32 res;

    temp_lo = (arg1->h * (arg0->x - arg1->x)) / arg1->w;
    res = 0;
    if (temp_lo < (arg0->z - arg1->z)) {
        res = 2;
        if (-temp_lo < (arg0->z - (arg1->z + arg1->h))) {
            res = 3;
        }
    } else if (-temp_lo > (arg0->z - (arg1->z + arg1->h))) {
        res = 1;
    }
    return res;
}

s32 sca_get_box_hit_face(Vec32 *arg0, ScaHitFaceBox *arg1, s32 arg2, s32 arg3) {

    s32 x, z, y, dy;
    u32 w, h;

    x = arg1->x;
    y = sca_get_entry_top_y(arg1);
    z = arg1->z;
    w = arg1->w;
    dy = sca_get_entry_bottom_y(arg1) - y;
    h = arg1->h;

    if (arg3 != 0) {
        switch (sca_get_dominant_face(arg2)) {
        case SCA_DOM_FACE_POS_Y:
            return sca_get_rect_quadrant_side(arg0->x, arg0->z, x, z, w, h);
        case SCA_DOM_FACE_NEG_Y:
            return -sca_get_rect_quadrant_side(arg0->x, arg0->z, x, z, w, h) & 3;
        case SCA_DOM_FACE_POS_X:
            return sca_get_rect_quadrant_side(arg0->z, arg0->y, z, y, h, dy);
        case SCA_DOM_FACE_NEG_X:
            return -sca_get_rect_quadrant_side(arg0->z, arg0->y, z, y, h, dy) & 3;
        case SCA_DOM_FACE_POS_Z:
            return sca_get_rect_quadrant_side(arg0->y, arg0->x, y, x, dy, w);
        case SCA_DOM_FACE_NEG_Z:
            return -sca_get_rect_quadrant_side(arg0->y, arg0->x, y, x, dy, w) & 3;
        }
    } else {
        switch (sca_get_dominant_axis(arg2)) {
        case SCA_DOM_AXIS_Y:
            return sca_get_rect_quadrant_side(arg0->x, arg0->z, x, z, w, h);
        case SCA_DOM_AXIS_X:
            return sca_get_rect_quadrant_side(arg0->z, arg0->y, z, y, h, dy);
        case SCA_DOM_AXIS_Z:
            return sca_get_rect_quadrant_side(arg0->y, arg0->x, y, x, dy, w);
        }
    }
}

u16 sca_get_rect_quadrant_side(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 temp_lo;
    s32 var_a0;

    temp_lo = (s32)(arg5 * (arg0 - arg2)) / arg4;
    var_a0 = 0;
    if (temp_lo < (arg1 - arg3)) {
        var_a0 = 2;
        if (-temp_lo < (arg1 - (arg3 + arg5))) {
            var_a0 = 3;
        }
    } else if (-temp_lo > (arg1 - (arg3 + arg5))) {
        var_a0 = 1;
    }
    return var_a0;
}

u32 sca_get_dominant_axis(s32 arg0) {
    extern void camutil_rotate_vec_y_mtx(s32, s32, ScaAxisVec3s *, ScaAxisVec3s *);

    ScaAxisVec3s sp10 = k_sca_axis_neg_unit_vec;
    s32 res = 0;
    s32 v;

    camutil_rotate_vec_y_mtx(0, arg0, &sp10, &sp10);
    v = sp10.x;
    if (v < 0) {
        v = -v;
    }
    if (v > 0x4000) {
        res = 1;
    }
    v = sp10.z;
    if (v < 0) {
        v = -v;
    }
    if (v > 0x4000) {
        res = 2;
    }
    return res;
}

u32 sca_get_dominant_face(s32 arg0) {
    extern void camutil_rotate_vec_y_mtx(s32, s32, ScaFaceVec3s *, ScaFaceVec3s *);

    ScaFaceVec3s v = k_sca_axis_pos_unit_vec;
    s32 res;

    camutil_rotate_vec_y_mtx(0, arg0, &v, &v);
    res = 0;
    if (v.y < -0x4000) {
        res = 1;
    }
    if (v.x > 0x4000) {
        res = 2;
    }
    if (v.x < -0x4000) {
        res = 3;
    }
    if (v.z > 0x4000) {
        res = 4;
    }
    if (v.z < -0x4000) {
        res = 5;
    }
    return res;
}

s32 sca_get_box_side_coord(s32 arg0, ScaSideCoordBox *arg1) {
    switch (arg0) {
    case SCA_RECT_SIDE_POS_X:
        return arg1->x + arg1->w;
    case SCA_RECT_SIDE_NEG_Z:
        return arg1->z;
    case SCA_RECT_SIDE_NEG_X:
        return arg1->x;
    case SCA_RECT_SIDE_POS_Z:
        return arg1->z + arg1->h;
    }
}

void sca_clamp_pos_to_box_surface(s32 *arg0, RectLike *arg1, s32 arg2, s32 *arg3) {
    Unaligned8 local = k_sca_box_clamp_offset_vec;
    s32 x = arg1->x;
    s32 y = sca_get_entry_top_y(arg1);
    s32 z = arg1->z;
    s32 w = arg1->w;
    s32 h = sca_get_entry_bottom_y(arg1) - y;
    s32 d = arg1->d;

    switch (sca_get_dominant_axis(arg2)) {
    case SCA_DOM_AXIS_Y:
        sca_clamp_2d_to_rect_edge(arg0[0], arg0[2], x, z, w, d, &arg3[0], &arg3[2]);
        break;
    case SCA_DOM_AXIS_X:
        sca_clamp_2d_to_rect_edge(arg0[1], arg0[2], y, z, h, d, &arg3[1], &arg3[2]);
        break;
    case SCA_DOM_AXIS_Z:
        sca_clamp_2d_to_rect_edge(arg0[0], arg0[1], x, y, w, h, &arg3[0], &arg3[1]);
        break;
    }
}

s32 sca_clamp_2d_to_rect_edge(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6, s32 *arg7) {
    s32 temp_lo;
    s32 var_a0;

    temp_lo = (arg5 * (arg0 - arg2)) / arg4;
    var_a0 = 0;
    if (temp_lo < (arg1 - arg3)) {
        var_a0 = 2;
        if (-temp_lo < (arg1 - (arg3 + arg5))) {
            var_a0 = 3;
        }
    } else if (-temp_lo > (arg1 - (arg3 + arg5))) {
        var_a0 = 1;
    }
    switch (var_a0) {
    case SCA_RECT_SIDE_POS_X:
        *arg6 = arg2 + arg4;
        break;
    case SCA_RECT_SIDE_NEG_Z:
        *arg7 = arg3;
        break;
    case SCA_RECT_SIDE_NEG_X:
        *arg6 = arg2;
        break;
    case SCA_RECT_SIDE_POS_Z:
        *arg7 = arg3 + arg5;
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
s32 sca_raycast_los(VECTOR *arg0, VECTOR *arg1, s32 arg2, s32 arg3) {
    extern ScaLosGameView g_game_state;

    ColEntry *p = g_game_state.room_data->sca_entries;
    ColEntry *end = p + ((ColHeader *)p)->count;
    s32 e;

loop:
    p++;
    if (p == end) {
        goto ret0;
    }
    if ((p->flags & arg2) == 0) {
        goto loop;
    }
    if (k_sca_los_solid_shape_flags[p->flags & 0xF] != 0) {
        goto loop;
    }

    g_sca_raycast_los_mask = 3;

    if ((u32)(arg0->vx - p->x) < p->w && (u32)(arg0->vz - p->z) < p->d) {
        g_sca_raycast_los_mask = 2;
    } else if ((u32)(arg1->vx - p->x) < p->w && (u32)(arg1->vz - p->z) < p->d) {
        g_sca_raycast_los_mask ^= 1;
    } else {
        s32 pz = p->z;
        s32 a0z = arg0->vz;
        s32 pw = p->w;
        s32 px = p->x;
        s32 a0x = arg0->vx;
        s32 pd = p->d;
        s32 a1z = arg1->vz;
        s32 a1x = arg1->vx;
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

    if (arg3 == 0) {
        return 1;
    }

    {
        s32 mask = p->mask;
        s32 y_hi = 0;
        s32 y_lo;
        u16 yi;

        while (!(mask & 1)) {
            mask >>= 1;
            y_hi -= 1800;
        }
        yi = p->y_info;
        {
            s32 y_step = ((yi >> 6) & 0x1F) * 1800;
            y_lo = -((yi >> 11) * 100) - y_step;
        }

        if ((u32)(arg0->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(arg0->vz - p->z) < p->d) {
            goto yz_hit;
        }
        if (((u32)end << 1) & 1U) { e = 0; goto yz_a1; }
        if (((u32)end << 2) & 1U) { e = 1; goto yz_a1; }
    yz_a1:
        if ((u32)(arg1->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(arg1->vz - p->z) < p->d) {
        yz_hit:
            g_sca_raycast_los_mask ^= 2;
            goto check_xy;
        }
        {
            s32 a0y = arg0->vy;
            s32 pd = p->d;
            s32 pz = p->z;
            s32 a0z = arg0->vz;
            s32 dy = y_hi - y_lo;
            s32 a1y = arg1->vy;
            s32 a1z = arg1->vz;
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
        if ((u32)(arg0->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(arg0->vx - p->x) < p->w) {
            goto xy_hit;
        }
        if (((u32)end << 3) & 1U) { e = 0; goto xy_a1; }
        if (((u32)end << 4) & 1U) { e = 1; goto xy_a1; }
    xy_a1:
        if ((u32)(arg1->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(arg1->vx - p->x) < p->w) {
        xy_hit:
            if (g_sca_raycast_los_mask == 0) {
                goto loop;
            }
            return 1;
        }
        {
            s32 a0y = arg0->vy;
            s32 pw = p->w;
            s32 px = p->x;
            s32 a0x = arg0->vx;
            s32 dy = y_hi - y_lo;
            s32 a1y = arg1->vy;
            s32 a1x = arg1->vx;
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

s32 sca_get_entry_top_y(void *arg0) {
    u16 temp_a0;
    s32 v1;

    temp_a0 = (*(u16 *)((s8 *)(arg0) + (0xA)));
    v1 = ((temp_a0 >> 6) & 0x1F) * 0x708;
    return -((temp_a0 >> 0xB) * 0x64) - v1;
}

s32 sca_get_entry_bottom_y(void *arg0) {
    s32 var_a0;
    s32 var_v1;

    var_v1 = (*(s32 *)((s8 *)(arg0) + (0xC)));
    var_a0 = 0;
    if (!(var_v1 & 1)) {
        do {
            var_v1 = var_v1 >> 1;
            var_a0 -= 0x708;
        } while (!(var_v1 & 1));
    }
    return var_a0;
}

void sca_collect_entries(s32 arg0, s32 arg1, s32 arg2) {
    extern ScaCollectGameView g_game_state;

    ScaCollectGameView *g = &g_game_state;
    CollElem **dst = g->hit_entries;
    CollElem *p;
    CollElem *end;
    s32 cnt;

    *dst = NULL;
    p = g->room_data->sca_entries;
    cnt = 0;
    end = p + p->count;
    goto next;
loop:
    if ((p->floor_info & arg0) && (p->attr & arg1) && (p->floor_mask & arg2)) {
        *dst++ = p;
        cnt++;
        *dst = NULL;
        if (cnt == 0x20) {
            return;
        }
    }
next:
    p++;
    if (p != end) {
        goto loop;
    }
}
