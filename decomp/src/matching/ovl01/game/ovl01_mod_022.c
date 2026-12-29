#define JPEG_INTERNALS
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

extern const INT16 D_800b6b40[DCTSIZE2];
extern const double D_800b6bc0[DCTSIZE];
extern const int D_800b6c00[DCTSIZE2];

METHODDEF void
func_800293a0 (j_decompress_ptr cinfo)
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
	  ismtbl[i] = (ISLOW_MULT_TYPE) qtbl->quantval[D_800b6c00[i]];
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
	    DESCALE(MULTIPLY16V16((INT32) qtbl->quantval[D_800b6c00[i]],
				  (INT32) D_800b6b40[i]),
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
	      ((double) qtbl->quantval[D_800b6c00[i]] *
	       D_800b6bc0[row] * D_800b6bc0[col]);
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
