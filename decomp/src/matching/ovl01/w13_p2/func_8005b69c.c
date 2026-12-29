typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad_0[0x18];
    s32 x;
    s32 y;
    s32 z;
} Obj5B69C_1;

typedef struct {
    s16 f_0x0;
    s16 f_0x2;
    u16 f_0x4;
    s16 f_0x6;
} Obj5B69C_2;

extern void func_8004226c(MATRIX *, MATRIX *, MATRIX *);
extern void func_800424ec(s32, MATRIX *, MATRIX *);
extern void func_8004276c(s32, SVECTOR *, SVECTOR *);
extern MATRIX D_800e9028;

s32 func_8005b69c(s32 arg0, Obj5B69C_1 *arg1, Obj5B69C_2 *arg2) {
    SVECTOR sv0, sv1, sv2;
    SVECTOR p0, p1, p2;
    MATRIX m0, m1;
    s32 base = arg0 + 4;
    u32 d;

    m0 = D_800e9028;
    m0.t[0] = arg2->f_0x0;
    m0.t[1] = 0;
    m0.t[2] = -arg2->f_0x2 - arg2->f_0x6 * 4;
    func_800424ec(base, &m0, &m1);

    p0.vy = 0;
    p0.vx = m1.t[0] >> 2;
    p0.vz = m1.t[2] >> 2;

    sv0.vx = arg2->f_0x4;
    *(s32 *)&sv0.vz = 0;
    sv0.vy = 0;
    func_8004276c(base, &sv0, &sv1);

    sv0.vz = (u16)arg2->f_0x6 * 2;
    *(s32 *)&sv0.vx = 0;
    sv0.pad = 0;
    func_8004276c(base, &sv0, &sv2);

    p1.vy = 0;
    p2.vy = 0;
    p1.vx = p0.vx + sv1.vx;
    p1.vz = p0.vz + sv1.vz;
    p2.vx = p0.vx + sv2.vx;
    p2.vz = p0.vz + sv2.vz;

    d = (arg1->x >> 2) - p0.vx;
    p0.vx = d;
    p0.vy = d >> 16;
    p0.vz = (arg1->z >> 2) - p0.vz;

    d = (arg1->x >> 2) - p1.vx;
    p1.vx = d;
    p1.vy = d >> 16;
    p1.vz = (arg1->z >> 2) - p1.vz;

    d = (arg1->x >> 2) - p2.vx;
    p2.vx = d;
    p2.vy = d >> 16;
    p2.vz = (arg1->z >> 2) - p2.vz;

    m0.m[0][0] = sv1.vx;
    m0.m[0][1] = 0;
    m0.m[0][2] = sv1.vz;
    m0.m[1][0] = sv2.vx;
    m0.m[1][1] = 0;
    m0.m[1][2] = sv2.vz;

    m1.m[0][0] = p0.vx;
    m1.m[0][1] = p1.vx;
    m1.m[0][2] = p2.vx;
    m1.m[1][0] = 0;
    m1.m[1][1] = 0;
    m1.m[1][2] = 0;
    m1.m[2][0] = p0.vz;
    m1.m[2][1] = p1.vz;
    m1.m[2][2] = p2.vz;

    func_8004226c(&m0, &m1, &m0);
    if ((m0.m[0][0] & 0x8000) != (m0.m[0][1] & 0x8000)) {
        if ((m0.m[1][0] & 0x8000) != (m0.m[1][2] & 0x8000)) {
            return 1;
        }
    }
    return 0;
}
