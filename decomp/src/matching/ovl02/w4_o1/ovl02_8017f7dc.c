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
} Pair2;

extern s32 ovl02_8017bbb0();
extern s32 ovl02_8017bbe8();
extern Pair2 ovl02_D_80184cac[];
extern Pair2 ovl02_D_80184cec[];
extern Pair2 ovl02_D_80184d6c[];
extern s32 ovl02_D_80185780;

s8 ovl02_8017f7dc(void) {
    s32 v = ovl02_8017bbb0(9);
    Pair2 *tbl;
    Pair2 *p;

    if (v >= 0x80) {
        v >>= 4;
        tbl = ovl02_D_80184cac;
    } else if (v >= 8) {
        v >>= 1;
        tbl = ovl02_D_80184cec;
    } else if (v <= 0) {
        goto err;
    } else {
        tbl = ovl02_D_80184d6c;
    }
    p = (Pair2 *)((u32)(v * 2) + (u32)tbl);
    ovl02_8017bbe8(p->b);
    return p->a;
err:
    ovl02_D_80185780 = 1;
    return 0;
}
