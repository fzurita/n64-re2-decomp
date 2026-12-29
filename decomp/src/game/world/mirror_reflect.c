/* game/world/mirror_reflect.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

typedef enum MirrorAxis {
    MIRROR_AXIS_Z = 0,
    MIRROR_AXIS_X = 1,
    MIRROR_AXIS_Y = 2
} MirrorAxis;

#define MIRROR_AXIS_VEC_MASK      0x3F8
#define MIRROR_DRAW_FLAG_ACTIVE   1
#define MIRROR_PART_FLAG_CULLABLE 0x8000
#define MIRROR_PART_FLAG_CULLED   0x4000
#define MIRROR_DISP_ROW_SHIFT     15
#define MIRROR_DISP_NORM_SHIFT    6

typedef struct {
    u32 vert_off;
    u32 vert_cnt;
    u32 norm_off;
    u32 norm_cnt;
    u32 prim_off;
    u32 prim_cnt;
    u32 tex_off;
} MirrorModelChunk;
typedef struct {
    u32 hdr_flags;
    s32 chunk_cnt;
    MirrorModelChunk arr[1];
} MirrorModelHeader;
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
    u8 b[8];
} Unaligned8;
typedef struct {
    u32 part_flags;
    u32 pad4;
    MATRIX local_mtx;
    Unaligned8 pos_rot_pair;
    u8 pad30[8];
    MATRIX world_mtx;
    Unaligned8 world_pos_pair;
    u8 pad60[4];
    u32 render_flags;
    u8 pad68[0xA9];
    u8 part_idx;
    u8 parent_idx;
    u8 pad113;
    Unaligned8 joint_offset;
    u16 mesh_id;
    u16 tex_page;
    u8 pad120[4];
    Unaligned8 bound_min_max;
    u32 col_radius_xy;
    u32 col_offset_xy;
    u32 col_size_xy;
    u32 col_size_zh;
    u32 model_ptr;
    u32 extra_data;
    u8 pad144[0x34];
} MirrorActorPart;
typedef struct {
    u8 pad0[0x1A3];
    u8 part_count;
    u8 pad1A4[0x90];
    F5_PTR_CELL(MirrorActorPart) parts_src;
    u8 pad238[8];
    F5_PTR_CELL(MirrorActorPart) parts_mirror;
} MirrorActorWork;
typedef struct {
    s32 cut_flags;
    s32 cam_pos_x;
    s32 cam_pos_y;
    s32 cam_pos_z;
    s32 target_x;
    s32 target_y;
    s32 target_z;
    s32 fov_val;
} MirrorCamCut;
typedef struct {
    u8 pad0[0x19A42];
    s16 mirror_plane_coord;
    s16 mirror_span_max;
    s16 mirror_span_min;
} MirrorPlaneGameState;
typedef struct {
    s32 c0;
    s32 c1;
    s32 c2;
    s32 c3;
} MirrorPlaneVec;
typedef struct {
    u32 actor_flags;
    u8 pad0[0x28 - 4];
    u8 pos_x;
    u8 pad1[0x234 - 0x29];
    F5_PTR_CELL(void) parts_ptr;
} MirrorRenderActor;
typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(u8) cam_cuts;
} MirrorRoomCamTable;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(MirrorRoomCamTable) room_data;
    u8 pad1[0x19A41 - 0x18280];
    u8 mirror_axis;
    u8 pad2[0x215FC - 0x19A42];
    s16 cur_cam_cut;
} MirrorRenderGameState;
typedef struct {
    u32 part_flags;
    u8 pad0[0x48];
    s32 world_pos_x;
    u8 pad1[0x178 - 0x50];
} MirrorCullPart;
typedef struct {
    u8 pad0[0x1A3];
    u8 part_count;
    u8 pad1[0x234 - 0x1A4];
    F5_PTR_CELL(MirrorCullPart) parts_ptr;
} MirrorCullActor;
typedef struct {
    u8 pad[0x24];
    F5_PTR_CELL(u8) cam_cuts;
} MirrorCullRoomData;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(MirrorCullRoomData) room_data;
    u8 pad1[0x19A41 - 0x18280];
    u8 mirror_axis;
    u8 pad2[0x215FC - 0x19A42];
    s16 cur_cam_cut;
} MirrorCullGameState;
typedef struct {
    u8 pad0[0x24];
    s32 cam_cuts_addr;
} MirrorSetupRoomData;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(MirrorSetupRoomData) room_data;
    u8 pad1[0x19A41 - 0x18280];
    u8 mirror_axis;
    s16 mirror_plane_coord;
    u8 pad2[0x215FC - 0x19A44];
    s16 cur_cam_cut;
} MirrorSetupGameState;
typedef struct {
    s32 cut_flags;
    s32 cam_pos[3];
    s32 cam_target[4];
} MirrorCamParams;
typedef struct {
    union {
        struct {
            s16 ob[3];
            s16 flag;
        } s;
        struct {
            s16 x;
            s16 y;
            u32 z_flag;
        } p;
    } v;
    s16 tc[2];
    s8 n[3];
    u8 padF;
} MirrorDispVtx;
typedef struct {
    F5_PTR_CELL(MirrorDispVtx) src;
    u8 pad4[8];
    s16 vtx_idx;
    s16 count;
} MirrorDispSpan;
typedef struct {
    s32 cnt;
    u32 pad4;
    F5_PTR_CELL(MirrorDispSpan) entries;
} MirrorDispHeader;
typedef struct {
    u8 pad0[0x48];
    F5_PTR_CELL(MirrorDispVtx) dst_vtx;
} MirrorDispDstMesh;
typedef struct {
    u8 pad0[0xC8];
    F5_PTR_CELL(MirrorDispHeader) disp_hdr;
    u8 padCC[0x6C];
    u16 disp_table_idx;
} MirrorDispSrcActor;

extern u32 g_t64rq_cur_draw_flags;
extern s16 g_mirror_normal_disp_table[2][30];
extern u8 g_game_state[];

extern void gte_mtx_transpose(MATRIX *, MATRIX *);
extern void gte_apply_matrix_lv_asm(MATRIX *, VECTOR *, VECTOR *);
extern void gte_mul_matrix0_asm(MATRIX *, MATRIX *, MATRIX *);
extern void skelanim_render_actor(MirrorRenderActor *, void *, u32, void *);
extern void camutil_set_mirror_matrix(s32 *, s32 *);
void mirror_cull_actor_parts(MirrorCullActor *actor);

s32 mirror_alloc_passthrough_a(s32 unused, s32 val) {
    return val;
}

s32 mirror_alloc_passthrough_b(s32 unused, s32 val) {
    return val;
}

void mirror_reloc_model_ptrs(MirrorModelHeader *hdr) {
    s32 cnt = hdr->chunk_cnt;
    MirrorModelChunk *p = hdr->arr;
    u32 base = F5_PTR_ADDR(p);

    do {
        p->vert_off += base;
        p->norm_off += base;
        p->prim_off += base;
        p->tex_off += base;
        p++;
        cnt--;
    } while (cnt != 0);
}

void mirror_calc_rel_matrix(MATRIX *parent_mtx, MATRIX *child_mtx, MATRIX *out_mtx) {
    MATRIX mat;
    VECTOR v;

    gte_mtx_transpose(parent_mtx, &mat);
    gte_mul_matrix0_asm(&mat, child_mtx, out_mtx);
    v.vx = child_mtx->t[0] - parent_mtx->t[0];
    v.vy = child_mtx->t[1] - parent_mtx->t[1];
    v.vz = child_mtx->t[2] - parent_mtx->t[2];
    gte_apply_matrix_lv_asm(&mat, &v, &v);
    out_mtx->t[0] = v.vx;
    out_mtx->t[1] = v.vy;
    out_mtx->t[2] = v.vz;
}

void mirror_pre_pass_noop(void) {

}

void mirror_clone_actor_parts(MirrorActorWork *actor) {
    MirrorActorPart *src = F5_PTR_GET(actor->parts_src, MirrorActorPart);
    MirrorActorPart *dst = F5_PTR_GET(actor->parts_mirror, MirrorActorPart);
    s32 cnt = actor->part_count;

    do {
        dst->part_flags = src->part_flags;
        dst->local_mtx = src->local_mtx;
        dst->world_mtx = src->world_mtx;
        dst->render_flags = src->render_flags;
        dst->col_radius_xy = src->col_radius_xy;
        dst->mesh_id = src->mesh_id;
        dst->part_idx = src->part_idx;
        dst->parent_idx = src->parent_idx;
        dst->tex_page = src->tex_page;
        dst->bound_min_max = src->bound_min_max;
        dst->joint_offset = src->joint_offset;
        dst->world_pos_pair = src->world_pos_pair;
        dst->pos_rot_pair = src->pos_rot_pair;
        dst->col_offset_xy = src->col_offset_xy;
        dst->col_size_xy = src->col_size_xy;
        dst->col_size_zh = src->col_size_zh;
        dst->model_ptr = src->model_ptr;
        dst->extra_data = src->extra_data;
        src++;
        dst++;
        cnt--;
    } while (cnt != 0);
}

void mirror_reflect_cam_matrix(MirrorCamCut *src, MirrorCamCut *dst, u8 axis, s16 plane_coord) {
    *dst = *src;
    if (axis == MIRROR_AXIS_X) {
        dst->cam_pos_x = src->cam_pos_x + (plane_coord - src->cam_pos_x) * 2;
        dst->target_x = src->target_x + (plane_coord - src->target_x) * 2;
    } else if (axis == MIRROR_AXIS_Z) {
        dst->cam_pos_z = src->cam_pos_z + (plane_coord - src->cam_pos_z) * 2;
        dst->target_z = src->target_z + (plane_coord - src->target_z) * 2;
    } else {
        dst->cam_pos_y = src->cam_pos_y + (plane_coord - src->cam_pos_y) * 2;
        dst->target_y = src->target_y + (plane_coord - src->target_y) * 2;
    }
}

u8 mirror_is_point_visible(void *cam_cut_ptr, u32 axis, void *pos_ptr) {
    s32 cam_addr = (s32)F5_PTR_ADDR(cam_cut_ptr);
    s32 pos_addr = (s32)F5_PTR_ADDR(pos_ptr);
    MirrorPlaneGameState *g = (MirrorPlaneGameState *)g_game_state;
    s32 off = (axis * 8) & MIRROR_AXIS_VEC_MASK;
    s32 a = F5_PTR(MirrorPlaneVec, pos_addr - off)->c2 - g->mirror_plane_coord;
    s32 b = F5_PTR(MirrorPlaneVec, cam_addr - off)->c3 - g->mirror_plane_coord;

    if ((a ^ b) < 0) {
        return 0;
    }
    {
        s32 v0 = F5_PTR(MirrorPlaneVec, off + pos_addr)->c0;
        s32 v1 = F5_PTR(MirrorPlaneVec, off + cam_addr)->c1;
        return (u32)((((v0 - v1) * b) / (a + b) + v1) - g->mirror_span_min) < (u32)(g->mirror_span_max - g->mirror_span_min);
    }
}

void mirror_render_actor(MirrorRenderActor *actor) {
    s32 pad[24];
    (void)pad;

    if (((MirrorRenderGameState *)g_game_state)->mirror_axis == MIRROR_AXIS_Y || mirror_is_point_visible(F5_PTR_GET(F5_PTR_GET(((MirrorRenderGameState *)g_game_state)->room_data, MirrorRoomCamTable)->cam_cuts, u8) + (((MirrorRenderGameState *)g_game_state)->cur_cam_cut << 5), ((MirrorRenderGameState *)g_game_state)->mirror_axis, &actor->pos_x)) {
        mirror_cull_actor_parts((MirrorCullActor *)actor);
        g_t64rq_cur_draw_flags |= MIRROR_DRAW_FLAG_ACTIVE;
        skelanim_render_actor(actor, F5_PTR_GET(actor->parts_ptr, void), actor->actor_flags, &actor->pos_x);
        g_t64rq_cur_draw_flags &= ~MIRROR_DRAW_FLAG_ACTIVE;
    }
}

void mirror_cull_actor_parts(MirrorCullActor *actor) {
    MirrorCullPart *p = F5_PTR_GET(actor->parts_ptr, MirrorCullPart);
    s32 count = actor->part_count;
    u8 axis = ((MirrorCullGameState *)g_game_state)->mirror_axis;
    u8 *base = F5_PTR_GET(F5_PTR_GET(((MirrorCullGameState *)g_game_state)->room_data, MirrorCullRoomData)->cam_cuts, u8) + (((MirrorCullGameState *)g_game_state)->cur_cam_cut << 5);

    do {
        if (p->part_flags & MIRROR_PART_FLAG_CULLABLE) {
            p->part_flags &= ~MIRROR_PART_FLAG_CULLED;
            if (mirror_is_point_visible(base, axis, &p->world_pos_x) == 0) {
                p->part_flags |= MIRROR_PART_FLAG_CULLED;
            }
        }
        count--;
        p++;
    } while (count != 0);
}

void mirror_setup_reflected_cam(void) {
    u8 pad[64];
    MirrorCamParams cam_params;

    mirror_reflect_cam_matrix(F5_PTR(MirrorCamCut, F5_PTR_GET(((MirrorSetupGameState *)g_game_state)->room_data, MirrorSetupRoomData)->cam_cuts_addr + (((MirrorSetupGameState *)g_game_state)->cur_cam_cut << 5)), (MirrorCamCut *)&cam_params, ((MirrorSetupGameState *)g_game_state)->mirror_axis, ((MirrorSetupGameState *)g_game_state)->mirror_plane_coord);
    camutil_set_mirror_matrix(cam_params.cam_pos, cam_params.cam_target);
}

void mirror_post_pass_noop(void) {

}

void mirror_displace_mesh_normals(MirrorDispDstMesh *dst_mesh, MirrorDispSrcActor *src_actor) {
    MirrorDispHeader *hdr = F5_PTR_GET(src_actor->disp_hdr, MirrorDispHeader);
    MirrorDispVtx *dst_base = F5_PTR_GET(dst_mesh->dst_vtx, MirrorDispVtx);
    MirrorDispSpan *entry = F5_PTR_GET(hdr->entries, MirrorDispSpan);
    s32 scale;
    s32 cnt;
    s32 delta[3];

    if (dst_base == NULL || entry == NULL) {
        if (entry != NULL) {
            F5_PTR_SET(hdr->entries, MirrorDispSpan, NULL);
        }
        return;
    }
    {
        u16 idx = src_actor->disp_table_idx;
        s32 col = idx & S16_MAX_VAL;
        s32 row = idx >> MIRROR_DISP_ROW_SHIFT;
        scale = g_mirror_normal_disp_table[row][col];
    }
    cnt = hdr->cnt;
    for (;;) {
        MirrorDispVtx *src;
        MirrorDispVtx *dst;
        s32 n;
        if (--cnt == -1) {
            break;
        }
        src = F5_PTR_GET(entry->src, MirrorDispVtx);
        n = entry->count;
        dst = &dst_base[entry->vtx_idx];
        for (;;) {
            if (n == 0) {
                goto inner_done;
            }
            n -= 3;
            delta[0] = (src->n[0] * scale) >> MIRROR_DISP_NORM_SHIFT;
            delta[1] = (src->n[1] * scale) >> MIRROR_DISP_NORM_SHIFT;
            delta[2] = (src->n[2] * scale) >> MIRROR_DISP_NORM_SHIFT;

            dst->v.p.z_flag = src->v.p.z_flag;
            dst->v.s.ob[0] = src->v.s.ob[0] + delta[0];
            dst->v.s.ob[1] = src->v.s.ob[1] + delta[1];
            dst->v.s.ob[2] = src->v.s.ob[2] + delta[2];
            dst->v.s.flag = src->v.s.flag;
            dst++;
            src++;

            dst->v.p.z_flag = src->v.p.z_flag;
            dst->v.s.ob[0] = src->v.s.ob[0] + delta[0];
            dst->v.s.ob[1] = src->v.s.ob[1] + delta[1];
            dst->v.s.ob[2] = src->v.s.ob[2] + delta[2];
            dst->v.s.flag = src->v.s.flag;
            dst++;
            src++;

            dst->v.p.z_flag = src->v.p.z_flag;
            dst->v.s.ob[0] = src->v.s.ob[0] + delta[0];
            dst->v.s.ob[1] = src->v.s.ob[1] + delta[1];
            dst->v.s.ob[2] = src->v.s.ob[2] + delta[2];
            dst->v.s.flag = src->v.s.flag;
            dst++;
            src++;
        }
        inner_done:
        entry++;
    }
}
