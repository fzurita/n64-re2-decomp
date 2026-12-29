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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    SVECTOR v[4];
} Sv4;

typedef struct {
    u8 pad0[0x2CF];
    u8 f2CF;
    u8 pad2D0[8];
    s32 f2D8;
} Work;

typedef struct {
    u8 pad0[0x19C74];
    s16 f19C74;
} GlobalC76B0;

extern void func_800837d0(s32, void *, void *);
extern void ovl16_80166e8c(void *, s32, s32, s32, s32, s32, void *);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;
extern Sv4 ovl16_D_80167070;

void ovl16_8016514c(Work *arg0) {
    Sv4 buf = ovl16_D_80167070;

    if (!(arg0->f2CF & 1)) {
        if (((u32)arg0 << 1) & 1U) {
            arg0->f2CF = 0;
        }
        func_800837d0((D_800c76b0.f19C74 << 27) >> 16, &buf.v[arg0->f2CF >> 1], &buf.v[arg0->f2CF >> 1]);
        ovl16_80166e8c(&D_800e1130, 0, 2, 0x2400, 0, 0, &buf.v[arg0->f2CF >> 1]);
    }
    if (++arg0->f2CF == 7) {
        arg0->f2D8 = 0;
    }
}
