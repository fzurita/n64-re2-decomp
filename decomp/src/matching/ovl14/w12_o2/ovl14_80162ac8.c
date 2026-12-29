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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[0x08];
    MATRIX f08;
    u8 pad28[0x24];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad00[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    s16 f64[3];
    u8 pad6A[0x1CA];
    Part *f234;
} Work;

extern void func_80040e58(s16 *, MATRIX *);
extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);

void ovl14_80162ac8(Work *arg0, s32 arg1) {
    MATRIX m;
    Part *p;

    p = arg0->f234;
    func_80040e58(arg0->f64, &arg0->f14);
    func_800424ec(&arg0->f14, &p->f08, &m);
    p += arg1 * 4 + 16;
    func_800424ec(&m, &p[-2].f08, &m);
    func_800424ec(&m, &p[-1].f08, &m);
    func_800424ec(&m, &p[0].f08, &m);
    arg0->f14.t[0] -= m.t[0] - p->f4C;
    arg0->f14.t[2] -= m.t[2] - p->f54;
}
