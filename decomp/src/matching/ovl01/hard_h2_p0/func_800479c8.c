typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef struct { s32 f0, f4, f8, fC, f10; u32 f14, f18; } Tex479c8;
extern void func_80004cfc(u16, Tex479c8 *, s32, void *);
extern s32 D_800b8934;
u32 func_800479c8(Tex479c8 *arg0, Tex479c8 *arg1, u16 arg2) {
    u32 pix_sz;
    u32 pal_sz;
    u8 *src;
    u8 *src2;
    u8 *dst;
    s32 n1, n2;

    func_80004cfc(arg2, arg0, 0, &D_800b8934);
    *arg1 = *arg0;
    pix_sz = arg1->f4 * arg1->f8;
    src = (u8 *)arg0 + 0x14;
    if (arg1->f0 == 0 || (arg1->f0 & 0xFF) == 0xFF) {
        do { do { do { do { do { do { pix_sz >>= 1; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    }
    { u32 _p = (u32)arg0; if ((_p << 1) & 1U) { do { do { do { do { do { do { do { do { do { do { do { do { do { do { arg1->f14 = _p + (u32)src; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } }
    dst = (u8 *)(((u32)src + 7) & ~7);
    arg1->f14 = (u32)dst;
    pal_sz = arg1->fC * arg1->f10 * 2;
    if (src != dst) {
        n1 = pix_sz + pal_sz;
        if (n1 == 0) goto L1_done;
    L1:
        n1--;
        dst[n1] = src[n1];
        if (n1 != 0) goto L1;
    }
L1_done:
    src2 = (u8 *)(arg1->f14 + pix_sz);
    dst = (u8 *)(((u32)src2 + 7) & ~7);
    arg1->f18 = (u32)dst;
    if (src2 != dst) {
        n2 = pal_sz;
        while (n2 != 0) {
            n2--;
            dst[n2] = src2[n2];
        }
    }
    
    return arg1->f18 + pal_sz;
}
