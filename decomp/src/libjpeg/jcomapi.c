/* libjpeg/jcomapi.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "ijg_v5/jinclude.h"
#include "ijg_v5/jpeglib.h"

GLOBAL void
jpeg_abort (j_common_ptr cinfo);
GLOBAL void
jpeg_destroy (j_common_ptr cinfo);

void jcomapi_abort(j_common_ptr cinfo) {
    s32 pool;
    s32 cur_pool;
    s32 state;

    pool = JPOOL_NUMPOOLS - 1;
    do { cur_pool = JPOOL_NUMPOOLS - 1; } while (0);
    do {
        pool -= 1;
        (*cinfo->mem->free_pool)(cinfo, cur_pool);
        cur_pool = pool;
    } while (pool > 0);
    state = 100;
    if (cinfo->is_decompressor != 0) {
        state = 200;
    }
    cinfo->global_state = state;
}

void jcomapi_destroy(j_common_ptr cinfo) {
    if (cinfo->mem != NULL) {
        (*cinfo->mem->self_destruct)(cinfo);
    }
    cinfo->mem = NULL;
    cinfo->global_state = 0;
}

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
