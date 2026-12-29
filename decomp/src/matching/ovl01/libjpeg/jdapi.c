/* Merged Pure-C TU: ovl01/game/ovl01_mod_006 (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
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
extern s32 jmemmgr_init_memory_mgr();
extern s32 jcomapi_destroy();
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

void jdapi_create_decompress(JpegDecompressLayout *arg0) {
    s32 temp_s0;
    s32 i;

    temp_s0 = arg0->err;
    jmemnobs_memset(arg0, 0, 0x190);
    arg0->is_decompressor = 1;
    arg0->err = temp_s0;
    jmemmgr_init_memory_mgr(arg0);
    arg0->progress = 0;
    arg0->src = 0;
    for (i = 3; i >= 0; i--) {
        arg0->quant_tbl_ptrs[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        arg0->dc_huff_tbl_ptrs[i] = 0;
        arg0->ac_huff_tbl_ptrs[i] = 0;
    }
    arg0->sample_range_limit = 0;
    arg0->marker = 0;
    jinit_marker_reader(arg0);
    arg0->global_state = 0xC8;
}

void jdapi_destroy_decompress(void) {
    jcomapi_destroy();
}

void jdapi_set_marker_processor(JpegMarkerCtx *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0xFE) {
        arg0->marker->process_COM = arg2;
        return;
    }
    if ((u32)(arg1 - 0xE0) < 0x10U) {
        arg0->marker->process_APPn[arg1 - 0xE0] = arg2;
        return;
    }
    arg0->err->msg_code = 0x3C;
    arg0->err->msg_parm_i0 = arg1;
    arg0->err->error_exit();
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

s32 jdapi_read_header(void *arg0, s32 arg1) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v0;

    temp_v1 = (*(s32 *)((s8 *)(arg0) + (0x10)));
    if (temp_v1 == 0xC8) {
        (*(s32 (**)())((s8 *)((*(s32 **)(arg0))) + (0x10)))();
        (*(s32 (**)(void *))((*(s32 **)((s8 *)(arg0) + (0x174)))))(arg0);
        (*(s32 (**)(void *))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x14)))) + (8)))(arg0);
        (*(s32 *)((s8 *)(arg0) + (0x10))) = 0xC9;
    } else if (temp_v1 != 0xC9) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0xE;
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x10)));
        (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
    }
    temp_v0 = (*(s32 (**)(void *))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x174)))) + (4)))(arg0);
    switch (temp_v0) {
    case JPEG_HEADER_OK:
        default_decompress_parms(arg0);
        (*(s32 *)((s8 *)(arg0) + (0x10))) = 0xCA;
        break;
    case JPEG_HEADER_TABLES_ONLY:
        if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x174)))) + (0x54))) != 0) {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x33;
            (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
        }
        if (arg1 != 0) {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x2B;
            (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
        }
        (*(s32 *)((s8 *)(arg0) + (0x10))) = 0xC8;
        break;
    case JPEG_SUSPENDED:
        break;
    }
    return temp_v0;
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

s32 jdapi_read_scanlines(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp10;
    void *temp_v1;

    if ((*(s32 *)((s8 *)(arg0) + (0x10))) != 0xCB) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0xE;
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x10)));
        (*(s32 (**)())((*(s32 **)(arg0))))();
    }
    if ((u32) (*(u32 *)((s8 *)(arg0) + (0x78))) >= (u32) (*(u32 *)((s8 *)(arg0) + (0x60)))) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x6D;
        (*(s32 (**)(s32, s32))((s8 *)((*(s32 **)(arg0))) + (4)))(arg0, -1);
    }
    temp_v1 = (*(s32 **)((s8 *)(arg0) + (8)));
    if (temp_v1 != NULL) {
        (*(u32 *)((s8 *)(temp_v1) + (4))) = (u32) (*(u32 *)((s8 *)(arg0) + (0x78)));
        (*(u32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (8)))) + (8))) = (u32) (*(u32 *)((s8 *)(arg0) + (0x60)));
        (*(s32 (**)(s32))((*(s32 **)((s8 *)(arg0) + (8)))))(arg0);
    }
    sp10 = 0;
    (*(s32 (**)(s32, s32, s32 *, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x168)))) + (4)))(arg0, arg1, &sp10, arg2);
    do { (*(u32 *)((s8 *)(arg0) + (0x78))) = (u32) ((*(u32 *)((s8 *)(arg0) + (0x78))) + sp10); } while (0);
    return sp10;
}

u32 jdapi_read_raw_data(void *arg0, s32 arg1, u32 arg2) {
    u32 temp_lo;
    u32 temp_v1;
    void *temp_v0;

    if ((*(s32 *)((s8 *)(arg0) + (0x10))) != 0xCC) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0xE;
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x10)));
        (*(s32 (**)())((*(s32 **)(arg0))))();
    }
    temp_v1 = (*(u32 *)((s8 *)(arg0) + (0x78)));
    if (temp_v1 >= (u32) (*(u32 *)((s8 *)(arg0) + (0x60)))) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x6D;
        (*(s32 (**)(void *, s32))((s8 *)((*(s32 **)(arg0))) + (4)))(arg0, -1);
        return 0U;
    }
    temp_v0 = (*(s32 **)((s8 *)(arg0) + (8)));
    if (temp_v0 != NULL) {
        (*(u32 *)((s8 *)(temp_v0) + (4))) = temp_v1;
        (*(u32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (8)))) + (8))) = (u32) (*(u32 *)((s8 *)(arg0) + (0x60)));
        (*(s32 (**)(void *))((*(s32 **)((s8 *)(arg0) + (8)))))(arg0);
    }
    temp_lo = (*(s32 *)((s8 *)(arg0) + (0x108))) * (*(s32 *)((s8 *)(arg0) + (0x10C)));
    if (arg2 < temp_lo) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x10;
        (*(s32 (**)())((*(s32 **)(arg0))))(arg0);
    }
    if ((*(s32 (**)(void *, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (0x16C)))) + (4)))(arg0, arg1) == 0) {
        return 0U;
    }
    (*(u32 *)((s8 *)(arg0) + (0x78))) = (u32) ((*(u32 *)((s8 *)(arg0) + (0x78))) + temp_lo);
    return temp_lo;
}

s32 jdapi_finish_decompress(void *arg0) {
    extern void jcomapi_abort(void *);

    s32 state;

    state = *(s32 *)((s8 *)arg0 + 0x10);
    if (state == 0xCB || state == 0xCC) {
        if (*(u32 *)((s8 *)arg0 + 0x78) < *(u32 *)((s8 *)arg0 + 0x60)) {
            *(s32 *)((s8 *)(*(s32 **)arg0) + 0x14) = 0x3B;
            (*(void (**)())(*(s32 **)arg0))();
        }
        (*(void (**)(void *))((s8 *)(*(s32 **)((s8 *)arg0 + 0x164)) + 4))(arg0);
        *(s32 *)((s8 *)arg0 + 0x10) = 0xCD;
    } else if (state != 0xCD) {
        *(s32 *)((s8 *)(*(s32 **)arg0) + 0x14) = 0xE;
        *(s32 *)((s8 *)(*(s32 **)arg0) + 0x18) = *(s32 *)((s8 *)arg0 + 0x10);
        (*(void (**)(void *))(*(s32 **)arg0))(arg0);
    }
    if (*(s32 *)((s8 *)(*(s32 **)((s8 *)arg0 + 0x164)) + 0xC) == 0) {
        switch ((*(s32 (**)(void *))((s8 *)(*(s32 **)((s8 *)arg0 + 0x174)) + 4))(arg0)) {
        case JPEG_HEADER_OK:
            *(s32 *)((s8 *)(*(s32 **)arg0) + 0x14) = 0x1D;
            (*(void (**)(void *))(*(s32 **)arg0))(arg0);
            break;
        case JPEG_HEADER_TABLES_ONLY:
            break;
        case JPEG_SUSPENDED:
            return 0;
        }
    }
    (*(void (**)(void *))((s8 *)(*(s32 **)((s8 *)arg0 + 0x14)) + 0x18))(arg0);
    jcomapi_abort(arg0);
    return 1;
}

void jdapi_abort_decompress(void) {
    extern s32 jcomapi_abort();

    jcomapi_abort();
}
