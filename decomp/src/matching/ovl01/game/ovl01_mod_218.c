/* @rodata_f64 0x3f30000000000000=D_800b9d10 */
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
    s32 x;
    s32 y;
    s32 z;
} VEC;

typedef struct {
    u8 pad0[0x40];
    u8 f40[0x40];
    VEC f80;
    VEC f8C;
} Global131550;

extern s32 func_80040bb4(s32);
extern void func_80041fe0(MATRIX *, MATRIX *);
extern void func_800421b4(MATRIX *, VEC *, s32 *);
extern void func_80049b94(f32 *, void *, s32);

extern MATRIX D_800e9028;
extern MATRIX D_800e9134;
extern s32 D_8011c854;
extern Global131550 D_80131550;

void func_800828ac(VEC *arg0, VEC *arg1) {
    f32 mf[12];
    MATRIX mat;
    VEC neg;
    f32 unused[16];
    f32 *mf_ptr = mf;
    s32 dist, dist_xz;
    s32 dx, dy, dz;
    s32 dx2, dy2, dz2;
    s32 sin_x, cos_x;

    D_80131550.f80.x = arg0->x;
    D_80131550.f80.y = arg0->y;
    D_80131550.f80.z = arg0->z;
    D_80131550.f8C.x = arg1->x;
    D_80131550.f8C.y = arg1->y;
    D_80131550.f8C.z = arg1->z;

    D_800e9134 = D_800e9028;

    dx = arg1->x - arg0->x;
    dy = arg1->y - arg0->y;
    dz = arg1->z - arg0->z;
    dx2 = dx * dx;
    dy2 = dy * dy;
    dz2 = dz * dz;

    dist = func_80040bb4(dx2 + dy2 + dz2);
    sin_x = (dy << 12) / dist;
    D_8011c854 = dist;
    dist_xz = func_80040bb4(dx2 + dz2);
    cos_x = (dist_xz << 12) / dist;

    mat = D_800e9028;
    mat.m[1][1] = cos_x;
    mat.m[2][2] = cos_x;
    mat.m[1][2] = -sin_x;
    mat.m[2][1] = sin_x;
    func_80041fe0(&D_800e9134, &mat);

    if (dist_xz != 0) {
        s32 cos_y = (dz << 12) / dist_xz;
        s32 sin_y = (dx << 12) / dist_xz;
        mat = D_800e9028;
        mat.m[0][0] = cos_y;
        mat.m[2][2] = cos_y;
        mat.m[0][2] = -sin_y;
        mat.m[2][0] = sin_y;
        func_80041fe0(&D_800e9134, &mat);
    }

    neg.x = -arg0->x;
    neg.y = -arg0->y;
    neg.z = -arg0->z;
    func_800421b4(&D_800e9134, &neg, D_800e9134.t);

    mf[0] = D_800e9134.m[0][0] * (1.0 / 4096.0);
    mf[1] = -D_800e9134.m[1][0] * (1.0 / 4096.0);
    mf[2] = -D_800e9134.m[2][0] * (1.0 / 4096.0);
    mf[3] = D_800e9134.m[0][1] * (1.0 / 4096.0);
    mf[4] = -D_800e9134.m[1][1] * (1.0 / 4096.0);
    mf[5] = -D_800e9134.m[2][1] * (1.0 / 4096.0);
    mf[6] = D_800e9134.m[0][2] * (1.0 / 4096.0);
    mf[7] = -D_800e9134.m[1][2] * (1.0 / 4096.0);
    mf[8] = -D_800e9134.m[2][2] * (1.0 / 4096.0);
    mf[9] = D_800e9134.t[0];
    mf[10] = -D_800e9134.t[1];
    mf[11] = -D_800e9134.t[2];

    func_80049b94(mf_ptr, D_80131550.f40, 1);
}
