/* engine/jpeg_decode.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define JPEG_ERR_CANT_SUSPEND   0x11
#define JPEG_MARKER_COM         0xFE
#define JPEG_ADDON_MSG_FIRST    1000
#define JPEG_ADDON_MSG_LAST     1043

typedef struct JpegDecomp JpegDecomp;
typedef JpegDecomp *j_decompress_ptr;
typedef void *JSAMPARRAY;
typedef struct JpegErr JpegErr;
typedef struct {
    u8 *next_input_byte;
    s32 bytes_in_buffer;
    void *init_source;
    s32 (*fill_input_buffer)(void);
} JpegSrcMgr;
struct JpegDecomp {
    JpegErr *err;
    u8 pad04[0x10];
    JpegSrcMgr *src;
    u8 pad18[0x48];
    u32 output_height;
    u8 pad64[0x14];
    u32 output_scanline;
    u8 pad7C[0x190 - 0x7C];
};
struct JpegErr {
    s32 (*error_exit)(JpegDecomp *);
    u8 pad04[0x10];
    s32 msg_code;
    u8 pad18[0x60];
    void *addon_message_table;
    s32 first_addon_message;
    s32 last_addon_message;
};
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
extern s32 jdapi_read_header(j_decompress_ptr, s32);
extern void jpeg_start_decompress(JpegDecomp *);
extern u32 jdapi_read_scanlines(j_decompress_ptr, JSAMPARRAY, u32);
extern s32 jdapi_finish_decompress(j_decompress_ptr);
extern void jpeg_rom_src(JpegDecomp *, s32);
extern void *jerror_std_error(JpegErr *);
extern DjpegDest *jpeg_dest_init_buffer(JpegDecomp *, s32);

s32 jpeg_read_input_byte(JpegDecomp *cinfo) {
    u8 *next_byte;
    JpegSrcMgr *src;

    src = cinfo->src;
    if (src->bytes_in_buffer == 0) {
        if (src->fill_input_buffer() == 0) {
            cinfo->err->msg_code = JPEG_ERR_CANT_SUSPEND;
            cinfo->err->error_exit(cinfo);
        }
    }
    next_byte = src->next_input_byte;
    src->bytes_in_buffer -= 1;
    return *src->next_input_byte++;
}

s32 jpeg_skip_com_marker(JpegDecomp *cinfo) {
    s32 hi_byte;
    s32 remaining;

    hi_byte = jpeg_read_input_byte(cinfo) << 8;
    do { remaining = (hi_byte + jpeg_read_input_byte(cinfo)) - 3; } while (0);
    if (remaining >= 0) {
        do {
            jpeg_read_input_byte(cinfo);
            remaining -= 1;
        } while (remaining >= 0);
    }
    return 1;
}

s32 jpeg_decode_rom_bg(s32 output_dst, s32 rom_entry_id) {
    JpegDecomp cinfo;
    JpegErr jerr;
    DjpegDest *dest;

    if (rom_archive_get_unpacked_size(rom_entry_id) == 0) {
        return 1;
    }
    cinfo.err = jerror_std_error(&jerr);
    jdapi_create_decompress(&cinfo);
    jerr.addon_message_table = &k_jpeg_addon_message_table;
    jerr.first_addon_message = JPEG_ADDON_MSG_FIRST;
    jerr.last_addon_message = JPEG_ADDON_MSG_LAST;
    jdapi_set_marker_processor(&cinfo, JPEG_MARKER_COM, jpeg_skip_com_marker);
    jpeg_rom_src(&cinfo, rom_entry_id);
    jdapi_read_header(&cinfo, 1);
    dest = jpeg_dest_init_buffer(&cinfo, 0);
    dest->output_file = output_dst;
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
