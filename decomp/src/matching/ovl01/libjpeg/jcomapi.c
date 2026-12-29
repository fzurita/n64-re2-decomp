/* Merged Pure-C TU: ovl01/game/ovl01_mod_005 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "ijg_v5/jinclude.h"
#include "ijg_v5/jpeglib.h"

GLOBAL void
jpeg_abort (j_common_ptr cinfo);
GLOBAL void
jpeg_destroy (j_common_ptr cinfo);

void jcomapi_abort(void *arg0) {
    s32 var_a1;
    s32 var_s0;
    s32 var_v1;

    var_s0 = 1;
    do { var_a1 = 1; } while (0);
    do {
        var_s0 -= 1;
        (*(s32 (**)(void *, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (4)))) + (0x24)))(arg0, var_a1);
        var_a1 = var_s0;
    } while (var_s0 > 0);
    var_v1 = 0x64;
    if ((*(s32 *)((s8 *)(arg0) + (0xC))) != 0) {
        var_v1 = 0xC8;
    }
    (*(s32 *)((s8 *)(arg0) + (0x10))) = var_v1;
}

void jcomapi_destroy(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (4)));
    if (temp_v0 != NULL) {
        (*(s32 (**)())((s8 *)(temp_v0) + (0x28)))();
    }
    (*(s32 **)((s8 *)(arg0) + (4))) = NULL;
    (*(s32 *)((s8 *)(arg0) + (0x10))) = 0;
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
