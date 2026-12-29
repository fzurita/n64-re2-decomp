typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 x, y, z;
} VECTOR;

typedef struct {
    u8 pad[0x19A41];
    u8 f_19A41;
} S_800c76b0;

extern s32 func_80040bb4(s32);
extern void func_80041fe0(MATRIX *, MATRIX *);
extern void func_800421b4(MATRIX *, VECTOR *, s32 *);
extern void func_80049b94(f32 *, void *, s32);

extern S_800c76b0 D_800c76b0;
extern MATRIX D_800e9028;
extern MATRIX D_800e9154;
extern s32 D_8011c854;
extern s32 D_80131738;

void func_80082d4c(VECTOR *arg0, VECTOR *arg1) {
    f32 mtxf[12];
    MATRIX m;
    VECTOR v;
    s32 unused[16];
    s32 dx, dy, dz;
    s32 dx2, dz2;
    s32 dist, dist_xz;
    s32 sin_x, cos_x;

    D_800e9154 = D_800e9028;
    dx = arg1->x - arg0->x;
    dx2 = dx * dx;
    dy = arg1->y - arg0->y;
    dz = arg1->z - arg0->z;
    dz2 = dz * dz;
    dist = func_80040bb4(dx2 + dy * dy + dz2);
    sin_x = (dy << 12) / dist;
    D_8011c854 = dist;
    dist_xz = func_80040bb4(dx2 + dz2);
    cos_x = (dist_xz << 12) / dist;

    m = D_800e9028;
    m.m[1][1] = cos_x;
    m.m[2][2] = cos_x;
    m.m[1][2] = -sin_x;
    m.m[2][1] = sin_x;
    func_80041fe0(&D_800e9154, &m);

    if (dist_xz != 0) {
        s32 cos_y = (dz << 12) / dist_xz;
        s32 sin_y = (dx << 12) / dist_xz;
        m = D_800e9028;
        m.m[0][0] = cos_y;
        m.m[2][2] = cos_y;
        m.m[0][2] = -sin_y;
        m.m[2][0] = sin_y;
        func_80041fe0(&D_800e9154, &m);
    }

    v.x = -arg0->x;
    v.y = -arg0->y;
    v.z = -arg0->z;
    func_800421b4(&D_800e9154, &v, D_800e9154.t);

    if (D_800c76b0.f_19A41 != 2) {
        D_800e9154.m[0][0] *= -1;
        D_800e9154.m[0][1] *= -1;
        D_800e9154.m[0][2] *= -1;
        D_800e9154.t[0] = -D_800e9154.t[0];
    } else {
        D_800e9154.m[1][0] *= -1;
        D_800e9154.m[1][1] *= -1;
        D_800e9154.m[1][2] *= -1;
        D_800e9154.t[1] = -D_800e9154.t[1];
    }

    mtxf[0] = (f32)(D_800e9154.m[0][0] / 4096.0);
    mtxf[1] = (f32)(-D_800e9154.m[1][0] / 4096.0);
    mtxf[2] = (f32)(-D_800e9154.m[2][0] / 4096.0);
    mtxf[3] = (f32)(D_800e9154.m[0][1] / 4096.0);
    mtxf[4] = (f32)(-D_800e9154.m[1][1] / 4096.0);
    mtxf[5] = (f32)(-D_800e9154.m[2][1] / 4096.0);
    mtxf[6] = (f32)(D_800e9154.m[0][2] / 4096.0);
    mtxf[7] = (f32)(-D_800e9154.m[1][2] / 4096.0);
    mtxf[8] = (f32)(-D_800e9154.m[2][2] / 4096.0);
    mtxf[9] = (f32)D_800e9154.t[0];
    mtxf[10] = (f32)(-D_800e9154.t[1]);
    mtxf[11] = (f32)(-D_800e9154.t[2]);
    func_80049b94(mtxf, &D_80131738, 1);
}
