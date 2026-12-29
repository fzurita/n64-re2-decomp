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

typedef struct {
    u32 off0;
    u32 off1;
} Pair65034;

typedef struct {
    u32 f0;
    u32 f4;
} Hdr65034;

typedef struct {
    u8 pad0[0x60];
    Hdr65034 *f60;
} Sub65034;

typedef struct {
    u8 pad0[0x1827C];
    Sub65034 *f1827C;
    u8 pad18280[0x17B8];
    s32 f19A38;
} S_c76b0;

extern void func_8007659c(void);
extern void func_80082474(void *, void *, u32);
extern S_c76b0 D_800c76b0;

#define HDR (g->f1827C->f60)
#define ENT(h, idx) ((Pair65034 *)((u8 *)((Pair65034 *)(h) + (idx)) + (h)->f0))

void func_80065034(void) {
    S_c76b0 *g = &D_800c76b0;
    Hdr65034 *h = HDR;
    u32 i;
    u32 dst_idx;
    u32 cnt;
    u32 dst_off;

    if (h == NULL) {
        return;
    }
    i = 0;
    dst_idx = 0;
    cnt = h->f4;
    dst_off = ENT(h, 0)->off0;
    for (; ; ) {
        u32 src_off;
        if (i >= cnt) {
            break;
        }
        src_off = ENT(HDR, i)->off0;
        if (g->f19A38 >= 0) {
            if (dst_off != src_off) {
                u32 len;
                u32 diff;
                if (i == cnt - 1) {
                    len = HDR->f0 - src_off;
                } else {
                    len = ENT(HDR, i)[1].off1 - src_off;
                }
                func_80082474((u8 *)HDR + dst_off, (u8 *)HDR + src_off, len);
                diff = src_off - dst_off;
                ENT(HDR, dst_idx)->off0 = ENT(HDR, i)->off0 - diff;
                ((Pair65034 *)(HDR->f0 + (u32)((Pair65034 *)HDR + dst_idx)))->off1 =
                    ((Pair65034 *)(HDR->f0 + (u32)((Pair65034 *)HDR + i)))->off1 - diff;
            }
            if (i != cnt - 1) {
                dst_off += ENT(HDR, i)[1].off0 - src_off;
            } else {
                dst_off += HDR->f0 - src_off;
            }
            dst_idx++;
        }
        g->f19A38 <<= 1;
        i++;
    }
    func_80082474((u8 *)HDR + dst_off, (u8 *)HDR + HDR->f0, dst_idx * 8);
    HDR->f0 = dst_off;
    HDR->f4 = dst_idx;
    func_8007659c();
}
