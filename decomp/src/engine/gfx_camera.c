/* engine/gfx_camera.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define GFX_CAM_Z_NEAR_D          512.0
#define GFX_CAM_Z_NEAR_2X_D       1024.0
#define GFX_CAM_NTSC_HEIGHT       RE2_SCREEN_HEIGHT
#define GFX_CAM_PSX_HEIGHT        224
#define GFX_CAM_FAR_SCALE         0.25f
#define GFX_CAM_ASPECT_DENOM      384.0f
#define GFX_CAM_NEAR_PLANE        128.0f
#define GFX_CAM_RAD_TO_FULL_DEG   114.59155f
#define GFX_CAM_INIT_TARGET_Z     (-300.0f)
#define GFX_VP_Z_HALF_RANGE       0x1FF

/* F3DEX2 display list command words for camera setup */
#define GBI_RDPPIPESYNC_W0           0xE7000000
#define GBI_MOVEMEM_VP_W0            0xDC080008
#define GBI_MTX_PROJ_LOAD_W0         0xDA380007
#define GBI_MOVEWORD_PERSPNORM_W0    0xDB0E0000
#define GBI_MTX_MV_LOAD_W0           0xDA380003
#define GBI_SETCOMBINE_SHADE_W0      0xFCFFFFFF
#define GBI_SETCOMBINE_SHADE_W1      0xFFFE793C
#define GBI_MTX_MV_MUL_W0            0xDA380005
#define GBI_TEXTURE_OFF_W0           0xD7000000
#define GBI_OTHERMODE_H_PERSP_W0     0xE3000C00
#define GBI_OTHERMODE_H_PERSP_W1     0x00080000
#define GBI_GEOM_CLEAR_ALL_W0        0xD9D0F9FA
#define GBI_GEOM_SET_W0              0xD9FFFFFF
#define GBI_GEOM_SHADE_ZBUF_ON       0x00220405
#define GBI_GEOM_SHADE_ZBUF_OFF      0x00220404
#define GBI_OTHERMODE_L_RM_W0        0xE200001C
#define GBI_RM_OPA_SURF_ZBUF_ON      0x00552230
#define GBI_RM_OPA_SURF_ZBUF_OFF     0x0F0A4000
#define GBI_OTHERMODE_L_AC_W0        0xE2001D00
#define GBI_OTHERMODE_H_TC_W0        0xE3000A01

typedef struct {
    u8 pad0[0x98]; s32 proj_depth; u8 pad9C[0x14]; u8 persp_mtx[0x100];
    f32 fov_y; f32 near_plane; f32 far_plane; f32 aspect_ratio; u8 persp_norm[0x10];
} GfxCamProjState;
typedef struct {
    u8 pad0[0xF0];
    s32 view_mtx;
    u8 padf4[0xD0];
    s32 eye_x;
    s32 eye_y;
    s32 eye_z;
    f32 up_x;
    s32 up_y;
    s32 up_z;
    f32 target_z;
    s32 zbuffer_enabled;
    s32 extra_flags;
    u8 pad1e8[0x40];
    s32 cam_state_word;
} GfxCamInitState;
typedef struct {
    u8 pad[0xA0];
    s16 vp_scale_x;
    s16 vp_scale_y;
    s16 vp_scale_z;
    s16 vp_scale_pad;
    s16 vp_trans_x;
    s16 vp_trans_y;
    s16 vp_trans_z;
    s16 vp_trans_pad;
} GfxCamViewportState;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x18200];
    F5_PTR_CELL(Gfx) gfx_dl_ptr;
} GfxCamGameState;
typedef struct {
    u8 pad0[0x40];
    u8 model_mtx[0x60];
    u8 viewport[0x10];
    u8 persp_mtx[0x40];
    u8 view_mtx[0xC0];
    f32 fov_y;
    f32 near_plane;
    f32 far_plane;
    f32 aspect_ratio;
    u16 persp_norm;
    u8 pad1C2[0x1E];
    s32 zbuffer_enabled;
} GfxCamDlState;

extern f32 k_gfx_cam_persp_scale;
extern f32 k_gfx_cam_aspect_num;
extern f32 k_gfx_cam_fov_half_height;
extern u16 g_gfx_cam_proj_h_x;
extern u16 g_gfx_cam_proj_h_y;
extern f32 g_gfx_cam_z_proj_a;
extern f32 g_gfx_cam_z_proj_b;
extern u16 g_gfx_cam_vi_width_lo;
extern u16 g_gfx_cam_vi_height_lo;
extern GfxCamGameState g_game_state;
extern u8 g_gfx_camera_state[];

extern f32 fmath_atan2f(f32, f32);
extern void guMtxIdent(void *);
extern void guPerspective(void *, void *, f32, f32, f32, f32, f32);
extern void t64rq_flush_display_lists(void);
extern void t64rq_begin_frame_queues(void);
void gfx_cam_update_viewport(void);

void gfx_cam_set_projection(s32 proj_height) {
    GfxCamProjState *s = (GfxCamProjState *)g_gfx_camera_state;
    s32 v = proj_height << 7;
    f64 d = (f64)v;
    f32 fov;
    s->proj_depth = v;
    g_gfx_cam_proj_h_x = proj_height;
    g_gfx_cam_z_proj_a = (f32)((d + GFX_CAM_Z_NEAR_D) / (GFX_CAM_Z_NEAR_D - d));
    g_gfx_cam_proj_h_y = (proj_height * GFX_CAM_NTSC_HEIGHT) / GFX_CAM_PSX_HEIGHT;
    g_gfx_cam_z_proj_b = (f32)((d * GFX_CAM_Z_NEAR_2X_D) / (GFX_CAM_Z_NEAR_D - d));
    fov = fmath_atan2f(k_gfx_cam_fov_half_height / (f32)proj_height, 1.0f);
    s->far_plane = (f32)s->proj_depth * GFX_CAM_FAR_SCALE;
    s->aspect_ratio = k_gfx_cam_aspect_num / GFX_CAM_ASPECT_DENOM;
    s->near_plane = GFX_CAM_NEAR_PLANE;
    s->fov_y = fov * GFX_CAM_RAD_TO_FULL_DEG;
    guPerspective(s->persp_mtx, s->persp_norm, s->fov_y, s->aspect_ratio, s->near_plane, s->far_plane, k_gfx_cam_persp_scale);
}

static __inline__ s32 *get_view_mtx(GfxCamInitState *p) {
    return &p->view_mtx;
}

void gfx_cam_init(void) {
    GfxCamInitState *p = (GfxCamInitState *)g_gfx_camera_state;
    gfx_cam_update_viewport();
    guMtxIdent(get_view_mtx(p));
    p->eye_x = 0;
    p->eye_y = 0;
    p->eye_z = 0;
    p->up_y = 0;
    p->up_z = 0;
    p->cam_state_word = 0;
    p->extra_flags = 0;
    p->zbuffer_enabled = 1;
    p->up_x = 1.0f;
    p->target_z = GFX_CAM_INIT_TARGET_Z;
}

void gfx_cam_update_viewport(void) {
    GfxCamViewportState *p = (GfxCamViewportState *)g_gfx_camera_state;
    s16 vp_half_w;
    s16 vp_half_h;

    p->vp_scale_z = GFX_VP_Z_HALF_RANGE;
    p->vp_trans_z = GFX_VP_Z_HALF_RANGE;
    p->vp_scale_pad = 0;
    p->vp_trans_pad = 0;
    vp_half_w = g_gfx_cam_vi_width_lo * 2;
    vp_half_h = g_gfx_cam_vi_height_lo * 2;
    p->vp_scale_x = vp_half_w;
    p->vp_scale_y = vp_half_h;
    p->vp_trans_x = vp_half_w;
    p->vp_trans_y = vp_half_h;
}

void gfx_cam_flush_state(void) {
    t64rq_flush_display_lists();
}

Gfx *gfx_cam_emit_setup_dl(Gfx *gdl) {
    Gfx *saved = NULL;
    GfxCamDlState *s = (GfxCamDlState *)g_gfx_camera_state;

    if (gdl == NULL) {
        gdl = F5_PTR_GET(g_game_state.gfx_dl_ptr, Gfx);
        saved = gdl;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_RDPPIPESYNC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_MOVEMEM_VP_W0;
        _g->w1 = F5_PTR_ADDR(&s->viewport);
    }
    guPerspective(&s->persp_mtx, &s->persp_norm, s->fov_y, s->aspect_ratio, s->near_plane, s->far_plane, k_gfx_cam_persp_scale);
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_MTX_PROJ_LOAD_W0;
        _g->w1 = F5_PTR_ADDR(&s->persp_mtx);
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_MOVEWORD_PERSPNORM_W0;
        _g->w1 = s->persp_norm;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_MTX_MV_LOAD_W0;
        _g->w1 = F5_PTR_ADDR(&s->view_mtx);
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_SETCOMBINE_SHADE_W0;
        _g->w1 = GBI_SETCOMBINE_SHADE_W1;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_MTX_MV_MUL_W0;
        _g->w1 = F5_PTR_ADDR(&s->model_mtx);
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_TEXTURE_OFF_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_OTHERMODE_H_PERSP_W0;
        _g->w1 = GBI_OTHERMODE_H_PERSP_W1;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_GEOM_CLEAR_ALL_W0;
        _g->w1 = 0;
    }
    if (s->zbuffer_enabled != 0) {
        {
            Gfx *_g = gdl++;
            _g->w0 = GBI_GEOM_SET_W0;
            _g->w1 = GBI_GEOM_SHADE_ZBUF_ON;
        }
        {
            Gfx *_g = gdl++;
            _g->w0 = GBI_OTHERMODE_L_RM_W0;
            _g->w1 = GBI_RM_OPA_SURF_ZBUF_ON;
        }
    } else {
        {
            Gfx *_g = gdl++;
            _g->w0 = GBI_GEOM_SET_W0;
            _g->w1 = GBI_GEOM_SHADE_ZBUF_OFF;
        }
        {
            Gfx *_g = gdl++;
            _g->w0 = GBI_OTHERMODE_L_RM_W0;
            _g->w1 = GBI_RM_OPA_SURF_ZBUF_OFF;
        }
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_OTHERMODE_L_AC_W0;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = GBI_OTHERMODE_H_TC_W0;
        _g->w1 = 0;
    }
    if (saved != NULL) {
        F5_PTR_SET(g_game_state.gfx_dl_ptr, Gfx, gdl);
        t64rq_begin_frame_queues();
    }
    return gdl;
}
