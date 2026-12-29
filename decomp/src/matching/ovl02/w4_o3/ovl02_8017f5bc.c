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
extern s32 ovl02_8017bbe8();
extern Pair ovl02_D_80184c1c[];
extern Pair ovl02_D_80184c34[];
extern Pair ovl02_D_80184c44[];
extern s32 ovl02_D_80185780;
s8 ovl02_8017f5bc(void) {
    s32 v;
    Pair *p;

    v = ovl02_8017bbb0(9);
    if (v >= 0x40) {
        p = &ovl02_D_80184c1c[v >> 5];
    } else if (v >= 0x10) {
        p = &ovl02_D_80184c34[v >> 2];
    } else if (v < 8) {
        ovl02_D_80185780 = 1;
        return 0;
    } else {
        p = &ovl02_D_80184c44[v];
    }
    ovl02_8017bbe8(p->b);
    return p->a;
}
