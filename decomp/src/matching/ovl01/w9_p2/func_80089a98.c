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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 f0;
    u8 pad4[0x48];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0xD8];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    u16 f138;
    u16 pad13A;
    s16 f13C;
} Arg_89a98;

extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);

void func_80089a98(Arg_89a98 *arg0) {
    MATRIX mat;
    SVECTOR sv;
    SVECTOR out;

    if ((arg0->f138 & 0x7FFF) >= 29) {
        arg0->f0 = 0;
    } else {
        arg0->f138++;
    }
    arg0->f132 += arg0->f136;
    arg0->f50 += arg0->f132;
    sv.vy = arg0->f130;
    sv.vz = 0;
    sv.vx = 0;
    func_80040e58(&sv, &mat);
    arg0->f134 += arg0->f13C;
    if (arg0->f134 < 0) {
        arg0->f134 = 0;
    }
    sv.vx = arg0->f134;
    sv.vy = 0;
    func_8004276c(&mat, &sv, &out);
    arg0->f4C += out.vx;
    arg0->f54 += out.vz;
}
