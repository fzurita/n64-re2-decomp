typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef s16 JCOEF;
typedef JCOEF *JCOEFPTR;
typedef u8 JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef u32 JDIMENSION;
typedef s32 ISLOW_MULT_TYPE;

typedef struct {
    u8 pad0[0x114];
    JSAMPLE *sample_range_limit;
} j_decompress_ptr_s;

typedef struct {
    u8 pad0[0x4C];
    void *dct_table;
} jpeg_component_info;

#define DCTSIZE 8
#define DCTSIZE2 64
#define CONST_BITS 13
#define PASS1_BITS 2
#define CENTERJSAMPLE 128
#define RANGE_MASK 0x3FF

#define FIX_0_720959822 ((s32)5906)
#define FIX_0_850430095 ((s32)6967)
#define FIX_1_272758580 ((s32)10426)
#define FIX_3_624509785 ((s32)29692)

#define DESCALE(x, n) (((x) + ((s32)1 << ((n) - 1))) >> (n))
#define DEQUANTIZE(coef, quantval) (((ISLOW_MULT_TYPE)(coef)) * (quantval))
#define MULTIPLY(var, const) ((var) * (const))

void func_8002f884(j_decompress_ptr_s *cinfo, jpeg_component_info *compptr,
                   JCOEFPTR coef_block, JSAMPARRAY output_buf, JDIMENSION output_col) {
    s32 tmp0, tmp10, z1;
    JCOEFPTR inptr;
    ISLOW_MULT_TYPE *quantptr;
    s32 *wsptr;
    JSAMPROW outptr;
    JSAMPLE *range_limit = cinfo->sample_range_limit + CENTERJSAMPLE;
    s32 ctr;
    s32 workspace[DCTSIZE * 2];

    inptr = coef_block;
    quantptr = (ISLOW_MULT_TYPE *)compptr->dct_table;
    wsptr = workspace;
    ctr = DCTSIZE;
    while (1) {
        if (ctr <= 0)
            break;
        if (ctr != DCTSIZE - 2 && ctr != DCTSIZE - 4 && ctr != DCTSIZE - 6) {
            if ((inptr[DCTSIZE * 1] | inptr[DCTSIZE * 3] |
                 inptr[DCTSIZE * 5] | inptr[DCTSIZE * 7]) == 0) {
                s32 dcval = DEQUANTIZE(inptr[DCTSIZE * 0], quantptr[DCTSIZE * 0]) << PASS1_BITS;
                wsptr[DCTSIZE * 0] = dcval;
                wsptr[DCTSIZE * 1] = dcval;
            } else {
                z1 = DEQUANTIZE(inptr[DCTSIZE * 0], quantptr[DCTSIZE * 0]);
                tmp10 = z1 << (CONST_BITS + 2);

                z1 = DEQUANTIZE(inptr[DCTSIZE * 7], quantptr[DCTSIZE * 7]);
                tmp0 = MULTIPLY(z1, -FIX_0_720959822);
                z1 = DEQUANTIZE(inptr[DCTSIZE * 5], quantptr[DCTSIZE * 5]);
                tmp0 += MULTIPLY(z1, FIX_0_850430095);
                z1 = DEQUANTIZE(inptr[DCTSIZE * 3], quantptr[DCTSIZE * 3]);
                tmp0 += MULTIPLY(z1, -FIX_1_272758580);
                z1 = DEQUANTIZE(inptr[DCTSIZE * 1], quantptr[DCTSIZE * 1]);
                tmp0 += MULTIPLY(z1, FIX_3_624509785);

                wsptr[DCTSIZE * 0] = (s32)DESCALE(tmp10 + tmp0, CONST_BITS - PASS1_BITS + 2);
                wsptr[DCTSIZE * 1] = (s32)DESCALE(tmp10 - tmp0, CONST_BITS - PASS1_BITS + 2);
            }
        }
        inptr++;
        quantptr++;
        wsptr++;
        ctr--;
    }

    wsptr = workspace;
    ctr = 0;
    while (1) {
        if (ctr >= 2)
            break;
        outptr = output_buf[ctr] + output_col;

        if ((wsptr[1] | wsptr[3] | wsptr[5] | wsptr[7]) == 0) {
            JSAMPLE dcval = range_limit[(s32)DESCALE((s32)wsptr[0], PASS1_BITS + 3) & RANGE_MASK];
            outptr[0] = dcval;
            outptr[1] = dcval;
            wsptr += DCTSIZE;
        } else {
            tmp10 = ((s32)wsptr[0]) << (CONST_BITS + 2);

            tmp0 = MULTIPLY((s32)wsptr[7], -FIX_0_720959822)
                 + MULTIPLY((s32)wsptr[5], FIX_0_850430095)
                 + MULTIPLY((s32)wsptr[3], -FIX_1_272758580)
                 + MULTIPLY((s32)wsptr[1], FIX_3_624509785);

            outptr[0] = range_limit[(s32)DESCALE(tmp10 + tmp0, CONST_BITS + PASS1_BITS + 3 + 2) & RANGE_MASK];
            outptr[1] = range_limit[(s32)DESCALE(tmp10 - tmp0, CONST_BITS + PASS1_BITS + 3 + 2) & RANGE_MASK];
            wsptr += DCTSIZE;
        }
        ctr++;
    }
}
