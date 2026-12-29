/* Merged Pure-C TU: ovl01/game/ovl01_mod_136 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x1C];
    s32 mask_ptr;
} RdtCamEntry;
typedef struct {
    u8 pad0[0x24];
    RdtCamEntry *cam_table;
} RdtHeader;
typedef struct {
    u8 pad0[0x18204];
    s32 gfx_dl_ptr;
    u8 pad18208[0x74];
    RdtHeader *rdt_hdr;
    u8 pad18280[0x17BC];
    u32 sys_flags;
    u8 pad19A40[0x7BBC];
    s16 cam_id;
} GameStateBgMask;
typedef struct {
    u16 id_flags;
    u16 x;
    s16 y;
    u16 depth_z;
    u16 width;
    u16 height;
} BgMaskOverlayItem;
typedef struct {
    u8 pad0[4];
    u16 x0;
    s16 y0;
    u8 pad8[4];
    s16 x1;
    s16 y1;
    u8 u1;
    u8 pad11[3];
    u16 x2;
    s16 y2;
    u8 pad18;
    u8 v2;
    u16 depth_z;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
} BgMaskQuadPrim;
typedef struct {
    u32 mode;
    s32 tex_w;
    s32 tex_h;
    u32 alpha;
    u32 enable;
    u32 tex_addr;
    s32 pal_addr;
} BgMaskRenderCtx;
typedef struct {
    u32 w[4];
} BgMaskFlagBits;
typedef struct {
    u8 pad00[0x1C];
    u8 *mask_data;
} CamMaskEntry;
typedef struct {
    u8 pad00[0x24];
    CamMaskEntry *cam_entries;
} RdtCamHeader;
typedef struct {
    u8 pad00[0x1827C];
    RdtCamHeader *rdt_hdr;
    u8 pad18280[0x17BC];
    u32 sys_flags;
    u8 pad19A40[0x7BBC];
    s16 cam_id;
} GameStateZbuf;
typedef struct {
    s16 id_flags;
    s16 x;
    s16 y;
    u16 depth;
    u16 width;
    u16 height;
} MaskHdr;
typedef struct {
    u32 mode;
    u32 tex_w;
    u32 tex_h;
    u32 alpha;
    u32 enable;
    u32 tex_addr;
    u32 pal_addr;
} MaskState;
typedef struct {
    u16 id_flags;
    u8 x_lo;
    u8 y_lo;
    u16 packed_xyz;
    u8 width;
    u8 height;
} Pr2MaskInHdr;
typedef struct {
    u16 id_flags;
    u16 x;
    u16 y;
    u16 depth;
    u16 width;
    u16 height;
} Pr2MaskOutHdr;

extern BgMaskQuadPrim g_bg_mask_overlay_quad;
extern f32 k_bg_mask_depth_scale;
extern f32 g_gfx_cam_z_proj_a;
extern f32 g_gfx_cam_z_proj_b;
extern u16 *g_gfx_bg_zbuf_scratch_addr;
extern u32 g_n64_sched_vi_width;
extern u32 g_n64_sched_vi_height;
extern u16 g_bgmask_src_width;
extern u16 g_bgmask_src_height;
extern f32 g_bgmask_scale_x;
extern f32 g_bgmask_scale_y;

extern void prim_reset_rdp_cache(void);
extern s32 prim_draw_poly_ft4_quad(s32, BgMaskQuadPrim *, s32);

void bg_mask_draw_alpha_overlays(void) {
    extern s32 bitflag_test(BgMaskFlagBits *, u16);
    extern GameStateBgMask g_game_state;
    extern BgMaskFlagBits g_bg_mask_cam_flags[];
    extern BgMaskOverlayItem *g_bgmask_overlay_ptrs[];
    extern s32 g_bgmask_overlay_count;
    extern BgMaskRenderCtx g_bgmask_render_state;

    f32 scale = 15.0f / 14.0f;
    BgMaskFlagBits *flags;
    s32 i;
    BgMaskOverlayItem *p;
    u32 aligned;
    u16 w, h;
    s16 x2, y2, y1;
    u16 x1;
    BgMaskRenderCtx *r;
    BgMaskQuadPrim *q;

    prim_reset_rdp_cache();
    if (g_bgmask_render_state.pal_addr != 0 && (g_game_state.sys_flags & 0x40000000)) {
        s16 cam = g_game_state.cam_id;
        aligned = g_game_state.rdt_hdr->cam_table[cam].mask_ptr;
        if (aligned != (u32)-1) {
            flags = &g_bg_mask_cam_flags[cam];
            i = 0;
            for (;;) {
                r = &g_bgmask_render_state;
                q = &g_bg_mask_overlay_quad;
                if (i >= g_bgmask_overlay_count) {
                    return;
                }
                p = g_bgmask_overlay_ptrs[i];
                if (p != NULL) {
                    aligned = ((u32)p + 0x13) & ~7;
                    if (bitflag_test(flags, p->id_flags & 0x7FFF) != 0) {
                        r->tex_addr = aligned;
                        w = p->width;
                        r->tex_w = w;
                        do { q->u3 = w; } while (0);
                        q->u1 = w;
                        x2 = p->x + (u8)w;
                        q->x3 = x2;
                        q->x1 = x2;
                        h = p->height;
                        r->tex_h = h;
                        q->v3 = h;
                        q->v2 = h;
                        y2 = (u32)((f32)(p->y + (u8)h) * scale);
                        q->y3 = y2;
                        q->y2 = y2;
                        x1 = p->x;
                        q->x2 = x1;
                        q->x0 = x1;
                        q->depth_z = p->depth_z;
                        y1 = (u32)((f32)p->y * scale);
                        q->y1 = y1;
                        q->y0 = y1;
                        g_game_state.gfx_dl_ptr = prim_draw_poly_ft4_quad(g_game_state.gfx_dl_ptr, &g_bg_mask_overlay_quad, 1);
                    }
                }
                i++;
            }
        }
    }
}

u16 bg_mask_encode_rdp_z(u32 arg0) {
    s32 var_v0;
    s32 var_v1;
    s32 res;

    var_v1 = 0;
    if (arg0 <= 0x1FFFFU) {
        var_v0 = (arg0 >> 6) & 0x7FF;
    } else {
        var_v1 = 1;
        if (arg0 <= 0x2FFFFU) {
            var_v0 = (arg0 >> 5) & 0x7FF;
        } else {
            var_v1 = 2;
            if (arg0 <= 0x37FFFU) {
                var_v0 = (arg0 >> 4) & 0x7FF;
            } else {
                var_v1 = 3;
                if (arg0 <= 0x3BFFFU) {
                    var_v0 = (arg0 >> 3) & 0x7FF;
                } else {
                    var_v1 = 4;
                    if (arg0 <= 0x3DFFFU) {
                        var_v0 = (arg0 >> 2) & 0x7FF;
                    } else {
                        var_v1 = 5;
                        if (arg0 <= 0x3EFFFU) {
                            var_v0 = (arg0 >> 1) & 0x7FF;
                        } else {
                            var_v1 = 6;
                            if (arg0 > 0x3F7FFU) {
                                var_v1 = 7;
                            }
                            var_v0 = arg0 & 0x7FF;
                        }
                    }
                }
            }
        }
    }
    var_v1 <<= 0xD;
    res = (var_v0 << 2) | var_v1;
    if ((arg0 << 1) & 1U) {
        res = (s32)arg0;
    }
    return res;
}

u16 bg_mask_project_depth_to_z(f32 arg0) {
    f32 z;

    arg0 *= k_bg_mask_depth_scale;
    if (arg0 < 512.0) {
        arg0 = 512.0f;
    }
    arg0 = -arg0;
    z = (((arg0 * g_gfx_cam_z_proj_a + g_gfx_cam_z_proj_b) / -arg0) * 16352.0f) + 16352.0f;
    return bg_mask_encode_rdp_z(((s16)z) << 3);
}

void bg_mask_rasterize_zbuf(u8 arg0) {
    extern GameStateZbuf g_game_state;
    extern u8 g_bg_mask_cam_flags[][0x10];
    extern u8 *g_bgmask_overlay_ptrs[];
    extern u32 g_bgmask_overlay_count;
    extern MaskState g_bgmask_render_state;
    extern s32 bitflag_test(u8 *, u32);

    s16 cam;
    u16 x;
    u16 y;
    u16 x0;
    u16 y0;
    u16 x_end;
    u16 y_end;
    u8 *ptr;
    u32 count;
    u8 *flag_tbl;
    MaskHdr *hdr;
    u32 run;

    if ((g_game_state.sys_flags & 0x40200000) != 0x40000000) {
        return;
    }

    cam = g_game_state.cam_id;
    ptr = g_game_state.rdt_hdr->cam_entries[cam].mask_data;
    if (ptr == (u8 *)-1) {
        return;
    }

    g_bgmask_src_width = *(u16 *)ptr;
    ptr += 2;
    g_bgmask_src_height = *(u16 *)ptr;
    ptr += 2;
    count = *(u16 *)ptr;
    ptr += 2;
    g_bgmask_overlay_count = count;

    flag_tbl = g_bg_mask_cam_flags[cam];
    g_bgmask_scale_x = (f32)g_n64_sched_vi_width / (f32)g_bgmask_src_width;
    g_bgmask_scale_y = (f32)g_n64_sched_vi_height / (f32)g_bgmask_src_height;

    if (arg0 != 0) {
        while (1) {
            s32 active;

            if (count-- == 0) {
                break;
            }
            hdr = (MaskHdr *)ptr;
            active = bitflag_test(flag_tbl, (*(u16 *)ptr) & 0x7FFF);
            ptr += sizeof(MaskHdr);
            if (hdr->id_flags & 0x8000) {
                ptr = (u8 *)(((u32)ptr + 7) & ~7);
                ptr += (u32)hdr->width * (u32)hdr->height;
            } else {
                u16 z;

                g_bgmask_overlay_ptrs[count] = 0;
                x0 = hdr->x;
                if (hdr->x < 0) {
                    x0 = 0;
                }
                y0 = hdr->y;
                x = x0;
                if (hdr->y < 0) {
                    y0 = 0;
                }
                y = y0;
                z = bg_mask_project_depth_to_z((f32)hdr->depth) | 1;
                x_end = hdr->width + x0;
                y_end = hdr->height + y0;

                while (1) {
                    if (y >= y_end) {
                        break;
                    }
                    while (1) {
                        if (x == x_end) {
                            break;
                        }
                        run = *ptr++;
                        if (run & 0x80) {
                            run &= 0x7F;
                            x += run;
                            continue;
                        }
                        if (active != 0) {
                            u16 cy;
                            u16 sx1;
                            u16 sx0;
                            u16 cx;
                            u16 sy1;
                            u16 sy0;
                            cy = y;
                            sx1 = x + run;
                            sx0 = (u32)(x * g_bgmask_scale_x);
                            cx = sx0;
                            sx1 = (u32)(sx1 * g_bgmask_scale_x);
                            sy1 = (u32)((cy + 1) * g_bgmask_scale_y);
                            sy0 = (u32)(cy * g_bgmask_scale_y);
                            cy = sy0;

                            while (cy++ < sy1) {
                                u16 *dst = g_gfx_bg_zbuf_scratch_addr + cx + cy * g_n64_sched_vi_width;
                                do {
                                    if (z < *dst) {
                                        *dst = z;
                                    }
                                    dst++;
                                } while (cx++ < sx1);
                                cx = sx0;
                            }
                        }
                        x += run;
                        if ((count << 1) & 1U) { u32 t = run; t ^= run + 1; do { t ^= x; } while (0); g_bgmask_overlay_count = t; }
                    }
                    x = x0;
                    y++;
                }
            }
            if ((u32)ptr & 1) {
                ptr++;
            }
        }
    } else {
        g_bgmask_render_state.alpha = 0x100;
        g_bgmask_render_state.pal_addr = 0;
        g_bgmask_render_state.enable = 1;
        g_bgmask_render_state.mode = 1;

        while (count-- != 0) {
            hdr = (MaskHdr *)ptr;
            g_bgmask_overlay_ptrs[count] = ptr;
            ptr += sizeof(MaskHdr);
            if (hdr->id_flags & 0x8000) {
                g_bgmask_render_state.pal_addr = 1;
                ptr = (u8 *)(((u32)ptr + 7) & ~7);
                ptr += (u32)hdr->width * (u32)hdr->height;
            } else {
                g_bgmask_overlay_ptrs[count] = 0;
                x0 = hdr->x;
                if (hdr->x < 0) {
                    x0 = 0;
                }
                y0 = hdr->y;
                x = x0;
                if (hdr->y < 0) {
                    y0 = 0;
                }
                y = y0;
                x_end = hdr->width + x0;
                y_end = hdr->height + y0;

                while (y < y_end) {
                    while (x != x_end) {
                        run = *ptr++;
                        if (run & 0x80) {
                            run &= 0x7F;
                        }
                        x += run;
                    }
                    x = x0;
                    y++;
                }
            }
            if ((u32)ptr & 1) {
                ptr++;
            }
        }

        ptr = (u8 *)(((u32)ptr + 7) & ~7);
        if (g_bgmask_render_state.pal_addr != 0) {
            g_bgmask_render_state.pal_addr = (u32)ptr;
        }
    }
}

s32 bg_mask_unpack_pr2(u8 *arg0, s32 arg1) {
    u8 *src;
    u8 *dst;
    u8 *dst_start;
    s32 cnt;
    u16 has_pal;
    s32 size;
    Pr2MaskInHdr *in_hdr;
    Pr2MaskOutHdr *out_hdr;
    u16 x0, y0, z;
    u16 x, y, x_end, y_end;

    has_pal = 0;
    src = arg0;
    dst = (u8 *)(((u32)(src + arg1 + 7)) & ~7);
    dst_start = dst;

    *(u16 *)dst = *(u16 *)src;
    src += 2;
    dst += 2;
    *(u16 *)dst = *(u16 *)src;
    src += 2;
    dst += 2;
    cnt = *(u16 *)src;
    src += 2;
    *(u16 *)dst = cnt;
    dst += 2;

    while (1) {
        cnt--;
        if (cnt == -1) {
            break;
        }
        in_hdr = (Pr2MaskInHdr *)src;
        src += 8;
        out_hdr = (Pr2MaskOutHdr *)dst;
        dst += 12;

        {
            u16 tmp = in_hdr->packed_xyz;
            u16 ww = in_hdr->width;
            u16 hh = in_hdr->height;
            x0 = in_hdr->x_lo | ((tmp & 0xC000) >> 6);
            x = x0;
            y0 = in_hdr->y_lo | ((tmp & 0x2000) >> 5);
            y = y0;
            z = tmp & 0x1FFF;
            x_end = ww + x0;
            out_hdr->id_flags = in_hdr->id_flags;
            out_hdr->x = x0;
            out_hdr->y = y0;
            out_hdr->depth = z;
            out_hdr->width = ww;
            out_hdr->height = hh;
            y_end = hh + y0;
        }

        if ((s16)in_hdr->id_flags & 0x8000) {
            s32 zv = (s32)out_hdr->depth << 5;
            has_pal = 1;
            if ((f64)zv < 512.0) {
                zv = 512;
            }
            zv = -zv;
            dst = (u8 *)(((u32)(dst + 7)) & ~7);
            out_hdr->depth = (s32)(((((f32)zv * g_gfx_cam_z_proj_a) + g_gfx_cam_z_proj_b) / (f32)(-zv)) * 16352.0f + 16352.0f);
            while (y < y_end) {
                while (x != x_end) {
                    *dst++ = *src++;
                    x++;
                }
                y++;
                x = x0;
            }
        } else {
            while (y < y_end) {
                while (x != x_end) {
                    u32 run = *(u32 *)src >> 24;
                    run &= 0x7F;
                    *dst++ = *src++;
                    x += run;
                }
                y++;
                x = x0;
            }
        }
        if ((u32)src & 1) {
            src++;
            dst++;
        }
    }

    if (has_pal != 0) {
        has_pal = 256;
        dst = (u8 *)(((u32)(dst + 7)) & ~7);
        do {
            *(u16 *)dst = *(u16 *)src;
            src += 2;
            dst += 2;
            has_pal--;
        } while (has_pal != 0);
    }

    size = dst - dst_start;
    dst = dst_start;
    src = arg0;
    {
        s32 n = size;
        while (--n != -1) {
            *src++ = *dst++;
        }
    }
    return size;
}
