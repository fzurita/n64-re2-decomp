/* Merged Pure-C TU: ovl01/game/ovl01_mod_053 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum Prim2dBlendMode {
    PRIM2D_BLEND_OPAQUE      = 0,
    PRIM2D_BLEND_SEMI_DARK   = 1,
    PRIM2D_BLEND_SEMI_ALPHA  = 2,
    PRIM2D_BLEND_SOLID_CLAMP = 3,
    PRIM2D_BLEND_PRIM_ALPHA  = 4
} Prim2dBlendMode;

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
    s16 x, y, z, pad;
} SVec4;
typedef struct {
    u8 pad0[0x16];
    s16 tx;
    u8 pad18[2];
    s16 ty;
    u8 pad1C[2];
    s16 tz;
} Mat42;
typedef struct {
    u8 pad[0x80];
    s32 x, y, z;
} GfxCameraPosState;
typedef struct {
    s16 x, y, z;
} GteInputVec16;
typedef struct {
    u8 pad0[4];
    u32 pitch;
    u8 pad8[0xC];
    s32 img_addr;
} PrimSortTex;
typedef struct {
    u8 pad0[3];
    u8 mode;
    u8 pad4[4];
    u8 u0;
    u8 v0;
    u8 padA[0x18];
    u16 active;
    PrimSortTex *tex;
} PrimSortFt4Item;
typedef struct {
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;
    s16 w;
    s16 h;
} PrimSprt8;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    s32 fmt;
    u32 pitch;
    u8 pad8[0xC];
    u32 img;
    u32 tlut;
} Tex43988;
typedef struct {
    union {
        s32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 mode;
        } c;
    } tag;
    u16 x;
    u16 y;
    u8 u;
    u8 v;
    u16 tlut_off;
    Tex43988 *tex;
    u16 w;
    u16 h;
} Spr43988;
typedef struct {
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f_0;
    u32 f_4;          /* 0x04 */
    u8 pad_8[0xC];
    u32 f_14;         /* 0x14 */
    u32 f_18;         /* 0x18 */
} Tex44;
typedef struct {
    union {
        u32 rgba;
        struct {
            u8 r, g, b, a;
        } c;
    } u;
    s16 x0;           /* 0x04 */
    s16 y0;           /* 0x06 */
    u8 u0;            /* 0x08 */
    u8 v0;            /* 0x09 */
    u16 f_A;          /* 0x0A */
    u8 pad_C[0xE];
    u16 f_1A;         /* 0x1A */
    s16 x1;           /* 0x1C */
    s16 y1;           /* 0x1E */
    u8 u1;            /* 0x20 */
    u8 v1;            /* 0x21 */
    u16 f_22;         /* 0x22 */
    Tex44 *tex;       /* 0x24 */
} Spr44;
typedef struct {
    u32 f_0;          /* 0x00 */
    u32 f_4;          /* 0x04 */
    u8 pad_8[0xC];
    u32 f_14;         /* 0x14 */
    u32 f_18;         /* 0x18 */
} PrimQuadTex;
typedef struct {
    union {
        u32 rgba;
        struct {
            u8 r, g, b, a;
        } c;
    } u;
    s16 x0;           /* 0x04 */
    s16 y0;           /* 0x06 */
    u8 u0;            /* 0x08 */
    u8 v0;            /* 0x09 */
    u16 f_A;          /* 0x0A */
    s16 x1;           /* 0x0C */
    s16 y1;           /* 0x0E */
    u8 u1;            /* 0x10 */
    u8 v1;            /* 0x11 */
    u16 f_12;         /* 0x12 */
    s16 x2;           /* 0x14 */
    s16 y2;           /* 0x16 */
    u8 u2;            /* 0x18 */
    u8 v2;            /* 0x19 */
    u16 f_1A;         /* 0x1A */
    s16 x3;           /* 0x1C */
    s16 y3;           /* 0x1E */
    u8 u3;            /* 0x20 */
    u8 v3;            /* 0x21 */
    u16 f_22;         /* 0x22 */
    PrimQuadTex *tex; /* 0x24 */
} PrimQuadFt4;
typedef struct {
    s32 fmt;
    u32 pitch;
    u8 pad8[0xC];
    u8 *img;
    u32 tlut;
} Tex46208;
typedef struct {
    union {
        s32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 mode;
        } c;
    } tag;
    s16 x0;
    u16 y0;
    u8 u0;
    u8 v0;
    u16 tlut_off;
    u8 padC[4];
    s16 x1;
    u16 y1;
    u8 pad14[8];
    s16 x2;
    u16 y2;
    u8 pad20[8];
    s16 x3;
    u16 y3;
    u8 u3;
    u8 v3;
    u16 pad2E;
    Tex46208 *tex;
} Poly46208;
typedef struct {
    u32 tag;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 x;
    u16 y;
    u16 w;
    u16 h;
} Rect46f98;
typedef struct {
    union {
        u32 rgba;
        struct {
            u8 r, g, b, a;
        } c;
    } u;
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
} Rect47;
typedef struct { s32 fmt, pitch, height, pal_w, pal_h; u32 img_addr, tlut_addr; } PrimRomTexHdr;
typedef struct {
    u8 pad0[4];
    s32 pitch;
    u8 pad8[0x10];
    u8 *tlut_ptr;
} PrimClutDst;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} PrimClutRect;

extern s32 g_gte_trans_vec;
extern s16 g_gte_screen_z;
extern u16 g_gfx_cam_proj_h_x;
extern u16 g_gfx_cam_proj_h_y;
extern f32 g_gfx_cam_z_proj_a;
extern f32 g_gfx_cam_z_proj_b;
extern GfxCameraPosState g_gfx_camera_state;
extern s32 g_prim2d_cached_rgba_tag;
extern s32 g_prim2d_cached_draw_mode;
extern u16 g_prim2d_pipe_synced;
extern s32 g_prim2d_cached_tex_fmt;
extern f32 g_main_screen_scale_x;
extern f32 g_main_screen_scale_y;
extern Gfx g_gfx_prim2d_dl_limit[];
extern Gfx k_prim2d_dl_setup_zbuf_full[];
extern Gfx k_prim2d_dl_setup_zbuf_fast[];
extern u16 g_prim2d_cur_z_depth;
extern s32 g_prim2d_ident_mtx;
extern s32 k_tag_tim;

extern s32 gte_sqrt_u32(s32);
extern void guMtxIdent(void *);
extern void rom_archive_load_entry(u16, PrimRomTexHdr *, s32, void *);
extern u16 camutil_bswap16(s32);
s32 prim_draw_sprt8(s32 arg0, PrimSprt8 *arg1);
Gfx *prim_draw_sprt(Gfx *gdl, Spr43988 *spr, u16 arg2, u16 arg3);
Gfx *prim_draw_poly_ft4_rect(Gfx *dl, Spr44 *arg1);

void gte_set_rot_matrix(u16 *arg0) {
    extern u16 g_gte_rot_matrix[];

    u16 *dst = g_gte_rot_matrix;
    u16 *src = arg0;
    s32 i;
    for (i = 2; i != -1; i--) {
        u16 *d = dst;
        s32 j;
        u16 *s;
        for (j = 2, s = src; j != -1; j--) {
            *d++ = *s++;
        }
        dst += 3;
        src += 3;
    }
}

void gte_set_trans_matrix(s32 arg0) {
    s32 *var_a0;
    s32 *var_a1;
    s32 temp_v0;
    s32 var_v1;

    var_a1 = &g_gte_trans_vec;
    var_v1 = 2;
    var_a0 = arg0 + 0x14;
    do {
        temp_v0 = *var_a0;
        var_a0 += 1;
        var_v1 -= 1;
        *var_a1 = temp_v0;
        var_a1 += 1;
    } while (var_v1 != -1);
}

void gte_rot_trans_pers(void *arg0_) {
    extern SVECTOR g_gte_input_vec;
    extern SVECTOR g_gte_sxy0;
    extern s32 gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    extern MATRIX g_gte_rot_matrix;

    SVECTOR *arg0 = arg0_;

    SVECTOR sv;
    s32 sx;
    s32 sy;
    f32 fz;
    f32 z;

    g_gte_input_vec = *arg0;
    gte_apply_matrix_sv_asm(&g_gte_rot_matrix, &g_gte_input_vec, &sv);
    sv.vx += g_gte_rot_matrix.t[0];
    sv.vy += g_gte_rot_matrix.t[1];
    sv.vz += g_gte_rot_matrix.t[2];
    if (sv.vz == 0) {
        sv.vz++;
    }
    sx = (sv.vx * g_gfx_cam_proj_h_x) / sv.vz;
    sy = (sv.vy * g_gfx_cam_proj_h_y) / sv.vz;
    g_gte_sxy0.vz = sv.vz;
    fz = (f32)(-sv.vz);
    z = (fz * g_gfx_cam_z_proj_a + g_gfx_cam_z_proj_b) / -fz;
    g_gte_sxy0.vx = sx + 160;
    g_gte_sxy0.vy = sy + 120;
    g_gte_screen_z = (fz < -250.0f) ? (s16)(z * 16352.0f + 16352.0f) : -1;
}

void gte_rot_trans_pers3(SVec4 *arg0, SVec4 *arg1, SVec4 *arg2) {
    extern Mat42 g_gte_rot_matrix;
    extern s32 gte_apply_matrix_sv_asm(void *, void *, void *);

    extern SVec4 g_gte_input_vec;
    extern SVec4 g_gte_sxy0;
    extern SVec4 g_gte_sxy1;
    extern SVec4 g_gte_sxy2;

    SVec4 sp10;

    {
        s32 qx, qy;
        g_gte_input_vec = *arg2;
        gte_apply_matrix_sv_asm(&g_gte_rot_matrix, &g_gte_input_vec, &sp10);
        sp10.x += g_gte_rot_matrix.tx;
        sp10.y += g_gte_rot_matrix.ty;
        sp10.z += g_gte_rot_matrix.tz;
        if (sp10.z == 0) {
            sp10.z += 1;
        }
        qx = (s32)(sp10.x * g_gfx_cam_proj_h_x) / sp10.z;
        qy = (s32)(sp10.y * g_gfx_cam_proj_h_y) / sp10.z;
        g_gte_sxy2.z = sp10.z;
        qx += 0xA0;
        g_gte_sxy2.x = qx;
        qy += 0x78;
        g_gte_sxy2.y = qy;
    }

    {
        s32 qx, qy;
        g_gte_input_vec = *arg1;
        gte_apply_matrix_sv_asm(&g_gte_rot_matrix, &g_gte_input_vec, &sp10);
        sp10.x += g_gte_rot_matrix.tx;
        sp10.y += g_gte_rot_matrix.ty;
        sp10.z += g_gte_rot_matrix.tz;
        if (sp10.z == 0) {
            sp10.z += 1;
        }
        qx = (s32)(sp10.x * g_gfx_cam_proj_h_x) / sp10.z;
        qy = (s32)(sp10.y * g_gfx_cam_proj_h_y) / sp10.z;
        g_gte_sxy1.z = sp10.z;
        qx += 0xA0;
        g_gte_sxy1.x = qx;
        qy += 0x78;
        g_gte_sxy1.y = qy;
    }

    {
        s32 qx, qy;
        g_gte_input_vec = *arg0;
        gte_apply_matrix_sv_asm(&g_gte_rot_matrix, &g_gte_input_vec, &sp10);
        sp10.x += g_gte_rot_matrix.tx;
        sp10.y += g_gte_rot_matrix.ty;
        sp10.z += g_gte_rot_matrix.tz;
        if (sp10.z == 0) {
            sp10.z += 1;
        }
        qx = (s32)(sp10.x * g_gfx_cam_proj_h_x) / sp10.z;
        qy = (s32)(sp10.y * g_gfx_cam_proj_h_y) / sp10.z;
        g_gte_sxy0.z = sp10.z;
        qx += 0xA0;
        g_gte_sxy0.x = qx;
        qy += 0x78;
        g_gte_sxy0.y = qy;
    }
}

void gte_read_sxy_svector(void *arg0) {
    extern s16 g_gte_sxy0;

    (*(u16 *)(arg0)) = (u16) (*(s16 *)(&g_gte_sxy0));
    (*(u16 *)((s8 *)(arg0) + (2))) = (u16) (*(u16 *)((s8 *)(&g_gte_sxy0) + (2)));
    (*(u16 *)((s8 *)(arg0) + (4))) = (u16) (*(u16 *)((s8 *)(&g_gte_sxy0) + (4)));
}

s32 gte_calc_cam_dist(s32 *arg0) {
    extern GteInputVec16 g_gte_input_vec;

    s32 dx = g_gte_input_vec.x - g_gfx_camera_state.x;
    s32 dy = g_gte_input_vec.y - g_gfx_camera_state.y;
    s32 dz = g_gte_input_vec.z - g_gfx_camera_state.z;
    s32 r = gte_sqrt_u32(dx * dx + dy * dy + dz * dz);
    *arg0 = r;
    return r;
}

void gte_read_sxy_packed(s32 *arg0) {
    extern s16 g_gte_sxy0;

    *arg0 = ((*(s16 *)(&g_gte_sxy0)) << 0x10) | (*(u16 *)((s8 *)(&g_gte_sxy0) + (2)));
}

void gte_read_sxy_vector(void *arg0) {
    extern s16 g_gte_sxy0;

    (*(s32 *)(arg0)) = (s32) (*(s16 *)(&g_gte_sxy0));
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s16 *)((s8 *)(&g_gte_sxy0) + (2)));
    (*(s32 *)((s8 *)(arg0) + (8))) = (s32) (*(s16 *)((s8 *)(&g_gte_sxy0) + (4)));
}

void gte_read_sxy3_packed(s32 *arg0, s32 *arg1, s32 *arg2) {
    extern s16 g_gte_sxy0;
    extern s16 g_gte_sxy1;
    extern s16 g_gte_sxy2;

    *arg0 = ((*(s16 *)(&g_gte_sxy0)) << 0x10) | (*(u16 *)((s8 *)(&g_gte_sxy0) + (2)));
    *arg1 = ((*(s16 *)(&g_gte_sxy1)) << 0x10) | (*(u16 *)((s8 *)(&g_gte_sxy1) + (2)));
    *arg2 = ((*(s16 *)(&g_gte_sxy2)) << 0x10) | (*(u16 *)((s8 *)(&g_gte_sxy2) + (2)));
}

s16 gte_read_screen_z(void) {
    return g_gte_screen_z;
}

s16 gte_project_tri_packed(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6) {
    gte_rot_trans_pers(arg0);
    gte_read_sxy_packed(arg3);
    gte_rot_trans_pers(arg1);
    gte_read_sxy_packed(arg4);
    gte_rot_trans_pers(arg2);
    gte_read_sxy_packed(arg5);
    *arg6 = (s32) g_gte_screen_z;
    return g_gte_screen_z;
}

s16 gte_project_quad_packed(void *arg0, void *arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8) {
    gte_rot_trans_pers(arg0);
    gte_read_sxy_packed(arg4);
    gte_rot_trans_pers(arg1);
    gte_read_sxy_packed(arg5);
    gte_rot_trans_pers(arg2);
    gte_read_sxy_packed(arg6);
    gte_rot_trans_pers(arg3);
    gte_read_sxy_packed(arg7);
    *arg8 = (s32) g_gte_screen_z;
    return g_gte_screen_z;
}

void prim_reset_rdp_cache(void) {
    extern s32 g_prim2d_cached_tile_key;
    extern s32 g_prim2d_cached_tlut_addr;

    g_prim2d_cached_rgba_tag = -1;
    g_prim2d_cached_tlut_addr = 0;
    g_prim2d_cached_tile_key = 0;
    g_prim2d_cached_draw_mode = -1;
}

s32 prim_draw_ft4_batch_sorted(s32 arg0, PrimSortFt4Item *arg1, PrimSortFt4Item *arg2) {
    extern s32 g_prim2d_cached_tile_key;
    extern s32 g_prim2d_cached_tlut_addr;

    PrimSortFt4Item *q;
    PrimSortFt4Item *saved;
    PrimSortTex *tex;
    s32 key;

    g_prim2d_cached_rgba_tag = -1;
    g_prim2d_cached_tlut_addr = 0;
    g_prim2d_cached_tile_key = 0;
    saved = arg1;
    for (q = arg1; arg1 != arg2; arg1++, q = arg1) {
        tex = arg1->tex;
        if (tex != NULL && arg1->active != 0 && arg1->mode != 2) {
            key = tex->img_addr + (arg1->u0 >> 1) + (tex->pitch >> 1) * arg1->v0;
            for (; q != arg2; q++) {
                tex = q->tex;
                if (tex != NULL && (tex->img_addr + (q->u0 >> 1) + (tex->pitch >> 1) * q->v0) == key) {
                    arg0 = prim_draw_poly_ft4_rect(arg0, q);
                }
            }
        }
    }
    g_prim2d_cached_rgba_tag = -1;
    g_prim2d_cached_tlut_addr = 0;
    g_prim2d_cached_tile_key = 0;
    arg1 = saved;
    for (q = arg1; arg1 != arg2; arg1++, q = arg1) {
        tex = arg1->tex;
        if (tex != NULL && arg1->active != 0) {
            key = tex->img_addr + (arg1->u0 >> 1) + (tex->pitch >> 1) * arg1->v0;
            for (; q != arg2; q++) {
                tex = q->tex;
                if (tex != NULL && (tex->img_addr + (q->u0 >> 1) + (tex->pitch >> 1) * q->v0) == key) {
                    arg0 = prim_draw_poly_ft4_rect(arg0, q);
                }
            }
        }
    }
    return arg0;
}

s32 prim_draw_sprt_list(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 g_prim2d_cached_tile_key;
    extern s32 g_prim2d_cached_tlut_addr;

    g_prim2d_cached_rgba_tag = -1;
    g_prim2d_cached_tlut_addr = 0;
    g_prim2d_cached_tile_key = 0;
    while (arg1 != arg2) {
        arg0 = prim_draw_sprt(arg0, arg1, 0, 0);
        arg1 += 0x14;
    }
    return arg0;
}

s32 prim_draw_sprt8_list(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 g_prim2d_cached_tile_key;

    g_prim2d_cached_rgba_tag = -1;
    g_prim2d_cached_tile_key = 0;
    while (arg1 != arg2) {
        arg0 = prim_draw_sprt8(arg0, arg1);
        arg1 += 0x10;
    }
    return arg0;
}

s32 prim_draw_sprt8(s32 arg0, PrimSprt8 *arg1) {
    PrimSprt8 sp10;

    sp10 = *arg1;
    sp10.h = 8;
    sp10.w = 8;
    return (s32)prim_draw_sprt((Gfx *)arg0, &sp10, 0, 0);
}

#define EMIT(gdl, a, b) { Gfx *_g = (gdl)++; _g->w0 = (a); _g->w1 = (b); }
Gfx *prim_draw_sprt(Gfx *gdl, Spr43988 *spr, u16 arg2, u16 arg3) {
    extern u32 g_prim2d_cached_tile_key;
    extern u32 g_prim2d_cached_tlut_addr;

    extern Gfx k_prim2d_dl_setup_full[];
    extern Gfx k_prim2d_dl_setup_fast[];

    u16 cur_y = 0;
    u16 h;
    u16 y;
    u8 v;
    u16 x1;
    u16 x;
    u16 w;
    u8 u;
    u16 u_rem;
    u16 tile_w;
    u16 tile_h;
    u16 dst_h;
    f32 sx;
    f32 sy;
    Tex43988 *tex;

    g_prim2d_pipe_synced = 0;
    v = spr->v;
    w = arg2;
    if (w == 0) {
        w = spr->w;
    }
    h = arg3;
    if (h == 0) {
        h = spr->h;
    }
    if (w != 0 && h != 0) {
        x = spr->x;
        y = spr->y;
        if (arg2 != 0) {
            sx = (f32)arg2 / (f32)spr->w;
        } else {
            sx = 1.0f;
        }
        if (arg3 != 0) {
            sy = (f32)arg3 / (f32)spr->h;
        } else {
            sy = 1.0f;
        }
        tex = spr->tex;
        if ((s16)x < 0) {
            if (w <= -(s16)x) {
                return gdl;
            }
            w += x;
            u = spr->u - x;
            x = 0;
        } else {
            u = spr->u;
        }

        if (tex->fmt == 1) {
            u_rem = u & 7;
            tile_w = (u_rem + w + 7) & ~7;
            u &= ~7;
            if (tile_w * h > 0x800) {
                tile_h = 0x800 / tile_w;
                dst_h = (u32)((f32)tile_h / sy);
            } else {
                tile_h = dst_h = h;
            }
        } else if (tex->fmt == 0 || (tex->fmt & 0xFF) == 0xFF) {
            u_rem = u & 0xF;
            tile_w = (u_rem + w + 0xF) & ~0xF;
            u &= ~0xF;
            if (tile_w * h > 0x1000) {
                tile_h = (0x1000 / tile_w) & ~0xF;
                dst_h = (u32)((f32)tile_h / sy);
            } else {
                tile_h = dst_h = h;
            }
        }

        x1 = x + spr->w;
        if (g_prim2d_cached_rgba_tag == -1 || g_prim2d_cached_draw_mode != 1) {
            if (g_prim2d_pipe_synced == 0) {
                EMIT(gdl, 0xE7000000, 0);
                g_prim2d_pipe_synced = 1;
            }
            EMIT(gdl, 0xDE000000, (u32)k_prim2d_dl_setup_full);
            EMIT(gdl, 0xD7000002, 0x80008000);
            g_prim2d_cached_draw_mode = 1;
        } else {
            if (g_prim2d_pipe_synced == 0) {
                EMIT(gdl, 0xE7000000, 0);
                g_prim2d_pipe_synced = 1;
            }
            EMIT(gdl, 0xDE000000, (u32)k_prim2d_dl_setup_fast);
        }

        if (g_prim2d_cached_rgba_tag != spr->tag.word || g_prim2d_cached_tex_fmt != tex->fmt) {
            switch (spr->tag.c.mode) {
                case PRIM2D_BLEND_SOLID_CLAMP:
                    EMIT(gdl, 0xE200001C, 0x0F0A4000);
                    EMIT(gdl, 0xFA000000,
                         (((spr->tag.c.r * 2 - 1) & 0xFF) << 24) |
                         (((spr->tag.c.g * 2 - 1) & 0xFF) << 16) |
                         (((spr->tag.c.b * 2 - 1) & 0xFF) << 8));
                    EMIT(gdl, 0xFC11FE23, 0xFFFFF3F9);
                    break;
                case PRIM2D_BLEND_OPAQUE:
                    EMIT(gdl, 0xE200001C, 0x005041C8);
                    EMIT(gdl, 0xFA000000,
                         (((spr->tag.c.r * 2 - 1) & 0xFF) << 24) |
                         (((spr->tag.c.g * 2 - 1) & 0xFF) << 16) |
                         (((spr->tag.c.b * 2 - 1) & 0xFF) << 8));
                    EMIT(gdl, 0xFC11FE23, 0xFFFFF3F9);
                    break;
                case PRIM2D_BLEND_SEMI_DARK:
                    EMIT(gdl, 0xE200001C, 0x00504240);
                    EMIT(gdl, 0xFA000000, 0x3E3E3E5C);
                    EMIT(gdl, 0xFCF197E3, 0x112FFFFF);
                    break;
                case PRIM2D_BLEND_SEMI_ALPHA:
                default: {
                    u32 alpha;
                    EMIT(gdl, 0xE200001C, 0x00504240);
                    alpha = spr->tag.c.r + (spr->tag.c.r >> 1);
                    EMIT(gdl, 0xFA000000, (alpha < 0xFFU) ? ((alpha & 0xFF) | 0xBCBCBC00) : 0xBCBCBCFF);
                    EMIT(gdl, 0xFCFF97FF, 0xFF2CFE7F);
                    break;
                }
            }
            g_prim2d_cached_rgba_tag = spr->tag.word;
            g_prim2d_cached_tex_fmt = tex->fmt;
        }

        for (;;) {
            u16 y1;
            u16 sx0, sx1;
            u16 sy0, sy1;
            if (cur_y >= h) {
                break;
            }
            if (cur_y + tile_h < h) {
                cur_y += tile_h;
            } else {
                tile_h = h - cur_y;
                dst_h = (u32)((f32)tile_h / sy);
                cur_y += tile_h;
            }
            y1 = y + dst_h;

            if (tex->fmt == 1) {
                u32 addr = tex->img + u + tex->pitch * v;
                if (g_prim2d_cached_tile_key != (addr | ((u32)tile_w << 16))) {
                    EMIT(gdl, 0xFD480000 | ((tex->pitch - 1) & 0xFFF), addr);
                    EMIT(gdl, ((((s32)(tile_w + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x07080200);
                    EMIT(gdl, 0xE6000000, 0);
                    EMIT(gdl, 0xF4000000, 0x07000000 | ((((tile_w - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
                    EMIT(gdl, 0xE7000000, 0);
                    EMIT(gdl, ((((s32)(tile_w + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x00080200);
                    EMIT(gdl, 0xF2000000, ((((tile_w - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
                }
                if (g_prim2d_cached_tlut_addr != tex->tlut + spr->tlut_off) {
                    EMIT(gdl, 0xFD100000, tex->tlut + spr->tlut_off);
                    EMIT(gdl, 0xE8000000, 0);
                    EMIT(gdl, 0xF5000100, 0x07000000);
                    EMIT(gdl, 0xE6000000, 0);
                    EMIT(gdl, 0xF0000000, 0x073FC000);
                    EMIT(gdl, 0xE7000000, 0);
                    g_prim2d_cached_tlut_addr = tex->tlut + spr->tlut_off;
                }
            } else if (tex->fmt == 0) {
                u32 addr = tex->img + ((u32)u >> 1) + (tex->pitch >> 1) * v;
                if (g_prim2d_cached_tile_key != (addr | ((u32)tile_w << 16))) {
                    EMIT(gdl, 0xFD480000 | (((tex->pitch >> 1) - 1) & 0xFFF), addr);
                    EMIT(gdl, ((((s32)(((u32)tile_w >> 1) + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x07080200);
                    EMIT(gdl, 0xE6000000, 0);
                    EMIT(gdl, 0xF4000000, 0x07000000 | ((((tile_w - 1) * 2) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
                    EMIT(gdl, 0xE7000000, 0);
                    EMIT(gdl, ((((s32)(((u32)tile_w >> 1) + 7) >> 3) & 0x1FF) << 9) | 0xF5400000, 0x00F80200);
                    EMIT(gdl, 0xF2000000, ((((tile_w - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
                }
                if (g_prim2d_cached_tlut_addr != tex->tlut + spr->tlut_off) {
                    EMIT(gdl, 0xFD100000, tex->tlut + spr->tlut_off);
                    EMIT(gdl, 0xE8000000, 0);
                    EMIT(gdl, 0xF50001F0, 0x07000000);
                    EMIT(gdl, 0xE6000000, 0);
                    EMIT(gdl, 0xF0000000, 0x0703C000);
                    EMIT(gdl, 0xE7000000, 0);
                    g_prim2d_cached_tlut_addr = tex->tlut + spr->tlut_off;
                }
            }

            sx0 = (u32)((f32)x * g_main_screen_scale_x);
            sx1 = (u32)((f32)x1 * g_main_screen_scale_x);
            sy0 = (u32)((f32)y * g_main_screen_scale_y);
            sy1 = (u32)((f32)y1 * g_main_screen_scale_y);

            if (spr->w != 0 && spr->h != 0 && sy0 != sy1) {
                EMIT(gdl, 0xE4000000 | (((sx1 * 4) & 0xFFC) << 12) | ((sy1 * 4) & 0xFFF),
                          (((sx0 * 4) & 0xFFC) << 12) | ((sy0 * 4) & 0xFFF));
                EMIT(gdl, 0xE1000000, (u32)u_rem << 21);
                EMIT(gdl, 0xF1000000,
                     ((u32)(((f64)sx * 1024.0) / (f64)g_main_screen_scale_x) << 16) |
                     ((u32)((f64)((f32)tile_h / (f32)(sy1 - sy0)) * 1024.0) & 0xFFFF));
            }
            v += tile_h;
            y += dst_h;
        }
    }
    return gdl;
}

#define GBI(dl, a, b) { Gfx *_g = (dl)++; _g->w0 = (a); _g->w1 = (b); }
Gfx *prim_draw_poly_ft4_rect(Gfx *dl, Spr44 *arg1) {
    extern u32 g_prim2d_cached_tile_key;
    extern u32 g_prim2d_cached_tlut_addr;

    extern Gfx k_prim2d_dl_setup_full[];
    extern Gfx k_prim2d_dl_setup_fast[];

    Tex44 *tex;
    s16 sx0, sx1, sy0, sy1;
    u16 sw, sh;
    u16 tu, tv, tw, th;
    f32 scale_x;
    u16 slices;
    s32 u_rem;
    s32 load_w;

    if (dl > g_gfx_prim2d_dl_limit) {
        return dl;
    }

    tex = arg1->tex;
    g_prim2d_pipe_synced = 0;
    arg1->f_22 = 0;
    slices = 1;

    if (arg1->x0 > arg1->x1) {
        sx1 = arg1->x0;
        sx0 = arg1->x1;
    } else {
        sx0 = arg1->x0;
        sx1 = arg1->x1;
    }

    if (arg1->y0 > arg1->y1) {
        sy1 = arg1->y0;
        sy0 = arg1->y1;
    } else {
        sy0 = arg1->y0;
        sy1 = arg1->y1;
    }

    if (sx1 < 0 || sy1 < 0 || sx0 >= 320 || sy0 >= 240) {
        return dl;
    }

    sx0 = (s32)(sx0 * g_main_screen_scale_x);
    sx1 = (s32)(sx1 * g_main_screen_scale_x);
    sy0 = (s32)(sy0 * g_main_screen_scale_y);
    sy1 = (s32)(sy1 * g_main_screen_scale_y);
    sw = sx1 - sx0;
    sh = sy1 - sy0;
    tu = arg1->u0;
    tw = arg1->u1 - tu;
    tv = arg1->v0;
    th = arg1->v1 - tv;
    scale_x = (f32)tw / (f32)sw;
    if (sx0 < 0) {
        s16 cut = (s32)(sx0 * scale_x);
        if (-cut >= tw) {
            return dl;
        }
        tu -= cut;
        sx0 = 0;
    }
    if (sy0 < 0) {
        s16 cut = -(s32)(sy0 * scale_x);
        if (cut >= th) {
            return dl;
        }
        tv += cut;
        sy0 = 0;
    }

    u_rem = tu & 0xF;
    load_w = tw;
    load_w = (load_w + u_rem + 0xF) & 0xFFF0;
    tu &= 0xFFF0;
    if (load_w * th > 0x1000) {
        th >>= 1;
        sh >>= 1;
        sy1 = sy0 + sh;
        slices = 2;
    }

    if (g_prim2d_cached_rgba_tag == -1 || g_prim2d_cached_draw_mode != 1) {
        if (g_prim2d_pipe_synced == 0) {
            GBI(dl, 0xE7000000, 0);
            g_prim2d_pipe_synced = 1;
        }
        GBI(dl, 0xDE000000, (u32)k_prim2d_dl_setup_full);
        GBI(dl, 0xD7000002, 0x80008000);
        g_prim2d_cached_draw_mode = 1;
    } else {
        if (g_prim2d_pipe_synced == 0) {
            GBI(dl, 0xE7000000, 0);
            g_prim2d_pipe_synced = 1;
        }
        GBI(dl, 0xDE000000, (u32)k_prim2d_dl_setup_fast);
    }

    if ((u32)g_prim2d_cached_rgba_tag != arg1->u.rgba || (u32)g_prim2d_cached_tex_fmt != tex->f_0.w) {
        u8 mode;
        if (g_prim2d_pipe_synced == 0) {
            GBI(dl, 0xE7000000, 0);
            g_prim2d_pipe_synced = 1;
        }
        mode = arg1->u.c.a;
        switch (mode & 0xF) {
        case PRIM2D_BLEND_OPAQUE:
            if (!((tex->f_0.w != 0 && !(mode & 0x10)) || (mode & 0x20))) {
                GBI(dl, 0xE200001C, 0x005049D8);
                GBI(dl, 0xFCFFFFFF, 0xFFFCF279);
            } else {
                u16 c;
                u32 a;
                u16 *p;
                GBI(dl, 0xE200001C, 0x005048D0);
                p = (u16 *)(tex->f_18 + arg1->f_A);
                c = p[tex->f_0.b.b0];
                a = tex->f_0.b.b1;
                arg1->u.c.r = (c & 0xF800) >> 8;
                arg1->u.c.g = (c & 0x07C0) >> 3;
                arg1->u.c.b = (c & 0x003E) << 2;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | a);
                GBI(dl, 0xFC119623, 0xFF2FFFFF);
            }
            break;
        case PRIM2D_BLEND_SEMI_DARK:
            if (!((tex->f_0.w != 0 && !(mode & 0x10)) || (mode & 0x20))) {
                GBI(dl, 0xE200001C, 0x005049D8);
                GBI(dl, 0xFA000000, 0x3E3E3E5C);
                GBI(dl, 0xFCF197E3, 0x112FFFFF);
            } else {
                GBI(dl, 0xE200001C, 0x005048D0);
                arg1->u.c.b = 0;
                arg1->u.c.g = 0;
                arg1->u.c.r = 0;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | 0x9E);
                GBI(dl, 0xFC119623, 0xFF2FFFFF);
            }
            break;
        case PRIM2D_BLEND_SEMI_ALPHA:
        default:
            GBI(dl, 0xE200001C, 0x005048D0);
            if (!((tex->f_0.w != 0 && !(arg1->u.c.a & 0x10)) || (arg1->u.c.a & 0x20))) {
                GBI(dl, 0xFA000000, 0x80808058);
                GBI(dl, 0xFCFF97FF, 0xFF2CFE7F);
            } else {
                u16 *p = (u16 *)(tex->f_18 + arg1->f_A);
                u16 c = p[tex->f_0.b.b0];
                u32 a = tex->f_0.b.b1;
                arg1->u.c.r = (c & 0xF800) >> 8;
                arg1->u.c.g = (c & 0x07C0) >> 3;
                arg1->u.c.b = (c & 0x003E) << 2;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | a);
                GBI(dl, 0xFC119623, 0xFF2FFFFF);
            }
            break;
        }
        g_prim2d_cached_rgba_tag = arg1->u.rgba;
        g_prim2d_cached_tex_fmt = tex->f_0.w;
    }

    if (!((tex->f_0.w != 0 && !(arg1->u.c.a & 0x10)) || (arg1->u.c.a & 0x20))) {
        u32 pal = tex->f_18 + arg1->f_A;
        if (g_prim2d_cached_tlut_addr != pal) {
            g_prim2d_cached_tlut_addr = pal;
            GBI(dl, 0xFD100000, pal);
            GBI(dl, 0xE8000000, 0);
            GBI(dl, 0xF5000100, 0x07000000);
            GBI(dl, 0xE6000000, 0);
            GBI(dl, 0xF0000000, 0x0703C000);
            GBI(dl, 0xE7000000, 0);
        }
    } else {
        g_prim2d_cached_tlut_addr = (u32)-1;
        GBI(dl, 0xE3001001, 0);
    }

    {
        while (1) {
            u32 img;
            if (slices == 0) {
                break;
            }
            if (dl > g_gfx_prim2d_dl_limit) {
                return dl;
            }
            img = tex->f_14 + (tu >> 1) + (tex->f_4 >> 1) * tv;
            if (tex->f_0.w == 0 && !(arg1->u.c.a & 0x20)) {
                GBI(dl, 0xFD480000 | (((tex->f_4 >> 1) - 1) & 0xFFF), img);
                GBI(dl, 0xF5480000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x07080200);
                GBI(dl, 0xE6000000, 0);
                GBI(dl, 0xF4000000,
                    0x07000000 | ((((load_w - 1) << 1) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
                GBI(dl, 0xE7000000, 0);
                GBI(dl, 0xF5400000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x00080200);
                GBI(dl, 0xF2000000, ((((load_w - 1) << 2) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
            } else {
                GBI(dl, 0xFD880000 | (((tex->f_4 >> 1) - 1) & 0xFFF), img);
                GBI(dl, 0xF5880000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x07080200);
                GBI(dl, 0xE6000000, 0);
                GBI(dl, 0xF4000000,
                    0x07000000 | ((((load_w - 1) << 1) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
                GBI(dl, 0xE7000000, 0);
                GBI(dl, 0xF5800000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x00080200);
                GBI(dl, 0xF2000000, ((((load_w - 1) << 2) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
            }
            g_prim2d_cached_tile_key = img;
            if (sw != 0 && sh != 0) {
                f64 k1024 = 1024.0;
                GBI(dl, 0xEE000000, (arg1->f_1A << 16) | 1);
                GBI(dl, 0xE4000000 | (((sx1 << 2) & 0xFFC) << 12) | ((sy1 << 2) & 0xFFC),
                    (((sx0 << 2) & 0xFFC) << 12) | ((sy0 << 2) & 0xFFC));
                GBI(dl, 0xE1000000, u_rem << 21);
                GBI(dl, 0xF1000000,
                    ((s32)(((f64)tw * k1024) / (f64)sw) << 16) |
                        ((s32)(((f64)th * k1024) / (f64)sh) & 0xFFFF));
            }
            slices--;
            sy0 += sh;
            sy1 += sh;
            tv += th;
        }
    }

    return dl;
}

Gfx *prim_draw_poly_ft4_quad(Gfx *dl, PrimQuadFt4 *arg1, u8 arg2) {
    extern u32 g_prim2d_cached_tile_key;
    extern u32 g_prim2d_cached_tlut_addr;

    extern Gfx k_prim2d_dl_setup_full[];
    extern Gfx k_prim2d_dl_setup_fast[];

    extern u8 k_prim2d_quad_vtx_template[];

    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    s16 u0, v0;
    s16 tw, th;
    s16 dx, dy;
    PrimQuadTex *tex;
    f32 scale_y;
    u16 u_rem;
    u16 load_w;
    s16 strip_h;
    u16 sx0, sx1, sx2, sx3;
    u16 sy0, sy1, sy2, sy3;
    s16 cur_v;
    u16 v_off0, v_off1;

    if (dl > g_gfx_prim2d_dl_limit) {
        return dl;
    }

    g_prim2d_pipe_synced = 0;
    y0 = arg1->y0;
    x0 = arg1->x0;
    x1 = arg1->x1;
    x2 = arg1->x2;
    x3 = arg1->x3;
    y1 = arg1->y1;
    y2 = arg1->y2;
    y3 = arg1->y3;

    if (x0 >= 320 && x1 >= 320 && x2 >= 320 && x3 >= 320) {
        return dl;
    }
    if (y0 >= 240 && y1 >= 240 && y2 >= 240 && y3 >= 240) {
        return dl;
    }
    if (x0 < 0 && x1 < 0 && x2 < 0 && x3 < 0) {
        return dl;
    }
    if (y0 < 0 && y1 < 0 && y2 < 0 && y3 < 0) {
        return dl;
    }

    {
        u8 u3, v3;
        u0 = arg1->u0;
        u3 = arg1->u3;
        v0 = arg1->v0;
        v3 = arg1->v3;
        tex = arg1->tex;
        tw = (u0 < u3) ? (u3 - u0) : (u0 - u3);
        if (tw == 0) {
            return dl;
        }
        th = (v0 < v3) ? (v3 - v0) : (v0 - v3);
        if (th == 0) {
            return dl;
        }
    }

    dx = (x3 > x0) ? (x3 - x0) : (x0 - x3);
    if (dx == 0) {
        x0 = x3 + 1;
    }
    dy = (y3 > y0) ? (y3 - y0) : (y0 - y3);
    if (dy == 0) {
        dy = 1;
        y0 = y3 + 1;
    }

    scale_y = (g_main_screen_scale_y * (f32)dy) / (f32)th;

    if (tex->f_0 == 1) {
        u_rem = u0 & 7;
        u0 &= ~7;
        load_w = (tw + (u_rem + 15)) & ~7;
        if (load_w * th > 0x800) {
            strip_h = 0x800 / load_w;
        } else {
            strip_h = th;
        }
    } else if (tex->f_0 == 0 || (tex->f_0 & 0xFF) == 0xFF) {
        u_rem = u0 & 0xF;
        u0 &= ~0xF;
        load_w = (tw + (u_rem + 15)) & ~0xF;
        if (load_w * th > 0x1000) {
            strip_h = 0x1000 / load_w;
        } else {
            strip_h = th;
        }
    }

    sy0 = (u16)(y0 * g_main_screen_scale_y);
    sy1 = (u16)(y1 * g_main_screen_scale_y);
    sy2 = (u16)(y2 * g_main_screen_scale_y);
    sy3 = (u16)(y3 * g_main_screen_scale_y);
    sx0 = (u16)(x0 * g_main_screen_scale_x);
    sx1 = (u16)(x1 * g_main_screen_scale_x);
    sx2 = (u16)(x2 * g_main_screen_scale_x);
    sx3 = (u16)(x3 * g_main_screen_scale_x);

    cur_v = 0;
    v_off0 = 0;
    v_off1 = strip_h;

    if (g_prim2d_pipe_synced == 0) {
        GBI(dl, 0xE7000000, 0);
        g_prim2d_pipe_synced = 1;
    }

    if (g_prim2d_cached_rgba_tag == -1 || g_prim2d_cached_draw_mode != 1) {
        if (arg2 != 0) {
            GBI(dl, 0xDE000000, (u32)k_prim2d_dl_setup_zbuf_full);
        } else {
            GBI(dl, 0xDE000000, (u32)k_prim2d_dl_setup_full);
        }
        GBI(dl, 0xD7000002, 0x80008000);
        g_prim2d_cached_draw_mode = 1;
    } else {
        if (arg2 != 0) {
            GBI(dl, 0xDE000000, (u32)k_prim2d_dl_setup_zbuf_fast);
        } else {
            GBI(dl, 0xDE000000, (u32)k_prim2d_dl_setup_fast);
        }
    }

    if ((u32)g_prim2d_cached_rgba_tag != arg1->u.rgba || (u32)g_prim2d_cached_tex_fmt != tex->f_0) {
        GBI(dl, 0xE7000000, 0);
        switch (arg1->u.c.a) {
        case PRIM2D_BLEND_OPAQUE:
            if (arg1->f_1A != 0) {
                if (arg2 != 0) {
                    GBI(dl, 0xE200001C, 0x00504A70);
                } else {
                    GBI(dl, 0xE200001C, 0x00504A50);
                }
            } else {
                GBI(dl, 0xE200001C, 0x00504240);
            }
            GBI(dl, 0xFA000000,
                (((arg1->u.c.r * 2 - 1) & 0xFF) << 24) |
                (((arg1->u.c.g * 2 - 1) & 0xFF) << 16) |
                (((arg1->u.c.b * 2 - 1) & 0xFF) << 8));
            GBI(dl, 0xFC11FE23, 0xFFFFF3F9);
            break;
        case PRIM2D_BLEND_SEMI_DARK:
            if (arg1->f_1A != 0) {
                GBI(dl, 0xE200001C, 0x00504A50);
            } else {
                GBI(dl, 0xE200001C, 0x00504240);
            }
            GBI(dl, 0xFA000000, 0xFFFFFF5C);
            GBI(dl, 0xFC6196C3, 0x112FFFFF);
            break;
        case PRIM2D_BLEND_PRIM_ALPHA:
            if (arg1->f_1A != 0) {
                GBI(dl, 0xE200001C, 0x00504A50);
            } else {
                GBI(dl, 0xE200001C, 0x00504240);
            }
            GBI(dl, 0xFA000000, arg1->u.c.b);
            GBI(dl, 0xFCFF97FF, 0xFF2CFE7F);
            break;
        case PRIM2D_BLEND_SEMI_ALPHA:
        default:
            if (arg2 != 0) {
                GBI(dl, 0xE200001C, 0x00504A70);
            } else {
                GBI(dl, 0xE200001C, 0x005048D0);
            }
            if ((tex->f_0 & 0xFF) == 0xFF) {
                u32 p = tex->f_18 + arg1->f_A;
                u16 c = *(u16 *)(((tex->f_0 >> 24) << 1) + p);
                u32 a = (tex->f_0 >> 16) & 0xFF;
                arg1->u.c.r = ((c & 0xF800) >> 8) + 1;
                arg1->u.c.g = ((c & 0x07C0) >> 3) + 1;
                arg1->u.c.b = ((c & 0x003E) << 2) + 1;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | a);
            } else {
                GBI(dl, 0xFA000000,
                    (((arg1->u.c.r * 2 - 1) & 0xFF) << 24) |
                    (((arg1->u.c.g * 2 - 1) & 0xFF) << 16) |
                    (((arg1->u.c.b * 2 - 1) & 0xFF) << 8) | 0x8A);
            }
            GBI(dl, 0xFC119623, 0xFF2FFFFF);
            break;
        }
        g_prim2d_cached_rgba_tag = arg1->u.rgba;
        g_prim2d_cached_tex_fmt = tex->f_0;
    }

    {
        s32 th_i = th;
        while (1) {
            u16 py0, py1, py2, py3;
            u16 u_shift;
            if (cur_v >= th_i) {
                break;
            }
            if (dl > g_gfx_prim2d_dl_limit) {
                return dl;
            }
            if (v_off0 != 0) {
                u16 dy0 = sy0 + (u16)(v_off0 * scale_y);
                py1 = dy0;
                py0 = dy0;
            } else {
                py0 = sy0;
                py1 = sy1;
            }
            if (cur_v + strip_h < th_i) {
                u16 dy1;
                cur_v += strip_h;
                dy1 = sy0 + (u16)(v_off1 * scale_y);
                py3 = dy1;
                py2 = dy1;
            } else {
                strip_h = th - cur_v;
                cur_v += strip_h;
                py2 = sy2;
                py3 = sy3;
            }

            if (tex->f_0 == 1) {
                u32 addr = tex->f_14 + u0 + tex->f_4 * v0;
                u_shift = (u_rem + addr) & 7;
                addr &= ~7;
                if (g_prim2d_cached_tile_key != (addr | ((u32)load_w << 16))) {
                    u32 line = ((((load_w) + 7) >> 3) & 0x1FF) << 9;
                    u32 lrs, lrt, lrt7;
                    GBI(dl, 0xFD480000 | ((tex->f_4 - 1) & 0xFFF), addr);
                    GBI(dl, 0xF5480000 | line, 0x07080200);
                    g_prim2d_cached_tile_key = addr | ((u32)load_w << 16);
                    GBI(dl, 0xE6000000, 0);
                    lrs = (((load_w - 1) << 2) & 0xFFF) << 12;
                    lrt = ((strip_h - 1) << 2) & 0xFFF;
                    lrt7 = lrt | 0x07000000;
                    GBI(dl, 0xF4000000, lrs | lrt7);
                    GBI(dl, 0xE7000000, 0);
                    GBI(dl, 0xF5480000 | line, 0x00080200);
                    GBI(dl, 0xF2000000,
                        ((((load_w - 1) << 2) & 0xFFF) << 12) | lrt);
                }
                if (g_prim2d_cached_tlut_addr != tex->f_18 + arg1->f_A) {
                    GBI(dl, 0xFD100000, tex->f_18 + arg1->f_A);
                    GBI(dl, 0xE8000000, 0);
                    GBI(dl, 0xF5000100, 0x07000000);
                    GBI(dl, 0xE6000000, 0);
                    GBI(dl, 0xF0000000, 0x073FC000);
                    GBI(dl, 0xE7000000, 0);
                    g_prim2d_cached_tlut_addr = tex->f_18 + arg1->f_A;
                }
            } else if (tex->f_0 == 0) {
                u32 addr = tex->f_14 + (u0 >> 1) + (tex->f_4 >> 1) * v0;
                u_shift = u_rem + ((addr & 7) << 1);
                addr &= ~7;
                if (g_prim2d_cached_tile_key != (addr | ((u32)load_w << 16))) {
                    u32 line = (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9);
                    u32 lrs, lrt, lrt7;
                    GBI(dl, 0xFD480000 | (((tex->f_4 >> 1) - 1) & 0xFFF), addr);
                    GBI(dl, 0xF5480000 | line, 0x07080200);
                    g_prim2d_cached_tile_key = addr | ((u32)load_w << 16);
                    GBI(dl, 0xE6000000, 0);
                    lrs = (((load_w - 1) << 1) & 0xFFF) << 12;
                    lrt = ((strip_h - 1) << 2) & 0xFFF;
                    lrt7 = lrt | 0x07000000;
                    GBI(dl, 0xF4000000, lrs | lrt7);
                    GBI(dl, 0xE7000000, 0);
                    GBI(dl, 0xF5400000 | line, 0x00F80200);
                    GBI(dl, 0xF2000000,
                        ((((load_w - 1) << 2) & 0xFFF) << 12) | lrt);
                }
                if (g_prim2d_cached_tlut_addr != tex->f_18 + arg1->f_A) {
                    GBI(dl, 0xFD100000, tex->f_18 + arg1->f_A);
                    GBI(dl, 0xE8000000, 0);
                    GBI(dl, 0xF50001F0, 0x07000000);
                    GBI(dl, 0xE6000000, 0);
                    GBI(dl, 0xF0000000, 0x0703C000);
                    GBI(dl, 0xE7000000, 0);
                    g_prim2d_cached_tlut_addr = tex->f_18 + arg1->f_A;
                }
            } else if ((tex->f_0 & 0xFF) == 0xFF) {
                u32 raw = tex->f_14 + (u0 >> 1) + (tex->f_4 >> 1) * v0;
                u32 addr;
                GBI(dl, 0xE3001001, 0);
                g_prim2d_cached_tlut_addr = (u32)-1;
                u_shift = u_rem + ((raw & 7) << 1);
                addr = raw & ~7;
                if (g_prim2d_cached_tile_key != (addr | ((u32)load_w << 16))) {
                    u32 line = (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9);
                    u32 lrs, lrt, lrt7;
                    g_prim2d_cached_tile_key = addr | ((u32)load_w << 16);
                    GBI(dl, 0xFD880000 | (((tex->f_4 >> 1) - 1) & 0xFFF), addr);
                    lrs = (((load_w - 1) << 1) & 0xFFF) << 12;
                    lrt = ((strip_h - 1) << 2) & 0xFFF;
                    GBI(dl, 0xF5880000 | line, 0x07080200);
                    GBI(dl, 0xE6000000, 0);
                    lrt7 = lrt | 0x07000000;
                    GBI(dl, 0xF4000000, lrs | lrt7);
                    GBI(dl, 0xE7000000, 0);
                    GBI(dl, 0xF5800000 | line, 0x00F80200);
                    GBI(dl, 0xF2000000,
                        ((((load_w - 1) << 2) & 0xFFF) << 12) | lrt);
                }
            }

            GBI(dl, 0x01004008, (u32)k_prim2d_quad_vtx_template);
            py0 <<= 2;
            py1 <<= 2;
            py2 <<= 2;
            py3 <<= 2;
            GBI(dl, 0x02180000, ((u32)sx0 << 18) | py0);
            GBI(dl, 0x02180002, ((u32)sx1 << 18) | py1);
            GBI(dl, 0x02180004, ((u32)sx2 << 18) | py2);
            GBI(dl, 0x02180006, ((u32)sx3 << 18) | py3);
            GBI(dl, 0xEE000000, (arg1->f_1A << 16) | 1);
            GBI(dl, 0x02140000, (u32)u_shift << 22);
            GBI(dl, 0x02140002, (u32)(u_shift + tw) << 22);
            GBI(dl, 0x02140004, ((u32)u_shift << 22) | ((s32)strip_h << 6));
            GBI(dl, 0x02140006, ((u32)(u_shift + tw) << 22) | ((s32)strip_h << 6));
            GBI(dl, 0x07000406, 0x00000602);

            v0 += strip_h;
            v_off0 += strip_h;
            v_off1 += strip_h;
        }
    }

    GBI(dl, 0xE7000000, 0);
    if (arg2 != 0) {
        GBI(dl, 0xE3001201, 0x2000);
        GBI(dl, 0xE3001801, 0xC0);
    }
    return dl;
}

#define PIPE_SYNC(gdl) { if (g_prim2d_pipe_synced == 0) { EMIT(gdl, 0xE7000000, 0); g_prim2d_pipe_synced = 1; } }
Gfx *prim_draw_poly_gt4_quad(Gfx *gdl, Poly46208 *poly) {
    extern u32 g_prim2d_cached_tile_key;
    extern u32 g_prim2d_cached_tlut_addr;

    extern Gfx k_prim2d_dl_setup_full[];

    extern s32 k_prim2d_quad_vtx_template;

    u16 w;
    u16 h;
    u16 tile_h;
    u8 u;
    u16 x0;
    u16 tile_w;
    u16 cur_x;
    u32 w_aligned;
    u16 sx0, sx1, sx2, sx3;
    u16 sy0, sy1, sy2, sy3;
    Tex46208 *tex;

    g_prim2d_pipe_synced = 0;
    cur_x = 0;
    w = poly->u3 - poly->u0;
    if (poly->v3 > poly->v0) {
        h = poly->v3 - poly->v0;
    } else {
        h = poly->v0 - poly->v3;
    }
    tex = poly->tex;
    x0 = poly->x0;
    if (poly->x0 < 0) {
        if (w <= -poly->x0) {
            return gdl;
        }
        w += x0;
        u = poly->u0 - x0;
    } else {
        u = poly->u0;
    }

    if (((w + 7) & 0xFFF8) * h > 0x800) {
        tile_w = (0x800 / h) & 0xFF8;
    } else {
        tile_w = (w + 7) & 0xFFF8;
    }
    tile_h = h;

    sx0 = 0;
    if (poly->x0 > 0) {
        sx0 = poly->x0;
    }
    sx0 = (u32)((f32)sx0 * g_main_screen_scale_x);
    sx1 = 0;
    if (poly->x1 > 0) {
        sx1 = poly->x1;
    }
    sx1 = (u32)((f32)sx1 * g_main_screen_scale_x);
    sx2 = 0;
    if (poly->x2 > 0) {
        sx2 = poly->x2;
    }
    sx2 = (u32)((f32)sx2 * g_main_screen_scale_x);
    sx3 = 0;
    if (poly->x3 > 0) {
        sx3 = poly->x3;
    }
    sx3 = (u32)((f32)sx3 * g_main_screen_scale_x);
    sy0 = poly->y0;
    sy0 = (u32)((f32)sy0 * g_main_screen_scale_y);
    sy1 = poly->y1;
    sy1 = (u32)((f32)sy1 * g_main_screen_scale_y);
    sy2 = poly->y2;
    sy2 = (u32)((f32)sy2 * g_main_screen_scale_y);
    sy3 = poly->y3;
    sy3 = (u32)((f32)sy3 * g_main_screen_scale_y);

    if (sx0 == sx1 || sx0 == sx3 || sx2 == sx1 || sx2 == sx3) {
        return gdl;
    }

    if (cur_x + tile_w >= w) {
        tile_w = w - cur_x;
    }
    w_aligned = (u16)(tile_w + 3) & 0xFFFC;

    if (g_prim2d_cached_rgba_tag == -1 || g_prim2d_cached_draw_mode != 1) {
        PIPE_SYNC(gdl);
        EMIT(gdl, 0xDE000000, (u32)k_prim2d_dl_setup_full);
        EMIT(gdl, 0xD7000002, 0x80008000);
        g_prim2d_cached_draw_mode = 1;
        EMIT(gdl, 0xD9FFFFFE, 0);
    }

    if (poly->tag.word != g_prim2d_cached_rgba_tag) {
        PIPE_SYNC(gdl);
        switch (poly->tag.c.mode) {
            case PRIM2D_BLEND_OPAQUE:
                EMIT(gdl, 0xE200001C, 0x00504240);
                EMIT(gdl, 0xFA000000,
                     (((poly->tag.c.r * 2 - 1) & 0xFF) << 24) |
                     (((poly->tag.c.g * 2 - 1) & 0xFF) << 16) |
                     (((poly->tag.c.b * 2 - 1) & 0xFF) << 8));
                EMIT(gdl, 0xFCFFFFFF, 0xFFFCF279);
                break;
            case PRIM2D_BLEND_SEMI_DARK:
                EMIT(gdl, 0xE200001C, 0x00504240);
                EMIT(gdl, 0xFA000000, 0x3E3E3E5C);
                EMIT(gdl, 0xFCF197E3, 0x112FFFFF);
                break;
            case PRIM2D_BLEND_SEMI_ALPHA:
            default:
                EMIT(gdl, 0xE200001C, 0x00504240);
                EMIT(gdl, 0xFA000000, poly->tag.c.r | 0xBCBCBC00);
                EMIT(gdl, 0xFCFF97FF, 0xFF2CFE7F);
                break;
        }
        g_prim2d_cached_rgba_tag = poly->tag.word;
    }

    if (tex->fmt == 1) {
        u8 *addr = tex->img + (u & ~7) + tex->pitch * poly->v0;
        u32 tw = (w_aligned + (u & 7) + 3) & 0xFFFC;
        if (g_prim2d_cached_tile_key != ((u32)addr | (tw << 16))) {
            PIPE_SYNC(gdl);
            g_prim2d_cached_tile_key = (u32)addr | (tw << 16);
            EMIT(gdl, 0xFD480000 | ((tex->pitch - 1) & 0xFFF), (u32)addr);
            EMIT(gdl, ((((s32)(tw + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x07080200);
            EMIT(gdl, 0xE6000000, 0);
            EMIT(gdl, 0xF4000000, 0x07000000 | ((((tw - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
            EMIT(gdl, 0xE7000000, 0);
            EMIT(gdl, ((((s32)(tw + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x00080200);
            EMIT(gdl, 0xF2000000, ((((tw - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
        }
        if ((((u32)addr) << 1) & 1U) { g_prim2d_pipe_synced = (u16)(u32)addr; g_prim2d_cached_rgba_tag = (s32)addr; g_prim2d_cached_draw_mode = (s32)addr; }
        if (g_prim2d_cached_tlut_addr != tex->tlut + poly->tlut_off) {
            PIPE_SYNC(gdl);
            EMIT(gdl, 0xFD100000, tex->tlut + poly->tlut_off);
            EMIT(gdl, 0xE8000000, 0);
            EMIT(gdl, 0xF5000100, 0x07000000);
            EMIT(gdl, 0xE6000000, 0);
            EMIT(gdl, 0xF0000000, 0x073FC000);
            EMIT(gdl, 0xE7000000, 0);
            g_prim2d_cached_tlut_addr = tex->tlut + poly->tlut_off;
        }
    } else if (tex->fmt == 0) {
        u8 *addr = tex->img + ((u32)(u & ~0xF) >> 1) + (tex->pitch >> 1) * poly->v0;
        u32 tw = (w_aligned + (u & 0xF) + 3) & 0xFFFC;
        if (g_prim2d_cached_tile_key != ((u32)addr | (tw << 16))) {
            PIPE_SYNC(gdl);
            g_prim2d_cached_tile_key = (u32)addr | (tw << 16);
            EMIT(gdl, 0xFD480000 | (((tex->pitch >> 1) - 1) & 0xFFF), (u32)addr);
            EMIT(gdl, ((((s32)((tw >> 1) + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x07080200);
            EMIT(gdl, 0xE6000000, 0);
            EMIT(gdl, 0xF4000000, 0x07000000 | ((((tw - 1) * 2) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
            EMIT(gdl, 0xE7000000, 0);
            EMIT(gdl, ((((s32)((tw >> 1) + 7) >> 3) & 0x1FF) << 9) | 0xF5400000, 0x00F80200);
            EMIT(gdl, 0xF2000000, ((((tw - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
        }
        if ((((u32)addr) << 1) & 1U) { g_prim2d_pipe_synced = (u16)(u32)addr; g_prim2d_cached_rgba_tag = (s32)addr; g_prim2d_cached_draw_mode = (s32)addr; }
        if (g_prim2d_cached_tlut_addr != tex->tlut + poly->tlut_off) {
            PIPE_SYNC(gdl);
            EMIT(gdl, 0xFD100000, tex->tlut + poly->tlut_off);
            EMIT(gdl, 0xE8000000, 0);
            EMIT(gdl, 0xF50001F0, 0x07000000);
            EMIT(gdl, 0xE6000000, 0);
            EMIT(gdl, 0xF0000000, 0x0703C000);
            EMIT(gdl, 0xE7000000, 0);
            g_prim2d_cached_tlut_addr = tex->tlut + poly->tlut_off;
        }
    }

    EMIT(gdl, 0x01004008, (u32)&k_prim2d_quad_vtx_template);
    EMIT(gdl, 0x02180000, ((u32)sx0 << 18) | ((u32)sy0 << 2));
    EMIT(gdl, 0x02180002, ((u32)sx1 << 18) | ((u32)sy1 << 2));
    EMIT(gdl, 0x02180004, ((u32)sx2 << 18) | ((u32)sy2 << 2));
    EMIT(gdl, 0x02180006, ((u32)sx3 << 18) | ((u32)sy3 << 2));
    EMIT(gdl, 0x02140000, 0);
    EMIT(gdl, 0x02140002, (u32)(poly->u3 - poly->u0) << 22);
    EMIT(gdl, 0x02140004, (u32)(poly->v3 - poly->v0) << 6);
    EMIT(gdl, 0x02140006, ((u32)(poly->u3 - poly->u0) << 22) | ((u32)(poly->v3 - poly->v0) << 6));
    EMIT(gdl, 0x07000406, 0x00000602);
    EMIT(gdl, 0xE7000000, 0);
    return gdl;
}

Gfx *prim_begin_2d_dl(Gfx *gdl) {
    extern s32 k_prim2d_dl_setup_full;
    extern s32 k_prim2d_dl_setup_fast;

    guMtxIdent(&g_prim2d_ident_mtx);
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&k_prim2d_dl_setup_full;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE200001C;
        _g->w1 = 0x005049D8;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFA000000;
        _g->w1 = 0xFFFFFF00;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFC11FE23;
        _g->w1 = 0xFFFFF3F9;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&k_prim2d_dl_setup_fast;
    }
    g_prim2d_cur_z_depth = 100;
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xD9C0F9FA;
        _g->w1 = 0;
    }
    return gdl;
}

Gfx *prim_draw_tile(Gfx *gdl, Rect46f98 *arg1) {
    extern Gfx k_prim2d_dl_setup_full[];

    extern Gfx k_prim2d_dl_setup_fast[];

    s16 x0;
    u16 x1;
    u16 y0;
    u16 y1;
    u16 w;

    x0 = arg1->x;
    y0 = arg1->y;
    w = arg1->w;
    if (x0 < 0) {
        if (-x0 >= w) {
            return gdl;
        }
        x0 = 0;
    }
    x1 = arg1->x + arg1->w;
    y1 = arg1->y + arg1->h;
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    if (g_prim2d_cached_rgba_tag == -1 || g_prim2d_cached_draw_mode != 0) {
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xDE000000;
            _g->w1 = (u32)k_prim2d_dl_setup_full;
        }
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xD7000000;
            _g->w1 = 0x80008000;
        }
        g_prim2d_cached_draw_mode = 0;
    } else {
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xDE000000;
            _g->w1 = (u32)k_prim2d_dl_setup_fast;
        }
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE200001C;
        _g->w1 = 0x00504240;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFA000000;
        _g->w1 = (arg1->r << 24) | (arg1->g << 16) | (arg1->b << 8) | arg1->a;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFCFFFFFF;
        _g->w1 = 0xFFFDF6FB;
    }
    x0 = (u32)((f32)(u16)x0 * g_main_screen_scale_x);
    x1 = (u32)((f32)x1 * g_main_screen_scale_x);
    y0 = (u32)((f32)y0 * g_main_screen_scale_y);
    y1 = (u32)((f32)y1 * g_main_screen_scale_y);
    if (arg1->w != 0 && arg1->h != 0) {
        Gfx *_g = gdl++;
        _g->w0 = 0xF6000000 | ((x1 & 0x3FF) << 14) | ((y1 & 0x3FF) << 2);
        _g->w1 = ((x0 & 0x3FF) << 14) | ((y0 & 0x3FF) << 2);
    }
    return gdl;
}

Gfx *prim_draw_line_f2(Gfx *dl, Rect47 *arg1) {
    extern s32 k_prim2d_quad_vtx_template;

    extern s32 k_prim2d_dl_setup_fast;

    u16 x0 = (u32)(arg1->x0 * g_main_screen_scale_x) + 1;
    u16 y0 = (u32)(arg1->y0 * g_main_screen_scale_y);
    u16 x1 = (u32)(arg1->x1 * g_main_screen_scale_x) + 1;
    u16 y1 = (u32)(arg1->y1 * g_main_screen_scale_y) + 1;
    u16 x2 = (u32)(arg1->x0 * g_main_screen_scale_x);
    u16 y2 = (u32)(arg1->y0 * g_main_screen_scale_y) + 1;
    u16 x3 = (u32)(arg1->x1 * g_main_screen_scale_x);
    u16 y3 = (u32)(arg1->y1 * g_main_screen_scale_y);

    GBI(dl, 0xE7000000, 0);

    if (g_prim2d_cached_draw_mode != 0) {
        GBI(dl, 0xD9C0F9FB, 0);
        GBI(dl, 0xD7000000, 0x80008000);
        g_prim2d_cached_draw_mode = 0;
    }

    GBI(dl, 0xDE000000, (u32)&k_prim2d_dl_setup_fast);

    if (arg1->u.rgba != (u32)g_prim2d_cached_rgba_tag) {
        switch (arg1->u.c.a) {
        case PRIM2D_BLEND_OPAQUE:
            GBI(dl, 0xE200001C, 0x00504240);
            GBI(dl, 0xFA000000,
                (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | 0xFF);
            GBI(dl, 0xFCFFFFFF, 0xFFFDF6FB);
            break;
        case PRIM2D_BLEND_PRIM_ALPHA: {
            s32 sum;
            s16 alpha;
            s32 a2;
            GBI(dl, 0xE200001C, 0x00504240);
            sum = arg1->u.c.b + (arg1->u.c.r + arg1->u.c.g);
            if ((u32)sum < 0x1FFU) {
                alpha = (u32)sum >> 1;
            } else {
                alpha = 0x1FF;
            }
            {
                Gfx *_g = dl++;
                u32 rgb;
                _g->w0 = 0xFA000000;
                rgb = (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8);
                if (((u32)arg1 << 2) & 1U) rgb = 2;
                a2 = alpha;
                if (((u32)arg1 << 1) & 1U) a2 = 1;
                if ((u32)a2 >= 0x30U) {
                    rgb |= (u8)a2;
                }
                _g->w1 = rgb;
            }
            GBI(dl, 0xFCFFFFFF, 0xFFFDF6FB);
            break;
        }
        }
        g_prim2d_cached_rgba_tag = arg1->u.rgba;
    }

    GBI(dl, 0x01004008, (u32)&k_prim2d_quad_vtx_template);
    GBI(dl, 0x02180000, (x0 << 18) | (y0 << 2));
    GBI(dl, 0x02180002, (x1 << 18) | (y1 << 2));
    GBI(dl, 0x02180004, (x2 << 18) | (y2 << 2));
    GBI(dl, 0x02180006, (x3 << 18) | (y3 << 2));
    GBI(dl, 0x06000204, 0x00040600);

    return dl;
}

void prim_set_ft4_uv_wh(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4) {
    s32 t1 = arg1 + arg3;
    s32 t2 = arg2 + arg4;
    arg0[0x10] = arg1;
    arg0[0x08] = arg1;
    arg0[0x20] = t1;
    arg0[0x18] = t1;
    arg0[0x19] = arg2;
    arg0[0x09] = arg2;
    arg0[0x21] = t2;
    arg0[0x11] = t2;
}

void prim_set_sprt_uv_wh(void *arg0, s8 arg1, s8 arg2, s16 arg3, s32 arg4) {
    (*(s8 *)((s8 *)(arg0) + (8))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (9))) = arg2;
    (*(s16 *)((s8 *)(arg0) + (0x10))) = arg3;
    (*(s16 *)((s8 *)(arg0) + (0x12))) = (s16) arg4;
}

void prim_set_rgb0_ft4(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    (*(s8 *)(arg0)) = arg1;
    (*(s8 *)((s8 *)(arg0) + (1))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (2))) = arg3;
}

void prim_set_rgb0_gt4(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    (*(s8 *)(arg0)) = arg1;
    (*(s8 *)((s8 *)(arg0) + (1))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (2))) = arg3;
}

void prim_set_rgb0_sprt(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    (*(s8 *)(arg0)) = arg1;
    (*(s8 *)((s8 *)(arg0) + (1))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (2))) = arg3;
}

void prim_set_rgb0_tile(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    (*(s8 *)((s8 *)(arg0) + (4))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (5))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (6))) = arg3;
}

void prim_set_uv0(void *arg0, s8 arg1, s8 arg2) {
    (*(s8 *)((s8 *)(arg0) + (8))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (9))) = arg2;
}

void prim_set_xy0(void *arg0, s16 arg1, s16 arg2) {
    (*(s16 *)((s8 *)(arg0) + (4))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (6))) = arg2;
}

void prim_set_tile_xy_wh(void *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    (*(s16 *)((s8 *)(arg0) + (4))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (6))) = arg2;
    (*(s16 *)((s8 *)(arg0) + (8))) = arg3;
    (*(s16 *)((s8 *)(arg0) + (0xA))) = (s16) arg4;
}

void prim_set_xy4(void *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    (*(s16 *)((s8 *)(arg0) + (4))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (6))) = arg2;
    (*(s16 *)((s8 *)(arg0) + (0xC))) = arg3;
    (*(s16 *)((s8 *)(arg0) + (0xE))) = (s16) arg4;
    (*(s16 *)((s8 *)(arg0) + (0x14))) = (s16) arg5;
    (*(s16 *)((s8 *)(arg0) + (0x16))) = (s16) arg6;
    (*(s16 *)((s8 *)(arg0) + (0x1C))) = (s16) arg7;
    (*(s16 *)((s8 *)(arg0) + (0x1E))) = (s16) arg8;
}

void prim_set_uv4_gt4(void *arg0, s8 arg1, s8 arg2, s8 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7, u16 arg8) {
    (*(s8 *)((s8 *)(arg0) + (8))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (9))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (0x14))) = arg3;
    (*(s8 *)((s8 *)(arg0) + (0x15))) = (s8) arg4;
    (*(s8 *)((s8 *)(arg0) + (0x20))) = (s8) arg5;
    (*(s8 *)((s8 *)(arg0) + (0x21))) = (s8) arg6;
    (*(s8 *)((s8 *)(arg0) + (0x2C))) = (s8) arg7;
    (*(s8 *)((s8 *)(arg0) + (0x2D))) = (s8) arg8;
}

void prim_set_uv4_ft4(void *arg0, s8 arg1, s8 arg2, s8 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7, u16 arg8) {
    (*(s8 *)((s8 *)(arg0) + (8))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (9))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (0x10))) = arg3;
    (*(s8 *)((s8 *)(arg0) + (0x11))) = (s8) arg4;
    (*(s8 *)((s8 *)(arg0) + (0x18))) = (s8) arg5;
    (*(s8 *)((s8 *)(arg0) + (0x19))) = (s8) arg6;
    (*(s8 *)((s8 *)(arg0) + (0x20))) = (s8) arg7;
    (*(s8 *)((s8 *)(arg0) + (0x21))) = (s8) arg8;
}

void prim_set_uv4_packed(void *arg0, s8 arg1, s8 arg2, s8 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7, u16 arg8) {
    (*(s8 *)((s8 *)(arg0) + (0x48))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (0x49))) = arg2;
    (*(s8 *)((s8 *)(arg0) + (0x4A))) = arg3;
    (*(s8 *)((s8 *)(arg0) + (0x4B))) = (s8) arg4;
    (*(s8 *)((s8 *)(arg0) + (0x4C))) = (s8) arg5;
    (*(s8 *)((s8 *)(arg0) + (0x4D))) = (s8) arg6;
    (*(s8 *)((s8 *)(arg0) + (0x4E))) = (s8) arg7;
    (*(s8 *)((s8 *)(arg0) + (0x4F))) = (s8) arg8;
}

void prim_set_sprt_wh(void *arg0, s16 arg1, s16 arg2) {
    (*(s16 *)((s8 *)(arg0) + (0x10))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (0x12))) = arg2;
}

u32 prim_load_rom_tex(PrimRomTexHdr *arg0, PrimRomTexHdr *arg1, u16 arg2) {
    u32 pix_sz;
    u32 pal_sz;
    u8 *src;
    u8 *src2;
    u8 *dst;
    s32 n1, n2;

    rom_archive_load_entry(arg2, arg0, 0, &k_tag_tim);
    *arg1 = *arg0;
    pix_sz = arg1->pitch * arg1->height;
    src = (u8 *)arg0 + 0x14;
    if (arg1->fmt == 0 || (arg1->fmt & 0xFF) == 0xFF) {
        do { do { do { do { do { do { pix_sz >>= 1; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    }
    { u32 _p = (u32)arg0; if ((_p << 1) & 1U) { do { do { do { do { do { do { do { do { do { do { do { do { do { do { arg1->img_addr = _p + (u32)src; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } }
    dst = (u8 *)(((u32)src + 7) & ~7);
    arg1->img_addr = (u32)dst;
    pal_sz = arg1->pal_w * arg1->pal_h * 2;
    if (src != dst) {
        n1 = pix_sz + pal_sz;
        if (n1 == 0) goto L1_done;
    L1:
        n1--;
        dst[n1] = src[n1];
        if (n1 != 0) goto L1;
    }
L1_done:
    src2 = (u8 *)(arg1->img_addr + pix_sz);
    dst = (u8 *)(((u32)src2 + 7) & ~7);
    arg1->tlut_addr = (u32)dst;
    if (src2 != dst) {
        n2 = pal_sz;
        while (n2 != 0) {
            n2--;
            dst[n2] = src2[n2];
        }
    }
    
    return arg1->tlut_addr + pal_sz;
}

void prim_set_semi_trans_ft4(void *arg0, u16 arg1) {
    if (arg1) {
        (*(s8 *)((s8 *)(arg0) + (3))) = 2;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (3))) = 0;
}

void prim_set_semi_trans_tile(void *arg0, u16 arg1) {
    if (arg1) {
        (*(s8 *)((s8 *)(arg0) + (7))) = 2;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (7))) = 0;
}

void prim_set_semi_trans_sprt(void *arg0, u16 arg1) {
    if (arg1) {
        (*(s8 *)((s8 *)(arg0) + (3))) = 2;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (3))) = 0;
}

void prim_set_semi_trans_line(void *arg0, u16 arg1) {
    if (arg1) {
        (*(s8 *)((s8 *)(arg0) + (3))) = 2;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (3))) = 0;
}

void prim_load_image_rect(void *arg0, void *arg1, u16 *arg2) {
    s32 var_t0;
    s32 var_v1;
    u16 *var_a2;
    u16 *var_a3;
    u16 temp_v0;

    var_a2 = arg2;
    var_t0 = 0;
    var_a3 = (u16 *)((*(s32 *)((s8 *)(arg0) + (0x14))) + ((*(s32 *)((s8 *)(arg0) + (4))) * (*(s16 *)((s8 *)(arg1) + (2)))) + (*(s16 *)(arg1)));
    if ((*(s16 *)((s8 *)(arg1) + (6))) > 0) {
        do {
            var_v1 = 0;
            if ((*(s16 *)((s8 *)(arg1) + (4))) > 0) {
                do {
                    temp_v0 = *var_a2;
                    var_a2 += 1;
                    var_v1 += 2;
                    *var_a3 = temp_v0;
                    var_a3 += 1;
                } while (var_v1 < (*(s16 *)((s8 *)(arg1) + (4))));
            }
            var_t0 += 1;
            var_a3 = (u16 *)((unsigned char *)var_a3 + ((*(s32 *)((s8 *)(arg0) + (4))) - (*(s16 *)((s8 *)(arg1) + (4)))));
        } while (var_t0 < (*(s16 *)((s8 *)(arg1) + (6))));
    }
}

void prim_load_clut_rect_swap(PrimClutDst *arg0, PrimClutRect *arg1, s16 *arg2) {
    s16 *dst;
    s32 y;
    s32 x;
    dst = (s16 *)(arg0->tlut_ptr + arg0->pitch * arg1->y * 2 + arg1->x);
    for (y = 0; y < arg1->h; y++) {
        for (x = 0; x < arg1->w; x += 2) {
            *dst++ = camutil_bswap16(*arg2++);
        }
        dst = (s16 *)((u8 *)dst + (arg0->pitch - arg1->w));
    }
}

void prim_move_image_rect(void *arg0, void *arg1, u16 arg2, u16 arg3) {
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_t0;
    s32 var_v1;
    u16 *var_a2;
    u16 *var_a3;
    u16 temp_v0_2;

    temp_v1 = (*(s32 *)((s8 *)(arg0) + (4)));
    var_t0 = 0;
    temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x14)));
    var_a3 = temp_v0 + (temp_v1 * arg3) + arg2;
    var_a2 = temp_v0 + (temp_v1 * (*(s16 *)((s8 *)(arg1) + (2)))) + (*(s16 *)(arg1));
    if ((*(s16 *)((s8 *)(arg1) + (6))) > 0) {
        do {
            var_v1 = 0;
            if ((*(s16 *)((s8 *)(arg1) + (4))) > 0) {
                do {
                    temp_v0_2 = *var_a2;
                    var_a2 += 1;
                    var_v1 += 2;
                    *var_a3 = temp_v0_2;
                    var_a3 += 1;
                } while (var_v1 < (*(s16 *)((s8 *)(arg1) + (4))));
            }
            var_t0 += 1;
            temp_v1_2 = (*(s32 *)((s8 *)(arg0) + (4))) - (*(s16 *)((s8 *)(arg1) + (4)));
            var_a3 = (u16 *)((unsigned char *)var_a3 + temp_v1_2);
            var_a2 = (u16 *)((unsigned char *)var_a2 + temp_v1_2);
        } while (var_t0 < (*(s16 *)((s8 *)(arg1) + (6))));
    }
}
