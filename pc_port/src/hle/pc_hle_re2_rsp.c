/* pc_hle_re2_rsp.c — Native C HLE for RE2 N64's 5 custom RSP pixel tasks:
 *
 *   1. 0x00031460 (ovl01): scale_blit  — BGR24 JPEG background -> scaled RGBA5551
 *   2. 0x00184060 (ovl02): yuv2rgb_16  — FMV YUV420 -> RGBA5551 (4 rows/slice)
 *   3. 0x00184470 (ovl02): yuv2rgb_32  — FMV YUV420 -> RGBA8888 (2 rows/slice)
 *   4. 0x001847e0 (ovl02): fb_blend_16 — FMV 50/50 temporal blend (RGBA5551)
 *   5. 0x00184970 (ovl02): fb_blend_32 — FMV 50/50 temporal blend (RGBA8888)
 *
 * Parameter blocks are populated by decomp/src/game/sys/fmv_rsp_video.c in
 * host-endian u32 fields inside guest RDRAM. Pixel buffers in RDRAM are written
 * in N64 big-endian RGBA5551 (u16 BE) / RGBA8888 (u32 BE) format so S2DEX2,
 * RDP, and RT64 consume them identically to retail hardware.
 */
#include "pc_guestmem.h"
#include "pc_config.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RE2_UCODE_SCALE_BLIT_PHYS   0x00031460u
#define RE2_UCODE_YUV2RGB_16_PHYS   0x00184060u
#define RE2_UCODE_YUV2RGB_32_PHYS   0x00184470u
#define RE2_UCODE_FB_BLEND_16_PHYS  0x001847e0u
#define RE2_UCODE_FB_BLEND_32_PHYS  0x00184970u

static inline uint8_t clamp_u8(int32_t v)
{
    if (v < 0) return 0;
    if (v > 255) return 255;
    return (uint8_t)v;
}

static inline uint16_t pack_rgba5551(uint8_t r, uint8_t g, uint8_t b)
{
    return (uint16_t)((((uint16_t)(r >> 3)) << 11) |
                      (((uint16_t)(g >> 3)) << 6)  |
                      (((uint16_t)(b >> 3)) << 1)  |
                      1u);
}

/* 2x2 ordered Bayer dither for 8-bit -> 5-bit RGBA5551 quantization:
 * removes 15-bit banding in smooth gradients (title eye, dark rooms) while
 * staying subtle and deterministic. */
static inline uint16_t pack_rgba5551_dither(uint8_t r, uint8_t g, uint8_t b, uint32_t x, uint32_t y)
{
    static const int8_t kBayer2x2[2][2] = { { 1, 5 }, { 7, 3 } };
    int32_t d = kBayer2x2[y & 1u][x & 1u];
    uint32_t r5 = (uint32_t)clamp_u8((int32_t)r + d) >> 3;
    uint32_t g5 = (uint32_t)clamp_u8((int32_t)g + d) >> 3;
    uint32_t b5 = (uint32_t)clamp_u8((int32_t)b + d) >> 3;
    return (uint16_t)((r5 << 11) | (g5 << 6) | (b5 << 1) | 1u);
}

/* Edge-preserving 8x8 JPEG block-boundary deblock on BGR24 source texel.
 * Softens 8x8 DCT seam discontinuities when |delta| <= 20 while preserving
 * real artwork edges. */
static inline void sample_bgr24_deblock(const uint8_t *src, uint32_t src_w, uint32_t src_stride,
                                        uint32_t sx, uint32_t sy, int allow_down, uint8_t out_bgr[3])
{
    const uint8_t *row = src + (size_t)sy * src_stride;
    const uint8_t *p = row + sx * 3u;
    int32_t c0 = p[0], c1 = p[1], c2 = p[2];

    /* Horizontal 8x8 block boundary */
    const uint8_t *hn = NULL;
    if ((sx & 7u) == 0u && sx > 0u) {
        hn = p - 3u;
    } else if ((sx & 7u) == 7u && sx + 1u < src_w) {
        hn = p + 3u;
    }
    if (hn) {
        int32_t d0 = (int32_t)hn[0] - c0;
        int32_t d1 = (int32_t)hn[1] - c1;
        int32_t d2 = (int32_t)hn[2] - c2;
        if (d0 >= -20 && d0 <= 20 && d1 >= -20 && d1 <= 20 && d2 >= -20 && d2 <= 20) {
            c0 += (d0 + (d0 >= 0 ? 1 : -1)) / 3;
            c1 += (d1 + (d1 >= 0 ? 1 : -1)) / 3;
            c2 += (d2 + (d2 >= 0 ? 1 : -1)) / 3;
        }
    }

    /* Vertical 8x8 block boundary */
    const uint8_t *vn = NULL;
    if ((sy & 7u) == 0u && sy > 0u) {
        vn = p - src_stride;
    } else if ((sy & 7u) == 7u && allow_down) {
        vn = p + src_stride;
    }
    if (vn) {
        int32_t d0 = (int32_t)vn[0] - c0;
        int32_t d1 = (int32_t)vn[1] - c1;
        int32_t d2 = (int32_t)vn[2] - c2;
        if (d0 >= -20 && d0 <= 20 && d1 >= -20 && d1 <= 20 && d2 >= -20 && d2 <= 20) {
            c0 += (d0 + (d0 >= 0 ? 1 : -1)) / 3;
            c1 += (d1 + (d1 >= 0 ? 1 : -1)) / 3;
            c2 += (d2 + (d2 >= 0 ? 1 : -1)) / 3;
        }
    }

    out_bgr[0] = clamp_u8(c0);
    out_bgr[1] = clamp_u8(c1);
    out_bgr[2] = clamp_u8(c2);
}

static inline void store_be16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)(v & 0xFFu);
}

/* Direct VI framebuffer pixel accessors (RT64 Framebuffer::copyRAMToNativeAndChanges
 * applies _byteswap_ulong to every 32-bit RDRAM word before decoding RGBA16/RGBA32). */
static inline void store_vi16(uint8_t *row, uint32_t x, uint16_t v)
{
    uint32_t off = (x ^ 1u) * 2u;
    memcpy(row + off, &v, 2);
}

static inline uint16_t load_vi16(const uint8_t *row, uint32_t x)
{
    uint32_t off = (x ^ 1u) * 2u;
    uint16_t v;
    memcpy(&v, row + off, 2);
    return v;
}

static inline void store_vi32(uint8_t *row, uint32_t x, uint32_t v)
{
    memcpy(row + x * 4u, &v, 4);
}

/* 1. scale_blit (0x00031460): BGR24 JPEG -> scaled RGBA5551 background buffer */
static void exec_scale_blit(uint32_t params_phys)
{
    typedef struct {
        uint32_t src_addr;
        uint32_t dst_addr;
        uint32_t dst_width;
        uint32_t slice_height;
        uint32_t x_step;
        uint32_t y_step;
        uint32_t dst_pitch;
        uint32_t lut_addr;
        uint32_t src_x_acc;
        uint32_t src_y_acc;
    } ScaleParams;

    const ScaleParams *p = (const ScaleParams *)pc_guest_cptr(0x80000000u | (params_phys & 0x1FFFFFFFu));
    const uint8_t *src = (const uint8_t *)pc_guest_cptr(0x80000000u | (p->src_addr & 0x1FFFFFFFu));
    uint8_t *dst = (uint8_t *)pc_guest_ptr(0x80000000u | (p->dst_addr & 0x1FFFFFFFu));

    uint32_t dst_w = p->dst_width;
    uint32_t slice_h = p->slice_height;
    uint32_t x_step = p->x_step;
    uint32_t y_step = p->y_step;
    uint32_t dst_pitch = p->dst_pitch;
    if (dst_w == 0 || slice_h == 0 || x_step == 0)
        return;

    /* Source JPEG width recovered from 16.16 x_step: (src_w * 65536) / dst_w + 1 */
    uint32_t src_w = (uint32_t)(((uint64_t)(x_step > 0 ? x_step - 1u : 0u) * dst_w + 32768u) >> 16);
    if (src_w == 0) src_w = 320;
    uint32_t src_stride = (src_w * 3u + 3u) & ~3u; /* jpeg_dest.c pads row_width to 4B */

    uint32_t y_acc = p->src_y_acc;
    for (uint32_t dy = 0; dy < slice_h; dy++) {
        uint32_t sy = y_acc >> 16;
        uint32_t fy = (y_acc >> 8) & 0xFFu;
        int allow_down = (dy + 1u < slice_h);
        uint32_t sy1 = (fy != 0u || allow_down) ? (sy + 1u) : sy;
        uint8_t *out = dst + (size_t)dy * dst_pitch;

        uint32_t x_acc = p->src_x_acc;
        for (uint32_t dx = 0; dx < dst_w; dx++) {
            uint32_t sx = x_acc >> 16;
            uint32_t fx = (x_acc >> 8) & 0xFFu;
            if (sx >= src_w) sx = src_w - 1u;
            uint32_t sx1 = (sx + 1u < src_w) ? (sx + 1u) : sx;

            uint8_t p00[3], p01[3], p10[3], p11[3];
            sample_bgr24_deblock(src, src_w, src_stride, sx, sy, allow_down, p00);
            if (fx != 0u) {
                sample_bgr24_deblock(src, src_w, src_stride, sx1, sy, allow_down, p01);
            } else {
                p01[0] = p00[0]; p01[1] = p00[1]; p01[2] = p00[2];
            }
            if (fy != 0u) {
                sample_bgr24_deblock(src, src_w, src_stride, sx, sy1, (dy + 2u < slice_h), p10);
                if (fx != 0u) {
                    sample_bgr24_deblock(src, src_w, src_stride, sx1, sy1, (dy + 2u < slice_h), p11);
                } else {
                    p11[0] = p10[0]; p11[1] = p10[1]; p11[2] = p10[2];
                }
            } else {
                p10[0] = p00[0]; p10[1] = p00[1]; p10[2] = p00[2];
                p11[0] = p01[0]; p11[1] = p01[1]; p11[2] = p01[2];
            }

            /* Rounded bilinear blend on BGR24 (dst[2]=R, dst[1]=G, dst[0]=B per jpeg_dest.c) */
            uint32_t w00 = (256u - fx) * (256u - fy);
            uint32_t w01 = fx * (256u - fy);
            uint32_t w10 = (256u - fx) * fy;
            uint32_t w11 = fx * fy;

            uint8_t b = (uint8_t)((p00[0] * w00 + p01[0] * w01 + p10[0] * w10 + p11[0] * w11 + 32768u) >> 16);
            uint8_t g = (uint8_t)((p00[1] * w00 + p01[1] * w01 + p10[1] * w10 + p11[1] * w11 + 32768u) >> 16);
            uint8_t r = (uint8_t)((p00[2] * w00 + p01[2] * w01 + p10[2] * w10 + p11[2] * w11 + 32768u) >> 16);

            store_be16(out + dx * 2u, pack_rgba5551_dither(r, g, b, dx, dy));
            x_acc += x_step;
        }
        y_acc += y_step;
    }
}

/* Adaptive 8x8 MPEG-1/2 block-boundary deblocking + centered 4:2:0 bilinear chroma.
 * RE2 N64 encodes all FMVs as 240x120 4:2:0 MPEG-1 at very low bitrate to fit on a
 * 64 MiB cartridge, creating heavy 8x8 luma and 16x16 chroma macroblock squares.
 * Post-processing operates on private scratch copies (never mutating live MPEG
 * reference planes in guest RDRAM) and is bypassed when Scaling Filter = Nearest. */
static inline int32_t mpeg_div8_round(int32_t v)
{
    return (v >= 0) ? ((v + 4) >> 3) : -((-v + 4) >> 3);
}

static void deblock_mpeg_line(uint8_t *buf, size_t stride, uint32_t len,
                              int32_t t_flat, int32_t t_strong, int32_t t_norm)
{
    for (uint32_t b = 8u; b + 3u < len; b += 8u) {
        int32_t p3 = buf[(size_t)(b - 4u) * stride];
        int32_t p2 = buf[(size_t)(b - 3u) * stride];
        int32_t p1 = buf[(size_t)(b - 2u) * stride];
        int32_t p0 = buf[(size_t)(b - 1u) * stride];
        int32_t q0 = buf[(size_t)(b + 0u) * stride];
        int32_t q1 = buf[(size_t)(b + 1u) * stride];
        int32_t q2 = buf[(size_t)(b + 2u) * stride];
        int32_t q3 = buf[(size_t)(b + 3u) * stride];

        int32_t diff = q0 - p0;
        int32_t adiff = (diff >= 0) ? diff : -diff;
        if (adiff == 0)
            continue;

        int32_t ap0 = (p0 >= p1) ? (p0 - p1) : (p1 - p0);
        int32_t ap1 = (p1 >= p2) ? (p1 - p2) : (p2 - p1);
        int32_t ap2 = (p2 >= p3) ? (p2 - p3) : (p3 - p2);
        int32_t aq0 = (q0 >= q1) ? (q0 - q1) : (q1 - q0);
        int32_t aq1 = (q1 >= q2) ? (q1 - q2) : (q2 - q1);
        int32_t aq2 = (q2 >= q3) ? (q2 - q3) : (q3 - q2);

        if (ap0 <= t_flat && aq0 <= t_flat && adiff <= t_strong) {
            int32_t d3 = mpeg_div8_round(diff * 3);
            buf[(size_t)(b - 1u) * stride] = clamp_u8(p0 + d3);
            buf[(size_t)(b + 0u) * stride] = clamp_u8(q0 - d3);
            if (ap1 <= t_flat && aq1 <= t_flat) {
                int32_t d2 = mpeg_div8_round(diff * 2);
                int32_t d1 = mpeg_div8_round(diff);
                buf[(size_t)(b - 2u) * stride] = clamp_u8(p1 + d2);
                buf[(size_t)(b + 1u) * stride] = clamp_u8(q1 - d2);
                if (ap2 <= t_flat)
                    buf[(size_t)(b - 3u) * stride] = clamp_u8(p2 + d1);
                if (aq2 <= t_flat)
                    buf[(size_t)(b + 2u) * stride] = clamp_u8(q2 - d1);
            } else {
                int32_t d1 = mpeg_div8_round(diff);
                buf[(size_t)(b - 2u) * stride] = clamp_u8(p1 + d1);
                buf[(size_t)(b + 1u) * stride] = clamp_u8(q1 - d1);
            }
        } else if (adiff <= t_norm) {
            int32_t d = mpeg_div8_round(4 * diff + (p1 - q1));
            int32_t tc = t_norm >> 2;
            if (d > tc) d = tc;
            else if (d < -tc) d = -tc;
            buf[(size_t)(b - 1u) * stride] = clamp_u8(p0 + d);
            buf[(size_t)(b + 0u) * stride] = clamp_u8(q0 - d);
            if (ap0 <= t_flat)
                buf[(size_t)(b - 2u) * stride] = clamp_u8(p1 + (d / 2));
            if (aq0 <= t_flat)
                buf[(size_t)(b + 1u) * stride] = clamp_u8(q1 - (d / 2));
        }
    }
}

static void deblock_mpeg_plane(uint8_t *buf, uint32_t w, uint32_t h,
                               int32_t t_flat, int32_t t_strong, int32_t t_norm)
{
    for (uint32_t y = 0; y < h; y++)
        deblock_mpeg_line(buf + (size_t)y * w, 1u, w, t_flat, t_strong, t_norm);
    for (uint32_t x = 0; x < w; x++)
        deblock_mpeg_line(buf + x, w, h, t_flat, t_strong, t_norm);
}

static void bilateral_chroma_3x3(const uint8_t *src, uint8_t *dst,
                                 uint32_t w, uint32_t h, int32_t thresh)
{
    memcpy(dst, src, (size_t)w * h);
    if (w < 3u || h < 3u)
        return;
    for (uint32_t y = 1u; y + 1u < h; y++) {
        const uint8_t *rm = src + (size_t)(y - 1u) * w;
        const uint8_t *r0 = src + (size_t)y * w;
        const uint8_t *rp = src + (size_t)(y + 1u) * w;
        uint8_t *out = dst + (size_t)y * w;
        for (uint32_t x = 1u; x + 1u < w; x++) {
            int32_t c = r0[x];
            int32_t acc = c * 4;
            int32_t wt = 4;
            int32_t n[8] = {
                rm[x], rp[x], r0[x - 1u], r0[x + 1u],
                rm[x - 1u], rm[x + 1u], rp[x - 1u], rp[x + 1u]
            };
            for (int k = 0; k < 8; k++) {
                int32_t d = n[k] - c;
                if (d >= -thresh && d <= thresh) {
                    int32_t kw = (k < 4) ? 2 : 1;
                    acc += n[k] * kw;
                    wt += kw;
                }
            }
            out[x] = (uint8_t)((acc + (wt >> 1)) / wt);
        }
    }
}

/* 2 & 3. yuv2rgb_16 (0x00184060) & yuv2rgb_32 (0x00184470) */
static void exec_yuv2rgb(uint32_t params_phys, int is_32bpp)
{
    typedef struct {
        uint32_t y_addr;
        uint32_t u_addr;
        uint32_t v_addr;
        uint32_t fb_addr;
        uint32_t src_width;
        uint32_t src_height;
        uint32_t rows_per_slice;
        uint32_t slice_count;
        uint32_t dma_ctrl;
        uint32_t dst_stride;
    } YuvParams;

    const YuvParams *p = (const YuvParams *)pc_guest_cptr(0x80000000u | (params_phys & 0x1FFFFFFFu));
    const uint8_t *yp = (const uint8_t *)pc_guest_cptr(0x80000000u | (p->y_addr & 0x1FFFFFFFu));
    const uint8_t *up = (const uint8_t *)pc_guest_cptr(0x80000000u | (p->u_addr & 0x1FFFFFFFu));
    const uint8_t *vp = (const uint8_t *)pc_guest_cptr(0x80000000u | (p->v_addr & 0x1FFFFFFFu));
    uint8_t *fb = (uint8_t *)pc_guest_ptr(0x80000000u | (p->fb_addr & 0x1FFFFFFFu));

    uint32_t w = p->src_width;
    uint32_t h = p->src_height;
    uint32_t fb_w = p->dst_stride >> 3; /* fmvrsp_config_yuv2rgb sets dst_stride = fb_width << 3 */
    if (fb_w == 0) fb_w = w;
    uint32_t uv_w = w >> 1;
    uint32_t uv_h = h >> 1;
    uint32_t row_bytes = fb_w * (is_32bpp ? 4u : 2u);
    static int s_verbose = -1;
    static unsigned s_yuv_cnt = 0;
    if (s_verbose < 0) s_verbose = (getenv("RE2_VERBOSE") != NULL);
    s_yuv_cnt++;
    if (s_verbose && (s_yuv_cnt <= 5 || (s_yuv_cnt % 20) == 0)) {
        uint8_t ymin = 255, ymax = 0;
        for (uint32_t k = 0; k < w * h; k += 17) {
            if (yp[k] < ymin) ymin = yp[k];
            if (yp[k] > ymax) ymax = yp[k];
        }
        fprintf(stderr, "[re2_rsp] yuv2rgb #%u %ux%u fb_w=%u 32b=%d fb=0x%08x Y=[%u..%u] U0=%u V0=%u\n",
                s_yuv_cnt, w, h, fb_w, is_32bpp, p->fb_addr, ymin, ymax, up[0], vp[0]);
    }

    /* Post-process into private scratch copies unless user requested raw Nearest pixels. */
    static uint8_t s_y_tmp[320 * 240];
    static uint8_t s_u_tmp[160 * 120];
    static uint8_t s_v_tmp[160 * 120];
    static uint8_t s_u_flt[160 * 120];
    static uint8_t s_v_flt[160 * 120];
    const uint8_t *y_src = yp;
    const uint8_t *u_src = up;
    const uint8_t *v_src = vp;
    int smooth_fmv = (pc_scaling_filter_mode() != 2) &&
                     (w >= 16u && h >= 16u && uv_w >= 8u && uv_h >= 8u) &&
                     ((size_t)w * h <= sizeof(s_y_tmp)) &&
                     ((size_t)uv_w * uv_h <= sizeof(s_u_tmp));
    if (smooth_fmv) {
        memcpy(s_y_tmp, yp, (size_t)w * h);
        memcpy(s_u_tmp, up, (size_t)uv_w * uv_h);
        memcpy(s_v_tmp, vp, (size_t)uv_w * uv_h);
        deblock_mpeg_plane(s_y_tmp, w, h, 20, 48, 40);
        deblock_mpeg_plane(s_u_tmp, uv_w, uv_h, 24, 56, 48);
        deblock_mpeg_plane(s_v_tmp, uv_w, uv_h, 24, 56, 48);
        bilateral_chroma_3x3(s_u_tmp, s_u_flt, uv_w, uv_h, 16);
        bilateral_chroma_3x3(s_v_tmp, s_v_flt, uv_w, uv_h, 16);
        y_src = s_y_tmp;
        u_src = s_u_flt;
        v_src = s_v_flt;
    }

    for (uint32_t y = 0; y < h; y++) {
        const uint8_t *yrow = y_src + (size_t)y * w;
        uint32_t cy0 = y >> 1;
        uint32_t cy1 = cy0;
        if (smooth_fmv) {
            if ((y & 1u) == 0u) {
                if (cy0 > 0u) cy1 = cy0 - 1u;
            } else {
                if (cy0 + 1u < uv_h) cy1 = cy0 + 1u;
            }
        }
        const uint8_t *urow0 = u_src + (size_t)cy0 * uv_w;
        const uint8_t *urow1 = u_src + (size_t)cy1 * uv_w;
        const uint8_t *vrow0 = v_src + (size_t)cy0 * uv_w;
        const uint8_t *vrow1 = v_src + (size_t)cy1 * uv_w;
        uint8_t *dst = fb + (size_t)y * row_bytes;
        for (uint32_t x = 0; x < w; x++) {
            int32_t cy = (int32_t)yrow[x] - 16;
            int32_t cu, cv;
            uint32_t cx0 = x >> 1;
            if (smooth_fmv) {
                /* Centered MPEG-1 4:2:0 9:3:3:1 bilinear chroma upsampling */
                uint32_t cx1 = cx0;
                if ((x & 1u) == 0u) {
                    if (cx0 > 0u) cx1 = cx0 - 1u;
                } else {
                    if (cx0 + 1u < uv_w) cx1 = cx0 + 1u;
                }
                int32_t u = (9 * urow0[cx0] + 3 * urow0[cx1] + 3 * urow1[cx0] + urow1[cx1] + 8) >> 4;
                int32_t v = (9 * vrow0[cx0] + 3 * vrow0[cx1] + 3 * vrow1[cx0] + vrow1[cx1] + 8) >> 4;
                cu = u - 128;
                cv = v - 128;
            } else {
                cu = (int32_t)urow0[cx0] - 128;
                cv = (int32_t)vrow0[cx0] - 128;
            }
            int32_t c298 = 298 * cy + 128;
            uint8_t r = clamp_u8((c298 + 409 * cv) >> 8);
            uint8_t g = clamp_u8((c298 - 100 * cu - 208 * cv) >> 8);
            uint8_t b = clamp_u8((c298 + 516 * cu) >> 8);
            if (is_32bpp) {
                store_vi32(dst, x, ((uint32_t)r << 24) | ((uint32_t)g << 16) | ((uint32_t)b << 8) | 0xFFu);
            } else if (smooth_fmv) {
                store_vi16(dst, x, pack_rgba5551_dither(r, g, b, x, y));
            } else {
                store_vi16(dst, x, pack_rgba5551(r, g, b));
            }
        }
    }

    /* Clear 4 guard scanlines immediately below the decoded FMV rows (y = h..h+3)
     * across the full framebuffer stride. N64 FMV VI mode sets ORIGIN to row 2
     * and V_START..V_END = 157 lines at Y_SCALE = 0x300 (0.75), so the VI
     * bilinear filter taps row h (row 120) at the bottom edge — which otherwise
     * still holds stale 16-bpp RGBA5551 pixels from the prior screen (appearing
     * as bright green/magenta glitches when read as 32-bpp RGBA8888). */
    {
        uint32_t bpp = is_32bpp ? 4u : 2u;
        uint32_t left_pad = (fb_w > w) ? ((fb_w - w) >> 1) : 0u;
        uint32_t fb_phys = p->fb_addr & 0x1FFFFFFFu;
        uint32_t row0_phys = (fb_phys >= left_pad * bpp) ? (fb_phys - left_pad * bpp) : fb_phys;
        uint32_t guard_phys = row0_phys + h * row_bytes;
        uint32_t guard_bytes = 4u * row_bytes;
        if (guard_phys + guard_bytes <= 0x00800000u) {
            uint8_t *guard_ptr = (uint8_t *)pc_guest_ptr(0x80000000u | guard_phys);
            memset(guard_ptr, 0, guard_bytes);
        }
    }
}

/* 4 & 5. fb_blend_16 (0x001847e0) & fb_blend_32 (0x00184970) */
static void exec_fb_blend(uint32_t params_phys, int is_32bpp)
{
    typedef struct {
        uint32_t src_fb_addr;
        uint32_t dst_fb_addr;
        uint32_t src_slice_bytes;
        uint32_t lines_per_slice;
        uint32_t slice_count;
        uint32_t rem_lines;
        uint32_t dma_ctrl;
        uint32_t dst_slice_bytes;
    } BlendParams;

    const BlendParams *p = (const BlendParams *)pc_guest_cptr(0x80000000u | (params_phys & 0x1FFFFFFFu));
    const uint8_t *src = (const uint8_t *)pc_guest_cptr(0x80000000u | (p->src_fb_addr & 0x1FFFFFFFu));
    uint8_t *dst = (uint8_t *)pc_guest_ptr(0x80000000u | (p->dst_fb_addr & 0x1FFFFFFFu));

    uint32_t total_lines = p->slice_count * p->lines_per_slice + p->rem_lines;
    if (p->lines_per_slice == 0 || total_lines == 0)
        return;
    uint32_t bpp = is_32bpp ? 4u : 2u;
    uint32_t src_row_bytes = p->src_slice_bytes / p->lines_per_slice;
    uint32_t dst_row_bytes = p->dst_slice_bytes / p->lines_per_slice;
    uint32_t w = src_row_bytes / bpp;

    for (uint32_t y = 0; y < total_lines; y++) {
        const uint8_t *srow = src + (size_t)y * dst_row_bytes;
        uint8_t *drow = dst + (size_t)y * dst_row_bytes;
        if (is_32bpp) {
            for (uint32_t x = 0; x < w * 4u; x++) {
                drow[x] = (uint8_t)(((uint32_t)srow[x] + (uint32_t)drow[x]) >> 1);
            }
        } else {
            for (uint32_t x = 0; x < w; x++) {
                uint16_t a = load_vi16(srow, x);
                uint16_t b = load_vi16(drow, x);
                uint16_t r = (uint16_t)((((a >> 11) & 31u) + ((b >> 11) & 31u)) >> 1);
                uint16_t g = (uint16_t)((((a >> 6)  & 31u) + ((b >> 6)  & 31u)) >> 1);
                uint16_t bl = (uint16_t)((((a >> 1) & 31u) + ((b >> 1)  & 31u)) >> 1);
                store_vi16(drow, x, (uint16_t)((r << 11) | (g << 6) | (bl << 1) | 1u));
            }
        }
    }
}

/* Dispatch entry point called from __wrap___osSpSetStatus when task_type == 1.
 * Returns 1 if ucode_phys matched one of the 5 custom RE2 RSP pixel tasks
 * (and executed it), or 0 if it is a normal S2DEX2/F3DEX2.Rej display list. */
int pc_re2_try_exec_custom_rsp(uint32_t ucode_phys, uint32_t ucode_data_phys)
{
    uint32_t up = ucode_phys & 0x1FFFFFFFu;
    switch (up) {
    case RE2_UCODE_SCALE_BLIT_PHYS:
        exec_scale_blit(ucode_data_phys);
        return 1;
    case RE2_UCODE_YUV2RGB_16_PHYS:
        exec_yuv2rgb(ucode_data_phys, 0);
        return 1;
    case RE2_UCODE_YUV2RGB_32_PHYS:
        exec_yuv2rgb(ucode_data_phys, 1);
        return 1;
    case RE2_UCODE_FB_BLEND_16_PHYS:
        exec_fb_blend(ucode_data_phys, 0);
        return 1;
    case RE2_UCODE_FB_BLEND_32_PHYS:
        exec_fb_blend(ucode_data_phys, 1);
        return 1;
    default:
        return 0;
    }
}
