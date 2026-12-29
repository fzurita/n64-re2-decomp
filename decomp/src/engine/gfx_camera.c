/* engine/gfx_camera.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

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
    Gfx *gfx_dl_ptr;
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
extern f32 guMtxIdent();
extern void guPerspective(void *, void *, f32, f32, f32, f32, f32);
extern s32 t64rq_flush_display_lists();
extern void t64rq_begin_frame_queues(void);
void gfx_cam_update_viewport(void);

void gfx_cam_set_projection(s32 proj_height) {
    GfxCamProjState *s = (GfxCamProjState *)g_gfx_camera_state;
    s32 v = proj_height << 7;
    f64 d = (f64)v;
    f32 fov;
    s->proj_depth = v;
    g_gfx_cam_proj_h_x = proj_height;
    g_gfx_cam_z_proj_a = (f32)((d + 512.0) / (512.0 - d));
    g_gfx_cam_proj_h_y = (proj_height * 240) / 224;
    g_gfx_cam_z_proj_b = (f32)((d * 1024.0) / (512.0 - d));
    fov = fmath_atan2f(k_gfx_cam_fov_half_height / (f32)proj_height, 1.0f);
    s->far_plane = (f32)s->proj_depth * 0.25f;
    s->aspect_ratio = k_gfx_cam_aspect_num / 384.0f;
    s->near_plane = 128.0f;
    s->fov_y = fov * 114.59155f;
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
    p->target_z = -300.0f;
}

void gfx_cam_update_viewport(void) {
    GfxCamViewportState *p = (GfxCamViewportState *)g_gfx_camera_state;
    s16 vp_half_w;
    s16 vp_half_h;

    p->vp_scale_z = 0x1FF;
    p->vp_trans_z = 0x1FF;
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
        gdl = g_game_state.gfx_dl_ptr;
        saved = gdl;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDC080008;
        _g->w1 = (u32)&s->viewport;
    }
    guPerspective(&s->persp_mtx, &s->persp_norm, s->fov_y, s->aspect_ratio, s->near_plane, s->far_plane, k_gfx_cam_persp_scale);
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDA380007;
        _g->w1 = (u32)&s->persp_mtx;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDB0E0000;
        _g->w1 = s->persp_norm;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDA380003;
        _g->w1 = (u32)&s->view_mtx;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFCFFFFFF;
        _g->w1 = 0xFFFE793C;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDA380005;
        _g->w1 = (u32)&s->model_mtx;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xD7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE3000C00;
        _g->w1 = 0x00080000;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xD9D0F9FA;
        _g->w1 = 0;
    }
    if (s->zbuffer_enabled != 0) {
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xD9FFFFFF;
            _g->w1 = 0x00220405;
        }
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xE200001C;
            _g->w1 = 0x00552230;
        }
    } else {
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xD9FFFFFF;
            _g->w1 = 0x00220404;
        }
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xE200001C;
            _g->w1 = 0x0F0A4000;
        }
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE2001D00;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE3000A01;
        _g->w1 = 0;
    }
    if (saved != NULL) {
        g_game_state.gfx_dl_ptr = gdl;
        t64rq_begin_frame_queues();
    }
    return gdl;
}
