/* engine/gfx_prim2d.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

/* 2D primitive projection, buffer, and stride constants */
#define PRIM2D_SCREEN_HALF_W            (RE2_SCREEN_WIDTH / 2)
#define PRIM2D_SCREEN_HALF_H            (RE2_SCREEN_HEIGHT / 2)
#define PRIM2D_GTE_NEAR_CLIP_Z          (-250.0f)
#define PRIM2D_GTE_ZBUF_HALF_SCALE      16352.0f
#define PRIM2D_SXY_X_SHIFT              16
#define PRIM2D_SPRT_STRIDE              0x14
#define PRIM2D_SPRT8_STRIDE             0x10
#define PRIM2D_DEFAULT_Z_DEPTH          100

/* Texture format & mode flags */
#define PRIM2D_TEX_FMT_CI4              0
#define PRIM2D_TEX_FMT_CI8              1
#define PRIM2D_TEX_FMT_IA4              0xFF
#define PRIM2D_MODE_FLAG_NO_PAL_COLOR   0x10
#define PRIM2D_MODE_FLAG_FORCE_IA       0x20

/* TMEM half-capacity pixel counts (upper 2KB reserved for TLUT) */
#define PRIM2D_TMEM_CI8_PIXELS          0x800
#define PRIM2D_TMEM_CI4_PIXELS          0x1000

/* Alignment and coordinate masks */
#define PRIM2D_ALIGN_16_MASK            0xFFF0
#define PRIM2D_ALIGN_8_MASK             0xFFF8
#define PRIM2D_TILE_W_ALIGN8_MASK       0xFF8
#define PRIM2D_ALIGN_4_MASK             0xFFFC
#define RDP_COORD_12BIT_MASK            0xFFF
#define RDP_TILE_LINE_MASK              0x1FF
#define RDP_TEXRECT_COORD_MASK          0xFFC
#define RDP_FILLRECT_COORD_MASK         0x3FF
#define RDP_TEXRECT_DSDX_UNIT           1024.0

/* RGBA5551 palette color channel extraction masks */
#define RGBA5551_R_MASK                 0xF800
#define RGBA5551_G_MASK                 0x07C0
#define RGBA5551_B_MASK                 0x003E

/* Line primitive alpha clamping constants */
#define PRIM2D_LINE_ALPHA_SUM_MAX       0x1FF
#define PRIM2D_LINE_ALPHA_SUM_MAX_U     0x1FFU
#define PRIM2D_LINE_ALPHA_MIN_U         0x30U

/* FT4 raw byte offsets for UV writes */
#define FT4_OFF_U0                      0x08
#define FT4_OFF_V0                      0x09
#define FT4_OFF_U1                      0x10
#define FT4_OFF_V1                      0x11
#define FT4_OFF_U2                      0x18
#define FT4_OFF_V2                      0x19
#define FT4_OFF_U3                      0x20
#define FT4_OFF_V3                      0x21

/* N64 F3DEX2 / RDP GBI command opcodes */
#define RDP_CMD_PIPE_SYNC               0xE7000000
#define RDP_CMD_LOAD_SYNC               0xE6000000
#define RDP_CMD_TILE_SYNC               0xE8000000
#define GBI_CMD_DL                      0xDE000000
#define GBI_CMD_TEXTURE_ON              0xD7000002
#define GBI_CMD_TEXTURE_OFF             0xD7000000
#define GBI_TEX_SCALE_HALF              0x80008000
#define GBI_CMD_CLEAR_ZBUFFER           0xD9FFFFFE
#define GBI_CMD_GEOM_2D_INIT            0xD9C0F9FA
#define GBI_CMD_GEOM_2D_LINE            0xD9C0F9FB
#define RDP_CMD_SET_OTHERMODE_L         0xE200001C
#define RDP_CMD_SET_TEXTLUT_NONE        0xE3001001
#define RDP_CMD_SET_TEXTFILT            0xE3001201
#define RDP_TEXTFILT_BILERP             0x2000
#define RDP_CMD_SET_RGBDITHER           0xE3001801
#define RDP_RGBDITHER_DISABLE           0xC0
#define RDP_CMD_SET_PRIM_COLOR          0xFA000000
#define RDP_CMD_SET_PRIM_DEPTH          0xEE000000
#define RDP_CMD_SET_TIMG_CI8            0xFD480000
#define RDP_CMD_SET_TIMG_IA8            0xFD880000
#define RDP_CMD_SET_TIMG_RGBA16         0xFD100000
#define RDP_CMD_SET_TILE_CI8            0xF5480000
#define RDP_CMD_SET_TILE_CI4            0xF5400000
#define RDP_CMD_SET_TILE_IA8            0xF5880000
#define RDP_CMD_SET_TILE_IA4            0xF5800000
#define RDP_CMD_SET_TILE_TLUT_256       0xF5000100
#define RDP_CMD_SET_TILE_TLUT_16        0xF50001F0
#define RDP_CMD_LOAD_TILE               0xF4000000
#define RDP_CMD_SET_TILE_SIZE           0xF2000000
#define RDP_CMD_LOAD_TLUT               0xF0000000
#define RDP_CMD_TEX_RECT                0xE4000000
#define RDP_CMD_RDPHALF_1               0xE1000000
#define RDP_CMD_RDPHALF_2               0xF1000000
#define RDP_CMD_FILL_RECT               0xF6000000
#define GBI_CMD_VTX_QUAD                0x01004008
#define GBI_CMD_MODVTX_XY_V0            0x02180000
#define GBI_CMD_MODVTX_XY_V1            0x02180002
#define GBI_CMD_MODVTX_XY_V2            0x02180004
#define GBI_CMD_MODVTX_XY_V3            0x02180006
#define GBI_CMD_MODVTX_ST_V0            0x02140000
#define GBI_CMD_MODVTX_ST_V1            0x02140002
#define GBI_CMD_MODVTX_ST_V2            0x02140004
#define GBI_CMD_MODVTX_ST_V3            0x02140006
#define GBI_CMD_QUAD_2TRI_HI            0x07000406
#define GBI_CMD_QUAD_2TRI_LO            0x00000602
#define GBI_CMD_TRI2_LINE_HI            0x06000204
#define GBI_CMD_TRI2_LINE_LO            0x00040600

/* RDP tile descriptor words and TLUT load counts */
#define RDP_TILE_LOAD_CLAMP_T7          0x07080200
#define RDP_TILE_RENDER_CLAMP_T0        0x00080200
#define RDP_TILE_RENDER_CLAMP_CI4_P15   0x00F80200
#define RDP_TILE_DESC_LOADTILE          0x07000000
#define RDP_LOAD_TLUT_256_T7            0x073FC000
#define RDP_LOAD_TLUT_16_T7             0x0703C000

/* RDP render mode presets (G_SETOTHERMODE_L w1) */
#define RDP_RM_SOLID_CLAMP              0x0F0A4000
#define RDP_RM_XLU_TEX_EDGE             0x005041C8
#define RDP_RM_XLU_SURF                 0x00504240
#define RDP_RM_AA_XLU_TEX_EDGE          0x005049D8
#define RDP_RM_XLU_Z_CMP                0x005048D0
#define RDP_RM_XLU_Z_CMP_UPD            0x00504A70
#define RDP_RM_XLU_SURF_DECAL           0x00504A50

/* RDP color combiner presets (G_SETCOMBINE w0/w1) */
#define RDP_CC_MODULATE_PRIM_HI         0xFC11FE23
#define RDP_CC_MODULATE_PRIM_LO         0xFFFFF3F9
#define RDP_CC_SEMI_DARK_HI             0xFCF197E3
#define RDP_CC_SEMI_DARK_LO             0x112FFFFF
#define RDP_CC_SEMI_ALPHA_HI            0xFCFF97FF
#define RDP_CC_SEMI_ALPHA_LO            0xFF2CFE7F
#define RDP_CC_DECAL_TEX_HI             0xFCFFFFFF
#define RDP_CC_DECAL_TEX_LO             0xFFFCF279
#define RDP_CC_MODULATE_IA_PRIM_HI      0xFC119623
#define RDP_CC_MODULATE_IA_PRIM_LO      0xFF2FFFFF
#define RDP_CC_QUAD_SEMI_DARK_HI        0xFC6196C3
#define RDP_CC_QUAD_SEMI_DARK_LO        0x112FFFFF
#define RDP_CC_PRIMITIVE_SOLID_HI       0xFCFFFFFF
#define RDP_CC_PRIMITIVE_SOLID_LO       0xFFFDF6FB

/* Primitive color RGBA presets */
#define PRIM2D_PRIM_COLOR_SEMI_DARK     0x3E3E3E5C
#define PRIM2D_PRIM_RGB_SEMI_ALPHA      0xBCBCBC00
#define PRIM2D_PRIM_COLOR_SEMI_ALPHA_MX 0xBCBCBCFF
#define PRIM2D_PRIM_COLOR_FT4_SEMI      0x80808058
#define PRIM2D_PRIM_COLOR_QUAD_DARK     0xFFFFFF5C
#define PRIM2D_PRIM_COLOR_WHITE_TRANSP  0xFFFFFF00
#define PRIM2D_ALPHA_DARK_IA            0x9E
#define PRIM2D_ALPHA_QUAD_SEMI          0x8A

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
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 m[3][3];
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
    F5_PTR_CELL(PrimSortTex) tex;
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
    F5_PTR_CELL(Tex43988) tex;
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
    F5_PTR_CELL(Tex44) tex;       /* 0x24 */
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
    F5_PTR_CELL(PrimQuadTex) tex; /* 0x24 */
} PrimQuadFt4;
typedef struct {
    s32 fmt;
    u32 pitch;
    u8 pad8[0xC];
    F5_PTR_CELL(u8) img;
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
    u8 u1;
    u8 v1;
    u8 pad16[6];
    s16 x2;
    u16 y2;
    u8 u2;
    u8 v2;
    u8 pad22[6];
    s16 x3;
    u16 y3;
    u8 u3;
    u8 v3;
    u16 pad2E;
    F5_PTR_CELL(Tex46208) tex;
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
    F5_PTR_CELL(u8) tlut_ptr;
} PrimClutDst;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} PrimClutRect;
typedef struct {
    u32 tag;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} PrimTileRect;
typedef struct {
    u8 pad_00[0x48];
    s8 u0;
    s8 v0;
    s8 u1;
    s8 v1;
    s8 u2;
    s8 v2;
    s8 u3;
    s8 v3;
} PrimPackedUv4;
typedef struct {
    u8 pad_00[4];
    s32 pitch;
    u8 pad_08[0xC];
    s32 img_addr;
} PrimImageBuf;

extern SVECTOR g_gte_input_vec;
extern MATRIX g_gte_rot_matrix;
extern SVECTOR g_gte_sxy0;
extern SVECTOR g_gte_sxy1;
extern SVECTOR g_gte_sxy2;
extern s32 g_gte_trans_vec;
extern s16 g_gte_screen_z;
extern u16 g_gfx_cam_proj_h_x;
extern u16 g_gfx_cam_proj_h_y;
extern f32 g_gfx_cam_z_proj_a;
extern f32 g_gfx_cam_z_proj_b;
extern GfxCameraPosState g_gfx_camera_state;
extern s32 g_prim2d_cached_rgba_tag;
extern s32 g_prim2d_cached_draw_mode;
extern u32 g_prim2d_cached_tile_key;
extern u32 g_prim2d_cached_tlut_addr;
extern u16 g_prim2d_pipe_synced;
extern s32 g_prim2d_cached_tex_fmt;
extern f32 g_main_screen_scale_x;
extern f32 g_main_screen_scale_y;
extern Gfx g_gfx_prim2d_dl_limit[];
extern Gfx k_prim2d_dl_setup_full[];
extern Gfx k_prim2d_dl_setup_fast[];
extern Gfx k_prim2d_dl_setup_zbuf_full[];
extern Gfx k_prim2d_dl_setup_zbuf_fast[];
extern u8 k_prim2d_quad_vtx_template[];
extern u16 g_prim2d_cur_z_depth;
extern s32 g_prim2d_ident_mtx;
extern s32 k_tag_tim;

extern s32 gte_apply_matrix_sv_asm(void *, void *, void *);
extern s32 gte_sqrt_u32(s32);
extern void guMtxIdent(void *);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern u16 camutil_bswap16(s32);
s32 prim_draw_sprt8(s32 gdl, PrimSprt8 *spr);
Gfx *prim_draw_sprt(Gfx *gdl, Spr43988 *spr, u16 override_w, u16 override_h);
Gfx *prim_draw_poly_ft4_rect(Gfx *dl, Spr44 *poly);

void gte_set_rot_matrix(u16 *rot_mtx) {
    u16 *dst = (u16 *)&g_gte_rot_matrix;
    u16 *src = rot_mtx;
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

void gte_set_trans_matrix(MATRIX *mtx) {
    s32 *src;
    s32 *dst;
    s32 val;
    s32 rem;

    dst = &g_gte_trans_vec;
    rem = 2;
    src = mtx->t;
    do {
        val = *src;
        src += 1;
        rem -= 1;
        *dst = val;
        dst += 1;
    } while (rem != -1);
}

void gte_rot_trans_pers(void *in_vec_ptr) {
    SVECTOR *in_vec = in_vec_ptr;

    SVECTOR sv;
    s32 sx;
    s32 sy;
    f32 fz;
    f32 z;

    g_gte_input_vec = *in_vec;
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
    g_gte_sxy0.vx = sx + PRIM2D_SCREEN_HALF_W;
    g_gte_sxy0.vy = sy + PRIM2D_SCREEN_HALF_H;
    g_gte_screen_z = (fz < PRIM2D_GTE_NEAR_CLIP_Z)
        ? (s16)(z * PRIM2D_GTE_ZBUF_HALF_SCALE + PRIM2D_GTE_ZBUF_HALF_SCALE)
        : -1;
}

void gte_rot_trans_pers3(SVec4 *v0, SVec4 *v1, SVec4 *v2) {
    SVec4 trans_vec;

    {
        s32 qx, qy;
        *(SVec4 *)&g_gte_input_vec = *v2;
        gte_apply_matrix_sv_asm(&g_gte_rot_matrix, &g_gte_input_vec, &trans_vec);
        trans_vec.x += ((Mat42 *)&g_gte_rot_matrix)->tx;
        trans_vec.y += ((Mat42 *)&g_gte_rot_matrix)->ty;
        trans_vec.z += ((Mat42 *)&g_gte_rot_matrix)->tz;
        if (trans_vec.z == 0) {
            trans_vec.z += 1;
        }
        qx = (s32)(trans_vec.x * g_gfx_cam_proj_h_x) / trans_vec.z;
        qy = (s32)(trans_vec.y * g_gfx_cam_proj_h_y) / trans_vec.z;
        g_gte_sxy2.vz = trans_vec.z;
        qx += PRIM2D_SCREEN_HALF_W;
        g_gte_sxy2.vx = qx;
        qy += PRIM2D_SCREEN_HALF_H;
        g_gte_sxy2.vy = qy;
    }

    {
        s32 qx, qy;
        *(SVec4 *)&g_gte_input_vec = *v1;
        gte_apply_matrix_sv_asm(&g_gte_rot_matrix, &g_gte_input_vec, &trans_vec);
        trans_vec.x += ((Mat42 *)&g_gte_rot_matrix)->tx;
        trans_vec.y += ((Mat42 *)&g_gte_rot_matrix)->ty;
        trans_vec.z += ((Mat42 *)&g_gte_rot_matrix)->tz;
        if (trans_vec.z == 0) {
            trans_vec.z += 1;
        }
        qx = (s32)(trans_vec.x * g_gfx_cam_proj_h_x) / trans_vec.z;
        qy = (s32)(trans_vec.y * g_gfx_cam_proj_h_y) / trans_vec.z;
        g_gte_sxy1.vz = trans_vec.z;
        qx += PRIM2D_SCREEN_HALF_W;
        g_gte_sxy1.vx = qx;
        qy += PRIM2D_SCREEN_HALF_H;
        g_gte_sxy1.vy = qy;
    }

    {
        s32 qx, qy;
        *(SVec4 *)&g_gte_input_vec = *v0;
        gte_apply_matrix_sv_asm(&g_gte_rot_matrix, &g_gte_input_vec, &trans_vec);
        trans_vec.x += ((Mat42 *)&g_gte_rot_matrix)->tx;
        trans_vec.y += ((Mat42 *)&g_gte_rot_matrix)->ty;
        trans_vec.z += ((Mat42 *)&g_gte_rot_matrix)->tz;
        if (trans_vec.z == 0) {
            trans_vec.z += 1;
        }
        qx = (s32)(trans_vec.x * g_gfx_cam_proj_h_x) / trans_vec.z;
        qy = (s32)(trans_vec.y * g_gfx_cam_proj_h_y) / trans_vec.z;
        g_gte_sxy0.vz = trans_vec.z;
        qx += PRIM2D_SCREEN_HALF_W;
        g_gte_sxy0.vx = qx;
        qy += PRIM2D_SCREEN_HALF_H;
        g_gte_sxy0.vy = qy;
    }
}

void gte_read_sxy_svector(SVECTOR *out_vec) {
    out_vec->vx = g_gte_sxy0.vx;
    out_vec->vy = (u16)g_gte_sxy0.vy;
    out_vec->vz = (u16)g_gte_sxy0.vz;
}

s32 gte_calc_cam_dist(s32 *out_dist) {
    s32 dx = g_gte_input_vec.vx - g_gfx_camera_state.x;
    s32 dy = g_gte_input_vec.vy - g_gfx_camera_state.y;
    s32 dz = g_gte_input_vec.vz - g_gfx_camera_state.z;
    s32 r = gte_sqrt_u32(dx * dx + dy * dy + dz * dz);
    *out_dist = r;
    return r;
}

void gte_read_sxy_packed(s32 *out_xy) {
    *out_xy = ((s32)g_gte_sxy0.vx << PRIM2D_SXY_X_SHIFT) | (u16)g_gte_sxy0.vy;
}

void gte_read_sxy_vector(VECTOR *out_vec) {
    out_vec->vx = g_gte_sxy0.vx;
    out_vec->vy = g_gte_sxy0.vy;
    out_vec->vz = g_gte_sxy0.vz;
}

void gte_read_sxy3_packed(s32 *out_xy0, s32 *out_xy1, s32 *out_xy2) {
    *out_xy0 = ((s32)g_gte_sxy0.vx << PRIM2D_SXY_X_SHIFT) | (u16)g_gte_sxy0.vy;
    *out_xy1 = ((s32)g_gte_sxy1.vx << PRIM2D_SXY_X_SHIFT) | (u16)g_gte_sxy1.vy;
    *out_xy2 = ((s32)g_gte_sxy2.vx << PRIM2D_SXY_X_SHIFT) | (u16)g_gte_sxy2.vy;
}

s16 gte_read_screen_z(void) {
    return g_gte_screen_z;
}

s16 gte_project_tri_packed(void *v0, void *v1, void *v2, s32 out_xy0, s32 out_xy1, s32 out_xy2, s32 *out_z) {
    gte_rot_trans_pers(v0);
    gte_read_sxy_packed(F5_PTR(s32, out_xy0));
    gte_rot_trans_pers(v1);
    gte_read_sxy_packed(F5_PTR(s32, out_xy1));
    gte_rot_trans_pers(v2);
    gte_read_sxy_packed(F5_PTR(s32, out_xy2));
    *out_z = (s32) g_gte_screen_z;
    return g_gte_screen_z;
}

s16 gte_project_quad_packed(void *v0, void *v1, void *v2, void *v3, s32 out_xy0, s32 out_xy1, s32 out_xy2, s32 out_xy3, s32 *out_z) {
    gte_rot_trans_pers(v0);
    gte_read_sxy_packed(F5_PTR(s32, out_xy0));
    gte_rot_trans_pers(v1);
    gte_read_sxy_packed(F5_PTR(s32, out_xy1));
    gte_rot_trans_pers(v2);
    gte_read_sxy_packed(F5_PTR(s32, out_xy2));
    gte_rot_trans_pers(v3);
    gte_read_sxy_packed(F5_PTR(s32, out_xy3));
    *out_z = (s32) g_gte_screen_z;
    return g_gte_screen_z;
}

void prim_reset_rdp_cache(void) {
    g_prim2d_cached_rgba_tag = -1;
    g_prim2d_cached_tlut_addr = 0;
    g_prim2d_cached_tile_key = 0;
    g_prim2d_cached_draw_mode = -1;
}

s32 prim_draw_ft4_batch_sorted(s32 gdl, PrimSortFt4Item *cur, PrimSortFt4Item *end) {
    PrimSortFt4Item *q;
    PrimSortFt4Item *saved;
    PrimSortTex *tex;
    s32 key;

    g_prim2d_cached_rgba_tag = -1;
    g_prim2d_cached_tlut_addr = 0;
    g_prim2d_cached_tile_key = 0;
    saved = cur;
    for (q = cur; cur != end; cur++, q = cur) {
        tex = F5_PTR_GET(cur->tex, PrimSortTex);
        if (tex != NULL && cur->active != 0 && cur->mode != 2) {
            key = tex->img_addr + (cur->u0 >> 1) + (tex->pitch >> 1) * cur->v0;
            for (; q != end; q++) {
                tex = F5_PTR_GET(q->tex, PrimSortTex);
                if (tex != NULL && (tex->img_addr + (q->u0 >> 1) + (tex->pitch >> 1) * q->v0) == key) {
                    gdl = F5_PTR_ADDR(prim_draw_poly_ft4_rect(F5_PTR(Gfx, gdl), (Spr44 *)q));
                }
            }
        }
    }
    g_prim2d_cached_rgba_tag = -1;
    g_prim2d_cached_tlut_addr = 0;
    g_prim2d_cached_tile_key = 0;
    cur = saved;
    for (q = cur; cur != end; cur++, q = cur) {
        tex = F5_PTR_GET(cur->tex, PrimSortTex);
        if (tex != NULL && cur->active != 0) {
            key = tex->img_addr + (cur->u0 >> 1) + (tex->pitch >> 1) * cur->v0;
            for (; q != end; q++) {
                tex = F5_PTR_GET(q->tex, PrimSortTex);
                if (tex != NULL && (tex->img_addr + (q->u0 >> 1) + (tex->pitch >> 1) * q->v0) == key) {
                    gdl = F5_PTR_ADDR(prim_draw_poly_ft4_rect(F5_PTR(Gfx, gdl), (Spr44 *)q));
                }
            }
        }
    }
    return gdl;
}

Gfx *prim_draw_sprt_list(Gfx *gdl, Spr43988 *cur, Spr43988 *end) {
    g_prim2d_cached_rgba_tag = -1;
    g_prim2d_cached_tlut_addr = 0;
    g_prim2d_cached_tile_key = 0;
    while (cur != end) {
        gdl = prim_draw_sprt(gdl, cur, 0, 0);
        cur++;
    }
    return gdl;
}

s32 prim_draw_sprt8_list(s32 gdl, s32 cur, s32 end) {
    g_prim2d_cached_rgba_tag = -1;
    g_prim2d_cached_tile_key = 0;
    while (cur != end) {
        gdl = prim_draw_sprt8(gdl, F5_PTR(PrimSprt8, cur));
        cur += PRIM2D_SPRT8_STRIDE;
    }
    return gdl;
}

s32 prim_draw_sprt8(s32 gdl, PrimSprt8 *spr) {
    PrimSprt8 tmp_spr;

    tmp_spr = *spr;
    tmp_spr.h = 8;
    tmp_spr.w = 8;
    return F5_PTR_ADDR(prim_draw_sprt(F5_PTR(Gfx, gdl), (Spr43988 *)&tmp_spr, 0, 0));
}

#define EMIT(gdl, a, b) { Gfx *_g = (gdl)++; _g->w0 = (a); _g->w1 = (b); }
Gfx *prim_draw_sprt(Gfx *gdl, Spr43988 *spr, u16 override_w, u16 override_h) {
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
    w = override_w;
    if (w == 0) {
        w = spr->w;
    }
    h = override_h;
    if (h == 0) {
        h = spr->h;
    }
    if (w != 0 && h != 0) {
        x = spr->x;
        y = spr->y;
        if (override_w != 0) {
            sx = (f32)override_w / (f32)spr->w;
        } else {
            sx = 1.0f;
        }
        if (override_h != 0) {
            sy = (f32)override_h / (f32)spr->h;
        } else {
            sy = 1.0f;
        }
        tex = F5_PTR_GET(spr->tex, Tex43988);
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

        if (tex->fmt == PRIM2D_TEX_FMT_CI8) {
            u_rem = u & 7;
            tile_w = (u_rem + w + 7) & ~7;
            u &= ~7;
            if (tile_w * h > PRIM2D_TMEM_CI8_PIXELS) {
                tile_h = PRIM2D_TMEM_CI8_PIXELS / tile_w;
                dst_h = (u32)((f32)tile_h / sy);
            } else {
                tile_h = dst_h = h;
            }
        } else if (tex->fmt == PRIM2D_TEX_FMT_CI4 || (tex->fmt & BYTE_MASK) == PRIM2D_TEX_FMT_IA4) {
            u_rem = u & BIT_MASK_4;
            tile_w = (u_rem + w + BIT_MASK_4) & ~BIT_MASK_4;
            u &= ~BIT_MASK_4;
            if (tile_w * h > PRIM2D_TMEM_CI4_PIXELS) {
                tile_h = (PRIM2D_TMEM_CI4_PIXELS / tile_w) & ~BIT_MASK_4;
                dst_h = (u32)((f32)tile_h / sy);
            } else {
                tile_h = dst_h = h;
            }
        }

        x1 = x + spr->w;
        if (g_prim2d_cached_rgba_tag == -1 || g_prim2d_cached_draw_mode != 1) {
            if (g_prim2d_pipe_synced == 0) {
                EMIT(gdl, RDP_CMD_PIPE_SYNC, 0);
                g_prim2d_pipe_synced = 1;
            }
            EMIT(gdl, GBI_CMD_DL, F5_PTR_ADDR(k_prim2d_dl_setup_full));
            EMIT(gdl, GBI_CMD_TEXTURE_ON, GBI_TEX_SCALE_HALF);
            g_prim2d_cached_draw_mode = 1;
        } else {
            if (g_prim2d_pipe_synced == 0) {
                EMIT(gdl, RDP_CMD_PIPE_SYNC, 0);
                g_prim2d_pipe_synced = 1;
            }
            EMIT(gdl, GBI_CMD_DL, F5_PTR_ADDR(k_prim2d_dl_setup_fast));
        }

        if (g_prim2d_cached_rgba_tag != spr->tag.word || g_prim2d_cached_tex_fmt != tex->fmt) {
            switch (spr->tag.c.mode) {
                case PRIM2D_BLEND_SOLID_CLAMP:
                    EMIT(gdl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_SOLID_CLAMP);
                    EMIT(gdl, RDP_CMD_SET_PRIM_COLOR,
                         (((spr->tag.c.r * 2 - 1) & BYTE_MASK) << 24) |
                         (((spr->tag.c.g * 2 - 1) & BYTE_MASK) << 16) |
                         (((spr->tag.c.b * 2 - 1) & BYTE_MASK) << 8));
                    EMIT(gdl, RDP_CC_MODULATE_PRIM_HI, RDP_CC_MODULATE_PRIM_LO);
                    break;
                case PRIM2D_BLEND_OPAQUE:
                    EMIT(gdl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_TEX_EDGE);
                    EMIT(gdl, RDP_CMD_SET_PRIM_COLOR,
                         (((spr->tag.c.r * 2 - 1) & BYTE_MASK) << 24) |
                         (((spr->tag.c.g * 2 - 1) & BYTE_MASK) << 16) |
                         (((spr->tag.c.b * 2 - 1) & BYTE_MASK) << 8));
                    EMIT(gdl, RDP_CC_MODULATE_PRIM_HI, RDP_CC_MODULATE_PRIM_LO);
                    break;
                case PRIM2D_BLEND_SEMI_DARK:
                    EMIT(gdl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF);
                    EMIT(gdl, RDP_CMD_SET_PRIM_COLOR, PRIM2D_PRIM_COLOR_SEMI_DARK);
                    EMIT(gdl, RDP_CC_SEMI_DARK_HI, RDP_CC_SEMI_DARK_LO);
                    break;
                case PRIM2D_BLEND_SEMI_ALPHA:
                default: {
                    u32 alpha;
                    EMIT(gdl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF);
                    alpha = spr->tag.c.r + (spr->tag.c.r >> 1);
                    EMIT(gdl, RDP_CMD_SET_PRIM_COLOR,
                         (alpha < BYTE_MASK_U) ? ((alpha & BYTE_MASK) | PRIM2D_PRIM_RGB_SEMI_ALPHA) : PRIM2D_PRIM_COLOR_SEMI_ALPHA_MX);
                    EMIT(gdl, RDP_CC_SEMI_ALPHA_HI, RDP_CC_SEMI_ALPHA_LO);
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

            if (tex->fmt == PRIM2D_TEX_FMT_CI8) {
                u32 addr = tex->img + u + tex->pitch * v;
                if (g_prim2d_cached_tile_key != (addr | ((u32)tile_w << 16))) {
                    EMIT(gdl, RDP_CMD_SET_TIMG_CI8 | ((tex->pitch - 1) & RDP_COORD_12BIT_MASK), addr);
                    EMIT(gdl, ((((s32)(tile_w + 7) >> 3) & RDP_TILE_LINE_MASK) << 9) | RDP_CMD_SET_TILE_CI8, RDP_TILE_LOAD_CLAMP_T7);
                    EMIT(gdl, RDP_CMD_LOAD_SYNC, 0);
                    EMIT(gdl, RDP_CMD_LOAD_TILE,
                         RDP_TILE_DESC_LOADTILE | ((((tile_w - 1) * 4) & RDP_COORD_12BIT_MASK) << 12) | (((tile_h - 1) * 4) & RDP_COORD_12BIT_MASK));
                    EMIT(gdl, RDP_CMD_PIPE_SYNC, 0);
                    EMIT(gdl, ((((s32)(tile_w + 7) >> 3) & RDP_TILE_LINE_MASK) << 9) | RDP_CMD_SET_TILE_CI8, RDP_TILE_RENDER_CLAMP_T0);
                    EMIT(gdl, RDP_CMD_SET_TILE_SIZE,
                         ((((tile_w - 1) * 4) & RDP_COORD_12BIT_MASK) << 12) | (((tile_h - 1) * 4) & RDP_COORD_12BIT_MASK));
                }
                if (g_prim2d_cached_tlut_addr != tex->tlut + spr->tlut_off) {
                    EMIT(gdl, RDP_CMD_SET_TIMG_RGBA16, tex->tlut + spr->tlut_off);
                    EMIT(gdl, RDP_CMD_TILE_SYNC, 0);
                    EMIT(gdl, RDP_CMD_SET_TILE_TLUT_256, RDP_TILE_DESC_LOADTILE);
                    EMIT(gdl, RDP_CMD_LOAD_SYNC, 0);
                    EMIT(gdl, RDP_CMD_LOAD_TLUT, RDP_LOAD_TLUT_256_T7);
                    EMIT(gdl, RDP_CMD_PIPE_SYNC, 0);
                    g_prim2d_cached_tlut_addr = tex->tlut + spr->tlut_off;
                }
            } else if (tex->fmt == PRIM2D_TEX_FMT_CI4) {
                u32 addr = tex->img + ((u32)u >> 1) + (tex->pitch >> 1) * v;
                if (g_prim2d_cached_tile_key != (addr | ((u32)tile_w << 16))) {
                    EMIT(gdl, RDP_CMD_SET_TIMG_CI8 | (((tex->pitch >> 1) - 1) & RDP_COORD_12BIT_MASK), addr);
                    EMIT(gdl, ((((s32)(((u32)tile_w >> 1) + 7) >> 3) & RDP_TILE_LINE_MASK) << 9) | RDP_CMD_SET_TILE_CI8, RDP_TILE_LOAD_CLAMP_T7);
                    EMIT(gdl, RDP_CMD_LOAD_SYNC, 0);
                    EMIT(gdl, RDP_CMD_LOAD_TILE,
                         RDP_TILE_DESC_LOADTILE | ((((tile_w - 1) * 2) & RDP_COORD_12BIT_MASK) << 12) | (((tile_h - 1) * 4) & RDP_COORD_12BIT_MASK));
                    EMIT(gdl, RDP_CMD_PIPE_SYNC, 0);
                    EMIT(gdl, ((((s32)(((u32)tile_w >> 1) + 7) >> 3) & RDP_TILE_LINE_MASK) << 9) | RDP_CMD_SET_TILE_CI4, RDP_TILE_RENDER_CLAMP_CI4_P15);
                    EMIT(gdl, RDP_CMD_SET_TILE_SIZE,
                         ((((tile_w - 1) * 4) & RDP_COORD_12BIT_MASK) << 12) | (((tile_h - 1) * 4) & RDP_COORD_12BIT_MASK));
                }
                if (g_prim2d_cached_tlut_addr != tex->tlut + spr->tlut_off) {
                    EMIT(gdl, RDP_CMD_SET_TIMG_RGBA16, tex->tlut + spr->tlut_off);
                    EMIT(gdl, RDP_CMD_TILE_SYNC, 0);
                    EMIT(gdl, RDP_CMD_SET_TILE_TLUT_16, RDP_TILE_DESC_LOADTILE);
                    EMIT(gdl, RDP_CMD_LOAD_SYNC, 0);
                    EMIT(gdl, RDP_CMD_LOAD_TLUT, RDP_LOAD_TLUT_16_T7);
                    EMIT(gdl, RDP_CMD_PIPE_SYNC, 0);
                    g_prim2d_cached_tlut_addr = tex->tlut + spr->tlut_off;
                }
            }

            sx0 = (u32)((f32)x * g_main_screen_scale_x);
            sx1 = (u32)((f32)x1 * g_main_screen_scale_x);
            sy0 = (u32)((f32)y * g_main_screen_scale_y);
            sy1 = (u32)((f32)y1 * g_main_screen_scale_y);

            if (spr->w != 0 && spr->h != 0 && sy0 != sy1) {
                EMIT(gdl, RDP_CMD_TEX_RECT | (((sx1 * 4) & RDP_TEXRECT_COORD_MASK) << 12) | ((sy1 * 4) & RDP_COORD_12BIT_MASK),
                          (((sx0 * 4) & RDP_TEXRECT_COORD_MASK) << 12) | ((sy0 * 4) & RDP_COORD_12BIT_MASK));
                EMIT(gdl, RDP_CMD_RDPHALF_1, (u32)u_rem << 21);
                EMIT(gdl, RDP_CMD_RDPHALF_2,
                     ((u32)(((f64)sx * RDP_TEXRECT_DSDX_UNIT) / (f64)g_main_screen_scale_x) << 16) |
                     ((u32)((f64)((f32)tile_h / (f32)(sy1 - sy0)) * RDP_TEXRECT_DSDX_UNIT) & HALFWORD_MASK));
            }
            v += tile_h;
            y += dst_h;
        }
    }
    return gdl;
}

#define GBI(dl, a, b) { Gfx *_g = (dl)++; _g->w0 = (a); _g->w1 = (b); }
Gfx *prim_draw_poly_ft4_rect(Gfx *dl, Spr44 *poly) {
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

    tex = F5_PTR_GET(poly->tex, Tex44);
    g_prim2d_pipe_synced = 0;
    poly->f_22 = 0;
    slices = 1;

    if (poly->x0 > poly->x1) {
        sx1 = poly->x0;
        sx0 = poly->x1;
    } else {
        sx0 = poly->x0;
        sx1 = poly->x1;
    }

    if (poly->y0 > poly->y1) {
        sy1 = poly->y0;
        sy0 = poly->y1;
    } else {
        sy0 = poly->y0;
        sy1 = poly->y1;
    }

    if (sx1 < 0 || sy1 < 0 || sx0 >= RE2_SCREEN_WIDTH || sy0 >= RE2_SCREEN_HEIGHT) {
        return dl;
    }

    sx0 = (s32)(sx0 * g_main_screen_scale_x);
    sx1 = (s32)(sx1 * g_main_screen_scale_x);
    sy0 = (s32)(sy0 * g_main_screen_scale_y);
    sy1 = (s32)(sy1 * g_main_screen_scale_y);
    sw = sx1 - sx0;
    sh = sy1 - sy0;
    tu = poly->u0;
    tw = poly->u1 - tu;
    tv = poly->v0;
    th = poly->v1 - tv;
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

    u_rem = tu & BIT_MASK_4;
    load_w = tw;
    load_w = (load_w + u_rem + BIT_MASK_4) & PRIM2D_ALIGN_16_MASK;
    tu &= PRIM2D_ALIGN_16_MASK;
    if (load_w * th > PRIM2D_TMEM_CI4_PIXELS) {
        th >>= 1;
        sh >>= 1;
        sy1 = sy0 + sh;
        slices = 2;
    }

    if (g_prim2d_cached_rgba_tag == -1 || g_prim2d_cached_draw_mode != 1) {
        if (g_prim2d_pipe_synced == 0) {
            GBI(dl, RDP_CMD_PIPE_SYNC, 0);
            g_prim2d_pipe_synced = 1;
        }
        GBI(dl, GBI_CMD_DL, F5_PTR_ADDR(k_prim2d_dl_setup_full));
        GBI(dl, GBI_CMD_TEXTURE_ON, GBI_TEX_SCALE_HALF);
        g_prim2d_cached_draw_mode = 1;
    } else {
        if (g_prim2d_pipe_synced == 0) {
            GBI(dl, RDP_CMD_PIPE_SYNC, 0);
            g_prim2d_pipe_synced = 1;
        }
        GBI(dl, GBI_CMD_DL, F5_PTR_ADDR(k_prim2d_dl_setup_fast));
    }

    if ((u32)g_prim2d_cached_rgba_tag != poly->u.rgba || (u32)g_prim2d_cached_tex_fmt != tex->f_0.w) {
        u8 mode;
        if (g_prim2d_pipe_synced == 0) {
            GBI(dl, RDP_CMD_PIPE_SYNC, 0);
            g_prim2d_pipe_synced = 1;
        }
        mode = poly->u.c.a;
        switch (mode & BIT_MASK_4) {
        case PRIM2D_BLEND_OPAQUE:
            if (!((tex->f_0.w != 0 && !(mode & PRIM2D_MODE_FLAG_NO_PAL_COLOR)) || (mode & PRIM2D_MODE_FLAG_FORCE_IA))) {
                GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_AA_XLU_TEX_EDGE);
                GBI(dl, RDP_CC_DECAL_TEX_HI, RDP_CC_DECAL_TEX_LO);
            } else {
                u16 c;
                u32 a;
                u16 *p;
                GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_Z_CMP);
                p = F5_PTR(u16, tex->f_18 + poly->f_A);
                c = p[tex->f_0.b.b0];
                a = tex->f_0.b.b1;
                poly->u.c.r = (c & RGBA5551_R_MASK) >> 8;
                poly->u.c.g = (c & RGBA5551_G_MASK) >> 3;
                poly->u.c.b = (c & RGBA5551_B_MASK) << 2;
                GBI(dl, RDP_CMD_SET_PRIM_COLOR,
                    (poly->u.c.r << 24) | (poly->u.c.g << 16) | (poly->u.c.b << 8) | a);
                GBI(dl, RDP_CC_MODULATE_IA_PRIM_HI, RDP_CC_MODULATE_IA_PRIM_LO);
            }
            break;
        case PRIM2D_BLEND_SEMI_DARK:
            if (!((tex->f_0.w != 0 && !(mode & PRIM2D_MODE_FLAG_NO_PAL_COLOR)) || (mode & PRIM2D_MODE_FLAG_FORCE_IA))) {
                GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_AA_XLU_TEX_EDGE);
                GBI(dl, RDP_CMD_SET_PRIM_COLOR, PRIM2D_PRIM_COLOR_SEMI_DARK);
                GBI(dl, RDP_CC_SEMI_DARK_HI, RDP_CC_SEMI_DARK_LO);
            } else {
                GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_Z_CMP);
                poly->u.c.b = 0;
                poly->u.c.g = 0;
                poly->u.c.r = 0;
                GBI(dl, RDP_CMD_SET_PRIM_COLOR,
                    (poly->u.c.r << 24) | (poly->u.c.g << 16) | (poly->u.c.b << 8) | PRIM2D_ALPHA_DARK_IA);
                GBI(dl, RDP_CC_MODULATE_IA_PRIM_HI, RDP_CC_MODULATE_IA_PRIM_LO);
            }
            break;
        case PRIM2D_BLEND_SEMI_ALPHA:
        default:
            GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_Z_CMP);
            if (!((tex->f_0.w != 0 && !(poly->u.c.a & PRIM2D_MODE_FLAG_NO_PAL_COLOR)) || (poly->u.c.a & PRIM2D_MODE_FLAG_FORCE_IA))) {
                GBI(dl, RDP_CMD_SET_PRIM_COLOR, PRIM2D_PRIM_COLOR_FT4_SEMI);
                GBI(dl, RDP_CC_SEMI_ALPHA_HI, RDP_CC_SEMI_ALPHA_LO);
            } else {
                u16 *p = F5_PTR(u16, tex->f_18 + poly->f_A);
                u16 c = p[tex->f_0.b.b0];
                u32 a = tex->f_0.b.b1;
                poly->u.c.r = (c & RGBA5551_R_MASK) >> 8;
                poly->u.c.g = (c & RGBA5551_G_MASK) >> 3;
                poly->u.c.b = (c & RGBA5551_B_MASK) << 2;
                GBI(dl, RDP_CMD_SET_PRIM_COLOR,
                    (poly->u.c.r << 24) | (poly->u.c.g << 16) | (poly->u.c.b << 8) | a);
                GBI(dl, RDP_CC_MODULATE_IA_PRIM_HI, RDP_CC_MODULATE_IA_PRIM_LO);
            }
            break;
        }
        g_prim2d_cached_rgba_tag = poly->u.rgba;
        g_prim2d_cached_tex_fmt = tex->f_0.w;
    }

    if (!((tex->f_0.w != 0 && !(poly->u.c.a & PRIM2D_MODE_FLAG_NO_PAL_COLOR)) || (poly->u.c.a & PRIM2D_MODE_FLAG_FORCE_IA))) {
        u32 pal = tex->f_18 + poly->f_A;
        if (g_prim2d_cached_tlut_addr != pal) {
            g_prim2d_cached_tlut_addr = pal;
            GBI(dl, RDP_CMD_SET_TIMG_RGBA16, pal);
            GBI(dl, RDP_CMD_TILE_SYNC, 0);
            GBI(dl, RDP_CMD_SET_TILE_TLUT_256, RDP_TILE_DESC_LOADTILE);
            GBI(dl, RDP_CMD_LOAD_SYNC, 0);
            GBI(dl, RDP_CMD_LOAD_TLUT, RDP_LOAD_TLUT_16_T7);
            GBI(dl, RDP_CMD_PIPE_SYNC, 0);
        }
    } else {
        g_prim2d_cached_tlut_addr = (u32)-1;
        GBI(dl, RDP_CMD_SET_TEXTLUT_NONE, 0);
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
            if (tex->f_0.w == 0 && !(poly->u.c.a & PRIM2D_MODE_FLAG_FORCE_IA)) {
                GBI(dl, RDP_CMD_SET_TIMG_CI8 | (((tex->f_4 >> 1) - 1) & RDP_COORD_12BIT_MASK), img);
                GBI(dl, RDP_CMD_SET_TILE_CI8 | (((((load_w >> 1) + 7) >> 3) & RDP_TILE_LINE_MASK) << 9), RDP_TILE_LOAD_CLAMP_T7);
                GBI(dl, RDP_CMD_LOAD_SYNC, 0);
                GBI(dl, RDP_CMD_LOAD_TILE,
                    RDP_TILE_DESC_LOADTILE | ((((load_w - 1) << 1) & RDP_COORD_12BIT_MASK) << 12) | (((th - 1) << 2) & RDP_COORD_12BIT_MASK));
                GBI(dl, RDP_CMD_PIPE_SYNC, 0);
                GBI(dl, RDP_CMD_SET_TILE_CI4 | (((((load_w >> 1) + 7) >> 3) & RDP_TILE_LINE_MASK) << 9), RDP_TILE_RENDER_CLAMP_T0);
                GBI(dl, RDP_CMD_SET_TILE_SIZE, ((((load_w - 1) << 2) & RDP_COORD_12BIT_MASK) << 12) | (((th - 1) << 2) & RDP_COORD_12BIT_MASK));
            } else {
                GBI(dl, RDP_CMD_SET_TIMG_IA8 | (((tex->f_4 >> 1) - 1) & RDP_COORD_12BIT_MASK), img);
                GBI(dl, RDP_CMD_SET_TILE_IA8 | (((((load_w >> 1) + 7) >> 3) & RDP_TILE_LINE_MASK) << 9), RDP_TILE_LOAD_CLAMP_T7);
                GBI(dl, RDP_CMD_LOAD_SYNC, 0);
                GBI(dl, RDP_CMD_LOAD_TILE,
                    RDP_TILE_DESC_LOADTILE | ((((load_w - 1) << 1) & RDP_COORD_12BIT_MASK) << 12) | (((th - 1) << 2) & RDP_COORD_12BIT_MASK));
                GBI(dl, RDP_CMD_PIPE_SYNC, 0);
                GBI(dl, RDP_CMD_SET_TILE_IA4 | (((((load_w >> 1) + 7) >> 3) & RDP_TILE_LINE_MASK) << 9), RDP_TILE_RENDER_CLAMP_T0);
                GBI(dl, RDP_CMD_SET_TILE_SIZE, ((((load_w - 1) << 2) & RDP_COORD_12BIT_MASK) << 12) | (((th - 1) << 2) & RDP_COORD_12BIT_MASK));
            }
            g_prim2d_cached_tile_key = img;
            if (sw != 0 && sh != 0) {
                f64 k1024 = RDP_TEXRECT_DSDX_UNIT;
                GBI(dl, RDP_CMD_SET_PRIM_DEPTH, (poly->f_1A << 16) | 1);
                GBI(dl, RDP_CMD_TEX_RECT | (((sx1 << 2) & RDP_TEXRECT_COORD_MASK) << 12) | ((sy1 << 2) & RDP_TEXRECT_COORD_MASK),
                    (((sx0 << 2) & RDP_TEXRECT_COORD_MASK) << 12) | ((sy0 << 2) & RDP_TEXRECT_COORD_MASK));
                GBI(dl, RDP_CMD_RDPHALF_1, u_rem << 21);
                GBI(dl, RDP_CMD_RDPHALF_2,
                    ((s32)(((f64)tw * k1024) / (f64)sw) << 16) |
                        ((s32)(((f64)th * k1024) / (f64)sh) & HALFWORD_MASK));
            }
            slices--;
            sy0 += sh;
            sy1 += sh;
            tv += th;
        }
    }

    return dl;
}

Gfx *prim_draw_poly_ft4_quad(Gfx *dl, PrimQuadFt4 *poly, u8 use_zbuf) {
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
    y0 = poly->y0;
    x0 = poly->x0;
    x1 = poly->x1;
    x2 = poly->x2;
    x3 = poly->x3;
    y1 = poly->y1;
    y2 = poly->y2;
    y3 = poly->y3;

    if (x0 >= RE2_SCREEN_WIDTH && x1 >= RE2_SCREEN_WIDTH && x2 >= RE2_SCREEN_WIDTH && x3 >= RE2_SCREEN_WIDTH) {
        return dl;
    }
    if (y0 >= RE2_SCREEN_HEIGHT && y1 >= RE2_SCREEN_HEIGHT && y2 >= RE2_SCREEN_HEIGHT && y3 >= RE2_SCREEN_HEIGHT) {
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
        u0 = poly->u0;
        u3 = poly->u3;
        v0 = poly->v0;
        v3 = poly->v3;
        tex = F5_PTR_GET(poly->tex, PrimQuadTex);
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

    if (tex->f_0 == PRIM2D_TEX_FMT_CI8) {
        u_rem = u0 & 7;
        u0 &= ~7;
        load_w = (tw + (u_rem + BIT_MASK_4)) & ~7;
        if (load_w * th > PRIM2D_TMEM_CI8_PIXELS) {
            strip_h = PRIM2D_TMEM_CI8_PIXELS / load_w;
        } else {
            strip_h = th;
        }
    } else if (tex->f_0 == PRIM2D_TEX_FMT_CI4 || (tex->f_0 & BYTE_MASK) == PRIM2D_TEX_FMT_IA4) {
        u_rem = u0 & BIT_MASK_4;
        u0 &= ~BIT_MASK_4;
        load_w = (tw + (u_rem + BIT_MASK_4)) & ~BIT_MASK_4;
        if (load_w * th > PRIM2D_TMEM_CI4_PIXELS) {
            strip_h = PRIM2D_TMEM_CI4_PIXELS / load_w;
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
        GBI(dl, RDP_CMD_PIPE_SYNC, 0);
        g_prim2d_pipe_synced = 1;
    }

    if (g_prim2d_cached_rgba_tag == -1 || g_prim2d_cached_draw_mode != 1) {
        if (use_zbuf != 0) {
            GBI(dl, GBI_CMD_DL, F5_PTR_ADDR(k_prim2d_dl_setup_zbuf_full));
        } else {
            GBI(dl, GBI_CMD_DL, F5_PTR_ADDR(k_prim2d_dl_setup_full));
        }
        GBI(dl, GBI_CMD_TEXTURE_ON, GBI_TEX_SCALE_HALF);
        g_prim2d_cached_draw_mode = 1;
    } else {
        if (use_zbuf != 0) {
            GBI(dl, GBI_CMD_DL, F5_PTR_ADDR(k_prim2d_dl_setup_zbuf_fast));
        } else {
            GBI(dl, GBI_CMD_DL, F5_PTR_ADDR(k_prim2d_dl_setup_fast));
        }
    }

    if ((u32)g_prim2d_cached_rgba_tag != poly->u.rgba || (u32)g_prim2d_cached_tex_fmt != tex->f_0) {
        GBI(dl, RDP_CMD_PIPE_SYNC, 0);
        switch (poly->u.c.a) {
        case PRIM2D_BLEND_OPAQUE:
            if (poly->f_1A != 0) {
                if (use_zbuf != 0) {
                    GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_Z_CMP_UPD);
                } else {
                    GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF_DECAL);
                }
            } else {
                GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF);
            }
            GBI(dl, RDP_CMD_SET_PRIM_COLOR,
                (((poly->u.c.r * 2 - 1) & BYTE_MASK) << 24) |
                (((poly->u.c.g * 2 - 1) & BYTE_MASK) << 16) |
                (((poly->u.c.b * 2 - 1) & BYTE_MASK) << 8));
            GBI(dl, RDP_CC_MODULATE_PRIM_HI, RDP_CC_MODULATE_PRIM_LO);
            break;
        case PRIM2D_BLEND_SEMI_DARK:
            if (poly->f_1A != 0) {
                GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF_DECAL);
            } else {
                GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF);
            }
            GBI(dl, RDP_CMD_SET_PRIM_COLOR, PRIM2D_PRIM_COLOR_QUAD_DARK);
            GBI(dl, RDP_CC_QUAD_SEMI_DARK_HI, RDP_CC_QUAD_SEMI_DARK_LO);
            break;
        case PRIM2D_BLEND_PRIM_ALPHA:
            if (poly->f_1A != 0) {
                GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF_DECAL);
            } else {
                GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF);
            }
            GBI(dl, RDP_CMD_SET_PRIM_COLOR, poly->u.c.b);
            GBI(dl, RDP_CC_SEMI_ALPHA_HI, RDP_CC_SEMI_ALPHA_LO);
            break;
        case PRIM2D_BLEND_SEMI_ALPHA:
        default:
            if (use_zbuf != 0) {
                GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_Z_CMP_UPD);
            } else {
                GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_Z_CMP);
            }
            if ((tex->f_0 & BYTE_MASK) == PRIM2D_TEX_FMT_IA4) {
                u32 p = tex->f_18 + poly->f_A;
                u16 c = *F5_PTR(u16, ((tex->f_0 >> 24) << 1) + p);
                u32 a = (tex->f_0 >> 16) & BYTE_MASK;
                poly->u.c.r = ((c & RGBA5551_R_MASK) >> 8) + 1;
                poly->u.c.g = ((c & RGBA5551_G_MASK) >> 3) + 1;
                poly->u.c.b = ((c & RGBA5551_B_MASK) << 2) + 1;
                GBI(dl, RDP_CMD_SET_PRIM_COLOR,
                    (poly->u.c.r << 24) | (poly->u.c.g << 16) | (poly->u.c.b << 8) | a);
            } else {
                GBI(dl, RDP_CMD_SET_PRIM_COLOR,
                    (((poly->u.c.r * 2 - 1) & BYTE_MASK) << 24) |
                    (((poly->u.c.g * 2 - 1) & BYTE_MASK) << 16) |
                    (((poly->u.c.b * 2 - 1) & BYTE_MASK) << 8) | PRIM2D_ALPHA_QUAD_SEMI);
            }
            GBI(dl, RDP_CC_MODULATE_IA_PRIM_HI, RDP_CC_MODULATE_IA_PRIM_LO);
            break;
        }
        g_prim2d_cached_rgba_tag = poly->u.rgba;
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

            if (tex->f_0 == PRIM2D_TEX_FMT_CI8) {
                u32 addr = tex->f_14 + u0 + tex->f_4 * v0;
                u_shift = (u_rem + addr) & 7;
                addr &= ~7;
                if (g_prim2d_cached_tile_key != (addr | ((u32)load_w << 16))) {
                    u32 line = ((((load_w) + 7) >> 3) & RDP_TILE_LINE_MASK) << 9;
                    u32 lrs, lrt, lrt7;
                    GBI(dl, RDP_CMD_SET_TIMG_CI8 | ((tex->f_4 - 1) & RDP_COORD_12BIT_MASK), addr);
                    GBI(dl, RDP_CMD_SET_TILE_CI8 | line, RDP_TILE_LOAD_CLAMP_T7);
                    g_prim2d_cached_tile_key = addr | ((u32)load_w << 16);
                    GBI(dl, RDP_CMD_LOAD_SYNC, 0);
                    lrs = (((load_w - 1) << 2) & RDP_COORD_12BIT_MASK) << 12;
                    lrt = ((strip_h - 1) << 2) & RDP_COORD_12BIT_MASK;
                    lrt7 = lrt | RDP_TILE_DESC_LOADTILE;
                    GBI(dl, RDP_CMD_LOAD_TILE, lrs | lrt7);
                    GBI(dl, RDP_CMD_PIPE_SYNC, 0);
                    GBI(dl, RDP_CMD_SET_TILE_CI8 | line, RDP_TILE_RENDER_CLAMP_T0);
                    GBI(dl, RDP_CMD_SET_TILE_SIZE,
                        ((((load_w - 1) << 2) & RDP_COORD_12BIT_MASK) << 12) | lrt);
                }
                if (g_prim2d_cached_tlut_addr != tex->f_18 + poly->f_A) {
                    GBI(dl, RDP_CMD_SET_TIMG_RGBA16, tex->f_18 + poly->f_A);
                    GBI(dl, RDP_CMD_TILE_SYNC, 0);
                    GBI(dl, RDP_CMD_SET_TILE_TLUT_256, RDP_TILE_DESC_LOADTILE);
                    GBI(dl, RDP_CMD_LOAD_SYNC, 0);
                    GBI(dl, RDP_CMD_LOAD_TLUT, RDP_LOAD_TLUT_256_T7);
                    GBI(dl, RDP_CMD_PIPE_SYNC, 0);
                    g_prim2d_cached_tlut_addr = tex->f_18 + poly->f_A;
                }
            } else if (tex->f_0 == PRIM2D_TEX_FMT_CI4) {
                u32 addr = tex->f_14 + (u0 >> 1) + (tex->f_4 >> 1) * v0;
                u_shift = u_rem + ((addr & 7) << 1);
                addr &= ~7;
                if (g_prim2d_cached_tile_key != (addr | ((u32)load_w << 16))) {
                    u32 line = (((((load_w >> 1) + 7) >> 3) & RDP_TILE_LINE_MASK) << 9);
                    u32 lrs, lrt, lrt7;
                    GBI(dl, RDP_CMD_SET_TIMG_CI8 | (((tex->f_4 >> 1) - 1) & RDP_COORD_12BIT_MASK), addr);
                    GBI(dl, RDP_CMD_SET_TILE_CI8 | line, RDP_TILE_LOAD_CLAMP_T7);
                    g_prim2d_cached_tile_key = addr | ((u32)load_w << 16);
                    GBI(dl, RDP_CMD_LOAD_SYNC, 0);
                    lrs = (((load_w - 1) << 1) & RDP_COORD_12BIT_MASK) << 12;
                    lrt = ((strip_h - 1) << 2) & RDP_COORD_12BIT_MASK;
                    lrt7 = lrt | RDP_TILE_DESC_LOADTILE;
                    GBI(dl, RDP_CMD_LOAD_TILE, lrs | lrt7);
                    GBI(dl, RDP_CMD_PIPE_SYNC, 0);
                    GBI(dl, RDP_CMD_SET_TILE_CI4 | line, RDP_TILE_RENDER_CLAMP_CI4_P15);
                    GBI(dl, RDP_CMD_SET_TILE_SIZE,
                        ((((load_w - 1) << 2) & RDP_COORD_12BIT_MASK) << 12) | lrt);
                }
                if (g_prim2d_cached_tlut_addr != tex->f_18 + poly->f_A) {
                    GBI(dl, RDP_CMD_SET_TIMG_RGBA16, tex->f_18 + poly->f_A);
                    GBI(dl, RDP_CMD_TILE_SYNC, 0);
                    GBI(dl, RDP_CMD_SET_TILE_TLUT_16, RDP_TILE_DESC_LOADTILE);
                    GBI(dl, RDP_CMD_LOAD_SYNC, 0);
                    GBI(dl, RDP_CMD_LOAD_TLUT, RDP_LOAD_TLUT_16_T7);
                    GBI(dl, RDP_CMD_PIPE_SYNC, 0);
                    g_prim2d_cached_tlut_addr = tex->f_18 + poly->f_A;
                }
            } else if ((tex->f_0 & BYTE_MASK) == PRIM2D_TEX_FMT_IA4) {
                u32 raw = tex->f_14 + (u0 >> 1) + (tex->f_4 >> 1) * v0;
                u32 addr;
                GBI(dl, RDP_CMD_SET_TEXTLUT_NONE, 0);
                g_prim2d_cached_tlut_addr = (u32)-1;
                u_shift = u_rem + ((raw & 7) << 1);
                addr = raw & ~7;
                if (g_prim2d_cached_tile_key != (addr | ((u32)load_w << 16))) {
                    u32 line = (((((load_w >> 1) + 7) >> 3) & RDP_TILE_LINE_MASK) << 9);
                    u32 lrs, lrt, lrt7;
                    g_prim2d_cached_tile_key = addr | ((u32)load_w << 16);
                    GBI(dl, RDP_CMD_SET_TIMG_IA8 | (((tex->f_4 >> 1) - 1) & RDP_COORD_12BIT_MASK), addr);
                    lrs = (((load_w - 1) << 1) & RDP_COORD_12BIT_MASK) << 12;
                    lrt = ((strip_h - 1) << 2) & RDP_COORD_12BIT_MASK;
                    GBI(dl, RDP_CMD_SET_TILE_IA8 | line, RDP_TILE_LOAD_CLAMP_T7);
                    GBI(dl, RDP_CMD_LOAD_SYNC, 0);
                    lrt7 = lrt | RDP_TILE_DESC_LOADTILE;
                    GBI(dl, RDP_CMD_LOAD_TILE, lrs | lrt7);
                    GBI(dl, RDP_CMD_PIPE_SYNC, 0);
                    GBI(dl, RDP_CMD_SET_TILE_IA4 | line, RDP_TILE_RENDER_CLAMP_CI4_P15);
                    GBI(dl, RDP_CMD_SET_TILE_SIZE,
                        ((((load_w - 1) << 2) & RDP_COORD_12BIT_MASK) << 12) | lrt);
                }
            }

            GBI(dl, GBI_CMD_VTX_QUAD, F5_PTR_ADDR(k_prim2d_quad_vtx_template));
            py0 <<= 2;
            py1 <<= 2;
            py2 <<= 2;
            py3 <<= 2;
            GBI(dl, GBI_CMD_MODVTX_XY_V0, ((u32)sx0 << 18) | py0);
            GBI(dl, GBI_CMD_MODVTX_XY_V1, ((u32)sx1 << 18) | py1);
            GBI(dl, GBI_CMD_MODVTX_XY_V2, ((u32)sx2 << 18) | py2);
            GBI(dl, GBI_CMD_MODVTX_XY_V3, ((u32)sx3 << 18) | py3);
            GBI(dl, RDP_CMD_SET_PRIM_DEPTH, (poly->f_1A << 16) | 1);
            GBI(dl, GBI_CMD_MODVTX_ST_V0, (u32)u_shift << 22);
            GBI(dl, GBI_CMD_MODVTX_ST_V1, (u32)(u_shift + tw) << 22);
            GBI(dl, GBI_CMD_MODVTX_ST_V2, ((u32)u_shift << 22) | ((s32)strip_h << 6));
            GBI(dl, GBI_CMD_MODVTX_ST_V3, ((u32)(u_shift + tw) << 22) | ((s32)strip_h << 6));
            GBI(dl, GBI_CMD_QUAD_2TRI_HI, GBI_CMD_QUAD_2TRI_LO);

            v0 += strip_h;
            v_off0 += strip_h;
            v_off1 += strip_h;
        }
    }

    GBI(dl, RDP_CMD_PIPE_SYNC, 0);
    if (use_zbuf != 0) {
        GBI(dl, RDP_CMD_SET_TEXTFILT, RDP_TEXTFILT_BILERP);
        GBI(dl, RDP_CMD_SET_RGBDITHER, RDP_RGBDITHER_DISABLE);
    }
    return dl;
}

#define PIPE_SYNC(gdl) { if (g_prim2d_pipe_synced == 0) { EMIT(gdl, RDP_CMD_PIPE_SYNC, 0); g_prim2d_pipe_synced = 1; } }
Gfx *prim_draw_poly_gt4_quad(Gfx *gdl, Poly46208 *poly) {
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
    tex = F5_PTR_GET(poly->tex, Tex46208);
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

    if (((w + 7) & PRIM2D_ALIGN_8_MASK) * h > PRIM2D_TMEM_CI8_PIXELS) {
        tile_w = (PRIM2D_TMEM_CI8_PIXELS / h) & PRIM2D_TILE_W_ALIGN8_MASK;
    } else {
        tile_w = (w + 7) & PRIM2D_ALIGN_8_MASK;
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
    w_aligned = (u16)(tile_w + 3) & PRIM2D_ALIGN_4_MASK;

    if (g_prim2d_cached_rgba_tag == -1 || g_prim2d_cached_draw_mode != 1) {
        PIPE_SYNC(gdl);
        EMIT(gdl, GBI_CMD_DL, F5_PTR_ADDR(k_prim2d_dl_setup_full));
        EMIT(gdl, GBI_CMD_TEXTURE_ON, GBI_TEX_SCALE_HALF);
        g_prim2d_cached_draw_mode = 1;
        EMIT(gdl, GBI_CMD_CLEAR_ZBUFFER, 0);
    }

    if (poly->tag.word != g_prim2d_cached_rgba_tag) {
        PIPE_SYNC(gdl);
        switch (poly->tag.c.mode) {
            case PRIM2D_BLEND_OPAQUE:
                EMIT(gdl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF);
                EMIT(gdl, RDP_CMD_SET_PRIM_COLOR,
                     (((poly->tag.c.r * 2 - 1) & BYTE_MASK) << 24) |
                     (((poly->tag.c.g * 2 - 1) & BYTE_MASK) << 16) |
                     (((poly->tag.c.b * 2 - 1) & BYTE_MASK) << 8));
                EMIT(gdl, RDP_CC_DECAL_TEX_HI, RDP_CC_DECAL_TEX_LO);
                break;
            case PRIM2D_BLEND_SEMI_DARK:
                EMIT(gdl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF);
                EMIT(gdl, RDP_CMD_SET_PRIM_COLOR, PRIM2D_PRIM_COLOR_SEMI_DARK);
                EMIT(gdl, RDP_CC_SEMI_DARK_HI, RDP_CC_SEMI_DARK_LO);
                break;
            case PRIM2D_BLEND_SEMI_ALPHA:
            default:
                EMIT(gdl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF);
                EMIT(gdl, RDP_CMD_SET_PRIM_COLOR, poly->tag.c.r | PRIM2D_PRIM_RGB_SEMI_ALPHA);
                EMIT(gdl, RDP_CC_SEMI_ALPHA_HI, RDP_CC_SEMI_ALPHA_LO);
                break;
        }
        g_prim2d_cached_rgba_tag = poly->tag.word;
    }

    if (tex->fmt == PRIM2D_TEX_FMT_CI8) {
        u8 *addr = F5_PTR_GET(tex->img, u8) + (u & ~7) + tex->pitch * poly->v0;
        u32 tw = (w_aligned + (u & 7) + 3) & PRIM2D_ALIGN_4_MASK;
        if (g_prim2d_cached_tile_key != (F5_PTR_ADDR(addr) | (tw << 16))) {
            PIPE_SYNC(gdl);
            g_prim2d_cached_tile_key = F5_PTR_ADDR(addr) | (tw << 16);
            EMIT(gdl, RDP_CMD_SET_TIMG_CI8 | ((tex->pitch - 1) & RDP_COORD_12BIT_MASK), F5_PTR_ADDR(addr));
            EMIT(gdl, ((((s32)(tw + 7) >> 3) & RDP_TILE_LINE_MASK) << 9) | RDP_CMD_SET_TILE_CI8, RDP_TILE_LOAD_CLAMP_T7);
            EMIT(gdl, RDP_CMD_LOAD_SYNC, 0);
            EMIT(gdl, RDP_CMD_LOAD_TILE,
                 RDP_TILE_DESC_LOADTILE | ((((tw - 1) * 4) & RDP_COORD_12BIT_MASK) << 12) | (((tile_h - 1) * 4) & RDP_COORD_12BIT_MASK));
            EMIT(gdl, RDP_CMD_PIPE_SYNC, 0);
            EMIT(gdl, ((((s32)(tw + 7) >> 3) & RDP_TILE_LINE_MASK) << 9) | RDP_CMD_SET_TILE_CI8, RDP_TILE_RENDER_CLAMP_T0);
            EMIT(gdl, RDP_CMD_SET_TILE_SIZE,
                 ((((tw - 1) * 4) & RDP_COORD_12BIT_MASK) << 12) | (((tile_h - 1) * 4) & RDP_COORD_12BIT_MASK));
        }
        if ((F5_PTR_ADDR(addr) << 1) & 1U) { g_prim2d_pipe_synced = (u16)F5_PTR_ADDR(addr); g_prim2d_cached_rgba_tag = (s32)F5_PTR_ADDR(addr); g_prim2d_cached_draw_mode = (s32)F5_PTR_ADDR(addr); }
        if (g_prim2d_cached_tlut_addr != tex->tlut + poly->tlut_off) {
            PIPE_SYNC(gdl);
            EMIT(gdl, RDP_CMD_SET_TIMG_RGBA16, tex->tlut + poly->tlut_off);
            EMIT(gdl, RDP_CMD_TILE_SYNC, 0);
            EMIT(gdl, RDP_CMD_SET_TILE_TLUT_256, RDP_TILE_DESC_LOADTILE);
            EMIT(gdl, RDP_CMD_LOAD_SYNC, 0);
            EMIT(gdl, RDP_CMD_LOAD_TLUT, RDP_LOAD_TLUT_256_T7);
            EMIT(gdl, RDP_CMD_PIPE_SYNC, 0);
            g_prim2d_cached_tlut_addr = tex->tlut + poly->tlut_off;
        }
    } else if (tex->fmt == PRIM2D_TEX_FMT_CI4) {
        u8 *addr = F5_PTR_GET(tex->img, u8) + ((u32)(u & ~BIT_MASK_4) >> 1) + (tex->pitch >> 1) * poly->v0;
        u32 tw = (w_aligned + (u & BIT_MASK_4) + 3) & PRIM2D_ALIGN_4_MASK;
        if (g_prim2d_cached_tile_key != (F5_PTR_ADDR(addr) | (tw << 16))) {
            PIPE_SYNC(gdl);
            g_prim2d_cached_tile_key = F5_PTR_ADDR(addr) | (tw << 16);
            EMIT(gdl, RDP_CMD_SET_TIMG_CI8 | (((tex->pitch >> 1) - 1) & RDP_COORD_12BIT_MASK), F5_PTR_ADDR(addr));
            EMIT(gdl, ((((s32)((tw >> 1) + 7) >> 3) & RDP_TILE_LINE_MASK) << 9) | RDP_CMD_SET_TILE_CI8, RDP_TILE_LOAD_CLAMP_T7);
            EMIT(gdl, RDP_CMD_LOAD_SYNC, 0);
            EMIT(gdl, RDP_CMD_LOAD_TILE,
                 RDP_TILE_DESC_LOADTILE | ((((tw - 1) * 2) & RDP_COORD_12BIT_MASK) << 12) | (((tile_h - 1) * 4) & RDP_COORD_12BIT_MASK));
            EMIT(gdl, RDP_CMD_PIPE_SYNC, 0);
            EMIT(gdl, ((((s32)((tw >> 1) + 7) >> 3) & RDP_TILE_LINE_MASK) << 9) | RDP_CMD_SET_TILE_CI4, RDP_TILE_RENDER_CLAMP_CI4_P15);
            EMIT(gdl, RDP_CMD_SET_TILE_SIZE,
                 ((((tw - 1) * 4) & RDP_COORD_12BIT_MASK) << 12) | (((tile_h - 1) * 4) & RDP_COORD_12BIT_MASK));
        }
        if ((F5_PTR_ADDR(addr) << 1) & 1U) { g_prim2d_pipe_synced = (u16)F5_PTR_ADDR(addr); g_prim2d_cached_rgba_tag = (s32)F5_PTR_ADDR(addr); g_prim2d_cached_draw_mode = (s32)F5_PTR_ADDR(addr); }
        if (g_prim2d_cached_tlut_addr != tex->tlut + poly->tlut_off) {
            PIPE_SYNC(gdl);
            EMIT(gdl, RDP_CMD_SET_TIMG_RGBA16, tex->tlut + poly->tlut_off);
            EMIT(gdl, RDP_CMD_TILE_SYNC, 0);
            EMIT(gdl, RDP_CMD_SET_TILE_TLUT_16, RDP_TILE_DESC_LOADTILE);
            EMIT(gdl, RDP_CMD_LOAD_SYNC, 0);
            EMIT(gdl, RDP_CMD_LOAD_TLUT, RDP_LOAD_TLUT_16_T7);
            EMIT(gdl, RDP_CMD_PIPE_SYNC, 0);
            g_prim2d_cached_tlut_addr = tex->tlut + poly->tlut_off;
        }
    }

    EMIT(gdl, GBI_CMD_VTX_QUAD, F5_PTR_ADDR(k_prim2d_quad_vtx_template));
    EMIT(gdl, GBI_CMD_MODVTX_XY_V0, ((u32)sx0 << 18) | ((u32)sy0 << 2));
    EMIT(gdl, GBI_CMD_MODVTX_XY_V1, ((u32)sx1 << 18) | ((u32)sy1 << 2));
    EMIT(gdl, GBI_CMD_MODVTX_XY_V2, ((u32)sx2 << 18) | ((u32)sy2 << 2));
    EMIT(gdl, GBI_CMD_MODVTX_XY_V3, ((u32)sx3 << 18) | ((u32)sy3 << 2));
    EMIT(gdl, GBI_CMD_MODVTX_ST_V0, 0);
    EMIT(gdl, GBI_CMD_MODVTX_ST_V1, (u32)(poly->u3 - poly->u0) << 22);
    EMIT(gdl, GBI_CMD_MODVTX_ST_V2, (u32)(poly->v3 - poly->v0) << 6);
    EMIT(gdl, GBI_CMD_MODVTX_ST_V3, ((u32)(poly->u3 - poly->u0) << 22) | ((u32)(poly->v3 - poly->v0) << 6));
    EMIT(gdl, GBI_CMD_QUAD_2TRI_HI, GBI_CMD_QUAD_2TRI_LO);
    EMIT(gdl, RDP_CMD_PIPE_SYNC, 0);
    return gdl;
}

Gfx *prim_begin_2d_dl(Gfx *gdl) {
    guMtxIdent(&g_prim2d_ident_mtx);
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_DL;
        _g->w1 = F5_PTR_ADDR(k_prim2d_dl_setup_full);
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = RDP_CMD_SET_OTHERMODE_L;
        _g->w1 = RDP_RM_AA_XLU_TEX_EDGE;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = RDP_CMD_SET_PRIM_COLOR;
        _g->w1 = PRIM2D_PRIM_COLOR_WHITE_TRANSP;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = RDP_CC_MODULATE_PRIM_HI;
        _g->w1 = RDP_CC_MODULATE_PRIM_LO;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_DL;
        _g->w1 = F5_PTR_ADDR(k_prim2d_dl_setup_fast);
    }
    g_prim2d_cur_z_depth = PRIM2D_DEFAULT_Z_DEPTH;
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_CMD_GEOM_2D_INIT;
        _g->w1 = 0;
    }
    return gdl;
}

Gfx *prim_draw_tile(Gfx *gdl, Rect46f98 *rect) {
    s16 x0;
    u16 x1;
    u16 y0;
    u16 y1;
    u16 w;

    x0 = rect->x;
    y0 = rect->y;
    w = rect->w;
    if (x0 < 0) {
        if (-x0 >= w) {
            return gdl;
        }
        x0 = 0;
    }
    x1 = rect->x + rect->w;
    y1 = rect->y + rect->h;
    {
        Gfx *_g = gdl++;
        _g->w0 = RDP_CMD_PIPE_SYNC;
        _g->w1 = 0;
    }
    if (g_prim2d_cached_rgba_tag == -1 || g_prim2d_cached_draw_mode != 0) {
        {
            Gfx *_g = gdl++;
            _g->w0 = GBI_CMD_DL;
            _g->w1 = F5_PTR_ADDR(k_prim2d_dl_setup_full);
        }
        {
            Gfx *_g = gdl++;
            _g->w0 = GBI_CMD_TEXTURE_OFF;
            _g->w1 = GBI_TEX_SCALE_HALF;
        }
        g_prim2d_cached_draw_mode = 0;
    } else {
        {
            Gfx *_g = gdl++;
            _g->w0 = GBI_CMD_DL;
            _g->w1 = F5_PTR_ADDR(k_prim2d_dl_setup_fast);
        }
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = RDP_CMD_SET_OTHERMODE_L;
        _g->w1 = RDP_RM_XLU_SURF;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = RDP_CMD_SET_PRIM_COLOR;
        _g->w1 = (rect->r << 24) | (rect->g << 16) | (rect->b << 8) | rect->a;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = RDP_CC_PRIMITIVE_SOLID_HI;
        _g->w1 = RDP_CC_PRIMITIVE_SOLID_LO;
    }
    x0 = (u32)((f32)(u16)x0 * g_main_screen_scale_x);
    x1 = (u32)((f32)x1 * g_main_screen_scale_x);
    y0 = (u32)((f32)y0 * g_main_screen_scale_y);
    y1 = (u32)((f32)y1 * g_main_screen_scale_y);
    if (rect->w != 0 && rect->h != 0) {
        Gfx *_g = gdl++;
        _g->w0 = RDP_CMD_FILL_RECT | ((x1 & RDP_FILLRECT_COORD_MASK) << 14) | ((y1 & RDP_FILLRECT_COORD_MASK) << 2);
        _g->w1 = ((x0 & RDP_FILLRECT_COORD_MASK) << 14) | ((y0 & RDP_FILLRECT_COORD_MASK) << 2);
    }
    return gdl;
}

Gfx *prim_draw_line_f2(Gfx *dl, Rect47 *line) {
    u16 x0 = (u32)(line->x0 * g_main_screen_scale_x) + 1;
    u16 y0 = (u32)(line->y0 * g_main_screen_scale_y);
    u16 x1 = (u32)(line->x1 * g_main_screen_scale_x) + 1;
    u16 y1 = (u32)(line->y1 * g_main_screen_scale_y) + 1;
    u16 x2 = (u32)(line->x0 * g_main_screen_scale_x);
    u16 y2 = (u32)(line->y0 * g_main_screen_scale_y) + 1;
    u16 x3 = (u32)(line->x1 * g_main_screen_scale_x);
    u16 y3 = (u32)(line->y1 * g_main_screen_scale_y);

    GBI(dl, RDP_CMD_PIPE_SYNC, 0);

    if (g_prim2d_cached_draw_mode != 0) {
        GBI(dl, GBI_CMD_GEOM_2D_LINE, 0);
        GBI(dl, GBI_CMD_TEXTURE_OFF, GBI_TEX_SCALE_HALF);
        g_prim2d_cached_draw_mode = 0;
    }

    GBI(dl, GBI_CMD_DL, F5_PTR_ADDR(k_prim2d_dl_setup_fast));

    if (line->u.rgba != (u32)g_prim2d_cached_rgba_tag) {
        switch (line->u.c.a) {
        case PRIM2D_BLEND_OPAQUE:
            GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF);
            GBI(dl, RDP_CMD_SET_PRIM_COLOR,
                (line->u.c.r << 24) | (line->u.c.g << 16) | (line->u.c.b << 8) | BYTE_MASK);
            GBI(dl, RDP_CC_PRIMITIVE_SOLID_HI, RDP_CC_PRIMITIVE_SOLID_LO);
            break;
        case PRIM2D_BLEND_PRIM_ALPHA: {
            s32 sum;
            s16 alpha;
            s32 a2;
            GBI(dl, RDP_CMD_SET_OTHERMODE_L, RDP_RM_XLU_SURF);
            sum = line->u.c.b + (line->u.c.r + line->u.c.g);
            if ((u32)sum < PRIM2D_LINE_ALPHA_SUM_MAX_U) {
                alpha = (u32)sum >> 1;
            } else {
                alpha = PRIM2D_LINE_ALPHA_SUM_MAX;
            }
            {
                Gfx *_g = dl++;
                u32 rgb;
                _g->w0 = RDP_CMD_SET_PRIM_COLOR;
                rgb = (line->u.c.r << 24) | (line->u.c.g << 16) | (line->u.c.b << 8);
                if ((F5_PTR_ADDR(line) << 2) & 1U) rgb = 2;
                a2 = alpha;
                if ((F5_PTR_ADDR(line) << 1) & 1U) a2 = 1;
                if ((u32)a2 >= PRIM2D_LINE_ALPHA_MIN_U) {
                    rgb |= (u8)a2;
                }
                _g->w1 = rgb;
            }
            GBI(dl, RDP_CC_PRIMITIVE_SOLID_HI, RDP_CC_PRIMITIVE_SOLID_LO);
            break;
        }
        }
        g_prim2d_cached_rgba_tag = line->u.rgba;
    }

    GBI(dl, GBI_CMD_VTX_QUAD, F5_PTR_ADDR(k_prim2d_quad_vtx_template));
    GBI(dl, GBI_CMD_MODVTX_XY_V0, (x0 << 18) | (y0 << 2));
    GBI(dl, GBI_CMD_MODVTX_XY_V1, (x1 << 18) | (y1 << 2));
    GBI(dl, GBI_CMD_MODVTX_XY_V2, (x2 << 18) | (y2 << 2));
    GBI(dl, GBI_CMD_MODVTX_XY_V3, (x3 << 18) | (y3 << 2));
    GBI(dl, GBI_CMD_TRI2_LINE_HI, GBI_CMD_TRI2_LINE_LO);

    return dl;
}

void prim_set_ft4_uv_wh(u8 *poly, s32 u, s32 v, s32 w, u16 h) {
    s32 t1 = u + w;
    s32 t2 = v + h;
    poly[FT4_OFF_U1] = u;
    poly[FT4_OFF_U0] = u;
    poly[FT4_OFF_U3] = t1;
    poly[FT4_OFF_U2] = t1;
    poly[FT4_OFF_V2] = v;
    poly[FT4_OFF_V0] = v;
    poly[FT4_OFF_V3] = t2;
    poly[FT4_OFF_V1] = t2;
}

void prim_set_sprt_uv_wh(Spr43988 *spr, s8 u, s8 v, s16 w, s32 h) {
    spr->u = u;
    spr->v = v;
    spr->w = w;
    spr->h = (s16)h;
}

void prim_set_rgb0_ft4(PrimQuadFt4 *poly, s8 r, s8 g, s8 b) {
    poly->u.c.r = r;
    poly->u.c.g = g;
    poly->u.c.b = b;
}

void prim_set_rgb0_gt4(Poly46208 *poly, s8 r, s8 g, s8 b) {
    poly->tag.c.r = r;
    poly->tag.c.g = g;
    poly->tag.c.b = b;
}

void prim_set_rgb0_sprt(Spr43988 *spr, s8 r, s8 g, s8 b) {
    spr->tag.c.r = r;
    spr->tag.c.g = g;
    spr->tag.c.b = b;
}

void prim_set_rgb0_tile(Rect46f98 *rect, s8 r, s8 g, s8 b) {
    rect->r = r;
    rect->g = g;
    rect->b = b;
}

void prim_set_uv0(PrimQuadFt4 *poly, s8 u0, s8 v0) {
    poly->u0 = u0;
    poly->v0 = v0;
}

void prim_set_xy0(PrimQuadFt4 *poly, s16 x0, s16 y0) {
    poly->x0 = x0;
    poly->y0 = y0;
}

void prim_set_tile_xy_wh(PrimTileRect *rect, s16 x, s16 y, s16 w, s32 h) {
    rect->x = x;
    rect->y = y;
    rect->w = w;
    rect->h = (s16)h;
}

void prim_set_xy4(PrimQuadFt4 *poly, s16 x0, s16 y0, s16 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3) {
    poly->x0 = x0;
    poly->y0 = y0;
    poly->x1 = x1;
    poly->y1 = (s16)y1;
    poly->x2 = (s16)x2;
    poly->y2 = (s16)y2;
    poly->x3 = (s16)x3;
    poly->y3 = (s16)y3;
}

void prim_set_uv4_gt4(Poly46208 *poly, s8 u0, s8 v0, s8 u1, u16 v1, u16 u2, u16 v2, u16 u3, u16 v3) {
    poly->u0 = u0;
    poly->v0 = v0;
    poly->u1 = u1;
    poly->v1 = (s8)v1;
    poly->u2 = (s8)u2;
    poly->v2 = (s8)v2;
    poly->u3 = (s8)u3;
    poly->v3 = (s8)v3;
}

void prim_set_uv4_ft4(PrimQuadFt4 *poly, s8 u0, s8 v0, s8 u1, u16 v1, u16 u2, u16 v2, u16 u3, u16 v3) {
    poly->u0 = u0;
    poly->v0 = v0;
    poly->u1 = u1;
    poly->v1 = (s8)v1;
    poly->u2 = (s8)u2;
    poly->v2 = (s8)v2;
    poly->u3 = (s8)u3;
    poly->v3 = (s8)v3;
}

void prim_set_uv4_packed(PrimPackedUv4 *poly, s8 u0, s8 v0, s8 u1, u16 v1, u16 u2, u16 v2, u16 u3, u16 v3) {
    poly->u0 = u0;
    poly->v0 = v0;
    poly->u1 = u1;
    poly->v1 = (s8)v1;
    poly->u2 = (s8)u2;
    poly->v2 = (s8)v2;
    poly->u3 = (s8)u3;
    poly->v3 = (s8)v3;
}

void prim_set_sprt_wh(Spr43988 *spr, s16 w, s16 h) {
    spr->w = w;
    spr->h = h;
}

void *prim_load_rom_tex(PrimRomTexHdr *raw_hdr, PrimRomTexHdr *out_hdr, u16 entry_id, s32 load_mode) {
    u32 pix_sz;
    u32 pal_sz;
    u8 *src;
    u8 *src2;
    u8 *dst;
    s32 n1, n2;

    rom_archive_load_entry(entry_id, raw_hdr, 0, &k_tag_tim);
    *out_hdr = *raw_hdr;
    pix_sz = out_hdr->pitch * out_hdr->height;
    src = (u8 *)&raw_hdr->img_addr;
    if (out_hdr->fmt == PRIM2D_TEX_FMT_CI4 || (out_hdr->fmt & BYTE_MASK) == PRIM2D_TEX_FMT_IA4) {
        do { do { do { do { do { do { pix_sz >>= 1; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    }
    { u32 _p = F5_PTR_ADDR(raw_hdr); if ((_p << 1) & 1U) { do { do { do { do { do { do { do { do { do { do { do { do { do { do { out_hdr->img_addr = _p + F5_PTR_ADDR(src); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } }
    dst = F5_PTR(u8, (F5_PTR_ADDR(src) + 7) & ~7);
    out_hdr->img_addr = F5_PTR_ADDR(dst);
    pal_sz = out_hdr->pal_w * out_hdr->pal_h * 2;
    if (src != dst) {
        n1 = pix_sz + pal_sz;
        if (n1 == 0) goto L1_done;
    L1:
        n1--;
        dst[n1] = src[n1];
        if (n1 != 0) goto L1;
    }
L1_done:
    src2 = F5_PTR(u8, out_hdr->img_addr + pix_sz);
    dst = F5_PTR(u8, (F5_PTR_ADDR(src2) + 7) & ~7);
    out_hdr->tlut_addr = F5_PTR_ADDR(dst);
    if (src2 != dst) {
        n2 = pal_sz;
        while (n2 != 0) {
            n2--;
            dst[n2] = src2[n2];
        }
    }
    
    return F5_PTR(void, out_hdr->tlut_addr + pal_sz);
}

void prim_set_semi_trans_ft4(PrimQuadFt4 *poly, u16 semi_trans) {
    if (semi_trans) {
        poly->u.c.a = PRIM2D_BLEND_SEMI_ALPHA;
        return;
    }
    poly->u.c.a = PRIM2D_BLEND_OPAQUE;
}

void prim_set_semi_trans_tile(Rect46f98 *rect, u16 semi_trans) {
    if (semi_trans) {
        rect->a = PRIM2D_BLEND_SEMI_ALPHA;
        return;
    }
    rect->a = PRIM2D_BLEND_OPAQUE;
}

void prim_set_semi_trans_sprt(Spr43988 *spr, u16 semi_trans) {
    if (semi_trans) {
        spr->tag.c.mode = PRIM2D_BLEND_SEMI_ALPHA;
        return;
    }
    spr->tag.c.mode = PRIM2D_BLEND_OPAQUE;
}

void prim_set_semi_trans_line(Rect47 *line, u16 semi_trans) {
    if (semi_trans) {
        line->u.c.a = PRIM2D_BLEND_SEMI_ALPHA;
        return;
    }
    line->u.c.a = PRIM2D_BLEND_OPAQUE;
}

void prim_load_image_rect(PrimImageBuf *dst_buf, PrimClutRect *rect, u16 *src_pixels) {
    s32 row;
    s32 col_bytes;
    u16 *src;
    u16 *dst;
    u16 pixel;

    src = src_pixels;
    row = 0;
    dst = F5_PTR(u16, dst_buf->img_addr + (dst_buf->pitch * rect->y) + rect->x);
    if (rect->h > 0) {
        do {
            col_bytes = 0;
            if (rect->w > 0) {
                do {
                    pixel = *src;
                    src += 1;
                    col_bytes += 2;
                    *dst = pixel;
                    dst += 1;
                } while (col_bytes < rect->w);
            }
            row += 1;
            dst = (u16 *)((unsigned char *)dst + (dst_buf->pitch - rect->w));
        } while (row < rect->h);
    }
}

void prim_load_clut_rect_swap(PrimClutDst *dst_buf, PrimClutRect *rect, s16 *src_pixels) {
    s16 *dst;
    s32 y;
    s32 x;
    dst = (s16 *)(F5_PTR_GET(dst_buf->tlut_ptr, u8) + dst_buf->pitch * rect->y * 2 + rect->x);
    for (y = 0; y < rect->h; y++) {
        for (x = 0; x < rect->w; x += 2) {
            *dst++ = camutil_bswap16(*src_pixels++);
        }
        dst = (s16 *)((u8 *)dst + (dst_buf->pitch - rect->w));
    }
}

void prim_move_image_rect(PrimImageBuf *img_buf, PrimClutRect *rect, u16 dst_x, u16 dst_y) {
    s32 img_addr;
    s32 pitch;
    s32 row_stride;
    s32 row;
    s32 col_bytes;
    u16 *src;
    u16 *dst;
    u16 pixel;

    pitch = img_buf->pitch;
    row = 0;
    img_addr = img_buf->img_addr;
    dst = F5_PTR(u16, img_addr + (pitch * dst_y) + dst_x);
    src = F5_PTR(u16, img_addr + (pitch * rect->y) + rect->x);
    if (rect->h > 0) {
        do {
            col_bytes = 0;
            if (rect->w > 0) {
                do {
                    pixel = *src;
                    src += 1;
                    col_bytes += 2;
                    *dst = pixel;
                    dst += 1;
                } while (col_bytes < rect->w);
            }
            row += 1;
            row_stride = img_buf->pitch - rect->w;
            dst = (u16 *)((unsigned char *)dst + row_stride);
            src = (u16 *)((unsigned char *)src + row_stride);
        } while (row < rect->h);
    }
}
