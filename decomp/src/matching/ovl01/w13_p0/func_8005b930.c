typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;

typedef struct {
    s16 x;
    s16 z;
    u16 w;
    s16 d;
} Box5B930;

extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_8004226c(MATRIX *, MATRIX *, MATRIX *);
extern MATRIX D_800e9028;

s32 func_8005b930(VECTOR *arg0, s16 arg1, VECTOR *arg2, Box5B930 *arg3) {
    SVECTOR tmp;
    SVECTOR u0;
    SVECTOR v0;
    SVECTOR v1;
    SVECTOR v2;
    SVECTOR v3;
    MATRIX m1;
    MATRIX m3;
    MATRIX m2;
    SVECTOR rot;
    s32 d;

    m1 = D_800e9028;
    m1.t[0] = arg3->x;
    m1.t[1] = 0;
    m1.t[2] = -arg3->z - (arg3->d << 2);
    rot.vx = 0;
    rot.vy = arg1;
    rot.vz = 0;
    func_80040e58(&rot, &m2);
    m2.t[0] = arg0->x;
    m2.t[1] = 0;
    m2.t[2] = arg0->z;
    func_800424ec(&m2, &m1, &m3);

    v1.vy = 0;
    v1.vx = m3.t[0] >> 2;
    v1.vz = m3.t[2] >> 2;

    tmp.vx = arg3->w;
    tmp.vy = 0;
    tmp.vz = 0;
    tmp.pad = 0;
    func_8004276c(&m2, &tmp, &u0);

    tmp.vx = 0;
    tmp.vy = 0;
    tmp.vz = arg3->d << 1;
    tmp.pad = 0;
    func_8004276c(&m2, &tmp, &v0);

    v2.vy = 0;
    v3.vy = 0;
    v2.vx = v1.vx + u0.vx;
    v2.vz = v1.vz + u0.vz;
    v3.vx = v1.vx + v0.vx;
    v3.vz = v1.vz + v0.vz;

    d = (arg2->x >> 2) - v1.vx;
    v1.vx = d;
    v1.vy = (u32)d >> 16;
    v1.vz = (arg2->z >> 2) - v1.vz;

    d = (arg2->x >> 2) - v2.vx;
    v2.vx = d;
    v2.vy = (u32)d >> 16;
    v2.vz = (arg2->z >> 2) - v2.vz;

    d = (arg2->x >> 2) - v3.vx;
    v3.vx = d;
    v3.vy = (u32)d >> 16;
    v3.vz = (arg2->z >> 2) - v3.vz;

    m1.m[0][0] = u0.vx;
    m1.m[0][1] = 0;
    m1.m[0][2] = u0.vz;
    m1.m[1][0] = v0.vx;
    m1.m[1][1] = 0;
    m1.m[1][2] = v0.vz;

    m3.m[0][0] = v1.vx;
    m3.m[0][1] = v2.vx;
    m3.m[0][2] = v3.vx;
    m3.m[1][0] = 0;
    m3.m[1][1] = 0;
    m3.m[1][2] = 0;
    m3.m[2][0] = v1.vz;
    m3.m[2][1] = v2.vz;
    m3.m[2][2] = v3.vz;

    func_8004226c(&m1, &m3, &m1);

    if ((m1.m[0][0] & 0x8000) != (m1.m[0][1] & 0x8000)) {
        if ((m1.m[1][0] & 0x8000) != (m1.m[1][2] & 0x8000)) {
            return 1;
        }
    }
    return 0;
}
