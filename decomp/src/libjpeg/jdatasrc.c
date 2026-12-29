/* libjpeg/jdatasrc.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct JpegErrorMgr {
    void (*error_exit)(void *);
    void (*emit_message)(void *, s32);
    u8 pad08[0xC];
    s32 msg_code;
} JpegErrorMgr;
typedef struct JpegMemMgr {
    void *(*alloc_small)(void *, s32, u32);
} JpegMemMgr;
typedef struct JpegRomSourceMgr {
    u8 *next_input_byte;
    s32 bytes_in_buffer;
    void *init_source;
    void *fill_input_buffer;
    void *skip_input_data;
    void *resync_to_restart;
    void *term_source;
    s32 rom_entry_id;
    u8 *buffer;
    s32 start_of_file;
} JpegRomSourceMgr;
typedef struct JpegDecompressInfo {
    JpegErrorMgr *err;
    JpegMemMgr *mem;
    u8 pad8[0xC];
    JpegRomSourceMgr *src;
} JpegDecompressInfo;

extern s32 k_str_jpeg_src_empty_tag;

extern s32 rom_archive_load_entry();
extern void jpeg_resync_to_restart(void);

void jdatasrc_init_source(JpegDecompressInfo *cinfo) {
    cinfo->src->start_of_file = 1;
}

s32 jdatasrc_fill_input_buffer(JpegDecompressInfo *cinfo) {
    s32 nbytes;
    JpegRomSourceMgr *src;

    src = cinfo->src;
    nbytes = rom_archive_load_entry(src->rom_entry_id, src->buffer, 0, &k_str_jpeg_src_empty_tag);
    if (nbytes == 0) {
        if (src->start_of_file != 0) {
            cinfo->err->msg_code = 0x24;
            cinfo->err->error_exit(cinfo);
        }
        cinfo->err->msg_code = 0x6A;
        cinfo->err->emit_message(cinfo, -1);
        nbytes = 2;
        src->buffer[0] = 0xFF;
        src->buffer[1] = 0xD9;
    }
    src->bytes_in_buffer = nbytes;
    src->start_of_file = 0;
    src->next_input_byte = src->buffer;
    return 1;
}

void jdatasrc_skip_input_data(JpegDecompressInfo *cinfo, s32 skip_bytes) {
    s32 avail;
    s32 num_bytes;
    JpegRomSourceMgr *src;

    num_bytes = skip_bytes;
    src = cinfo->src;
    if (num_bytes > 0) {
        do {
            avail = src->bytes_in_buffer;
            if (avail >= num_bytes) {
                break;
            }
            num_bytes -= avail;
            jdatasrc_fill_input_buffer(cinfo);
        } while (1);
        src->next_input_byte += num_bytes;
        src->bytes_in_buffer -= num_bytes;
    }
}

void jdatasrc_term_source(void) {

}

void jpeg_rom_src(JpegDecompressInfo *cinfo, s32 rom_entry_id) {
    JpegRomSourceMgr *s0;
    if (cinfo->src == NULL) {
        s0 = (JpegRomSourceMgr *)cinfo->mem->alloc_small(cinfo, 0, 0x28);
        cinfo->src = s0;
        s0->buffer = cinfo->mem->alloc_small(cinfo, 0, 0xA000);
    }
    s0 = cinfo->src;
    s0->init_source = jdatasrc_init_source;
    s0->fill_input_buffer = jdatasrc_fill_input_buffer;
    s0->skip_input_data = jdatasrc_skip_input_data;
    s0->resync_to_restart = jpeg_resync_to_restart;
    s0->term_source = jdatasrc_term_source;
    s0->rom_entry_id = rom_entry_id;
    s0->bytes_in_buffer = 0;
    s0->next_input_byte = NULL;
}
