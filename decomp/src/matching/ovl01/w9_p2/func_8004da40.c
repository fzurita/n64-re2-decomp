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
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[4];
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[6];
    s16 f1C;
    s16 f1E;
} Elem_20;

typedef struct {
    u32 f0;
    u8 pad4[0x62];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0xAC];
    Elem_20 arr[11];
    u8 pad280[4];
    s32 f284;
} Arg_4da40;

extern void func_80040cf4(s32, MATRIX *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);

void func_8004da40(Arg_4da40 *arg0, VECTOR *arg1) {
    SVECTOR sv;
    VECTOR v;
    MATRIX mat;
    s32 n = arg0->f284;
    Elem_20 *p = arg0->arr;

    while (n != 0) {
        s16 y = arg0->f66;
        sv.vz = 0;
        sv.vx = 0;
        sv.vy = y;
        func_80040e58(&sv, &mat);
        if (arg0->f0 & 0x02000000) {
            func_80040cf4(arg0->f70, &mat);
        }
        sv.vx = p->f10;
        sv.vy = p->f14;
        sv.vz = p->f12;
        func_80042824(&mat, &sv, &v);
        p->f1C = v.vx;
        p->f1E = v.vz;
        p->x = arg1->vx + v.vx;
        p->y = arg1->vy + v.vy;
        p->z = arg1->vz + v.vz;
        p++;
        n--;
    }
}
