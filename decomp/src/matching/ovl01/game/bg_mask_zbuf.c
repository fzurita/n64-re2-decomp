/* Merged Pure-C TU: ovl01/game/ovl01_mod_136 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
} S_cam;
typedef struct {
    u8 pad0[0x24];
    S_cam *f24;
} S_rdt;
typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
    u8 pad18208[0x74];
    S_rdt *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x7BBC];
    s16 f215FC;
} S_800c76b0;
typedef struct {
    u16 f0;
    u16 f2;
    s16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} S_item;
typedef struct {
    u8 pad0[4];
    u16 f4;
    s16 f6;
    u8 pad8[4];
    s16 fC;
    s16 fE;
    u8 f10;
    u8 pad11[3];
    u16 f14;
    s16 f16;
    u8 pad18;
    u8 f19;
    u16 f1A;
    s16 f1C;
    s16 f1E;
    u8 f20;
    u8 f21;
} S_80111170;
typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    s32 f18;
} S_80139e00;
typedef struct {
    u32 w[4];
} S_flag16;
typedef struct {
    u8 pad00[0x1C];
    u8 *f1C;
} CamMaskEntry;
typedef struct {
    u8 pad00[0x24];
    CamMaskEntry *f24;
} Sub27C;
typedef struct {
    u8 pad00[0x1827C];
    Sub27C *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x7BBC];
    s16 f215FC;
} GlobalC76B0;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    u16 f06;
    u16 f08;
    u16 f0A;
} MaskHdr;
typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
} MaskState;
typedef struct {
    u16 f00;
    u8 f02;
    u8 f03;
    u16 f04;
    u8 f06;
    u8 f07;
} InHdr632d8;
typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0A;
} OutHdr632d8;

extern S_80111170 g_bg_mask_overlay_quad;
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
extern s32 prim_draw_poly_ft4_quad(s32, S_80111170 *, s32);

void bg_mask_draw_alpha_overlays(void) {
    extern s32 bitflag_test(S_flag16 *, u16);
    extern S_800c76b0 g_game_state;
    extern S_flag16 g_bg_mask_cam_flags[];
    extern S_item *g_bgmask_overlay_ptrs[];
    extern s32 g_bgmask_overlay_count;
    extern S_80139e00 g_bgmask_render_state;

    f32 scale = 15.0f / 14.0f;
    S_flag16 *flags;
    s32 i;
    S_item *p;
    u32 aligned;
    u16 w, h;
    s16 x2, y2, y1;
    u16 x1;
    S_80139e00 *r;
    S_80111170 *q;

    prim_reset_rdp_cache();
    if (g_bgmask_render_state.f18 != 0 && (g_game_state.f19A3C & 0x40000000)) {
        s16 cam = g_game_state.f215FC;
        aligned = g_game_state.f1827C->f24[cam].f1C;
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
                    if (bitflag_test(flags, p->f0 & 0x7FFF) != 0) {
                        r->f14 = aligned;
                        w = p->f8;
                        r->f4 = w;
                        do { q->f20 = w; } while (0);
                        q->f10 = w;
                        x2 = p->f2 + (u8)w;
                        q->f1C = x2;
                        q->fC = x2;
                        h = p->fA;
                        r->f8 = h;
                        q->f21 = h;
                        q->f19 = h;
                        y2 = (u32)((f32)(p->f4 + (u8)h) * scale);
                        q->f1E = y2;
                        q->f16 = y2;
                        x1 = p->f2;
                        q->f14 = x1;
                        q->f4 = x1;
                        q->f1A = p->f6;
                        y1 = (u32)((f32)p->f4 * scale);
                        q->fE = y1;
                        q->f6 = y1;
                        g_game_state.f18204 = prim_draw_poly_ft4_quad(g_game_state.f18204, &g_bg_mask_overlay_quad, 1);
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
    extern GlobalC76B0 g_game_state;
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

    if ((g_game_state.f19A3C & 0x40200000) != 0x40000000) {
        return;
    }

    cam = g_game_state.f215FC;
    ptr = g_game_state.f1827C->f24[cam].f1C;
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
            if (hdr->f00 & 0x8000) {
                ptr = (u8 *)(((u32)ptr + 7) & ~7);
                ptr += (u32)hdr->f08 * (u32)hdr->f0A;
            } else {
                u16 z;

                g_bgmask_overlay_ptrs[count] = 0;
                x0 = hdr->f02;
                if (hdr->f02 < 0) {
                    x0 = 0;
                }
                y0 = hdr->f04;
                x = x0;
                if (hdr->f04 < 0) {
                    y0 = 0;
                }
                y = y0;
                z = bg_mask_project_depth_to_z((f32)hdr->f06) | 1;
                x_end = hdr->f08 + x0;
                y_end = hdr->f0A + y0;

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
        g_bgmask_render_state.f0C = 0x100;
        g_bgmask_render_state.f18 = 0;
        g_bgmask_render_state.f10 = 1;
        g_bgmask_render_state.f00 = 1;

        while (count-- != 0) {
            hdr = (MaskHdr *)ptr;
            g_bgmask_overlay_ptrs[count] = ptr;
            ptr += sizeof(MaskHdr);
            if (hdr->f00 & 0x8000) {
                g_bgmask_render_state.f18 = 1;
                ptr = (u8 *)(((u32)ptr + 7) & ~7);
                ptr += (u32)hdr->f08 * (u32)hdr->f0A;
            } else {
                g_bgmask_overlay_ptrs[count] = 0;
                x0 = hdr->f02;
                if (hdr->f02 < 0) {
                    x0 = 0;
                }
                y0 = hdr->f04;
                x = x0;
                if (hdr->f04 < 0) {
                    y0 = 0;
                }
                y = y0;
                x_end = hdr->f08 + x0;
                y_end = hdr->f0A + y0;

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
        if (g_bgmask_render_state.f18 != 0) {
            g_bgmask_render_state.f18 = (u32)ptr;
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
    InHdr632d8 *in_hdr;
    OutHdr632d8 *out_hdr;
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
        in_hdr = (InHdr632d8 *)src;
        src += 8;
        out_hdr = (OutHdr632d8 *)dst;
        dst += 12;

        {
            u16 tmp = in_hdr->f04;
            u16 ww = in_hdr->f06;
            u16 hh = in_hdr->f07;
            x0 = in_hdr->f02 | ((tmp & 0xC000) >> 6);
            x = x0;
            y0 = in_hdr->f03 | ((tmp & 0x2000) >> 5);
            y = y0;
            z = tmp & 0x1FFF;
            x_end = ww + x0;
            out_hdr->f00 = in_hdr->f00;
            out_hdr->f02 = x0;
            out_hdr->f04 = y0;
            out_hdr->f06 = z;
            out_hdr->f08 = ww;
            out_hdr->f0A = hh;
            y_end = hh + y0;
        }

        if ((s16)in_hdr->f00 & 0x8000) {
            s32 zv = (s32)out_hdr->f06 << 5;
            has_pal = 1;
            if ((f64)zv < 512.0) {
                zv = 512;
            }
            zv = -zv;
            dst = (u8 *)(((u32)(dst + 7)) & ~7);
            out_hdr->f06 = (s32)(((((f32)zv * g_gfx_cam_z_proj_a) + g_gfx_cam_z_proj_b) / (f32)(-zv)) * 16352.0f + 16352.0f);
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
