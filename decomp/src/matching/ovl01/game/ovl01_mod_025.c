typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct JpegErr {
    void (*error_exit)(void *);
    u8 pad4[0x10];
    s32 msg_code;
    s32 msg_parm;
} JpegErr;

typedef struct {
    u8 pad0[0x14];
    s32 dc_tbl_no;
    s32 ac_tbl_no;
} CompInfo;

typedef struct {
    u8 pad0[0xC];
    s32 bits_left;
    s32 last_dc_val[4];
    s32 restarts_to_go;
    s32 next_restart_num;
    void *dc_derived_tbls[4];
    void *ac_derived_tbls[4];
} HuffEntropy;

typedef struct {
    JpegErr *err;
    u8 pad4[0x88];
    void *dc_huff_tbl_ptrs[4];
    void *ac_huff_tbl_ptrs[4];
    u8 padAC[0x3C];
    s32 restart_interval;
    u8 padEC[0x2C];
    s32 comps_in_scan;
    CompInfo *cur_comp_info[4];
    u8 pad12C[0x4C];
    HuffEntropy *entropy;
} JpegDecomp;

extern void func_800299fc(JpegDecomp *, void *, void **);

void func_800298a0(JpegDecomp *cinfo) {
    HuffEntropy *entropy = cinfo->entropy;
    s32 ci;
    s32 dctbl;
    s32 actbl;
    CompInfo *compptr;

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        compptr = cinfo->cur_comp_info[ci];
        dctbl = compptr->dc_tbl_no;
        actbl = compptr->ac_tbl_no;
        if (dctbl < 0 || dctbl >= 4 || cinfo->dc_huff_tbl_ptrs[dctbl] == NULL) {
            cinfo->err->msg_code = 0x2A;
            cinfo->err->msg_parm = dctbl;
            cinfo->err->error_exit(cinfo);
        }
        if (actbl < 0 || actbl >= 4 || cinfo->ac_huff_tbl_ptrs[actbl] == NULL) {
            cinfo->err->msg_code = 0x2A;
            cinfo->err->msg_parm = actbl;
            cinfo->err->error_exit(cinfo);
        }
        func_800299fc(cinfo, cinfo->dc_huff_tbl_ptrs[dctbl], &entropy->dc_derived_tbls[dctbl]);
        func_800299fc(cinfo, cinfo->ac_huff_tbl_ptrs[actbl], &entropy->ac_derived_tbls[actbl]);
        entropy->last_dc_val[ci] = 0;
    }
    entropy->bits_left = 0;
    entropy->next_restart_num = 0;
    entropy->restarts_to_go = cinfo->restart_interval;
}
