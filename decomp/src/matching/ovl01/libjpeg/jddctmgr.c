/* Merged Pure-C TU: ovl01/game/ovl01_mod_010 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#define JPEG_INTERNALS
#include "types.h"
#include "ijg_v5/jinclude.h"
#include "ijg_v5/jpeglib.h"
#include "ijg_v5/jdct.h"

typedef struct {
  struct jpeg_inverse_dct pub;
  int cur_method[MAX_COMPONENTS];
} my_idct_controller;
typedef my_idct_controller * my_idct_ptr;
typedef union {
  ISLOW_MULT_TYPE islow_array[DCTSIZE2];
#ifdef DCT_IFAST_SUPPORTED
  IFAST_MULT_TYPE ifast_array[DCTSIZE2];
#endif
#ifdef DCT_FLOAT_SUPPORTED
  FLOAT_MULT_TYPE float_array[DCTSIZE2];
#endif
} multiplier_table;
typedef struct {
    void (*error_exit)(void *);
    u8 pad4[0x10];
    s32 msg_code;
    s32 msg_parm_i0;
} JpegErrMgrView;
typedef struct {
    u8 pad0[0x10];
    s32 quant_tbl_no;
    u8 pad14[0x1C];
    s32 component_needed;
    u8 pad34[0x18];
    s32 dct_table;
} JpegCompInfoView;
typedef struct {
    JpegErrMgrView *err;
    u8 pad4[0x1C];
    s32 count;
    u8 pad24[0x8C];
    JpegCompInfoView *comp_info;
} JpegDecompView;

extern const INT16 k_jpeg_ifast_aan_scale_factors[DCTSIZE2];
extern const double k_jpeg_float_aan_scale_factors[DCTSIZE];
extern const int k_jpeg_zigzag_index_lut[DCTSIZE2];

#define JPEG_INTERNALS
METHODDEF void
jddctmgr_start_input_pass (j_decompress_ptr cinfo)
{
  my_idct_ptr idct = (my_idct_ptr) cinfo->idct;
  int ci, i;
  jpeg_component_info *compptr;
  int qtblno;
  JQUANT_TBL * qtbl;
  void * dtbl;

  ci = 0;
  while (1) {
    if (ci >= cinfo->comps_in_scan) break;
    compptr = cinfo->cur_comp_info[ci];
    qtblno = compptr->quant_tbl_no;
    if (qtblno < 0 || qtblno >= NUM_QUANT_TBLS ||
	cinfo->quant_tbl_ptrs[qtblno] == NULL)
      ERREXIT1(cinfo, JERR_NO_QUANT_TABLE, qtblno);
    qtbl = cinfo->quant_tbl_ptrs[qtblno];
    if (compptr->dct_table == NULL)
    switch (idct->cur_method[compptr->component_index]) {
    case JDCT_ISLOW:
      {
	ISLOW_MULT_TYPE * ismtbl;
	dtbl = (*cinfo->mem->alloc_small) ((j_common_ptr) cinfo, JPOOL_IMAGE,
					   SIZEOF(multiplier_table));
	compptr->dct_table = dtbl;
	ismtbl = (ISLOW_MULT_TYPE *) dtbl;
	for (i = 0; i < DCTSIZE2; i++) {
	  ismtbl[i] = (ISLOW_MULT_TYPE) qtbl->quantval[k_jpeg_zigzag_index_lut[i]];
	}
      }
      break;
#ifdef DCT_IFAST_SUPPORTED
    case JDCT_IFAST:
      {
	IFAST_MULT_TYPE * ifmtbl;
#define CONST_BITS 14
	dtbl = (*cinfo->mem->alloc_small) ((j_common_ptr) cinfo, JPOOL_IMAGE,
					   SIZEOF(multiplier_table));
	compptr->dct_table = dtbl;
	ifmtbl = (IFAST_MULT_TYPE *) dtbl;
	for (i = 0; i < DCTSIZE2; i++) {
	  ifmtbl[i] = (IFAST_MULT_TYPE)
	    DESCALE(MULTIPLY16V16((INT32) qtbl->quantval[k_jpeg_zigzag_index_lut[i]],
				  (INT32) k_jpeg_ifast_aan_scale_factors[i]),
		    CONST_BITS-IFAST_SCALE_BITS);
	}
      }
      break;
#endif
#ifdef DCT_FLOAT_SUPPORTED
    case JDCT_FLOAT:
      {
	FLOAT_MULT_TYPE * fmtbl;
	int row, col;
	dtbl = (*cinfo->mem->alloc_small) ((j_common_ptr) cinfo, JPOOL_IMAGE,
					   SIZEOF(multiplier_table));
	compptr->dct_table = dtbl;
	fmtbl = (FLOAT_MULT_TYPE *) dtbl;
	i = 0;
	for (row = 0; row < DCTSIZE; row++) {
	  for (col = 0; col < DCTSIZE; col++) {
	    fmtbl[i] = (FLOAT_MULT_TYPE)
	      ((double) qtbl->quantval[k_jpeg_zigzag_index_lut[i]] *
	       k_jpeg_float_aan_scale_factors[row] * k_jpeg_float_aan_scale_factors[col]);
	    i++;
	  }
	}
      }
      break;
#endif
    default:
      ERREXIT(cinfo, JERR_NOT_COMPILED);
      break;
    }
    ci++;
  }
}

void jddctmgr_start_output_pass(JpegDecompView *arg0) {
    s32 i;
    JpegCompInfoView *p = arg0->comp_info;
    for (i = 0; i < arg0->count; i++, p++) {
        if (p->component_needed != 0 && p->dct_table == 0) {
            arg0->err->msg_code = 0x2C;
            arg0->err->msg_parm_i0 = p->quant_tbl_no;
            arg0->err->error_exit(arg0);
        }
    }
}

enum JddctScaledSize {
    JDDCT_SCALED_1X1 = 1,
    JDDCT_SCALED_2X2 = 2,
    JDDCT_SCALED_4X4 = 4
};

GLOBAL void
jddctmgr_init_inverse_dct (j_decompress_ptr cinfo)
{
  my_idct_ptr idct;
  int ci;
  jpeg_component_info *compptr;

  idct = (my_idct_ptr)
    (*cinfo->mem->alloc_small) ((j_common_ptr) cinfo, JPOOL_IMAGE,
				SIZEOF(my_idct_controller));
  cinfo->idct = (struct jpeg_inverse_dct *) idct;
  idct->pub.start_input_pass = jddctmgr_start_input_pass;
  idct->pub.start_output_pass = jddctmgr_start_output_pass;

  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components;
       ci++, compptr++) {
    compptr->dct_table = NULL;
    switch (compptr->DCT_scaled_size) {
#ifdef IDCT_SCALING_SUPPORTED
    case JDDCT_SCALED_1X1:
      idct->pub.inverse_DCT[ci] = jpeg_idct_1x1;
      idct->cur_method[ci] = JDCT_ISLOW;
      break;
    case JDDCT_SCALED_2X2:
      idct->pub.inverse_DCT[ci] = jpeg_idct_2x2;
      idct->cur_method[ci] = JDCT_ISLOW;
      break;
    case JDDCT_SCALED_4X4:
      idct->pub.inverse_DCT[ci] = jpeg_idct_4x4;
      idct->cur_method[ci] = JDCT_ISLOW;
      break;
#endif
    case DCTSIZE:
      switch (cinfo->dct_method) {
#ifdef DCT_IFAST_SUPPORTED
      case JDCT_IFAST:
	idct->pub.inverse_DCT[ci] = jpeg_idct_ifast;
	idct->cur_method[ci] = JDCT_IFAST;
	break;
#endif
#ifdef DCT_FLOAT_SUPPORTED
      case JDCT_FLOAT:
	idct->pub.inverse_DCT[ci] = jpeg_idct_float;
	idct->cur_method[ci] = JDCT_FLOAT;
	break;
#endif
      default:
	ERREXIT(cinfo, JERR_NOT_COMPILED);
	break;
      }
      break;
    default:
      ERREXIT1(cinfo, JERR_BAD_DCTSIZE, compptr->DCT_scaled_size);
      break;
    }
  }
}
