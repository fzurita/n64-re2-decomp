/* Merged Pure-C TU: ovl01/game/ovl01_mod_100 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x98]; s32 f98; u8 pad9C[0x14]; u8 fB0[0x100];
    f32 f1B0; f32 f1B4; f32 f1B8; f32 f1BC; u8 f1C0[0x10];
} S_80131550;
typedef struct {
    u8 pad0[0xF0];
    s32 f0f0;
    u8 padf4[0xD0];
    s32 f1c4;
    s32 f1c8;
    s32 f1cc;
    f32 f1d0;
    s32 f1d4;
    s32 f1d8;
    f32 f1dc;
    s32 f1e0;
    s32 f1e4;
    u8 pad1e8[0x40];
    s32 f228;
} S42a24;
typedef struct {
    u8 pad[0xA0];
    s16 a0;
    s16 a2;
    s16 a4;
    s16 a6;
    s16 a8;
    s16 aa;
    s16 ac;
    s16 ae;
} S_80131550_u1;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x18200];
    Gfx *f18200;
} G800c76b0;
typedef struct {
    u8 pad0[0x40];
    u8 f40[0x60];
    u8 fA0[0x10];
    u8 fB0[0x40];
    u8 fF0[0xC0];
    s32 f1B0;
    f32 f1B4;
    f32 f1B8;
    s32 f1BC;
    u16 f1C0;
    u8 pad1C2[0x1E];
    s32 f1E0;
} S80131550;

extern f32 k_gfx_cam_persp_scale;
extern f32 k_gfx_cam_aspect_num;
extern f32 k_gfx_cam_fov_half_height;
extern u16 g_gfx_cam_proj_h_x;
extern u16 g_gfx_cam_proj_h_y;
extern f32 g_gfx_cam_z_proj_a;
extern f32 g_gfx_cam_z_proj_b;
extern u16 g_gfx_cam_vi_width_lo;
extern u16 g_gfx_cam_vi_height_lo;
extern G800c76b0 g_game_state;

extern f32 fmath_atan2f(f32, f32);
extern f32 guMtxIdent();
extern s32 t64rq_flush_display_lists();
extern void t64rq_begin_frame_queues(void);
void gfx_cam_update_viewport(void);

void gfx_cam_set_projection(s32 arg0) {
    extern void guPerspective(void *, void *, f32, f32, f32, f32, f32);
    extern S_80131550 g_gfx_camera_state;

    S_80131550 *s = &g_gfx_camera_state;
    s32 v = arg0 << 7;
    f64 d = (f64)v;
    f32 fov;
    s->f98 = v;
    g_gfx_cam_proj_h_x = arg0;
    g_gfx_cam_z_proj_a = (f32)((d + 512.0) / (512.0 - d));
    g_gfx_cam_proj_h_y = (arg0 * 240) / 224;
    g_gfx_cam_z_proj_b = (f32)((d * 1024.0) / (512.0 - d));
    fov = fmath_atan2f(k_gfx_cam_fov_half_height / (f32)arg0, 1.0f);
    s->f1B8 = (f32)s->f98 * 0.25f;
    s->f1BC = k_gfx_cam_aspect_num / 384.0f;
    s->f1B4 = 128.0f;
    s->f1B0 = fov * 114.59155f;
    guPerspective(s->fB0, s->f1C0, s->f1B0, s->f1BC, s->f1B4, s->f1B8, k_gfx_cam_persp_scale);
}

static __inline__ s32 *get_f0f0(S42a24 *p) {
    return &p->f0f0;
}

void gfx_cam_init(void) {
    extern S42a24 g_gfx_camera_state;

    S42a24 *p = &g_gfx_camera_state;
    gfx_cam_update_viewport();
    guMtxIdent(get_f0f0(p));
    p->f1c4 = 0;
    p->f1c8 = 0;
    p->f1cc = 0;
    p->f1d4 = 0;
    p->f1d8 = 0;
    p->f228 = 0;
    p->f1e4 = 0;
    p->f1e0 = 1;
    p->f1d0 = 1.0f;
    p->f1dc = -300.0f;
}

void gfx_cam_update_viewport(void) {
    extern S_80131550_u1 g_gfx_camera_state;

    S_80131550_u1 *p = &g_gfx_camera_state;
    s16 temp_v1;
    s16 temp_a0;

    p->a4 = 0x1FF;
    p->ac = 0x1FF;
    p->a6 = 0;
    p->ae = 0;
    temp_v1 = g_gfx_cam_vi_width_lo * 2;
    temp_a0 = g_gfx_cam_vi_height_lo * 2;
    p->a0 = temp_v1;
    p->a2 = temp_a0;
    p->a8 = temp_v1;
    p->aa = temp_a0;
}

void gfx_cam_flush_state(void) {
    t64rq_flush_display_lists();
}

Gfx *gfx_cam_emit_setup_dl(Gfx *gdl) {
    extern void guPerspective(void *, u16 *, s32, s32, f32, f32, f32);

    extern S80131550 g_gfx_camera_state;

    Gfx *saved = NULL;
    S80131550 *s = &g_gfx_camera_state;

    if (gdl == NULL) {
        gdl = g_game_state.f18200;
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
        _g->w1 = (u32)&s->fA0;
    }
    guPerspective(&s->fB0, &s->f1C0, s->f1B0, s->f1BC, s->f1B4, s->f1B8, k_gfx_cam_persp_scale);
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDA380007;
        _g->w1 = (u32)&s->fB0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDB0E0000;
        _g->w1 = s->f1C0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDA380003;
        _g->w1 = (u32)&s->fF0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFCFFFFFF;
        _g->w1 = 0xFFFE793C;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDA380005;
        _g->w1 = (u32)&s->f40;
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
    if (s->f1E0 != 0) {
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
        g_game_state.f18200 = gdl;
        t64rq_begin_frame_queues();
    }
    return gdl;
}
