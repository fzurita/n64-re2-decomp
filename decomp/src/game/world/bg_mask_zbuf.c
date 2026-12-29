/* game/world/bg_mask_zbuf.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define BGMASK_SYS_FLAG_ENABLED     0x40000000
#define BGMASK_SYS_FLAG_MASK        0x40200000
#define BGMASK_HDR_ALIGN_PAD        0x13
#define BGMASK_FLAG_ALPHA_OVERLAY   0x8000
#define BGMASK_RLE_SKIP_BIT         0x80
#define BGMASK_DEFAULT_ALPHA        0x100
#define BGMASK_DEPTH_NEAR_MIN_D     512.0
#define BGMASK_DEPTH_NEAR_MIN_F     512.0f
#define BGMASK_DEPTH_NEAR_MIN       512
#define BGMASK_PROJ_Z_SCALE_F       16352.0f
#define BGMASK_PALETTE_ENTRIES      256

#define RDP_Z_RANGE_EXP0_MAX        0x1FFFFU
#define RDP_Z_RANGE_EXP1_MAX        0x2FFFFU
#define RDP_Z_RANGE_EXP2_MAX        0x37FFFU
#define RDP_Z_RANGE_EXP3_MAX        0x3BFFFU
#define RDP_Z_RANGE_EXP4_MAX        0x3DFFFU
#define RDP_Z_RANGE_EXP5_MAX        0x3EFFFU
#define RDP_Z_RANGE_EXP6_MAX        0x3F7FFU
#define RDP_Z_MANTISSA_MASK         0x7FF
#define RDP_Z_EXPONENT_SHIFT        13

#define PR2_MASK_X_HI_MASK          0xC000
#define PR2_MASK_Y_HI_MASK          0x2000
#define PR2_MASK_DEPTH_MASK         0x1FFF
#define PR2_MASK_OUT_HDR_SIZE       12

typedef struct {
    u8 pad0[0x1C];
    s32 mask_ptr;
} RdtCamEntry;
typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(RdtCamEntry) cam_table;
} RdtHeader;
typedef struct {
    u8 pad0[0x18204];
    s32 gfx_dl_ptr;
    u8 pad18208[0x74];
    F5_PTR_CELL(RdtHeader) rdt_hdr;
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
    F5_PTR_CELL(u8) mask_data;
} CamMaskEntry;
typedef struct {
    u8 pad00[0x24];
    F5_PTR_CELL(CamMaskEntry) cam_entries;
} RdtCamHeader;
typedef struct {
    u8 pad00[0x1827C];
    F5_PTR_CELL(RdtCamHeader) rdt_hdr;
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
extern F5_PTR_CELL(u16) g_gfx_bg_zbuf_scratch_addr;
extern u32 g_n64_sched_vi_width;
extern u32 g_n64_sched_vi_height;
extern u16 g_bgmask_src_width;
extern u16 g_bgmask_src_height;
extern f32 g_bgmask_scale_x;
extern f32 g_bgmask_scale_y;
extern u8 g_game_state[];
extern BgMaskFlagBits g_bg_mask_cam_flags[];
extern F5_PTR_CELL(BgMaskOverlayItem) g_bgmask_overlay_ptrs[];
extern s32 g_bgmask_overlay_count;
extern BgMaskRenderCtx g_bgmask_render_state;

extern void prim_reset_rdp_cache(void);
extern void *prim_draw_poly_ft4_quad(void *, BgMaskQuadPrim *, u8);
extern s32 bitflag_test(void *, u32);

void bg_mask_draw_alpha_overlays(void) {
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
    if (g_bgmask_render_state.pal_addr != 0 && (((GameStateBgMask *)g_game_state)->sys_flags & BGMASK_SYS_FLAG_ENABLED)) {
        s16 cam = ((GameStateBgMask *)g_game_state)->cam_id;
        aligned = F5_PTR_GET(F5_PTR_GET(((GameStateBgMask *)g_game_state)->rdt_hdr, RdtHeader)->cam_table, RdtCamEntry)[cam].mask_ptr;
        if (aligned != (u32)-1) {
            flags = &g_bg_mask_cam_flags[cam];
            i = 0;
            for (;;) {
                r = &g_bgmask_render_state;
                q = &g_bg_mask_overlay_quad;
                if (i >= g_bgmask_overlay_count) {
                    return;
                }
                p = F5_PTR_GET(g_bgmask_overlay_ptrs[i], BgMaskOverlayItem);
                if (p != NULL) {
                    aligned = (F5_PTR_ADDR(p) + BGMASK_HDR_ALIGN_PAD) & ~7;
                    if (bitflag_test(flags, p->id_flags & S16_MAX_VAL) != 0) {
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
                        ((GameStateBgMask *)g_game_state)->gfx_dl_ptr = F5_PTR_ADDR(prim_draw_poly_ft4_quad(F5_PTR(void, ((GameStateBgMask *)g_game_state)->gfx_dl_ptr), &g_bg_mask_overlay_quad, 1));
                    }
                }
                i++;
            }
        }
    }
}

u16 bg_mask_encode_rdp_z(u32 raw_z) {
    s32 mantissa;
    s32 exponent;
    s32 res;

    exponent = 0;
    if (raw_z <= RDP_Z_RANGE_EXP0_MAX) {
        mantissa = (raw_z >> 6) & RDP_Z_MANTISSA_MASK;
    } else {
        exponent = 1;
        if (raw_z <= RDP_Z_RANGE_EXP1_MAX) {
            mantissa = (raw_z >> 5) & RDP_Z_MANTISSA_MASK;
        } else {
            exponent = 2;
            if (raw_z <= RDP_Z_RANGE_EXP2_MAX) {
                mantissa = (raw_z >> 4) & RDP_Z_MANTISSA_MASK;
            } else {
                exponent = 3;
                if (raw_z <= RDP_Z_RANGE_EXP3_MAX) {
                    mantissa = (raw_z >> 3) & RDP_Z_MANTISSA_MASK;
                } else {
                    exponent = 4;
                    if (raw_z <= RDP_Z_RANGE_EXP4_MAX) {
                        mantissa = (raw_z >> 2) & RDP_Z_MANTISSA_MASK;
                    } else {
                        exponent = 5;
                        if (raw_z <= RDP_Z_RANGE_EXP5_MAX) {
                            mantissa = (raw_z >> 1) & RDP_Z_MANTISSA_MASK;
                        } else {
                            exponent = 6;
                            if (raw_z > RDP_Z_RANGE_EXP6_MAX) {
                                exponent = 7;
                            }
                            mantissa = raw_z & RDP_Z_MANTISSA_MASK;
                        }
                    }
                }
            }
        }
    }
    exponent <<= RDP_Z_EXPONENT_SHIFT;
    res = (mantissa << 2) | exponent;
    if ((raw_z << 1) & 1U) {
        res = (s32)raw_z;
    }
    return res;
}

u16 bg_mask_project_depth_to_z(f32 depth) {
    f32 z;

    depth *= k_bg_mask_depth_scale;
    if (depth < BGMASK_DEPTH_NEAR_MIN_D) {
        depth = BGMASK_DEPTH_NEAR_MIN_F;
    }
    depth = -depth;
    z = (((depth * g_gfx_cam_z_proj_a + g_gfx_cam_z_proj_b) / -depth) * BGMASK_PROJ_Z_SCALE_F) + BGMASK_PROJ_Z_SCALE_F;
    return bg_mask_encode_rdp_z(((s16)z) << 3);
}

void bg_mask_rasterize_zbuf(u8 write_zbuf) {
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

    if ((((GameStateZbuf *)g_game_state)->sys_flags & BGMASK_SYS_FLAG_MASK) != BGMASK_SYS_FLAG_ENABLED) {
        return;
    }

    cam = ((GameStateZbuf *)g_game_state)->cam_id;
    ptr = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(((GameStateZbuf *)g_game_state)->rdt_hdr, RdtCamHeader)->cam_entries, CamMaskEntry)[cam].mask_data, u8);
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

    flag_tbl = (u8 *)&g_bg_mask_cam_flags[cam];
    g_bgmask_scale_x = (f32)g_n64_sched_vi_width / (f32)g_bgmask_src_width;
    g_bgmask_scale_y = (f32)g_n64_sched_vi_height / (f32)g_bgmask_src_height;

    if (write_zbuf != 0) {
        while (1) {
            s32 active;

            if (count-- == 0) {
                break;
            }
            hdr = (MaskHdr *)ptr;
            active = bitflag_test(flag_tbl, (*(u16 *)ptr) & S16_MAX_VAL);
            ptr += sizeof(MaskHdr);
            if (hdr->id_flags & BGMASK_FLAG_ALPHA_OVERLAY) {
                ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
                ptr += (u32)hdr->width * (u32)hdr->height;
            } else {
                u16 z;

                F5_PTR_SET(g_bgmask_overlay_ptrs[count], BgMaskOverlayItem, 0);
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
                        if (run & BGMASK_RLE_SKIP_BIT) {
                            run &= BIT_MASK_7;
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
                                u16 *dst = F5_PTR_GET(g_gfx_bg_zbuf_scratch_addr, u16) + cx + cy * g_n64_sched_vi_width;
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
            if (F5_PTR_ADDR(ptr) & 1) {
                ptr++;
            }
        }
    } else {
        g_bgmask_render_state.alpha = BGMASK_DEFAULT_ALPHA;
        g_bgmask_render_state.pal_addr = 0;
        g_bgmask_render_state.enable = 1;
        g_bgmask_render_state.mode = 1;

        while (count-- != 0) {
            hdr = (MaskHdr *)ptr;
            F5_PTR_SET(g_bgmask_overlay_ptrs[count], BgMaskOverlayItem, (BgMaskOverlayItem *)ptr);
            ptr += sizeof(MaskHdr);
            if (hdr->id_flags & BGMASK_FLAG_ALPHA_OVERLAY) {
                g_bgmask_render_state.pal_addr = 1;
                ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
                ptr += (u32)hdr->width * (u32)hdr->height;
            } else {
                F5_PTR_SET(g_bgmask_overlay_ptrs[count], BgMaskOverlayItem, 0);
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
                        if (run & BGMASK_RLE_SKIP_BIT) {
                            run &= BIT_MASK_7;
                        }
                        x += run;
                    }
                    x = x0;
                    y++;
                }
            }
            if (F5_PTR_ADDR(ptr) & 1) {
                ptr++;
            }
        }

        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
        if (g_bgmask_render_state.pal_addr != 0) {
            g_bgmask_render_state.pal_addr = F5_PTR_ADDR(ptr);
        }
    }
}

s32 bg_mask_unpack_pr2(u8 *buf, s32 src_size) {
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
    src = buf;
    dst = F5_PTR(u8, (F5_PTR_ADDR(src + src_size + 7)) & ~7);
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
        dst += PR2_MASK_OUT_HDR_SIZE;

        {
            u16 tmp = in_hdr->packed_xyz;
            u16 ww = in_hdr->width;
            u16 hh = in_hdr->height;
            x0 = in_hdr->x_lo | ((tmp & PR2_MASK_X_HI_MASK) >> 6);
            x = x0;
            y0 = in_hdr->y_lo | ((tmp & PR2_MASK_Y_HI_MASK) >> 5);
            y = y0;
            z = tmp & PR2_MASK_DEPTH_MASK;
            x_end = ww + x0;
            out_hdr->id_flags = in_hdr->id_flags;
            out_hdr->x = x0;
            out_hdr->y = y0;
            out_hdr->depth = z;
            out_hdr->width = ww;
            out_hdr->height = hh;
            y_end = hh + y0;
        }

        if ((s16)in_hdr->id_flags & BGMASK_FLAG_ALPHA_OVERLAY) {
            s32 zv = (s32)out_hdr->depth << 5;
            has_pal = 1;
            if ((f64)zv < BGMASK_DEPTH_NEAR_MIN_D) {
                zv = BGMASK_DEPTH_NEAR_MIN;
            }
            zv = -zv;
            dst = F5_PTR(u8, (F5_PTR_ADDR(dst + 7)) & ~7);
            out_hdr->depth = (s32)(((((f32)zv * g_gfx_cam_z_proj_a) + g_gfx_cam_z_proj_b) / (f32)(-zv)) * BGMASK_PROJ_Z_SCALE_F + BGMASK_PROJ_Z_SCALE_F);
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
                    run &= BIT_MASK_7;
                    *dst++ = *src++;
                    x += run;
                }
                y++;
                x = x0;
            }
        }
        if (F5_PTR_ADDR(src) & 1) {
            src++;
            dst++;
        }
    }

    if (has_pal != 0) {
        has_pal = BGMASK_PALETTE_ENTRIES;
        dst = F5_PTR(u8, (F5_PTR_ADDR(dst + 7)) & ~7);
        do {
            *(u16 *)dst = *(u16 *)src;
            src += 2;
            dst += 2;
            has_pal--;
        } while (has_pal != 0);
    }

    size = dst - dst_start;
    dst = dst_start;
    src = buf;
    {
        s32 n = size;
        while (--n != -1) {
            *src++ = *dst++;
        }
    }
    return size;
}
