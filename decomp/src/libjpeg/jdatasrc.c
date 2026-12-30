/* libjpeg/jdatasrc.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "ijg_v5/jinclude.h"
#include "ijg_v5/jpeglib.h"
#include "ijg_v5/jerror.h"

typedef struct {
    struct jpeg_source_mgr pub;
    s32 rom_entry_id;
    JOCTET *buffer;
    boolean start_of_file;
} my_source_mgr;
typedef my_source_mgr * my_src_ptr;

extern s32 k_str_jpeg_src_empty_tag;

extern s32 rom_archive_load_entry();

void jdatasrc_init_source(j_decompress_ptr cinfo) {
    my_src_ptr src = (my_src_ptr) cinfo->src;
    src->start_of_file = TRUE;
}

boolean jdatasrc_fill_input_buffer(j_decompress_ptr cinfo) {
    my_src_ptr src = (my_src_ptr) cinfo->src;
    s32 nbytes;

    nbytes = rom_archive_load_entry(src->rom_entry_id, src->buffer, 0, &k_str_jpeg_src_empty_tag);
    if (nbytes == 0) {
        if (src->start_of_file) {
            ERREXIT(cinfo, JERR_INPUT_EMPTY);
        }
        WARNMS(cinfo, JWRN_JPEG_EOF);
        src->buffer[0] = (JOCTET) 0xFF;
        src->buffer[1] = (JOCTET) JPEG_EOI;
        nbytes = 2;
    }
    src->pub.bytes_in_buffer = nbytes;
    src->start_of_file = FALSE;
    src->pub.next_input_byte = src->buffer;
    return TRUE;
}

void jdatasrc_skip_input_data(j_decompress_ptr cinfo, long num_bytes) {
    my_src_ptr src = (my_src_ptr) cinfo->src;

    if (num_bytes > 0) {
        while (num_bytes > (long) src->pub.bytes_in_buffer) {
            num_bytes -= (long) src->pub.bytes_in_buffer;
            jdatasrc_fill_input_buffer(cinfo);
        }
        src->pub.next_input_byte += (size_t) num_bytes;
        src->pub.bytes_in_buffer -= (size_t) num_bytes;
    }
}

void jdatasrc_term_source(j_decompress_ptr cinfo) {

}

void jpeg_rom_src(j_decompress_ptr cinfo, s32 rom_entry_id) {
    my_src_ptr src;
    if (cinfo->src == NULL) {
        cinfo->src = (struct jpeg_source_mgr *)
            (*cinfo->mem->alloc_small) ((j_common_ptr) cinfo, JPOOL_PERMANENT,
                                        SIZEOF(my_source_mgr));
        src = (my_src_ptr) cinfo->src;
        src->buffer = (JOCTET *)
            (*cinfo->mem->alloc_small) ((j_common_ptr) cinfo, JPOOL_PERMANENT,
                                        0xA000 * SIZEOF(JOCTET));
    }
    src = (my_src_ptr) cinfo->src;
    src->pub.init_source = jdatasrc_init_source;
    src->pub.fill_input_buffer = jdatasrc_fill_input_buffer;
    src->pub.skip_input_data = jdatasrc_skip_input_data;
    src->pub.resync_to_restart = jpeg_resync_to_restart;
    src->pub.term_source = jdatasrc_term_source;
    src->rom_entry_id = rom_entry_id;
    src->pub.bytes_in_buffer = 0;
    src->pub.next_input_byte = NULL;
}
