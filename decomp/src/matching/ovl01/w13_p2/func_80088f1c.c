typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s16 mat3[3][3];
    u8 pad_0x1A[2];
    s32 f_0x1C;
    s32 f_0x20;
    s32 f_0x24;
    s16 f_0x28;
    s16 f_0x2A;
    s16 f_0x2C;
    u8 pad_0x2E[0xA];
    union {
        MATRIX m;
        struct {
            u8 pad[0x14];
            s16 f_0x14;
        } u;
    } m38;
    s32 f_0x58;
    s16 f_0x5C;
    u8 pad_0x5E[2];
    s32 f_0x60;
    void *f_0x64;
    u8 pad_0x68[0x40];
    s32 f_0xA8;
    s32 f_0xAC;
    s32 f_0xB0;
    void *f_0xB4;
    u8 pad_0xB8[4];
    s32 f_0xBC;
    u8 pad_0xC0[4];
    u16 f_0xC4;
    u16 f_0xC6;
    s32 f_0xC8;
    s32 f_0xCC;
    u8 pad_0xD0[0x40];
    s8 f_0x110;
    u8 pad_0x111[0x1B];
    void *f_0x12C;
    s16 f_0x130;
    s16 f_0x132;
    s16 f_0x134;
    s16 f_0x136;
    s16 f_0x138;
    s16 f_0x13A;
    u8 pad_0x13C[0x3C];
} Part88F1C;

typedef struct {
    u8 pad_0[0x14];
    MATRIX f_0x14;
    u8 pad_0x34[0x3C];
    MATRIX *f_0x70;
    u8 pad_0x74[0x44];
    s32 f_0xB8;
    s32 f_0xBC;
    s32 f_0xC0;
    s32 *f_0xC4;
    u8 pad_0xC8[0xC];
    u16 f_0xD4;
    u16 f_0xD6;
    u8 pad_0xD8[4];
    s32 f_0xDC;
    u8 pad_0xE0[0xC3];
    u8 f_0x1A3;
    u8 pad_0x1A4[0x14];
    MATRIX f_0x1B8;
    s32 f_0x1D8;
    s16 f_0x1DC;
    u8 pad_0x1DE[0x56];
    Part88F1C *f_0x234;
} Obj88F1C;

typedef struct {
    u16 f_0x0;
    u16 f_0x2;
    u16 f_0x4;
    u16 f_0x6;
} Hdr88F1C;

extern MATRIX D_800e9028;
extern s16 D_800e9048[3][3];

s32 func_80088f1c(Obj88F1C *arg0, s32 arg1, Hdr88F1C *arg2) {
    u8 unused[0x110];
    Part88F1C *p;
    Part88F1C *base;
    s16 *pos_tbl;
    u32 *hier_tbl;
    u32 *hier_base;
    s32 i, j, k;
    s32 count;
    s32 pos_idx;
    s32 model_off;
    s32 hier_cnt;
    s32 part_no;

    pos_idx = part_no = 0;
    count = arg0->f_0x1A3;
    base = p = arg0->f_0x234;
    hier_base = hier_tbl = (u32 *)((u8 *)arg2 + (arg2->f_0x2 & 0xFFFC));
    hier_cnt = arg2->f_0x6;
    pos_tbl = (s16 *)((u8 *)arg2 + 8);
    model_off = arg0->f_0xC4[2];

    p->f_0x64 = &arg0->f_0x14;
    p->f_0x12C = arg0;
    arg0->f_0x1D8 = 0;
    arg0->f_0x1DC = 0;
    arg0->f_0x1B8 = D_800e9028;
    arg0->f_0x70 = &arg0->f_0x1B8;

    for (count--; count != -1; count--) {
        s16 *dst_row;
        s16 *src_row;
        s32 v;

        p->m38.m = D_800e9028;
        dst_row = &p->mat3[0][0];
        i = 2;
        src_row = &D_800e9048[0][0];
        do {
            s16 *dst = dst_row;
            s16 *src;
            j = 2;
            src = src_row;
            do {
                *dst++ = *src++;
            } while (--j != -1);
            dst_row += 3;
            src_row += 3;
        } while (--i != -1);
        p->f_0x60 = 0x808080;
        p->f_0x4 = 0;
        p->f_0x58 = 0;
        p->f_0x5C = 0;
        p->f_0x130 = 0;
        p->f_0x132 = 0;
        p->f_0x134 = 0;
        p->f_0x136 = 0;
        p->f_0x138 = 0;
        p->f_0x13A = 0;
        p->f_0x0 = 1;
        p->m38.u.f_0x14 = 0;
        p->f_0x110 = part_no;
        p->f_0xA8 = arg0->f_0xB8;
        p->f_0xAC = arg0->f_0xBC;
        p->f_0xB0 = arg0->f_0xC0;
        p->f_0xB4 = arg0->f_0xC4;
        p->f_0xC4 = arg0->f_0xD4;
        p->f_0xC6 = arg0->f_0xD6;
        p->f_0xCC = arg0->f_0xDC;
        p->f_0xC8 = model_off;
        p->f_0xB4 = NULL;
        p->f_0xBC = 0;

        p->f_0x28 = p->f_0x1C = pos_tbl[pos_idx ^ 1];
        p->f_0x2A = p->f_0x20 = pos_tbl[(pos_idx + 1) ^ 1];
        p->f_0x2C = p->f_0x24 = pos_tbl[(pos_idx + 2) ^ 1];
        model_off += 0x10;
        pos_idx += 3;

        if (hier_cnt != 0) {
            u32 entry = *hier_tbl;
            u8 *child_ptr = (u8 *)hier_base + (entry >> 16);
            k = entry & 0xFFFF;
            for (k--; k != -1; k--) {
                u8 *cp = (u8 *)((u32)child_ptr ^ 3);
                child_ptr++;
                base[*cp].f_0x64 = &p->m38;
                base[*cp].f_0x12C = p;
            }
            hier_tbl++;
            hier_cnt--;
        } else {
            p->f_0x64 = &D_800e9028;
            p->f_0x12C = NULL;
        }
        p++;
        part_no++;
    }
    return arg1;
}
