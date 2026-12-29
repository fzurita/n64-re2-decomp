/* Merged Pure-C TU: ovl01/game/ovl01_mod_013 (2 TUs, profile=gcc281_o2_uchar_asn64) */
#include "ijg_v5/jinclude.h"
#include "ijg_v5/jpeglib.h"

GLOBAL void
jpeg_abort (j_common_ptr cinfo);
GLOBAL void
jpeg_destroy (j_common_ptr cinfo);

#define JPEG_INTERNALS
GLOBAL JQUANT_TBL *
jpeg_alloc_quant_table (j_common_ptr cinfo)
{
  JQUANT_TBL *tbl;

  tbl = (JQUANT_TBL *)
    (*cinfo->mem->alloc_small) (cinfo, JPOOL_PERMANENT, SIZEOF(JQUANT_TBL));
  tbl->sent_table = FALSE;	/* make sure this is false in any new table */
  return tbl;
}

GLOBAL JHUFF_TBL *
jpeg_alloc_huff_table (j_common_ptr cinfo)
{
  JHUFF_TBL *tbl;

  tbl = (JHUFF_TBL *)
    (*cinfo->mem->alloc_small) (cinfo, JPOOL_PERMANENT, SIZEOF(JHUFF_TBL));
  tbl->sent_table = FALSE;	/* make sure this is false in any new table */
  return tbl;
}
