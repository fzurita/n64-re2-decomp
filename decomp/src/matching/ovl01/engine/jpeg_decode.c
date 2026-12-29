/* Merged Pure-C TU: ovl01/game/ovl01_mod_039 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    void *err;
    u8 pad04[0x5C];
    u32 output_height;
    u8 pad64[0x14];
    u32 output_scanline;
    u8 pad7C[0x190 - 0x7C];
} JpegDecomp;
typedef struct {
    u8 pad0[0x78];
    void *addon_message_table;
    s32 first_addon_message;
    s32 last_addon_message;
} JpegErr;
typedef struct DjpegDest DjpegDest;
struct DjpegDest {
    void *start_output;
    void (*put_pixel_rows)(JpegDecomp *, DjpegDest *, u32);
    void (*finish_output)(JpegDecomp *, DjpegDest *);
    s32 output_file;
    void *buffer;
    u32 buffer_height;
};

extern s32 k_jpeg_addon_message_table;

extern s32 rom_archive_get_unpacked_size(s32);
extern void jdapi_create_decompress(JpegDecomp *);
extern void jdapi_destroy_decompress(JpegDecomp *);
extern void jdapi_set_marker_processor(JpegDecomp *, s32, s32 (*)(JpegDecomp *));
extern void jdapi_read_header(JpegDecomp *, s32);
extern void jpeg_start_decompress(JpegDecomp *);
extern u32 jdapi_read_scanlines(JpegDecomp *, void *, u32);
extern void jdapi_finish_decompress(JpegDecomp *);
extern void jpeg_rom_src(JpegDecomp *, s32);
extern void *jerror_std_error(JpegErr *);
extern DjpegDest *jpeg_dest_init_buffer(JpegDecomp *, s32);

s32 jpeg_read_input_byte(void *arg0) {
    u8 *temp_v1;
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x14)));
    if ((*(s32 *)((s8 *)(temp_s0) + (4))) == 0) {
        if ((*(s32 (**)())((s8 *)(temp_s0) + (0xC)))() == 0) {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x11;
            (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
        }
    }
    temp_v1 = (*(u8 **)(temp_s0));
    (*(s32 *)((s8 *)(temp_s0) + (4))) = (s32) ((*(s32 *)((s8 *)(temp_s0) + (4))) - 1);
    return *(*(u8 **)(temp_s0))++;
}

s32 jpeg_skip_com_marker(void *arg0) {
    s32 temp_s0;
    s32 var_s0;

    temp_s0 = jpeg_read_input_byte(arg0) << 8;
    do { var_s0 = (temp_s0 + jpeg_read_input_byte(arg0)) - 3; } while (0);
    if (var_s0 >= 0) {
        do {
            jpeg_read_input_byte(arg0);
            var_s0 -= 1;
        } while (var_s0 >= 0);
    }
    return 1;
}

s32 jpeg_decode_rom_bg(s32 arg0, s32 arg1) {
    JpegDecomp cinfo;
    JpegErr jerr;
    DjpegDest *dest;

    if (rom_archive_get_unpacked_size(arg1) == 0) {
        return 1;
    }
    cinfo.err = jerror_std_error(&jerr);
    jdapi_create_decompress(&cinfo);
    jerr.addon_message_table = &k_jpeg_addon_message_table;
    jerr.first_addon_message = 1000;
    jerr.last_addon_message = 1043;
    jdapi_set_marker_processor(&cinfo, 0xFE, jpeg_skip_com_marker);
    jpeg_rom_src(&cinfo, arg1);
    jdapi_read_header(&cinfo, 1);
    dest = jpeg_dest_init_buffer(&cinfo, 0);
    dest->output_file = arg0;
    jpeg_start_decompress(&cinfo);
    while (cinfo.output_scanline < cinfo.output_height) {
        u32 num_scanlines = jdapi_read_scanlines(&cinfo, dest->buffer, dest->buffer_height);
        dest->put_pixel_rows(&cinfo, dest, num_scanlines);
    }
    dest->finish_output(&cinfo, dest);
    jdapi_finish_decompress(&cinfo);
    jdapi_destroy_decompress(&cinfo);
    return 0;
}
