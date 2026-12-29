/* Merged Pure-C TU: ovl01/game/ovl01_mod_018 (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#define JPEG_INTERNALS
#include "types.h"
#include "ijg_v5/jinclude.h"
#include "ijg_v5/jpeglib.h"

typedef struct {
  struct jpeg_d_main_controller pub; /* public fields */

  /* Pointer to allocated workspace (M or M+2 row groups). */
  JSAMPARRAY buffer[MAX_COMPONENTS];

  boolean buffer_full;		/* Have we gotten an iMCU row from decoder? */
  JDIMENSION rowgroup_ctr;	/* counts row groups output to postprocessor */

  /* Remaining fields are only used in the context case. */

  /* These are the master pointers to the funny-order pointer lists. */
  JSAMPIMAGE xbuffer[2];	/* pointers to weird pointer lists */

  int whichptr;			/* indicates which pointer set is now in use */
  int context_state;		/* process_data state machine status */
  JDIMENSION rowgroups_avail;	/* row groups available to postprocessor */
  JDIMENSION iMCU_row_ctr;	/* counts iMCU rows to detect image top/bot */
} my_main_controller;
typedef my_main_controller * my_main_ptr;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x14];
    s32 f24;
    u8 pad28[0x28];
} Comp2a7b4;
typedef struct {
    u8 pad0[0x3C];
    s32 **f3C;
    s32 **f40;
} Sub168;
typedef struct {
    u8 pad0[0x20];
    s32 f20;
    u8 pad24[0x8C];
    Comp2a7b4 *fB0;
    u8 padB4[0x58];
    s32 f10C;
    u8 pad110[0x58];
    Sub168 *f168;
} Arg2a7b4;
typedef struct {
    u8 pad0[0x34];
    s32 f34;
    u32 f38;
    s32 f3c[2];
    s32 f44;
    s32 f48;
    u32 f4c;
    s32 f50;
} Sub;
typedef struct { s32 f0; s32 (*f4)(); } Vt;
typedef struct {
    u8 pad0[0x10C];
    s32 f10c;
    s32 f110;
    u8 pad114[0x54];
    Sub *f168;
    Vt *f16c;
    Vt *f170;
} Ctx;

LOCAL void
set_wraparound_pointers (j_decompress_ptr cinfo)
/* Set up the "wraparound" pointers at top and bottom of the pointer lists.
 * This changes the pointer list state from top-of-image to the normal state.
 */;
METHODDEF void
start_pass_main (j_decompress_ptr cinfo, J_BUF_MODE pass_mode);
METHODDEF void
process_data_context_main (j_decompress_ptr cinfo,
			   JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
			   JDIMENSION out_rows_avail);
GLOBAL void make_funny_pointers (j_decompress_ptr cinfo);
GLOBAL void process_data_simple_main (j_decompress_ptr cinfo, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr, JDIMENSION out_rows_avail);
GLOBAL void set_bottom_pointers (j_decompress_ptr cinfo);
void jdmainct_process_data_context(Ctx *arg0, s32 arg1, u32 *arg2, u32 arg3);

#define JPEG_INTERNALS
#define CTX_PREPARE_FOR_IMCU	0	/* need to prepare for MCU row */
#define CTX_PROCESS_IMCU	1	/* feeding iMCU to postprocessor */
#define CTX_POSTPONED_ROW	2	/* feeding postponed row group */
#ifdef D_MULTISCAN_FILES_SUPPORTED

#endif
#ifdef QUANT_2PASS_SUPPORTED

#endif
GLOBAL void
make_funny_pointers (j_decompress_ptr cinfo)
/* Create the funny pointer lists discussed in the comments above.
 * The actual workspace is already allocated (in main->buffer),
 * we just have to make the curiously ordered lists.
 */
{
  my_main_ptr main = (my_main_ptr) cinfo->main;
  int ci, i, rgroup;
  int M = cinfo->min_DCT_scaled_size;
  jpeg_component_info *compptr;
  JSAMPARRAY buf, xbuf0, xbuf1;

  /* Get top-level space for component array pointers.
   * We alloc both arrays with one call to save a few cycles.
   */
  main->xbuffer[0] = (JSAMPIMAGE)
    (*cinfo->mem->alloc_small) ((j_common_ptr) cinfo, JPOOL_IMAGE,
				cinfo->num_components * 2 * SIZEOF(JSAMPARRAY));
  main->xbuffer[1] = main->xbuffer[0] + cinfo->num_components;

  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components;
       ci++, compptr++) {
    rgroup = (compptr->v_samp_factor * compptr->DCT_scaled_size) /
      cinfo->min_DCT_scaled_size; /* height of a row group of component */
    /* Get space for pointer lists --- M+4 row groups in each list.
     * We alloc both pointer lists with one call to save a few cycles.
     */
    xbuf0 = (JSAMPARRAY)
      (*cinfo->mem->alloc_small) ((j_common_ptr) cinfo, JPOOL_IMAGE,
				  2 * (rgroup * (M + 4)) * SIZEOF(JSAMPROW));
    xbuf0 += rgroup;		/* want one row group at negative offsets */
    main->xbuffer[0][ci] = xbuf0;
    xbuf1 = xbuf0 + (rgroup * (M + 4));
    main->xbuffer[1][ci] = xbuf1;
    /* First copy the workspace pointers as-is */
    buf = main->buffer[ci];
    for (i = 0; i < rgroup * (M + 2); i++) {
      xbuf0[i] = xbuf1[i] = buf[i];
    }
    /* In the second list, put the last four row groups in swapped order */
    for (i = 0; i < rgroup * 2; i++) {
      xbuf1[rgroup*(M-2) + i] = buf[rgroup*M + i];
      xbuf1[rgroup*M + i] = buf[rgroup*(M-2) + i];
    }
    /* The wraparound pointers at top and bottom will be filled later
     * (see set_wraparound_pointers, below).  Initially we want the "above"
     * pointers to duplicate the first actual data line.  This only needs
     * to happen in xbuffer[0].
     */
    for (i = 0; i < rgroup; i++) {
      xbuf0[i - rgroup] = xbuf0[0];
    }
  }
}

#ifdef D_MULTISCAN_FILES_SUPPORTED

METHODDEF void
process_data_input_only (j_decompress_ptr cinfo,
			 JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
			 JDIMENSION out_rows_avail);


#endif /* D_MULTISCAN_FILES_SUPPORTED */
#ifdef QUANT_2PASS_SUPPORTED

METHODDEF void
process_data_crank_post (j_decompress_ptr cinfo,
			 JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
			 JDIMENSION out_rows_avail);


#endif /* QUANT_2PASS_SUPPORTED */
void jdmainct_set_wraparound_pointers(Arg2a7b4 *arg0) {
    Sub168 *temp_s0 = arg0->f168;
    s32 temp_v1 = arg0->f10C;
    Comp2a7b4 *p = arg0->fB0;
    s32 i;

    for (i = 0; i < arg0->f20; i++, p++) {
        s32 temp_lo = (p->fC * p->f24) / arg0->f10C;
        s32 *t2 = temp_s0->f3C[i];
        s32 *t0 = temp_s0->f40[i];
        s32 j;
        for (j = 0; j < temp_lo; j++) {
            t2[j - temp_lo] = t2[temp_lo * (temp_v1 + 1) + j];
            t0[j - temp_lo] = t0[temp_lo * (temp_v1 + 1) + j];
            t2[temp_lo * (temp_v1 + 2) + j] = t2[j];
            t0[temp_lo * (temp_v1 + 2) + j] = t0[j];
        }
    }
}

GLOBAL void
set_bottom_pointers (j_decompress_ptr cinfo)
/* Change the pointer lists to duplicate the last sample row at the bottom
 * of the image.  whichptr indicates which xbuffer holds the final iMCU row.
 * Also sets rowgroups_avail to indicate number of nondummy row groups in row.
 */
{
  my_main_ptr main = (my_main_ptr) cinfo->main;
  int ci, i, rgroup, iMCUheight, rows_left;
  jpeg_component_info *compptr;
  JSAMPARRAY xbuf;

  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components;
       ci++, compptr++) {
    /* Count sample rows in one iMCU row and in one row group */
    iMCUheight = compptr->v_samp_factor * compptr->DCT_scaled_size;
    rgroup = iMCUheight / cinfo->min_DCT_scaled_size;
    /* Count nondummy sample rows remaining for this component */
    rows_left = (int) (compptr->downsampled_height % (JDIMENSION) iMCUheight);
    if (rows_left == 0) rows_left = iMCUheight;
    /* Count nondummy row groups.  Should get same answer for each component,
     * so we need only do it once.
     */
    if (ci == 0) {
      main->rowgroups_avail = (JDIMENSION) ((rows_left-1) / rgroup + 1);
    }
    /* Duplicate the last real sample row rgroup*2 times; this pads out the
     * last partial rowgroup and ensures at least one full rowgroup of context.
     */
    xbuf = main->xbuffer[main->whichptr][ci];
    for (i = 0; i < rgroup * 2; i++) {
      xbuf[rows_left + i] = xbuf[rows_left-1];
    }
  }
}

void jdmainct_start_pass(void *arg0, s32 arg1) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x168)));
    (*(s32 *)((s8 *)(temp_s0) + (8))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x60)));
    if (arg1 == 0) {
        if ((*(s32 *)((s8 *)(arg0) + (0x40))) == 0) {
            if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x180)))) + (8))) != 0) {
                (*(s32 **)((s8 *)(temp_s0) + (4))) = &jdmainct_process_data_context;
                make_funny_pointers((j_decompress_ptr)arg0);
                (*(s32 *)((s8 *)(temp_s0) + (0x44))) = 0;
                (*(s32 *)((s8 *)(temp_s0) + (0x48))) = 0;
                (*(s32 *)((s8 *)(temp_s0) + (0x50))) = 0;
            } else {
                (*(s32 **)((s8 *)(temp_s0) + (4))) = &process_data_simple_main;
            }
            (*(s32 *)((s8 *)(temp_s0) + (0x34))) = 0;
            (*(s32 *)((s8 *)(temp_s0) + (0x38))) = 0;
        }
    } else {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 4;
        (*(s32 (**)())((*(s32 **)(arg0))))();
    }
}

GLOBAL void
process_data_simple_main (j_decompress_ptr cinfo,
			  JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
			  JDIMENSION out_rows_avail)
{
  my_main_ptr main = (my_main_ptr) cinfo->main;
  JDIMENSION rowgroups_avail;

  /* Read input data if we haven't filled the main buffer yet */
  if (! main->buffer_full) {
    if (! (*cinfo->coef->decompress_data) (cinfo, main->buffer))
      return;			/* suspension forced, can do nothing more */
    main->buffer_full = TRUE;	/* OK, we have an iMCU row to work with */
  }

  /* There are always min_DCT_scaled_size row groups in an iMCU row. */
  rowgroups_avail = (JDIMENSION) cinfo->min_DCT_scaled_size;
  /* Note: at the bottom of the image, we may pass extra garbage row groups
   * to the postprocessor.  The postprocessor has to check for bottom
   * of image anyway (at row resolution), so no point in us doing it too.
   */

  /* Feed the postprocessor */
  (*cinfo->post->post_process_data) (cinfo, main->buffer,
				     &main->rowgroup_ctr, rowgroups_avail,
				     output_buf, out_row_ctr, out_rows_avail);

  /* Has postprocessor consumed all the data yet? If so, mark buffer empty */
  if (main->rowgroup_ctr >= rowgroups_avail) {
    main->buffer_full = FALSE;
    main->rowgroup_ctr = 0;
  }
}

void jdmainct_process_data_context(Ctx *arg0, s32 arg1, u32 *arg2, u32 arg3) {
    Sub *s0 = arg0->f168;
    if (s0->f34 == 0) {
        if (arg0->f16c->f4(arg0, s0->f3c[s0->f44]) == 0) {
            return;
        }
        s0->f34 = 1;
        s0->f50 += 1;
    }
    switch (s0->f48) {
    case 2:
        arg0->f170->f4(arg0, s0->f3c[s0->f44], &s0->f38, s0->f4c, arg1, arg2, arg3);
        if (s0->f38 < s0->f4c) {
            return;
        }
        s0->f48 = 0;
        if (*arg2 >= arg3) {
            return;
        }
    case 0:
        s0->f38 = 0;
        s0->f4c = arg0->f10c - 1;
        if (s0->f50 == arg0->f110) {
            set_bottom_pointers(arg0);
        }
        s0->f48 = 1;
    case 1:
        arg0->f170->f4(arg0, s0->f3c[s0->f44], &s0->f38, s0->f4c, arg1, arg2, arg3);
        if (s0->f38 < s0->f4c) {
            return;
        }
        if (s0->f50 == 1) {
            jdmainct_set_wraparound_pointers(arg0);
        }
        s0->f34 = 0;
        s0->f44 ^= 1;
        s0->f38 = arg0->f10c + 1;
        s0->f4c = arg0->f10c + 2;
        s0->f48 = 2;
        break;
    }
}

GLOBAL void
jinit_d_main_controller (j_decompress_ptr cinfo, boolean need_full_buffer)
{
  my_main_ptr main;
  int ci, rgroup, ngroups;
  jpeg_component_info *compptr;

  main = (my_main_ptr)
    (*cinfo->mem->alloc_small) ((j_common_ptr) cinfo, JPOOL_IMAGE,
				SIZEOF(my_main_controller));
  cinfo->main = (struct jpeg_d_main_controller *) main;
  main->pub.start_pass = start_pass_main;

  if (need_full_buffer)		/* shouldn't happen */
    ERREXIT(cinfo, JERR_BAD_BUFFER_MODE);

  /* In raw-data mode, we don't need a workspace.  This module doesn't
   * do anything useful in that mode, except pass calls through to the
   * coef controller in CRANK_SOURCE mode (ie, reading a multiscan file).
   */
  if (cinfo->raw_data_out)
    return;

  /* Allocate the workspace.
   * ngroups is the number of row groups we need.
   */
  if (cinfo->upsample->need_context_rows) {
    if (cinfo->min_DCT_scaled_size < 2) /* unsupported, see comments above */
      ERREXIT(cinfo, JERR_NOTIMPL);
    ngroups = cinfo->min_DCT_scaled_size + 2;
  } else {
    ngroups = cinfo->min_DCT_scaled_size;
  }

  for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components;
       ci++, compptr++) {
    rgroup = (compptr->v_samp_factor * compptr->DCT_scaled_size) /
      cinfo->min_DCT_scaled_size; /* height of a row group of component */
    main->buffer[ci] = (*cinfo->mem->alloc_sarray)
			((j_common_ptr) cinfo, JPOOL_IMAGE,
			 compptr->width_in_blocks * compptr->DCT_scaled_size,
			 (JDIMENSION) (rgroup * ngroups));
  }
}
