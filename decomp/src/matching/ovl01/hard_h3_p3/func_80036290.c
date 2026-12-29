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
    u8 f0;
    u8 f1;
    u16 f2;
    u8 pad4[8];
    u8 *fC;
    u8 *f10;
    u8 pad14[0x10];
    u8 *f24;
    u8 pad28[0xC];
    void *f34;
} Arg36_2;

typedef struct {
    u32 count;
    u32 *ptrs;
    u32 unk8;
    u32 *hdr;
} ModelInfo;

typedef struct {
    u8 pad0[0xC8];
    ModelInfo *info;
} Arg36_1;

typedef struct {
    u8 pad0[0x234];
    u8 *parts;
} Arg36_0;

typedef struct {
    u8 pad0[0x16];
    s16 tx;
    u8 pad18[2];
    s16 ty;
    u8 pad1C[2];
    s16 tz;
} Mat36;

typedef struct {
    u16 count;
    s16 off;
} VtxGrp;

typedef struct {
    u16 grp_idx;
    u16 weight;
} BlendEntry;

typedef struct {
    s16 x, y, z, pad;
} SVec3;

typedef struct {
    s16 x, y, z;
    u8 pad6[6];
    s8 nx, ny, nz, padF;
} VtxOut;

extern void func_8004276c(void *, void *, void *);

void func_80036290(Arg36_0 *arg0, Arg36_1 *arg1, Arg36_2 *arg2) {
    u8 *bufs[8];
    SVec3 pos0;
    SVec3 norm0;
    SVec3 pos1;
    SVec3 norm1;
    u32 *base;
    u8 *src0;
    ModelInfo *info;
    u32 *hdr;
    u32 i;

    info = arg1->info;
    if (info->hdr != NULL) {
        u32 *src_ptrs = info->ptrs;
        base = info->hdr;
        hdr = info->hdr;
        i = 0;
        if (info->count != 0) {
            do {
                bufs[i] = (u8 *)*src_ptrs;
                src_ptrs += 4;
                i++;
            } while (i < info->count);
        }
        if (((u32)i << 1) & 1U) { *base = (i ^ 5) + (i ^ 7) + (i ^ 9) + (i ^ 11) + (i ^ 13) + (i ^ 15) + (i ^ 17) + (i ^ 19) + (i ^ 21) + (i ^ 23) + (i ^ 25) + (i ^ 27) + (i ^ 29) + (i ^ 31) + (i ^ 33) + (i ^ 35); }
        while (i < 8) {
            bufs[i] = NULL;
            i++;
        }
        {
            BlendEntry *ent;
            u8 *src2;
            u8 *src1;
            Mat36 *m0;
            Mat36 *m1;
            u8 *parts;
            s16 p1x;
            s16 m1tx;

            i = *hdr++;
            ent = (BlendEntry *)arg2->f34;
            src0 = arg2->fC;
            src2 = arg2->f24;
            src1 = arg2->f10;
            base = (u32 *)((u8 *)base + (i * 4 + 4));
            parts = arg0->parts;
            m0 = (Mat36 *)(parts + arg2->f0 * 0x178 + 0x38);
            m1 = (Mat36 *)(parts + arg2->f1 * 0x178 + 0x38);
            i = arg2->f2;
            do {
                u16 w = ent->weight;
                u32 w32 = w;
                if (w32 != 0) {
                    func_8004276c(m0, src0, &pos0);
                    func_8004276c(m0, src1, &norm0);
                    pos0.x += m0->tx;
                    pos0.y += m0->ty;
                    pos0.z += m0->tz;
                }
                if (w32 == 0) {
                    func_8004276c(m1, src2, &pos0);
                    func_8004276c(m1, src1, &norm0);
                    pos0.x += m1->tx;
                    pos0.y += m1->ty;
                    pos0.z += m1->tz;
                } else if (w32 < 0x1000) {
                    s32 iw;
                    func_8004276c(m1, src2, &pos1);
                    func_8004276c(m1, src1, &norm1);
                    iw = (u16)(0x1000 - w);
                    p1x = pos1.x;
                    m1tx = m1->tx;
                    pos1.x = p1x + m1tx;
                    pos1.y += m1->ty;
                    pos1.z += m1->tz;
                    pos0.x = (pos0.x * (s32)w32 + pos1.x * iw) >> 12;
                    pos0.y = (pos0.y * (s32)w32 + pos1.y * iw) >> 12;
                    pos0.z = (pos0.z * (s32)w32 + pos1.z * iw) >> 12;
                    norm0.x = (norm0.x * (s32)w32 + norm1.x * iw) >> 12;
                    norm0.y = (norm0.y * (s32)w32 + norm1.y * iw) >> 12;
                    norm0.z = (norm0.z * (s32)w32 + norm1.z * iw) >> 12;
                }
            L_apply:
                {
                    u8 **bp = bufs;
                    VtxGrp *g = (VtxGrp *)((u32)(ent->grp_idx * 4) + (u32)hdr);
                    u16 n = g->count;
                    u16 *idxp = (u16 *)(base + g->off);
                L_inner:
                    if (n != 0) {
                        u16 bi;
                        u16 vi;
                        VtxOut *vo;
                        bi = *idxp++;
                        vi = *idxp;
                        vo = (VtxOut *)(*(u8 **)((u32)bp + ((u32)bi << 2)) + vi * 0x10);
                        vo->x = pos0.x;
                        vo->y = pos0.y;
                        vo->z = pos0.z;
                        idxp++;
                        vo->nx = (s8)((u16)norm0.x >> 8);
                        vo->ny = (s8)((u16)norm0.y >> 8);
                        vo->nz = (s8)((u16)norm0.z >> 8);
                        n--;
                        goto L_inner;
                    }
                }
                src1 += 8;
                src2 += 8;
                i--;
                ent++;
                src0 += 8;
            } while (i != 0);
            if (((u32)hdr << 1) & 1U) { u32 a = hdr[1]; p1x = ((s16 *)hdr)[6]; m1tx = ((s16 *)hdr)[4]; base[1] = a; base[2] = p1x; *base = (u32)hdr + m1tx; }
        }
    }
}
