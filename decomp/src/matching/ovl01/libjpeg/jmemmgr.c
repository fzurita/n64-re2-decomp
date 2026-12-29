/*
 * jmemmgr.c (+ jutils.c tail)
 *
 * Copyright (C) 1991-1994, Thomas G. Lane.
 * This file is part of the Independent JPEG Group's software.
 * For conditions of distribution and use, see the accompanying README file.
 *
 * This file contains the JPEG system-independent memory management
 * routines.
 */

#define JPEG_INTERNALS
#define AM_MEMORY_MANAGER	/* we define jvirt_Xarray_control structs */
#include "types.h"
#include "ijg_v5/jinclude.h"
#include "ijg_v5/jpeglib.h"
#include "ijg_v5/jmemsys.h"		/* import the system-dependent declarations */

#ifndef NO_GETENV
#ifndef HAVE_STDLIB_H		/* <stdlib.h> should declare getenv() */
extern char * getenv JPP((const char * name));
#endif
#endif

#ifndef ALIGN_TYPE		/* so can override from jconfig.h */
#define ALIGN_TYPE  double
#endif


typedef union small_pool_struct * small_pool_ptr;

typedef union small_pool_struct {
  struct {
    small_pool_ptr next;	/* next in list of pools */
    size_t bytes_used;		/* how many bytes already used within pool */
    size_t bytes_left;		/* bytes still available in this pool */
  } hdr;
  ALIGN_TYPE dummy;		/* included in union to ensure alignment */
} small_pool_hdr;

typedef union large_pool_struct FAR * large_pool_ptr;

typedef union large_pool_struct {
  struct {
    large_pool_ptr next;	/* next in list of pools */
    size_t bytes_used;		/* how many bytes already used within pool */
    size_t bytes_left;		/* bytes still available in this pool */
  } hdr;
  ALIGN_TYPE dummy;		/* included in union to ensure alignment */
} large_pool_hdr;


typedef struct {
  struct jpeg_memory_mgr pub;	/* public fields */

  /* Each pool identifier (lifetime class) names a linked list of pools. */
  small_pool_ptr small_list[JPOOL_NUMPOOLS];
  large_pool_ptr large_list[JPOOL_NUMPOOLS];

  jvirt_sarray_ptr virt_sarray_list;
  jvirt_barray_ptr virt_barray_list;

  /* This counts total space obtained from jpeg_get_small/large */
  long total_space_allocated;

  /* alloc_sarray and alloc_barray set this value for use by virtual
   * array routines.
   */
  JDIMENSION last_rowsperchunk;	/* from most recent alloc_sarray/barray */
} my_memory_mgr;

typedef my_memory_mgr * my_mem_ptr;


struct jvirt_sarray_control {
  JSAMPARRAY mem_buffer;	/* => the in-memory buffer */
  JDIMENSION rows_in_array;	/* total virtual array height */
  JDIMENSION samplesperrow;	/* width of array (and of memory buffer) */
  JDIMENSION unitheight;	/* # of rows accessed by access_virt_sarray */
  JDIMENSION rows_in_mem;	/* height of memory buffer */
  JDIMENSION rowsperchunk;	/* allocation chunk size in mem_buffer */
  JDIMENSION cur_start_row;	/* first logical row # in the buffer */
  boolean dirty;		/* do current buffer contents need written? */
  boolean b_s_open;		/* is backing-store data valid? */
  jvirt_sarray_ptr next;	/* link to next virtual sarray control block */
  backing_store_info b_s_info;	/* System-dependent control info */
};

struct jvirt_barray_control {
  JBLOCKARRAY mem_buffer;	/* => the in-memory buffer */
  JDIMENSION rows_in_array;	/* total virtual array height */
  JDIMENSION blocksperrow;	/* width of array (and of memory buffer) */
  JDIMENSION unitheight;	/* # of rows accessed by access_virt_barray */
  JDIMENSION rows_in_mem;	/* height of memory buffer */
  JDIMENSION rowsperchunk;	/* allocation chunk size in mem_buffer */
  JDIMENSION cur_start_row;	/* first logical row # in the buffer */
  boolean dirty;		/* do current buffer contents need written? */
  boolean b_s_open;		/* is backing-store data valid? */
  jvirt_barray_ptr next;	/* link to next virtual barray control block */
  backing_store_info b_s_info;	/* System-dependent control info */
};


/* Local struct views matching original decompiled helper routines */
typedef struct {
    void (*fn)(void);
    u8 pad[0x10];
    s32 msg_code;
    s32 msg_parm;
} JmemErrMgr;

typedef struct {
    u8 pad[0x40];
    void *virt_sarray_list;
} JmemMgrView;

typedef struct {
    JmemErrMgr *err;
    JmemMgrView *mem;
} JmemCommonCtx;

typedef struct {
    s32 mem_buffer;
    s32 rows_in_array;
    s32 samplesperrow;
    s32 unitheight;
    u8 pad[0x10];
    s32 b_s_open;
    void *next;
} JmemVirtSarrayNode;

typedef struct JmemPoolErrMgr {
    void (*error_exit)(void);
    u8 pad0[0x10];
    s32 msg_code;
    u32 msg_parm;
} JmemPoolErrMgr;

typedef struct JmemPoolHdr {
    struct JmemPoolHdr *next;
    s32 bytes_used;
    s32 bytes_left;
} JmemPoolHdr;

typedef struct JmemVirtArrayHdr {
    u8 pad0[0x20];
    s32 open;
    struct JmemVirtArrayHdr *next;
    u8 info[8];
    void (*close_backing_store)(void *, void *);
} JmemVirtArrayHdr;

typedef struct JmemPoolMemMgr {
    u8 pad0[0x30];
    JmemPoolHdr *small_list[2];
    JmemPoolHdr *large_list[2];
    JmemVirtArrayHdr *virt_sarray_list;
    JmemVirtArrayHdr *virt_barray_list;
    s32 total_space_allocated;
} JmemPoolMemMgr;

typedef struct {
    JmemPoolErrMgr *err;
    JmemPoolMemMgr *mem;
} JmemPoolCinfo;

typedef struct {
    void (*err)(void *);
    u8 pad4[0x10];
    s32 msg_code;
    s32 msg_parm;
} JmemInitErrMgr;

typedef struct {
    JmemInitErrMgr *err;
    void *mem;
} JmemInitCinfo;

typedef struct {
    void *alloc_small_fn;
    void *alloc_large_fn;
    void *alloc_sarray_fn;
    void *alloc_barray_fn;
    void *request_virt_sarray_fn;
    void *request_virt_barray_fn;
    void *realize_virt_arrays_fn;
    void *access_virt_sarray_fn;
    void *access_virt_barray_fn;
    void *free_pool_fn;
    void *self_destruct_fn;
    s32 max_memory_to_use;
    s32 small_list[2];
    s32 large_list[2];
    s32 virt_sarray_list;
    s32 virt_barray_list;
    s32 total_space_allocated;
} JmemInitMemMgr;

extern void jmemnobs_free_large(JmemPoolCinfo *, JmemPoolHdr *, s32);
extern void *jmemnobs_get_small(void *, s32);
extern s32 jmemnobs_mem_init(void);
s32 jutils_round_up(s32 arg0, s32 arg1);


LOCAL void
out_of_memory (j_common_ptr cinfo, int which)
{
    void **arg0 = (void **) cinfo;
    (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0x2E;
    (*(s32 *)((s8 *)(*arg0) + (0x18))) = which;
    (*(s32 (**)())(*arg0))();
}


static const size_t first_pool_slop[JPOOL_NUMPOOLS] =
{
	1600,			/* first PERMANENT pool */
	16000			/* first IMAGE pool */
};

static const size_t extra_pool_slop[JPOOL_NUMPOOLS] =
{
	0,			/* additional PERMANENT pools */
	5000			/* additional IMAGE pools */
};

#define MIN_SLOP  50		/* greater than 0 to avoid futile looping */


METHODDEF void *
alloc_small (j_common_ptr cinfo, int pool_id, size_t sizeofobject)
/* Allocate a "small" object */
{
  my_mem_ptr mem = (my_mem_ptr) cinfo->mem;
  small_pool_ptr hdr_ptr, prev_hdr_ptr;
  char * data_ptr;
  size_t odd_bytes, min_request, slop;

  if (sizeofobject > (size_t) (MAX_ALLOC_CHUNK-SIZEOF(small_pool_hdr)))
    out_of_memory(cinfo, 1);

  odd_bytes = sizeofobject % SIZEOF(ALIGN_TYPE);
  if (odd_bytes > 0)
    sizeofobject += SIZEOF(ALIGN_TYPE) - odd_bytes;

  if (pool_id < 0 || pool_id >= JPOOL_NUMPOOLS)
    ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);
  prev_hdr_ptr = NULL;
  hdr_ptr = mem->small_list[pool_id];
  while (hdr_ptr != NULL) {
    if (hdr_ptr->hdr.bytes_left >= sizeofobject)
      break;
    prev_hdr_ptr = hdr_ptr;
    hdr_ptr = hdr_ptr->hdr.next;
  }

  if (hdr_ptr == NULL) {
    min_request = sizeofobject + SIZEOF(small_pool_hdr);
    if (prev_hdr_ptr == NULL)
      slop = first_pool_slop[pool_id];
    else
      slop = extra_pool_slop[pool_id];
    if (slop > (size_t) (MAX_ALLOC_CHUNK-min_request))
      slop = (size_t) (MAX_ALLOC_CHUNK-min_request);
    for (;;) {
      hdr_ptr = (small_pool_ptr) jpeg_get_small(cinfo, min_request + slop);
      if (hdr_ptr != NULL)
	break;
      slop /= 2;
      if (slop < MIN_SLOP)
	out_of_memory(cinfo, 2);
    }
    mem->total_space_allocated += min_request + slop;
    hdr_ptr->hdr.next = NULL;
    hdr_ptr->hdr.bytes_used = 0;
    hdr_ptr->hdr.bytes_left = sizeofobject + slop;
    if (prev_hdr_ptr == NULL)
      mem->small_list[pool_id] = hdr_ptr;
    else
      prev_hdr_ptr->hdr.next = hdr_ptr;
  }

  data_ptr = (char *) (hdr_ptr + 1);
  data_ptr += hdr_ptr->hdr.bytes_used;
  hdr_ptr->hdr.bytes_used += sizeofobject;
  hdr_ptr->hdr.bytes_left -= sizeofobject;

  return (void *) data_ptr;
}


METHODDEF void FAR *
alloc_large (j_common_ptr cinfo, int pool_id, size_t sizeofobject)
/* Allocate a "large" object */
{
  my_mem_ptr mem = (my_mem_ptr) cinfo->mem;
  large_pool_ptr hdr_ptr;
  size_t odd_bytes;

  if (sizeofobject > (size_t) (MAX_ALLOC_CHUNK-SIZEOF(large_pool_hdr)))
    out_of_memory(cinfo, 3);

  odd_bytes = sizeofobject % SIZEOF(ALIGN_TYPE);
  if (odd_bytes > 0)
    sizeofobject += SIZEOF(ALIGN_TYPE) - odd_bytes;

  if (pool_id < 0 || pool_id >= JPOOL_NUMPOOLS)
    ERREXIT1(cinfo, JERR_BAD_POOL_ID, pool_id);

  hdr_ptr = (large_pool_ptr) jpeg_get_large(cinfo, sizeofobject +
					    SIZEOF(large_pool_hdr));
  if (hdr_ptr == NULL)
    out_of_memory(cinfo, 4);
  mem->total_space_allocated += sizeofobject + SIZEOF(large_pool_hdr);

  hdr_ptr->hdr.next = mem->large_list[pool_id];
  hdr_ptr->hdr.bytes_used = sizeofobject;
  hdr_ptr->hdr.bytes_left = 0;
  mem->large_list[pool_id] = hdr_ptr;

  return (void FAR *) (hdr_ptr + 1);
}


GLOBAL JSAMPARRAY
alloc_sarray (j_common_ptr cinfo, int pool_id,
	      JDIMENSION samplesperrow, JDIMENSION numrows)
/* Allocate a 2-D sample array */
{
  my_mem_ptr mem = (my_mem_ptr) cinfo->mem;
  JSAMPARRAY result;
  JSAMPROW workspace;
  JDIMENSION rowsperchunk, currow, i;
  long ltemp;

  ltemp = (MAX_ALLOC_CHUNK-SIZEOF(large_pool_hdr)) /
	  ((long) samplesperrow * SIZEOF(JSAMPLE));
  if (ltemp <= 0)
    ERREXIT(cinfo, JERR_WIDTH_OVERFLOW);
  if (ltemp < (long) numrows)
    rowsperchunk = (JDIMENSION) ltemp;
  else
    rowsperchunk = numrows;
  mem->last_rowsperchunk = rowsperchunk;

  result = (JSAMPARRAY) alloc_small(cinfo, pool_id,
				    (size_t) (numrows * SIZEOF(JSAMPROW)));

  currow = 0;
  while (currow < numrows) {
    rowsperchunk = MIN(rowsperchunk, numrows - currow);
    workspace = (JSAMPROW) alloc_large(cinfo, pool_id,
	(size_t) ((size_t) rowsperchunk * (size_t) samplesperrow
		  * SIZEOF(JSAMPLE)));
    for (i = rowsperchunk; i > 0; i--) {
      result[currow++] = workspace;
      workspace += samplesperrow;
    }
  }

  return result;
}


GLOBAL JBLOCKARRAY
alloc_barray (j_common_ptr cinfo, int pool_id,
	      JDIMENSION blocksperrow, JDIMENSION numrows)
/* Allocate a 2-D coefficient-block array */
{
  my_mem_ptr mem = (my_mem_ptr) cinfo->mem;
  JBLOCKARRAY result;
  JBLOCKROW workspace;
  JDIMENSION rowsperchunk, currow, i;
  long ltemp;

  ltemp = (MAX_ALLOC_CHUNK-SIZEOF(large_pool_hdr)) /
	  ((long) blocksperrow * SIZEOF(JBLOCK));
  if (ltemp <= 0)
    ERREXIT(cinfo, JERR_WIDTH_OVERFLOW);
  if (ltemp < (long) numrows)
    rowsperchunk = (JDIMENSION) ltemp;
  else
    rowsperchunk = numrows;
  mem->last_rowsperchunk = rowsperchunk;

  result = (JBLOCKARRAY) alloc_small(cinfo, pool_id,
				     (size_t) (numrows * SIZEOF(JBLOCKROW)));

  currow = 0;
  while (currow < numrows) {
    rowsperchunk = MIN(rowsperchunk, numrows - currow);
    workspace = (JBLOCKROW) alloc_large(cinfo, pool_id,
	(size_t) ((size_t) rowsperchunk * (size_t) blocksperrow
		  * SIZEOF(JBLOCK)));
    for (i = rowsperchunk; i > 0; i--) {
      result[currow++] = workspace;
      workspace += blocksperrow;
    }
  }

  return result;
}


void jmemmgr_request_virt_sarray(JmemCommonCtx *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    JmemMgrView *mem = arg0->mem;
    JmemVirtSarrayNode *node;

    if (arg1 != 1) {
        do {
            arg0->err->msg_code = 0xB;
            arg0->err->msg_parm = arg1;
            arg0->err->fn();
        } while (0);
    }
    arg3 = jutils_round_up(arg3, arg4);
    node = (JmemVirtSarrayNode *) alloc_small((j_common_ptr) arg0, arg1, 0x74);
    node->mem_buffer = 0;
    node->rows_in_array = arg3;
    node->samplesperrow = arg2;
    node->unitheight = arg4;
    node->b_s_open = 0;
    node->next = mem->virt_sarray_list;
    mem->virt_sarray_list = node;
}


void jmemmgr_request_virt_barray(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void *temp_s3;
    void *temp_v0;

    temp_s3 = (*(s32 **)((s8 *)(arg0) + (4)));
    if (arg1 != 1) {
        do {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0xB;
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = arg1;
            (*(s32 (**)())((*(s32 **)(arg0))))();
        } while (0);
    }
    arg3 = jutils_round_up(arg3, arg4);
    temp_v0 = alloc_small((j_common_ptr) arg0, arg1, 0x74);
    (*(s32 *)(temp_v0)) = 0;
    (*(s32 *)((s8 *)(temp_v0) + (4))) = arg3;
    (*(s32 *)((s8 *)(temp_v0) + (8))) = arg2;
    (*(s32 *)((s8 *)(temp_v0) + (0xC))) = arg4;
    (*(s32 *)((s8 *)(temp_v0) + (0x20))) = 0;
    (*(s32 **)((s8 *)(temp_v0) + (0x24))) = (void *) (*(s32 **)((s8 *)(temp_s3) + (0x44)));
    (*(s32 **)((s8 *)(temp_s3) + (0x44))) = temp_v0;
}


GLOBAL void
realize_virt_arrays (j_common_ptr cinfo)
/* Allocate the in-memory buffers for any unrealized virtual arrays */
{
  my_mem_ptr mem = (my_mem_ptr) cinfo->mem;
  long space_per_unitheight, maximum_space, avail_mem;
  long unitheights, max_unitheights;
  jvirt_sarray_ptr sptr;
  jvirt_barray_ptr bptr;

  space_per_unitheight = 0;
  maximum_space = 0;
  for (sptr = mem->virt_sarray_list; sptr != NULL; sptr = sptr->next) {
    if (sptr->mem_buffer == NULL) {
      space_per_unitheight += (long) sptr->unitheight *
			      (long) sptr->samplesperrow * SIZEOF(JSAMPLE);
      maximum_space += (long) sptr->rows_in_array *
		       (long) sptr->samplesperrow * SIZEOF(JSAMPLE);
    }
  }
  for (bptr = mem->virt_barray_list; bptr != NULL; bptr = bptr->next) {
    if (bptr->mem_buffer == NULL) {
      space_per_unitheight += (long) bptr->unitheight *
			      (long) bptr->blocksperrow * SIZEOF(JBLOCK);
      maximum_space += (long) bptr->rows_in_array *
		       (long) bptr->blocksperrow * SIZEOF(JBLOCK);
    }
  }

  if (space_per_unitheight <= 0)
    return;

  avail_mem = jpeg_mem_available(cinfo, space_per_unitheight, maximum_space,
				 mem->total_space_allocated);

  if (avail_mem >= maximum_space)
    max_unitheights = 1000000000L;
  else {
    max_unitheights = avail_mem / space_per_unitheight;
    if (max_unitheights <= 0)
      max_unitheights = 1;
  }

  for (sptr = mem->virt_sarray_list; sptr != NULL; sptr = sptr->next) {
    if (sptr->mem_buffer == NULL) {
      unitheights = ((long) sptr->rows_in_array - 1L) / sptr->unitheight + 1L;
      if (unitheights <= max_unitheights) {
	sptr->rows_in_mem = sptr->rows_in_array;
      } else {
	sptr->rows_in_mem = (JDIMENSION) (max_unitheights * sptr->unitheight);
	jpeg_open_backing_store(cinfo, & sptr->b_s_info,
				(long) sptr->rows_in_array *
				(long) sptr->samplesperrow *
				(long) SIZEOF(JSAMPLE));
	sptr->b_s_open = TRUE;
      }
      sptr->mem_buffer = alloc_sarray(cinfo, JPOOL_IMAGE,
				      sptr->samplesperrow, sptr->rows_in_mem);
      sptr->rowsperchunk = mem->last_rowsperchunk;
      sptr->cur_start_row = 0;
      sptr->dirty = FALSE;
    }
  }

  for (bptr = mem->virt_barray_list; bptr != NULL; bptr = bptr->next) {
    if (bptr->mem_buffer == NULL) {
      unitheights = ((long) bptr->rows_in_array - 1L) / bptr->unitheight + 1L;
      if (unitheights <= max_unitheights) {
	bptr->rows_in_mem = bptr->rows_in_array;
      } else {
	bptr->rows_in_mem = (JDIMENSION) (max_unitheights * bptr->unitheight);
	jpeg_open_backing_store(cinfo, & bptr->b_s_info,
				(long) bptr->rows_in_array *
				(long) bptr->blocksperrow *
				(long) SIZEOF(JBLOCK));
	bptr->b_s_open = TRUE;
      }
      bptr->mem_buffer = alloc_barray(cinfo, JPOOL_IMAGE,
				      bptr->blocksperrow, bptr->rows_in_mem);
      bptr->rowsperchunk = mem->last_rowsperchunk;
      bptr->cur_start_row = 0;
      bptr->dirty = FALSE;
    }
  }
}


GLOBAL void
do_sarray_io (j_common_ptr cinfo, jvirt_sarray_ptr ptr, boolean writing)
/* Do backing store read or write of a virtual sample array */
{
  long bytesperrow, file_offset, byte_count, rows, i;

  bytesperrow = (long) ptr->samplesperrow * SIZEOF(JSAMPLE);
  file_offset = ptr->cur_start_row * bytesperrow;
  for (i = 0; i < (long) ptr->rows_in_mem; i += ptr->rowsperchunk) {
    rows = MIN((long) ptr->rowsperchunk, (long) ptr->rows_in_mem - i);
    rows = MIN(rows, (long) ptr->rows_in_array -
		    ((long) ptr->cur_start_row + i));
    if (rows <= 0)
      break;
    byte_count = rows * bytesperrow;
    if (writing)
      (*ptr->b_s_info.write_backing_store) (cinfo, & ptr->b_s_info,
					    (void FAR *) ptr->mem_buffer[i],
					    file_offset, byte_count);
    else
      (*ptr->b_s_info.read_backing_store) (cinfo, & ptr->b_s_info,
					   (void FAR *) ptr->mem_buffer[i],
					   file_offset, byte_count);
    file_offset += byte_count;
  }
}


GLOBAL void
do_barray_io (j_common_ptr cinfo, jvirt_barray_ptr ptr, boolean writing)
/* Do backing store read or write of a virtual coefficient-block array */
{
  long bytesperrow, file_offset, byte_count, rows, i;

  bytesperrow = (long) ptr->blocksperrow * SIZEOF(JBLOCK);
  file_offset = ptr->cur_start_row * bytesperrow;
  for (i = 0; i < (long) ptr->rows_in_mem; i += ptr->rowsperchunk) {
    rows = MIN((long) ptr->rowsperchunk, (long) ptr->rows_in_mem - i);
    rows = MIN(rows, (long) ptr->rows_in_array -
		    ((long) ptr->cur_start_row + i));
    if (rows <= 0)
      break;
    byte_count = rows * bytesperrow;
    if (writing)
      (*ptr->b_s_info.write_backing_store) (cinfo, & ptr->b_s_info,
					    (void FAR *) ptr->mem_buffer[i],
					    file_offset, byte_count);
    else
      (*ptr->b_s_info.read_backing_store) (cinfo, & ptr->b_s_info,
					   (void FAR *) ptr->mem_buffer[i],
					   file_offset, byte_count);
    file_offset += byte_count;
  }
}


s32 jmemmgr_access_virt_sarray(void **arg0, void *arg1, u32 arg2, s32 arg3) {
    s32 var_v0;
    u32 temp_a0;

    if ((arg2 >= (u32) (*(u32 *)((s8 *)(arg1) + (4)))) || ((*(s32 *)(arg1)) == 0)) {
        (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0xF;
        (*(s32 (**)(s32 **))(*arg0))((s32 **)arg0);
    }
    temp_a0 = (*(u32 *)((s8 *)(arg1) + (0x18)));
    if ((arg2 < temp_a0) || ((u32) (arg2 + (*(s32 *)((s8 *)(arg1) + (0xC)))) > (u32) (temp_a0 + (*(s32 *)((s8 *)(arg1) + (0x10)))))) {
        if ((*(s32 *)((s8 *)(arg1) + (0x20))) == 0) {
            (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0x3D;
            (*(s32 (**)(s32 **))(*arg0))((s32 **)arg0);
        }
        if ((*(s32 *)((s8 *)(arg1) + (0x1C))) != 0) {
            do_sarray_io((j_common_ptr) arg0, (jvirt_sarray_ptr) arg1, 1);
            (*(s32 *)((s8 *)(arg1) + (0x1C))) = 0;
        }
        if ((u32) (*(u32 *)((s8 *)(arg1) + (0x18))) < arg2) {
            (*(u32 *)((s8 *)(arg1) + (0x18))) = arg2;
        } else {
            var_v0 = (arg2 + (*(s32 *)((s8 *)(arg1) + (0xC)))) - (*(s32 *)((s8 *)(arg1) + (0x10)));
            if (var_v0 < 0) {
                var_v0 = 0;
            }
            (*(u32 *)((s8 *)(arg1) + (0x18))) = (u32) var_v0;
        }
        if (arg3 == 0) {
            do_sarray_io((j_common_ptr) arg0, (jvirt_sarray_ptr) arg1, 0);
            goto check_writable;
        }
        goto mark_dirty;
    }
check_writable:
    if (arg3 != 0) {
mark_dirty:
        (*(s32 *)((s8 *)(arg1) + (0x1C))) = 1;
    }
    return (*(s32 *)(arg1)) + ((arg2 - (*(u32 *)((s8 *)(arg1) + (0x18)))) * 4);
}


s32 jmemmgr_access_virt_barray(void **arg0, void *arg1, u32 arg2, s32 arg3) {
    s32 var_v0;
    u32 temp_a0;

    if ((arg2 >= (u32) (*(u32 *)((s8 *)(arg1) + (4)))) || ((*(s32 *)(arg1)) == 0)) {
        (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0xF;
        (*(s32 (**)(void **))(*arg0))(arg0);
    }
    temp_a0 = (*(u32 *)((s8 *)(arg1) + (0x18)));
    if ((arg2 < temp_a0) || ((u32) (arg2 + (*(s32 *)((s8 *)(arg1) + (0xC)))) > (u32) (temp_a0 + (*(s32 *)((s8 *)(arg1) + (0x10)))))) {
        if ((*(s32 *)((s8 *)(arg1) + (0x20))) == 0) {
            (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0x3D;
            (*(s32 (**)(void **))(*arg0))(arg0);
        }
        if ((*(s32 *)((s8 *)(arg1) + (0x1C))) != 0) {
            do_barray_io((j_common_ptr) arg0, (jvirt_barray_ptr) arg1, 1);
            (*(s32 *)((s8 *)(arg1) + (0x1C))) = 0;
        }
        if ((u32) (*(u32 *)((s8 *)(arg1) + (0x18))) < arg2) {
            (*(u32 *)((s8 *)(arg1) + (0x18))) = arg2;
        } else {
            var_v0 = (arg2 + (*(s32 *)((s8 *)(arg1) + (0xC)))) - (*(s32 *)((s8 *)(arg1) + (0x10)));
            if (var_v0 < 0) {
                var_v0 = 0;
            }
            (*(u32 *)((s8 *)(arg1) + (0x18))) = (u32) var_v0;
        }
        if (arg3 == 0) {
            do_barray_io((j_common_ptr) arg0, (jvirt_barray_ptr) arg1, 0);
            goto check_writable;
        }
        goto mark_dirty;
    }
check_writable:
    if (arg3 != 0) {
mark_dirty:
        (*(s32 *)((s8 *)(arg1) + (0x1C))) = 1;
    }
    return (*(s32 *)(arg1)) + ((arg2 - (*(u32 *)((s8 *)(arg1) + (0x18)))) * 4);
}


void jmemmgr_free_pool(JmemPoolCinfo *arg0, u32 arg1) {
    extern void jmemnobs_free_small(JmemPoolCinfo *, JmemPoolHdr *, s32);

    JmemPoolMemMgr *mem = arg0->mem;
    JmemPoolHdr *hdr;
    void *next;
    s32 freed;

    if (arg1 >= 2U) {
        arg0->err->msg_code = 11;
        arg0->err->msg_parm = arg1;
        arg0->err->error_exit();
    }
    if (arg1 == 1) {
        for (next = mem->virt_sarray_list; next != NULL; next = ((JmemVirtArrayHdr *)next)->next) {
            if (((JmemVirtArrayHdr *)next)->open) {
                ((JmemVirtArrayHdr *)next)->open = 0;
                ((JmemVirtArrayHdr *)next)->close_backing_store(arg0, ((JmemVirtArrayHdr *)next)->info);
            }
        }
        mem->virt_sarray_list = NULL;
        for (next = mem->virt_barray_list; next != NULL; next = ((JmemVirtArrayHdr *)next)->next) {
            if (((JmemVirtArrayHdr *)next)->open) {
                ((JmemVirtArrayHdr *)next)->open = 0;
                ((JmemVirtArrayHdr *)next)->close_backing_store(arg0, ((JmemVirtArrayHdr *)next)->info);
            }
        }
        mem->virt_barray_list = NULL;
    }
    hdr = mem->large_list[arg1];
    mem->large_list[arg1] = NULL;
loop1:
    if (hdr != NULL) {
        next = hdr->next;
        freed = hdr->bytes_used + hdr->bytes_left + 0x10;
        jmemnobs_free_large(arg0, hdr, freed);
        mem->total_space_allocated -= freed;
        hdr = (JmemPoolHdr *)next;
        goto loop1;
    }
    hdr = mem->small_list[arg1];
    mem->small_list[arg1] = NULL;
loop2:
    if (hdr != NULL) {
        next = hdr->next;
        freed = hdr->bytes_used + hdr->bytes_left + 0x10;
        jmemnobs_free_small(arg0, hdr, freed);
        mem->total_space_allocated -= freed;
        hdr = (JmemPoolHdr *)next;
        goto loop2;
    }
}


void jmemmgr_self_destruct(void *arg0) {
    extern void jmemnobs_free_small();
    extern void jmemnobs_mem_term();

    s32 var_s0;

    var_s0 = 1;
    do {
        jmemmgr_free_pool((JmemPoolCinfo *)arg0, var_s0);
        var_s0 -= 1;
    } while (var_s0 >= 0);
    jmemnobs_free_small(arg0, (*(s32 *)((s8 *)(arg0) + (4))), 0x50);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0;
    jmemnobs_mem_term(arg0);
}


void jmemmgr_init_memory_mgr(JmemInitCinfo *arg0) {
    extern void jmemnobs_mem_term(void *);

    s32 max_mem;
    JmemInitMemMgr *mem;
    s32 i;
    arg0->mem = NULL;
    max_mem = jmemnobs_mem_init();
    mem = (JmemInitMemMgr *)jmemnobs_get_small(arg0, 0x50);
    if (mem == NULL) {
        jmemnobs_mem_term(arg0);
        arg0->err->msg_code = 0x2E;
        arg0->err->msg_parm = 0;
        arg0->err->err(arg0);
    }
    mem->alloc_small_fn = (void *)alloc_small;
    mem->alloc_large_fn = (void *)alloc_large;
    mem->alloc_sarray_fn = (void *)alloc_sarray;
    mem->alloc_barray_fn = (void *)alloc_barray;
    mem->request_virt_sarray_fn = (void *)jmemmgr_request_virt_sarray;
    mem->request_virt_barray_fn = (void *)jmemmgr_request_virt_barray;
    mem->realize_virt_arrays_fn = (void *)realize_virt_arrays;
    mem->access_virt_sarray_fn = (void *)jmemmgr_access_virt_sarray;
    mem->access_virt_barray_fn = (void *)jmemmgr_access_virt_barray;
    mem->free_pool_fn = (void *)jmemmgr_free_pool;
    mem->self_destruct_fn = (void *)jmemmgr_self_destruct;
    mem->max_memory_to_use = max_mem;
    for (i = 1; i >= 0; i--) {
        mem->small_list[i] = 0;
        mem->large_list[i] = 0;
    }
    mem->virt_sarray_list = 0;
    mem->virt_barray_list = 0;
    mem->total_space_allocated = 0x50;
    arg0->mem = mem;
}


s32 jutils_div_round_up(s32 arg0, s32 arg1) {
    return (s32) ((arg0 + arg1) - 1) / arg1;
}


s32 jutils_round_up(s32 arg0, s32 arg1) {
    arg0 = arg0 - 1;
    arg0 += arg1;
    return arg0 - (arg0 % arg1);
}


void jutils_copy_sample_rows(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 var_t0;
    s32 var_v1;
    u8 **var_a0;
    u8 **var_a2;
    u8 *var_a1;
    u8 *var_a3;

    var_a0 = (u8 **)(arg0 + (arg1 * 4));
    var_t0 = arg4;
    var_a2 = (u8 **)(arg2 + (arg3 * 4));
    if (var_t0 > 0) {
        do {
            var_a3 = *var_a0++;
            var_a1 = *var_a2++;
            for (var_v1 = arg5; var_v1 != 0; var_v1--) {
                *var_a1++ = *var_a3++;
            }
            var_t0 -= 1;
        } while (var_t0 > 0);
    }
}


void jutils_copy_block_row(u16 *arg0, u16 *arg1, s32 arg2) {
    s32 var_a2;
    u16 *var_a0;
    u16 *var_a1;
    u16 temp_v0;

    var_a0 = arg0;
    var_a1 = arg1;
    var_a2 = arg2 << 6;
    if (var_a2 > 0) {
        do {
            temp_v0 = *var_a0;
            var_a0 += 1;
            var_a2 -= 1;
            *var_a1 = temp_v0;
            var_a1 += 1;
        } while (var_a2 > 0);
    }
}


void jutils_zero_far(s8 *arg0, s32 arg1) {
    s32 var_a1;
    s8 *var_a0;

    var_a0 = arg0;
    var_a1 = arg1;
    if (var_a1 != 0) {
        do {
            *var_a0 = 0;
            var_a1 -= 1;
            var_a0 += 1;
        } while (var_a1 != 0);
    }
}
