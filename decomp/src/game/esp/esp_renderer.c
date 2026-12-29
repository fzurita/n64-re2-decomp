/* game/esp/esp_renderer.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define ESP_GAME_FLAG_B_SUPPRESS    0x80000
#define ESP_GAME_FLAG_A_MASK        0x04000100
#define ESP_GAME_FLAG_A_HIDE        0x04000000
#define ESP_SLOT_FLAG_DRAW_READY    0xA000
#define ESP_SLOT_FLAG_SEMITRANS     0x1000
#define ESP_SLOT_FLAG_ORIENTED      0x200
#define ESP_EVENT_FLAG_MIRROR       0x10000
#define ESP_PRIM_MODE_OPAQUE        0x2C
#define ESP_PRIM_MODE_SEMITRANS     0x2E
#define ESP_QUAD_POLY_SIZE          0x28
#define ESP_QUAD_MIRROR_STRIDE      0x50
#define ESP_BLEND_TPAGE_OFFSET      0x20
#define ESP_BLEND_TPAGE_MASK        0x60
#define ESP_SCREEN_Z_MAX_U          0x7FFFU
#define ESP_FIXED_HI16_MASK_U       0xFFFF0000U
#define ESP_UV_STEP_ADJUST_THRESH   0x1FFFFU
#define ESP_TILE_V_UNIT             0x100
#define ESP_TEX_ID_SPECIAL          0x1A
#define ESP_SUB_ID_TEX2_CLUT2       0xD
#define ESP_SUB_ID_CLUT21           0x12
#define ESP_SUB_ID_CLUT10           0x1D
#define ESP_CLUT_CODE_SPECIAL       0x10
#define ESP_CLUT_CODE_ALT_A         0x21
#define ESP_CLUT_CODE_ALT_B         0x22
#define ESP_POLY_S16_DEPTH_IDX      13
#define ESP_POLY_S16_FLAG_IDX       17
#define ESP_QUAD_POOL_SLOT_COUNT    0x300
#define ESP_PACKED_HALFWORD_SHIFT   16

typedef struct {
    u8 pad0[0x19A3C];
    u32 game_flags_a;
    u8 pad1[0x40];
    u32 game_flags_b;
} EspEnableGameState;
typedef struct {
    u8 pad[0x7800];
    F5_PTR_CELL(void) ptr;
} EspQuadPoolHeader;
typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(u8) cam_cuts;
    u8 pad28[0x42];
    u16 cam_proj_h;
} EspRoomCamData;
typedef struct {
    u8 pad0[0x18204];
    s32 ot_gfx_ptr;
    u8 pad18208[0x74];
    F5_PTR_CELL(EspRoomCamData) room_data;
    u8 pad18280[0x10];
    s32 cull_quad_ptr;
    u8 pad18294[0x17AD];
    u8 mirror_axis;
    u8 pad19A42[0x1A];
    s32 event_flags;
    u8 pad19A60[0x7B9C];
    s16 cur_cam_cut;
} EspBuildGameState;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;
typedef struct {
    s16 m[3][3];
    Vec3i t;
} EspMatrix;
typedef struct {
    u8 uv_start_idx;
    u8 quad_count;
    u8 frame_flags;
    u8 tile_size;
    u8 pad04[4];
} EspSpriteFrameInfo;
typedef struct {
    u8 pad0[0x18];
    u16 slot_flags;
    u8 pad1A[7];
    u8 cur_frame_idx;
    u8 pad22[2];
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u8 pad2A[2];
    s16 base_x;
    s16 base_y;
    s16 base_z;
    u8 pad32[2];
    s16 world_x;
    s16 world_y;
    s16 world_z;
    u8 pad3A[0xA];
    s32 rot_vec_xy;
    s32 rot_vec_z;
    EspMatrix parent_mtx;
    u8 pad6C[4];
    F5_PTR_CELL(EspSpriteFrameInfo) frame_info_tbl;
    u8 pad74[8];
} EspWorkSlot;
typedef struct {
    u8 pad0[0x7800];
    F5_PTR_CELL(void) write_cursor;
} EspQuadPoolBuf;
typedef struct {
    u8 pad_0[3];
    u8 clut_code;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u32 uv2;
    u32 xy3;
    u32 uv3;
    F5_PTR_CELL(void) tex_desc;
} EspQuadPoly;
typedef struct {
    u8 pad_00[0x22];
    s16 active_flag;
    u8 pad_24[4];
} EspQuadPoolSlot;
typedef struct {
    u8 pad_0[4];
    u16 scale_x;
    u16 scale_y;
    u8 pad_8[0x14];
    u8 tex_id;
    u8 pad_1D;
    u8 sub_id;
    u8 pad_1F[0x13];
    u16 blend_mode;
    u8 world_pos_bytes[6];
    u16 size_scale;
    u8 pad_3C[0x38];
    F5_PTR_CELL(u8) uv_table;
} EspBillboardWork;
typedef struct {
    u16 tpage;
    u16 clut_id;
} EspTexClutEntry;
typedef struct {
    u8 pad[0x1C];
} EspTexDescriptor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 tag;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u32 uv2;
    u32 xy3;
    u32 uv3;
    F5_PTR_CELL(void) tex;
} QuadPkt;
typedef struct {
    u8 pad0[4];
    u16 scale_x;
    u16 scale_y;
    u8 pad08[0x14];
    u8 tex_id;
    u8 pad1D[0x15];
    u16 blend_mode;
    u8 pad34[6];
    u16 size_scale;
    u8 pad3C[0x38];
    F5_PTR_CELL(u8) uv_table;
} EspOrientedWork;
typedef struct {
    u8 u;
    u8 v;
    s8 x;
    s8 y;
} EspSpriteUvEntry;
typedef struct {
    u8 pad0[0x18204];
    s32 ot_gfx_ptr;
} EspOrientedGameState;
typedef struct {
    u16 tpage;
    u16 clut_id;
} EspOrientedClutEntry;
typedef struct {
    u8 raw[0x1C];
} EspOrientedTexDesc;

extern EspMatrix g_cam_view_mtx;
extern EspMatrix g_cam_mirror_view_mtx;
extern EspWorkSlot g_esp_slot_pool[96];
extern EspWorkSlot g_esprnd_work_slots_base[];
extern u8 g_esprnd_quad_pool_half_end[];
extern u8 g_game_state[];
extern u8 g_esprnd_quad_pool_buf[];
extern EspTexClutEntry k_esprnd_tex_clut_table[];
extern EspTexDescriptor g_esprnd_tex_descriptors[];

extern void gte_rot_matrix_yxz(s32 *, EspMatrix *);
extern void gte_comp_matrix_asm(EspMatrix *, EspMatrix *, EspMatrix *);
extern void gte_set_rot_matrix(EspMatrix *);
extern void gte_set_trans_matrix(EspMatrix *);
extern void prim_reset_rdp_cache(void);
extern s32 prim_draw_ft4_batch_sorted(s32, void *, void *);
extern u8 mirror_is_point_visible(void *, s32, Vec3i *);
extern s32 geom2d_point_in_quad(Vec3i *, void *);
extern s32 gte_calc_cam_dist(s32 *);
extern s16 gte_read_screen_z(void);
extern void gte_rot_trans_pers(void *);
extern void gte_read_sxy_packed(void *);
extern void gte_rot_trans_pers3(SVECTOR *, SVECTOR *, SVECTOR *);
extern void gte_read_sxy3_packed(void *, void *, void *);
extern void *prim_draw_poly_ft4_quad(void *, void *, u8);
s32 esprnd_build_all_effects(void);
u16 esprnd_emit_billboard_quads(EspQuadPoly *poly, EspBillboardWork *work, u32 tile_size, s32 quad_count, s32 cam_proj_scale, s32 unused_param, s32 prim_mode, s32 uv_start_idx);
void esprnd_emit_oriented_quads(EspOrientedWork *work, s32 tile_size, s32 quad_count, s32 cam_proj_scale, s32 unused_param, s32 prim_mode, s32 uv_start_idx);

void esprnd_render_if_enabled(void) {
    s32 pad[2];
    (void)pad;
    if (!(((EspEnableGameState *)g_game_state)->game_flags_b & ESP_GAME_FLAG_B_SUPPRESS) || (((EspEnableGameState *)g_game_state)->game_flags_a & ESP_GAME_FLAG_A_MASK) != ESP_GAME_FLAG_A_HIDE) {
        esprnd_build_all_effects();
    }
}

void esprnd_reset_quad_cursor(void) {
    F5_PTR_SET(((EspQuadPoolHeader *)g_esprnd_quad_pool_buf)->ptr, void, g_esprnd_quad_pool_buf);
}

s32 esprnd_build_all_effects(void) {
    EspMatrix m1;
    EspMatrix m2;
    EspMatrix m3;
    Vec3i pos2;
    s32 cull_quad_ptr;
    s32 unused_param;
    u32 cam_proj_scale;
    s32 mtx_dirty;
    EspWorkSlot *p;
    u8 *dst;
    EspBuildGameState *g;
    EspMatrix *mat0;
    EspMatrix *mat1;
    u8 *end_buf;
    s32 mode, a2, a6;

    prim_reset_rdp_cache();
    g = (EspBuildGameState *)g_game_state;
    dst = g_esprnd_quad_pool_buf;
    {
        u8 *cam = (u8 *)F5_PTR_GET(g->room_data, EspRoomCamData);
        cam_proj_scale = ((EspRoomCamData *)(cam + (((EspBuildGameState *)g_game_state)->cur_cam_cut << 5)))->cam_proj_h >> 7;
    }
    p = g_esprnd_work_slots_base;
    cull_quad_ptr = g->cull_quad_ptr;
    mat0 = &g_cam_view_mtx;
    mat1 = &g_cam_mirror_view_mtx;
    end_buf = g_esprnd_quad_pool_half_end;
    gte_set_rot_matrix(mat0);
    gte_set_trans_matrix(mat0);
loop:
    p--;
    {
        u16 flags;
        mode = p->world_x;
        a2 = p->world_y;
        a6 = p->world_z;
        m2.t.x = mode;
        m2.t.y = a2;
        m2.t.z = a6;
        if (((u32)a2 << 1) & 1U) { a2 += 1; }
        flags = p->slot_flags;
        if (flags != 0) {
            EspSpriteFrameInfo *info = &F5_PTR_GET(p->frame_info_tbl, EspSpriteFrameInfo)[p->cur_frame_idx];
            s32 cnt = info->quad_count;
            if ((flags & ESP_SLOT_FLAG_DRAW_READY) == ESP_SLOT_FLAG_DRAW_READY && geom2d_point_in_quad(&m2.t, F5_PTR(void, cull_quad_ptr)) != 0) {
                if (cnt != 0) {
                    mode = ESP_PRIM_MODE_OPAQUE;
                    if (flags & ESP_SLOT_FLAG_SEMITRANS) {
                        mode = ESP_PRIM_MODE_SEMITRANS;
                    }
                    a2 = info->tile_size;
                    a6 = info->uv_start_idx;
                    if (flags & ESP_SLOT_FLAG_ORIENTED) {
                        m2.t.x = p->base_x + p->ofs_x;
                        m2.t.y = p->base_y + p->ofs_y;
                        m2.t.z = p->base_z + p->ofs_z;
                        gte_rot_matrix_yxz(&p->rot_vec_xy, &m2);
                        gte_comp_matrix_asm(&p->parent_mtx, &m2, &m3);
                        gte_comp_matrix_asm(mat0, &m3, &m1);
                        gte_set_rot_matrix(&m1);
                        gte_set_trans_matrix(&m1);
                        if (((EspBuildGameState *)g_game_state)->event_flags & ESP_EVENT_FLAG_MIRROR) {
                            if ((u32)(cnt * ESP_QUAD_MIRROR_STRIDE) + F5_PTR_ADDR(dst) < F5_PTR_ADDR(end_buf)) {
                                esprnd_emit_oriented_quads((EspOrientedWork *)p, a2, cnt, cam_proj_scale, unused_param, mode, a6);
                                pos2.x = p->world_x;
                                pos2.y = p->world_y;
                                pos2.z = p->world_z;
                                if (mirror_is_point_visible(F5_PTR_GET(F5_PTR_GET(g->room_data, EspRoomCamData)->cam_cuts, u8) + (((EspBuildGameState *)g_game_state)->cur_cam_cut << 5), g->mirror_axis, &pos2) != 0) {
                                    gte_comp_matrix_asm(mat1, &m3, &m1);
                                    gte_set_rot_matrix(&m1);
                                    gte_set_trans_matrix(&m1);
                                    goto call_e04;
                                }
                                mtx_dirty = 1;
                            } else {
                                p->slot_flags = 0;
                            }
                        } else if (dst + cnt * ESP_QUAD_POLY_SIZE < end_buf) {
                        call_e04:
                            esprnd_emit_oriented_quads((EspOrientedWork *)p, a2, cnt, cam_proj_scale, unused_param, mode, a6);
                            mtx_dirty = 1;
                        } else {
                            p->slot_flags = 0;
                        }
                    } else {
                        if (mtx_dirty != 0) {
                            gte_set_rot_matrix(mat0);
                            gte_set_trans_matrix(mat0);
                            mtx_dirty = 0;
                        }
                        if (((EspBuildGameState *)g_game_state)->event_flags & ESP_EVENT_FLAG_MIRROR) {
                            s32 sz = cnt * ESP_QUAD_POLY_SIZE;
                            u8 *next = dst + sz;
                            if (next + sz < end_buf) {
                                if (esprnd_emit_billboard_quads((EspQuadPoly *)dst, (EspBillboardWork *)p, a2, cnt, cam_proj_scale, unused_param, mode, a6) != 0) {
                                    dst = next;
                                }
                                pos2.x = p->world_x;
                                pos2.y = p->world_y;
                                pos2.z = p->world_z;
                                if (mirror_is_point_visible(F5_PTR_GET(F5_PTR_GET(g->room_data, EspRoomCamData)->cam_cuts, u8) + (((EspBuildGameState *)g_game_state)->cur_cam_cut << 5), g->mirror_axis, &pos2) != 0) {
                                    gte_set_rot_matrix(mat1);
                                    gte_set_trans_matrix(mat1);
                                    if (esprnd_emit_billboard_quads((EspQuadPoly *)dst, (EspBillboardWork *)p, a2, cnt, cam_proj_scale, unused_param, mode, a6) != 0) {
                                        dst += sz;
                                    }
                                    mtx_dirty = 1;
                                }
                            } else {
                                p->slot_flags = 0;
                            }
                        } else {
                            u8 *next = dst + cnt * ESP_QUAD_POLY_SIZE;
                            if (next >= end_buf) {
                                p->slot_flags = 0;
                            } else if (esprnd_emit_billboard_quads((EspQuadPoly *)dst, (EspBillboardWork *)p, a2, cnt, cam_proj_scale, unused_param, mode, a6) != 0) {
                                dst = next;
                            }
                        }
                    }
                }
            }
        }
    }
    if (p != g_esp_slot_pool) {
        goto loop;
    }
    F5_PTR_SET(((EspQuadPoolBuf *)g_esprnd_quad_pool_buf)->write_cursor, void, dst);
    ((EspBuildGameState *)g_game_state)->ot_gfx_ptr = prim_draw_ft4_batch_sorted(((EspBuildGameState *)g_game_state)->ot_gfx_ptr, g_esprnd_quad_pool_buf, dst);
    return ((EspBuildGameState *)g_game_state)->ot_gfx_ptr;
}

u16 esprnd_emit_billboard_quads(EspQuadPoly *poly, EspBillboardWork *work, u32 tile_size, s32 quad_count, s32 cam_proj_scale, s32 unused_param, s32 prim_mode, s32 uv_start_idx) {
    struct { s32 a; s32 b; } sp;
    u32 w_scaled;
    u32 h_scaled;
    u32 tile_v_step;
    u32 x0;
    u32 y0;
    u32 step_x;
    u32 step_y;
    s32 scale;
    s32 t_scale;
    u32 tmp2;
    s32 dy_g;
    u32 m_hi;
    s32 flags;
    u16 code;
    s32 id;
    u32 sub;
    u8 *p;

    id = work->tex_id;
    gte_rot_trans_pers(&work->world_pos_bytes);
    tmp2 = work->size_scale;
    t_scale = (s32)(tile_size * tmp2) * cam_proj_scale;
    tile_v_step = tile_size << 8;
    sp.b = quad_count;
    p = F5_PTR_GET(work->uv_table, u8) + (uv_start_idx * 4);
    flags = work->blend_mode >> 1;
    flags -= ESP_BLEND_TPAGE_OFFSET;
    flags &= ESP_BLEND_TPAGE_MASK;

    if (gte_read_screen_z() < 0) {
        return 0;
    }
    gte_calc_cam_dist(&sp.a);
    if ((sp.a >> 9) == 0) {
        return 0;
    }
    if ((u32)sp.a > ESP_SCREEN_Z_MAX_U) {
        sp.a = S16_MAX_VAL;
    }
    gte_read_sxy_packed(&sp.b);
    dy_g = sp.a << 4;
    scale = t_scale / dy_g;
    m_hi = work->scale_x;
    w_scaled = (u32)scale * m_hi;
    step_x = w_scaled / tile_size;
    h_scaled = (u32)scale * work->scale_y;
    x0 = (u32)sp.b & ESP_FIXED_HI16_MASK_U;
    y0 = (u32)sp.b << 16;
    sp.b = scale;
    step_y = h_scaled / tile_size;

    if (step_x > ESP_UV_STEP_ADJUST_THRESH) {
        tile_size--;
    }
    if (step_y > ESP_UV_STEP_ADJUST_THRESH) {
        tile_v_step -= ESP_TILE_V_UNIT;
    }

    sub = work->sub_id;
    if (id == 3 || id == 4) {
        if (sub & 1) {
            code = 2;
            if (sub == ESP_SUB_ID_CLUT10) {
                code = ESP_CLUT_CODE_SPECIAL;
            }
        } else {
            code = ESP_CLUT_CODE_ALT_A;
            if (sub != ESP_SUB_ID_CLUT21) {
                code = ESP_CLUT_CODE_ALT_B;
                flags = 0;
            }
        }
    } else if (id == 2 && sub == ESP_SUB_ID_TEX2_CLUT2) {
        code = 2;
    } else if (id == ESP_TEX_ID_SPECIAL && sub == 9) {
        code = ESP_CLUT_CODE_SPECIAL;
    } else {
        code = k_esprnd_tex_clut_table[id].clut_id;
    }

loop:
    {
        u32 u0, v0, ya;
        poly->clut_code = code;
        t_scale = (s8)p[2];
        m_hi = t_scale * (s32)step_x;
        tmp2 = (s8)p[3];
        dy_g = (s32)tmp2 * (s32)step_y;
        sub = x0 + m_hi;
        sp.b = sub;
        t_scale = sub + w_scaled;
        m_hi = ESP_FIXED_HI16_MASK_U;
        t_scale &= m_hi;
        sub &= m_hi;
        *F5_PTR(s32, F5_PTR_ADDR(&sp.b) | ((F5_PTR_ADDR(poly) << 1) & 1U)) = sub;
        ya = y0 + dy_g;
        tmp2 = ya + h_scaled;
        tmp2 >>= ESP_PACKED_HALFWORD_SHIFT;
        sp.a = ya;
        ya >>= ESP_PACKED_HALFWORD_SHIFT;
        {
            u32 c4 = sub | ya;
            do { *F5_PTR(s32, F5_PTR_ADDR(&sp.a) | ((F5_PTR_ADDR(poly) << 1) & 1U)) = ya; } while (0);
            poly->xy1 = (u32)t_scale | ya;
            sub |= tmp2;
            poly->xy3 = (u32)t_scale | tmp2;
            poly->xy0 = c4;
            poly->xy2 = sub;
        }

        u0 = (u32)p[0] << 24;
        t_scale = u0 + (tile_size << 24);
        sp.b = u0;
        v0 = p[1];
        p += 4;
        F5_PTR_SET(poly->tex_desc, void, &g_esprnd_tex_descriptors[id]);
        { u32 s8 = tile_v_step << 8; v0 <<= ESP_PACKED_HALFWORD_SHIFT; do { tmp2 = v0 + s8; } while (0); }
        {
            u32 c8 = u0 | v0 | flags;
            u32 c10 = u0 | tmp2;
            u32 c18;
            do { sp.a = v0; } while (0);
            c18 = (u32)t_scale | v0;
            poly->uv0 = c8;
            poly->uv3 = (u32)t_scale | tmp2;
            poly->uv1 = c10;
            poly->uv2 = c18;
        }
        ((s16 *)poly)[ESP_POLY_S16_FLAG_IDX] = 1;
        ((s16 *)poly)[ESP_POLY_S16_DEPTH_IDX] = gte_read_screen_z();
        poly++;
        if (--quad_count != 0) {
            goto loop;
        }
    }

    if ((F5_PTR_ADDR(poly) << 1) & 1U) {
        s32 dm = (s32)tile_size * (s32)F5_PTR_ADDR(poly);
        if (poly->uv1) {
            poly->xy1 = x0 + (u32)dm;
        }
    }
    return 1;
}

void esprnd_emit_oriented_quads(EspOrientedWork *work, s32 tile_size, s32 quad_count, s32 cam_proj_scale, s32 unused_param, s32 prim_mode, s32 uv_start_idx) {
    QuadPkt pkt;
    SVECTOR v[4];
    s32 sx, sy;
    u32 dx, dy;
    union {
        u16 s;
        u8 b[2];
    } clut;
    EspSpriteUvEntry *p;
    s32 tpage;
    QuadPkt *pp = &pkt;
    u32 a, d, c, b;

    {
        s32 tx, ty;
        c = work->size_scale * (cam_proj_scale >> 4);
        p = (EspSpriteUvEntry *)F5_PTR_GET(work->uv_table, u8) + uv_start_idx;
        tx = ((s32)c * work->scale_x) >> 12;
        tpage = work->blend_mode >> 1;
        tpage -= ESP_BLEND_TPAGE_OFFSET;
        tpage &= ESP_BLEND_TPAGE_MASK;
        ty = ((s32)c * work->scale_y) >> 12;
        clut.s = k_esprnd_tex_clut_table[work->tex_id].clut_id;
        sx = tx;
        dx = (u32)(tile_size * tx) >> 12;
        v[0].vz = 0;
        v[1].vz = 0;
        v[2].vz = 0;
        v[3].vz = 0;
        sy = ty;
        dy = (u32)(tile_size * ty) >> 12;
        tile_size--;
    }
loop:
    a = (p->x * sx) >> 12;
    c = (p->y * sy) >> 12;
    b = a + dx;
    d = c + dy;
    v[0].vx = a;
    v[2].vx = a;
    v[1].vx = b;
    v[3].vx = b;
    v[0].vy = c;
    v[1].vy = c;
    v[2].vy = d;
    v[3].vy = d;

    a = p->u << 24;
    c = p->v << 16;
    b = a + (tile_size << 24);
    d = c + (tile_size << 16);

    gte_rot_trans_pers(&v[0]);
    if ((F5_PTR_ADDR(p) << 1) & 1U) { pp->uv2 = d; }
    gte_read_sxy_packed(&pp->xy0);
    {
        s32 z = gte_read_screen_z();
        if (gte_read_screen_z() < 0) {
            return;
        }
        gte_rot_trans_pers3(&v[1], &v[2], &v[3]);
        if (((u32)z >> 9) == 0) {
            return;
        }
        if ((u32)z > ESP_SCREEN_Z_MAX_U) {
            return;
        }
        pp->uv0 = a | c | tpage;
        pp->uv1 = b | c;
        pp->uv2 = a | d;
        pp->uv3 = b | d;
        pp->tag = prim_mode | ~BYTE_MASK;
        ((s16 *)&pp->uv2)[1] = z;
        gte_read_sxy3_packed(&pp->xy1, &pp->xy2, &pp->xy3);
        F5_PTR_SET(pp->tex, void, &g_esprnd_tex_descriptors[work->tex_id]);
        ((s16 *)&pp->uv3)[1] = 1;
        ((u8 *)&pp->tag)[3] = clut.b[1];
        ((EspOrientedGameState *)g_game_state)->ot_gfx_ptr = (s32)F5_PTR_ADDR(prim_draw_poly_ft4_quad(F5_PTR(void, ((EspOrientedGameState *)g_game_state)->ot_gfx_ptr), pp, 0));
        p++;
        if (--quad_count != 0) {
            goto loop;
        }
    }
}

void esprnd_init_quad_pool(void) {
    EspQuadPoolSlot *slot;
    s32 count;

    slot = (EspQuadPoolSlot *)g_esprnd_quad_pool_buf;
    count = ESP_QUAD_POOL_SLOT_COUNT;
    do {
        slot->active_flag = 0;
        count -= 1;
        slot += 1;
    } while (count != 0);
    esprnd_reset_quad_cursor();
}
