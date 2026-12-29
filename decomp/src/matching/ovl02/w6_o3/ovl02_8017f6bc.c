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
    s8 a;
    s8 b;
} Pair;

extern s32 ovl02_8017bbb0();
extern s32 ovl02_8017bbcc();
extern s32 ovl02_8017bbe8();
extern Pair ovl02_D_80184c74[];
extern Pair ovl02_D_80184c84[];
extern Pair ovl02_D_80184c94[];
extern s32 ovl02_D_80185780;
s32 ovl02_8017f6bc(void) {
    s32 v;
    s32 tbl;
    Pair *p;

    if (ovl02_8017bbcc() != 0) {
        return 0;
    }
    v = ovl02_8017bbb0(9);
    if (v >= 0x40) {
        v >>= 6;
        tbl = (s32)ovl02_D_80184c74;
    common:
        v <<= 1;
        p = (Pair *)(v + tbl);
        ovl02_8017bbe8(p->b);
        if (ovl02_8017bbcc() != 0) {
            goto neg;
        }
        goto pos;
    }
    if (v >= 0x18) {
        v >>= 3;
        tbl = (s32)ovl02_D_80184c84;
        goto common;
    }
    v -= 0xC;
    if (v < 0) {
        ovl02_D_80185780 = 1;
        return 0;
    }
    tbl = (s32)ovl02_D_80184c94;
    v <<= 1;
    p = (Pair *)(v + tbl);
    ovl02_8017bbe8(p->b);
    if (ovl02_8017bbcc() != 0) {
    neg:
        return -p->a;
    }
pos:
    return p->a;
}
