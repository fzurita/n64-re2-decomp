#define JPEG_INTERNALS
#include "ijg_v5/jinclude.h"
#include "ijg_v5/jpeglib.h"

#define HUFF_LOOKAHEAD	8

typedef struct {
  INT32 mincode[17];
  INT32 maxcode[18];
  int valptr[17];
  JHUFF_TBL *pub;
  int look_nbits[1<<HUFF_LOOKAHEAD];
  UINT8 look_sym[1<<HUFF_LOOKAHEAD];
} D_DERIVED_TBL;

typedef struct {
  INT32 get_buffer;
  int bits_left;
  int last_dc_val[MAX_COMPS_IN_SCAN];
} savable_state;

#ifndef NO_STRUCT_ASSIGN
#define ASSIGN_STATE(dest,src)  ((dest) = (src))
#else
#if MAX_COMPS_IN_SCAN == 4
#define ASSIGN_STATE(dest,src)  \
	((dest).get_buffer = (src).get_buffer, \
	 (dest).bits_left = (src).bits_left, \
	 (dest).last_dc_val[0] = (src).last_dc_val[0], \
	 (dest).last_dc_val[1] = (src).last_dc_val[1], \
	 (dest).last_dc_val[2] = (src).last_dc_val[2], \
	 (dest).last_dc_val[3] = (src).last_dc_val[3])
#endif
#endif

typedef struct {
  struct jpeg_entropy_decoder pub;
  savable_state saved;
  unsigned int restarts_to_go;
  boolean printed_eod;
  D_DERIVED_TBL * dc_derived_tbls[NUM_HUFF_TBLS];
  D_DERIVED_TBL * ac_derived_tbls[NUM_HUFF_TBLS];
} huff_entropy_decoder;

typedef huff_entropy_decoder * huff_entropy_ptr;

typedef struct {
  int unread_marker;
  const JOCTET * next_input_byte;
  size_t bytes_in_buffer;
  savable_state cur;
  j_decompress_ptr cinfo;
} working_state;

extern boolean func_80029c20(working_state * state, int nbits);
extern int func_80029db4(working_state * state, D_DERIVED_TBL * htbl, int min_bits);
extern boolean func_80029f08(j_decompress_ptr cinfo);

extern const int D_800b6d00[16];
extern const int D_800b6d40[16];
extern const int D_800b6d80[];

#define fill_bit_buffer func_80029c20
#define slow_DECODE func_80029db4
#define process_restart func_80029f08
#define extend_test D_800b6d00
#define extend_offset D_800b6d40
#define jpeg_natural_order D_800b6d80

#define check_bit_buffer(state,nbits,action) \
	{ if ((state).cur.bits_left < (nbits))  \
	    if (! fill_bit_buffer(&(state), nbits))  \
	      { action; } }

#define get_bits(state,nbits) \
	(((int) ((state).cur.get_buffer >> ((state).cur.bits_left -= (nbits)))) & ((1<<(nbits))-1))

#define peek_bits(state,nbits) \
	(((int) ((state).cur.get_buffer >> ((state).cur.bits_left -  (nbits)))) & ((1<<(nbits))-1))

#define drop_bits(state,nbits) \
	((state).cur.bits_left -= (nbits))

#define huff_DECODE(result,state,htbl,donelabel) \
{ if (state.cur.bits_left < HUFF_LOOKAHEAD) {  \
    if (! fill_bit_buffer(&state, 0)) return FALSE;  \
    if (state.cur.bits_left < HUFF_LOOKAHEAD) {  \
      if ((result = slow_DECODE(&state, htbl, 1)) < 0) return FALSE;  \
      goto donelabel;  \
    }  \
  }  \
  { int nb, look;  \
    look = peek_bits(state, HUFF_LOOKAHEAD);  \
    if ((nb = htbl->look_nbits[look]) != 0) {  \
      drop_bits(state, nb);  \
      result = htbl->look_sym[look];  \
    } else {  \
      if ((result = slow_DECODE(&state, htbl, HUFF_LOOKAHEAD+1)) < 0)  \
	return FALSE;  \
    }  \
  }  \
donelabel:;  \
}

#define HUFF_EXTEND(x,s)  ((x) < extend_test[s] ? (x) + extend_offset[s] : (x))

GLOBAL boolean
func_80029fa8 (j_decompress_ptr cinfo, JBLOCKROW *MCU_data)
{
  huff_entropy_ptr entropy = (huff_entropy_ptr) cinfo->entropy;
  int s, k, r;
  int blkn, ci;
  JBLOCKROW block;
  working_state state;
  D_DERIVED_TBL * dctbl;
  D_DERIVED_TBL * actbl;
  jpeg_component_info * compptr;

  if (cinfo->restart_interval) {
    if (entropy->restarts_to_go == 0)
      if (! process_restart(cinfo))
	return FALSE;
  }

  state.unread_marker = cinfo->unread_marker;
  state.next_input_byte = cinfo->src->next_input_byte;
  state.bytes_in_buffer = cinfo->src->bytes_in_buffer;
  ASSIGN_STATE(state.cur, entropy->saved);
  state.cinfo = cinfo;

  blkn = 0;
  while (1) {
    if (blkn >= cinfo->blocks_in_MCU)
      break;
    block = MCU_data[blkn];
    ci = cinfo->MCU_membership[blkn];
    compptr = cinfo->cur_comp_info[ci];
    dctbl = entropy->dc_derived_tbls[compptr->dc_tbl_no];
    actbl = entropy->ac_derived_tbls[compptr->ac_tbl_no];

    huff_DECODE(s, state, dctbl, label1);
    if (s) {
      check_bit_buffer(state, s, return FALSE);
      r = get_bits(state, s);
      s = HUFF_EXTEND(r, s);
    }

    if (compptr->component_needed) {
      s += state.cur.last_dc_val[ci];
      state.cur.last_dc_val[ci] = s;
      (*block)[0] = (JCOEF) s;

      if (compptr->DCT_scaled_size > 1) {
        k = 1;
        while (1) {
          if (k >= DCTSIZE2)
            break;
          huff_DECODE(s, state, actbl, label2);

          r = s >> 4;
          s &= 15;

          if (s) {
            k += r;
            check_bit_buffer(state, s, return FALSE);
            r = get_bits(state, s);
            s = HUFF_EXTEND(r, s);
            (*block)[jpeg_natural_order[k]] = (JCOEF) s;
          } else {
            if (r != 15)
              break;
            k += 15;
          }
          k++;
        }
        goto next_blk;
      }
    }

    k = 1;
    while (1) {
      if (k >= DCTSIZE2)
        break;
      huff_DECODE(s, state, actbl, label3);

      r = s >> 4;
      s &= 15;

      if (s) {
        k += r;
        check_bit_buffer(state, s, return FALSE);
        drop_bits(state, s);
      } else {
        if (r != 15)
          break;
        k += 15;
      }
      k++;
    }
next_blk:
    blkn++;
  }

  cinfo->unread_marker = state.unread_marker;
  cinfo->src->next_input_byte = state.next_input_byte;
  cinfo->src->bytes_in_buffer = state.bytes_in_buffer;
  ASSIGN_STATE(entropy->saved, state.cur);

  entropy->restarts_to_go--;

  return TRUE;
}
