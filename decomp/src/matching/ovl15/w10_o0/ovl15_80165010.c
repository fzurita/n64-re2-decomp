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
    s16 x, y, z;
} SVECTOR;

typedef struct {
    s32 x, y, z;
} VECTOR;

typedef struct {
    u8 pad00[0x1C];
    union {
        VECTOR v;
        struct {
            s16 x_hi, x_lo;
            s16 y_hi, y_lo;
            s16 z_hi, z_lo;
        } h;
    } f1C;
    u8 pad28[0x10];
    u8 f38[0x14];
    VECTOR f4C;
    u8 f58[4];
    s16 f5C;
    u8 pad5E[6];
    void *f64;
} Part;

typedef struct {
    u8 pad00[0x234];
    u8 *f234;
    u8 pad238[0x91];
    u8 f2C9;
} Work;

typedef struct {
    u8 pad00[0x19AAA];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
} GState;

extern s16 func_80032d14(s16, s16, s16, s16);
extern void func_800837d0(s16, SVECTOR *, SVECTOR *);
extern void func_800838c0(void *, void *, void *, SVECTOR *);
extern GState D_800c76b0;
extern s32 D_800e9028;
extern s16 ovl15_D_80166356;
extern s16 ovl15_D_80166358;
extern s16 ovl15_D_8016635a;
extern s16 ovl15_D_8016635c;
extern s16 ovl15_D_8016635e;

void ovl15_80165010(Work *arg0) {
    SVECTOR vec;
    Part *p;

    p = (Part *)(arg0->f234 + 0xA48);
    switch (arg0->f2C9) {
    case 0:
        break;
    case 1:
        p->f64 = &D_800e9028;
        p->f1C.v.x = p->f4C.x;
        p->f1C.v.y = p->f4C.y;
        p->f1C.v.z = p->f4C.z;
        vec.z = 0;
        vec.y = 0;
        vec.x = 0;
        func_800838c0(&p->f1C, p->f58, p->f38, &vec);
        ovl15_D_80166356 = -0x2BC;
        ovl15_D_80166358 = -0x1F4;
        ovl15_D_8016635a = 0x46;
        ovl15_D_8016635c = -0xD2;
        ovl15_D_8016635e = 0xA;
        arg0->f2C9++;
    case 2:
        {
            s16 ang = func_80032d14(p->f1C.h.x_lo, p->f1C.h.z_lo, D_800c76b0.f19AAA, D_800c76b0.f19AB2);
            vec.z = 0;
            vec.x = ovl15_D_80166356;
            func_800837d0(ang, &vec, &vec);
            p->f1C.v.x += vec.x;
            p->f1C.v.z += vec.z;
            p->f1C.v.y += ovl15_D_80166358;
            p->f5C += ovl15_D_8016635c;
            ovl15_D_80166358 += ovl15_D_8016635a;
            if (p->f1C.v.y >= 0) {
                p->f1C.v.y = 0;
                arg0->f2C9 = 0;
            }
            ovl15_D_8016635c += ovl15_D_8016635e;
            if (ovl15_D_8016635c >= 0) {
                ovl15_D_8016635c = 0;
                ovl15_D_8016635e = 0;
            }
        }
        break;
    }
}
