/* libjpeg/jdapi.c (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#define JPEG_INTERNALS
#include "types.h"
#include "ijg_v5/jinclude.h"
#include "ijg_v5/jpeglib.h"

typedef struct {
    s32 err;
    s32 mem;
    s32 progress;
    s32 is_decompressor;
    s32 global_state;
    s32 src;
    u8 pad18[0x64];
    s32 quant_tbl_ptrs[4];
    s32 dc_huff_tbl_ptrs[4];
    s32 ac_huff_tbl_ptrs[4];
    u8 padac[0x68];
    s32 sample_range_limit;
    u8 pad118[0x5c];
    s32 marker;
} JpegDecompressLayout;
typedef struct { s32 reset_marker_reader, read_markers, read_restart_marker, process_COM; s32 process_APPn[16]; } JpegMarkerReader;
typedef struct { void (*error_exit)(void); u8 pad[0x10]; s32 msg_code; s32 msg_parm_i0; } JpegErrorMgr;
typedef struct { JpegErrorMgr *err; u8 pad[0x170]; JpegMarkerReader *marker; } JpegMarkerCtx;

extern s32 jmemnobs_memset();
void jinit_memory_mgr(j_common_ptr cinfo);
void jpeg_destroy(j_common_ptr cinfo);
void jpeg_abort(j_common_ptr cinfo);
GLOBAL void
jpeg_create_decompress (j_decompress_ptr cinfo);
GLOBAL void
jpeg_destroy_decompress (j_decompress_ptr cinfo);
GLOBAL void
jpeg_set_marker_processor (j_decompress_ptr cinfo, int marker_code,
			   jpeg_marker_parser_method routine);
GLOBAL int
jpeg_read_header (j_decompress_ptr cinfo, boolean require_image);
GLOBAL JDIMENSION
jpeg_read_scanlines (j_decompress_ptr cinfo, JSAMPARRAY scanlines,
		     JDIMENSION max_lines);
GLOBAL JDIMENSION
jpeg_read_raw_data (j_decompress_ptr cinfo, JSAMPIMAGE data,
		    JDIMENSION max_lines);
GLOBAL boolean
jpeg_finish_decompress (j_decompress_ptr cinfo);
GLOBAL void
jpeg_abort_decompress (j_decompress_ptr cinfo);
LOCAL void
default_decompress_parms (j_decompress_ptr cinfo);

void jpeg_create_decompress(j_decompress_ptr cinfo_ptr) {
    JpegDecompressLayout *cinfo = (JpegDecompressLayout *)cinfo_ptr;
    s32 saved_err;
    s32 i;

    saved_err = cinfo->err;
    jmemnobs_memset(cinfo, 0, 0x190);
    cinfo->is_decompressor = 1;
    cinfo->err = saved_err;
    jinit_memory_mgr((j_common_ptr)cinfo);
    cinfo->progress = 0;
    cinfo->src = 0;
    for (i = 3; i >= 0; i--) {
        cinfo->quant_tbl_ptrs[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        cinfo->dc_huff_tbl_ptrs[i] = 0;
        cinfo->ac_huff_tbl_ptrs[i] = 0;
    }
    cinfo->sample_range_limit = 0;
    cinfo->marker = 0;
    jinit_marker_reader(cinfo);
    cinfo->global_state = 0xC8;
}

void jpeg_destroy_decompress(j_decompress_ptr cinfo) {
    jpeg_destroy((j_common_ptr)cinfo);
}

void jpeg_set_marker_processor(j_decompress_ptr cinfo_ptr, int marker_code, jpeg_marker_parser_method routine) {
    JpegMarkerCtx *cinfo = (JpegMarkerCtx *)cinfo_ptr;
    if (marker_code == 0xFE) {
        cinfo->marker->process_COM = (s32)routine;
        return;
    }
    if ((u32)(marker_code - 0xE0) < 0x10U) {
        cinfo->marker->process_APPn[marker_code - 0xE0] = (s32)routine;
        return;
    }
    cinfo->err->msg_code = 0x3C;
    cinfo->err->msg_parm_i0 = marker_code;
    cinfo->err->error_exit();
}

typedef enum JpegComponentCount {
    JPEG_COMPONENTS_GRAYSCALE = 1,
    JPEG_COMPONENTS_TRICOLOR  = 3,
    JPEG_COMPONENTS_QUAD      = 4
} JpegComponentCount;

typedef enum JpegAdobeTransform {
    JPEG_ADOBE_XFORM_NONE  = 0,
    JPEG_ADOBE_XFORM_YCBCR = 1,
    JPEG_ADOBE_XFORM_YCCK  = 2
} JpegAdobeTransform;

#define JPEG_INTERNALS
GLOBAL void
default_decompress_parms (j_decompress_ptr cinfo)
{
  /* Guess the input colorspace, and set output colorspace accordingly. */
  /* (Wish JPEG committee had provided a real way to specify this...) */
  /* Note application may override our guesses. */
  switch (cinfo->num_components) {
  case JPEG_COMPONENTS_GRAYSCALE:
    cinfo->jpeg_color_space = JCS_GRAYSCALE;
    cinfo->out_color_space = JCS_GRAYSCALE;
    break;
    
  case JPEG_COMPONENTS_TRICOLOR:
    if (cinfo->saw_JFIF_marker) {
      cinfo->jpeg_color_space = JCS_YCbCr; /* JFIF implies YCbCr */
    } else if (cinfo->saw_Adobe_marker) {
      switch (cinfo->Adobe_transform) {
      case JPEG_ADOBE_XFORM_NONE:
	cinfo->jpeg_color_space = JCS_RGB;
	break;
      case JPEG_ADOBE_XFORM_YCBCR:
	cinfo->jpeg_color_space = JCS_YCbCr;
	break;
      default:
	WARNMS1(cinfo, JWRN_ADOBE_XFORM, cinfo->Adobe_transform);
	cinfo->jpeg_color_space = JCS_YCbCr; /* assume it's YCbCr */
	break;
      }
    } else {
      /* Saw no special markers, try to guess from the component IDs */
      int cid0 = cinfo->comp_info[0].component_id;
      int cid1 = cinfo->comp_info[1].component_id;
      int cid2 = cinfo->comp_info[2].component_id;

      if (cid0 == 1 && cid1 == 2 && cid2 == 3)
	cinfo->jpeg_color_space = JCS_YCbCr; /* assume JFIF w/out marker */
      else if (cid0 == 82 && cid1 == 71 && cid2 == 66)
	cinfo->jpeg_color_space = JCS_RGB; /* ASCII 'R', 'G', 'B' */
      else {
	TRACEMS3(cinfo, 1, JTRC_UNKNOWN_IDS, cid0, cid1, cid2);
	cinfo->jpeg_color_space = JCS_YCbCr; /* assume it's YCbCr */
      }
    }
    /* Always guess RGB is proper output colorspace. */
    cinfo->out_color_space = JCS_RGB;
    break;
    
  case JPEG_COMPONENTS_QUAD:
    if (cinfo->saw_Adobe_marker) {
      switch (cinfo->Adobe_transform) {
      case JPEG_ADOBE_XFORM_NONE:
	cinfo->jpeg_color_space = JCS_CMYK;
	break;
      case JPEG_ADOBE_XFORM_YCCK:
	cinfo->jpeg_color_space = JCS_YCCK;
	break;
      default:
	WARNMS1(cinfo, JWRN_ADOBE_XFORM, cinfo->Adobe_transform);
	cinfo->jpeg_color_space = JCS_YCCK; /* assume it's YCCK */
	break;
      }
    } else {
      /* No special markers, assume straight CMYK. */
      cinfo->jpeg_color_space = JCS_CMYK;
    }
    cinfo->out_color_space = JCS_CMYK;
    break;
    
  default:
    cinfo->jpeg_color_space = JCS_UNKNOWN;
    cinfo->out_color_space = JCS_UNKNOWN;
    break;
  }

  /* Set defaults for other decompression parameters. */
  cinfo->scale_num = 1;		/* 1:1 scaling */
  cinfo->scale_denom = 1;
  cinfo->output_gamma = 1.0;
  cinfo->raw_data_out = FALSE;
  cinfo->quantize_colors = FALSE;
  /* We set these in case application only sets quantize_colors. */
  cinfo->two_pass_quantize = TRUE;
  cinfo->dither_mode = JDITHER_FS;
  cinfo->desired_number_of_colors = 256;
  cinfo->colormap = NULL;
  /* DCT algorithm preference */
  cinfo->dct_method = JDCT_IFAST;
  cinfo->do_fancy_upsampling = FALSE;
}

int jpeg_read_header(j_decompress_ptr cinfo, boolean require_image) {
    s32 retcode;
    s32 state;

    state = cinfo->global_state;
    if (state == DSTATE_START) {
        (*cinfo->err->reset_error_mgr)((j_common_ptr)cinfo);
        (*cinfo->marker->reset_marker_reader)(cinfo);
        (*cinfo->src->init_source)(cinfo);
        cinfo->global_state = DSTATE_INHEADER;
    } else if (state != DSTATE_INHEADER) {
        cinfo->err->msg_code = 0xE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((j_common_ptr)cinfo);
    }
    retcode = (*cinfo->marker->read_markers)(cinfo);
    switch (retcode) {
    case JPEG_HEADER_OK:
        default_decompress_parms(cinfo);
        cinfo->global_state = DSTATE_READY;
        break;
    case JPEG_HEADER_TABLES_ONLY:
        if (cinfo->marker->saw_SOF) {
            cinfo->err->msg_code = 0x33;
            (*cinfo->err->error_exit)((j_common_ptr)cinfo);
        }
        if (require_image) {
            cinfo->err->msg_code = 0x2B;
            (*cinfo->err->error_exit)((j_common_ptr)cinfo);
        }
        cinfo->global_state = DSTATE_START;
        break;
    case JPEG_SUSPENDED:
        break;
    }
    return retcode;
}

GLOBAL void
jpeg_start_decompress (j_decompress_ptr cinfo)
{
  JDIMENSION chunk_ctr, last_chunk_ctr;

  if (cinfo->global_state != DSTATE_READY)
    ERREXIT1(cinfo, JERR_BAD_STATE, cinfo->global_state);
  /* Perform master selection of active modules */
  jinit_master_decompress(cinfo);
  /* Do all but the final (output) pass, and set up for that one. */
  for (;;) {
    (*cinfo->master->prepare_for_pass) (cinfo);
    if (cinfo->master->is_last_pass)
      break;
    chunk_ctr = 0;
    while (chunk_ctr < cinfo->main->num_chunks) {
      /* Call progress monitor hook if present */
      if (cinfo->progress != NULL) {
	cinfo->progress->pass_counter = (long) chunk_ctr;
	cinfo->progress->pass_limit = (long) cinfo->main->num_chunks;
	(*cinfo->progress->progress_monitor) ((j_common_ptr) cinfo);
      }
      /* Process some data */
      last_chunk_ctr = chunk_ctr;
      (*cinfo->main->process_data) (cinfo, (JSAMPARRAY) NULL,
				    &chunk_ctr, (JDIMENSION) 0);
      if (chunk_ctr == last_chunk_ctr) /* check for failure to make progress */
	ERREXIT(cinfo, JERR_CANT_SUSPEND);
    }
    (*cinfo->master->finish_pass) (cinfo);
  }
  /* Ready for application to drive last pass through jpeg_read_scanlines
   * or jpeg_read_raw_data.
   */
  cinfo->output_scanline = 0;
  cinfo->global_state = (cinfo->raw_data_out ? DSTATE_RAW_OK : DSTATE_SCANNING);
}

JDIMENSION jpeg_read_scanlines(j_decompress_ptr cinfo, JSAMPARRAY scanlines, JDIMENSION max_lines) {
    JDIMENSION row_ctr;

    if (cinfo->global_state != DSTATE_SCANNING) {
        cinfo->err->msg_code = 0xE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((j_common_ptr)cinfo);
    }
    if (cinfo->output_scanline >= cinfo->output_height) {
        cinfo->err->msg_code = 0x6D;
        (*cinfo->err->emit_message)((j_common_ptr)cinfo, -1);
    }
    if (cinfo->progress != NULL) {
        cinfo->progress->pass_counter = (long)cinfo->output_scanline;
        cinfo->progress->pass_limit = (long)cinfo->output_height;
        (*cinfo->progress->progress_monitor)((j_common_ptr)cinfo);
    }
    row_ctr = 0;
    (*cinfo->main->process_data)(cinfo, scanlines, &row_ctr, max_lines);
    cinfo->output_scanline += row_ctr;
    return row_ctr;
}

JDIMENSION jpeg_read_raw_data(j_decompress_ptr cinfo, JSAMPIMAGE data, JDIMENSION max_lines) {
    JDIMENSION lines_per_iMCU_row;

    if (cinfo->global_state != DSTATE_RAW_OK) {
        cinfo->err->msg_code = 0xE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((j_common_ptr)cinfo);
    }
    if (cinfo->output_scanline >= cinfo->output_height) {
        cinfo->err->msg_code = 0x6D;
        (*cinfo->err->emit_message)((j_common_ptr)cinfo, -1);
        return 0;
    }
    if (cinfo->progress != NULL) {
        cinfo->progress->pass_counter = (long)cinfo->output_scanline;
        cinfo->progress->pass_limit = (long)cinfo->output_height;
        (*cinfo->progress->progress_monitor)((j_common_ptr)cinfo);
    }
    lines_per_iMCU_row = cinfo->max_v_samp_factor * cinfo->min_DCT_scaled_size;
    if (max_lines < lines_per_iMCU_row) {
        cinfo->err->msg_code = 0x10;
        (*cinfo->err->error_exit)((j_common_ptr)cinfo);
    }
    if (!(*cinfo->coef->decompress_data)(cinfo, data)) {
        return 0;
    }
    cinfo->output_scanline += lines_per_iMCU_row;
    return lines_per_iMCU_row;
}

boolean jpeg_finish_decompress(j_decompress_ptr cinfo) {
    s32 state;

    state = cinfo->global_state;
    if (state == DSTATE_SCANNING || state == DSTATE_RAW_OK) {
        if (cinfo->output_scanline < cinfo->output_height) {
            cinfo->err->msg_code = 0x3B;
            (*cinfo->err->error_exit)((j_common_ptr)cinfo);
        }
        (*cinfo->master->finish_pass)(cinfo);
        cinfo->global_state = DSTATE_STOPPING;
    } else if (state != DSTATE_STOPPING) {
        cinfo->err->msg_code = 0xE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((j_common_ptr)cinfo);
    }
    if (!cinfo->master->eoi_processed) {
        switch ((*cinfo->marker->read_markers)(cinfo)) {
        case JPEG_HEADER_OK:
            cinfo->err->msg_code = 0x1D;
            (*cinfo->err->error_exit)((j_common_ptr)cinfo);
            break;
        case JPEG_HEADER_TABLES_ONLY:
            break;
        case JPEG_SUSPENDED:
            return FALSE;
        }
    }
    (*cinfo->src->term_source)(cinfo);
    jpeg_abort((j_common_ptr)cinfo);
    return TRUE;
}

void jpeg_abort_decompress(j_decompress_ptr cinfo) {
    jpeg_abort((j_common_ptr)cinfo);
}
