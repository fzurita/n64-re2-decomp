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
    u8 pad[0x19CB4];
    s8 *f19CB4;
} S_c76b0;

typedef struct {
    s16 a, b, c;
    s16 rot;
    s32 part;
} Entry12;

typedef struct {
    s32 w[27];
} Tbl108;

extern s32 func_80037780();
extern S_c76b0 D_800c76b0;
extern Tbl108 ovl15_D_80165fbc;

void ovl15_80164e5c(s32 arg0) {
    Tbl108 tbl = ovl15_D_80165fbc;
    s32 off = arg0 * 0x24;
    s8 *p_tbl = (s8 *)&tbl;
    Entry12 *e0 = (Entry12 *)(p_tbl + off);
    Entry12 *e1;
    Entry12 *e2;
    s8 *base;
    s8 *p0;
    s8 *p1;
    s8 *p2;

    base = D_800c76b0.f19CB4 + (e0->part * 0x178);
    p0 = base + 0x38;
    func_80037780(0x11800, e0->rot, p0, e0);
    p1 = base + 0x1B0;
    e1 = (Entry12 *)(p_tbl + (off + 0xC));
    func_80037780(0x21000, e0->rot, p1, e1);
    p2 = base + 0x328;
    e2 = (Entry12 *)(p_tbl + (off + 0x18));
    func_80037780(0x11800, e0->rot, p2, e2);
    func_80037780(0x22000, (s16)(e0->rot + 0x400), p0, e0);
    func_80037780(0x1800, (s16)(e0->rot + 0x400), p1, e1);
    func_80037780(0x1000, (s16)(e0->rot + 0x400), p2, e2);
}
