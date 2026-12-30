/* PC compat overlay for engine/jpeg_decode.c
 *
 * Replaces the 32-bit-struct IJG libjpeg v5 glue (which mixed 32-bit
 * JpegDecompressLayout offsets with 64-bit jpeglib.h pointers) with direct
 * host-native JFIF decode via stb_image.h, feeding the exact same BGR24 buffer
 * into RE2's retail fmvrsp_dispatch_scale_blit() pipeline!
 */
#include "types.h"
#include "re2_constants.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_STATIC
#define STBI_ONLY_JPEG
#define STBI_NO_STDIO
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

extern s32 g_jpeg_dest_scale_blit_enable;
extern s32 g_n64_sched_vi_width;
extern s32 g_n64_sched_vi_height;
extern s32 k_str_jpeg_src_empty_tag;

extern s32 rom_archive_get_unpacked_size(s32);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern void fmvrsp_dispatch_scale_blit(u32, u32, u32, u32, u32, u32, s32);

/* Dedicated scratch addresses in the unused upper region of our 512 MiB KSEG0
 * mirror (well above RE2's 8 MiB RDRAM [0x80000000..0x80800000) and overlay
 * .data [0x80800000..0x80816880)), so 32-bit guest VA / phys & 0x1FFFFFFF
 * round-trips cleanly through rom_archive_load_entry and fmvrsp_dispatch_scale_blit! */
#define PC_JPEG_RAW_VA 0x80900000u  /* up to 256 KiB compressed JFIF */
#define PC_JPEG_BGR_VA 0x80940000u  /* up to 640*480*3 (~900 KiB) BGR24 */

s32 jpeg_decode_rom_bg(s32 output_dst, s32 rom_entry_id) {
    s32 unpacked_sz = rom_archive_get_unpacked_size(rom_entry_id);
    if (unpacked_sz <= 0) {
        return 1;
    }

    u8 *jpg_buf = (u8 *)(uintptr_t)PC_JPEG_RAW_VA;
    s32 nbytes = rom_archive_load_entry(rom_entry_id, jpg_buf, 0, &k_str_jpeg_src_empty_tag);
    if (nbytes <= 0) {
        return 1;
    }

    int w = 0, h = 0, comp = 0;
    unsigned char *rgb = stbi_load_from_memory(jpg_buf, nbytes, &w, &h, &comp, 3);
    if (!rgb || w <= 0 || h <= 0) {
        fprintf(stderr, "[re2_jpeg] WARN: decode failed entry=0x%x (%d B): %s\n",
                rom_entry_id, nbytes, stbi_failure_reason());
        if (rgb) stbi_image_free(rgb);
        return 1;
    }

    /* Convert RGB24 -> 4-byte-padded BGR24 matching jpeg_dest_put_pixel_rows */
    u32 row_w = ((u32)w * 3u + 3u) & ~3u;
    u32 pad = row_w - (u32)w * 3u;
    u8 *bgr_base = (u8 *)(uintptr_t)PC_JPEG_BGR_VA;
    for (int y = 0; y < h; y++) {
        const unsigned char *src = rgb + (size_t)y * (size_t)w * 3u;
        u8 *dst = bgr_base + (size_t)y * row_w;
        for (int x = 0; x < w; x++) {
            dst[2] = src[0]; /* R */
            dst[1] = src[1]; /* G */
            dst[0] = src[2]; /* B */
            src += 3;
            dst += 3;
        }
        for (u32 p = 0; p < pad; p++) {
            *dst++ = 0;
        }
    }
    stbi_image_free(rgb);

    if (g_jpeg_dest_scale_blit_enable != 0) {
        fmvrsp_dispatch_scale_blit(
            PC_JPEG_BGR_VA,
            (u32)output_dst,
            (u32)w,
            (u32)h,
            (u32)g_n64_sched_vi_width,
            (u32)g_n64_sched_vi_height,
            g_n64_sched_vi_width
        );
    }
    return 0;
}
