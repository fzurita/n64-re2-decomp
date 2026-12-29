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
    s16 x, y, z, pad;
} SVECTOR;

typedef struct {
    SVECTOR v[6];
} Vec6;

typedef struct {
    u8 pad00[0x44];
    u8 f44[4];
} Work;

extern void func_80037780(s32, s32, void *, SVECTOR *);
extern Work D_800e1c60;
extern Vec6 ovl15_D_80165f8c;

void ovl15_80164d08(void) {
    Work *w = &D_800e1c60;
    Vec6 vecs = ovl15_D_80165f8c;

    func_80037780(0x030F2000, 0, w->f44, &vecs.v[0]);
    func_80037780(0x030F3000, 0, w->f44, &vecs.v[1]);
    func_80037780(0x030F3000, 0, w->f44, &vecs.v[2]);
    func_80037780(0x030F2000, 0, w->f44, &vecs.v[3]);
    func_80037780(0x030F2000, 0, w->f44, &vecs.v[4]);
    func_80037780(0x030F3000, 0, w->f44, &vecs.v[5]);
}
