typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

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
    u8 pad0[0x1C];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    MATRIX mat;
    SVECTOR rot;
    u8 pad60[0x118];
} Part34e0c;

typedef struct {
    u8 pad0[0x234];
    Part34e0c *parts;
} Obj34e0c;

typedef struct {
    u16 f00;
    u16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    s16 f0C;
} Table34e0c;

extern void func_80041018(SVECTOR *, MATRIX *);
extern void func_80041454(s32, MATRIX *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);
extern f32 func_80047d70(f32, f32);
extern MATRIX D_800e9028;
extern Table34e0c *D_800eb2e0[];

void func_80034e0c(Obj34e0c *arg0, s32 arg1, s16 arg2) {
    VECTOR pad_v;
    VECTOR v0;
    SVECTOR sv0;
    SVECTOR pad_sv;
    MATRIX mat;
    SVECTOR sv1;
    VECTOR v1;
    SVECTOR sv2;
    VECTOR v2;
    Table34e0c *tbl;
    Part34e0c *parts;
    Part34e0c *cur;
    Part34e0c *prev;
    MATRIX *m_cur;
    MATRIX *m_prev;
    s32 *t_cur;
    u16 base_rot;
    s32 ang;

    tbl = D_800eb2e0[arg1];
    parts = arg0->parts;
    cur = &parts[arg1 + 15];
    if (tbl->f0C == 0) {
        prev = &parts[8];
        base_rot = parts[0].rot.vz + prev->rot.vz;
    } else {
        prev = &parts[arg1 + 14];
        base_rot = prev->rot.vz;
    }

    m_cur = &cur->mat;
    m_prev = &prev->mat;
    sv1.vx = tbl->f00 * 16;
    sv1.vy = tbl->f02 * 16;
    sv1.vz = 0;
    func_80042824(m_cur, &sv1, &v1);
    t_cur = cur->mat.t;
    v1.vx = (v1.vx >> 4) + t_cur[0];
    v1.vy = (v1.vy >> 4) + t_cur[1];
    v1.vz = (v1.vz >> 4) + t_cur[2];

    sv0.vx = (u16)cur->f1C * 16;
    sv0.vy = (u16)cur->f20 * 16;
    sv0.vz = (u16)cur->f24 * 16;
    func_80042824(m_prev, &sv0, &v0);
    t_cur[0] = v0.vx = (v0.vx >> 4) + m_prev->t[0];
    t_cur[1] = v0.vy = (v0.vy >> 4) + m_prev->t[1];
    t_cur[2] = v0.vz = (v0.vz >> 4) + m_prev->t[2];

    sv2.vx = ((u16)v1.vx - (u16)v0.vx) * 16;
    sv2.vy = ((u16)v1.vy - (u16)v0.vy) * 16;
    sv2.vz = ((u16)v1.vz - (u16)v0.vz) * 16;
    mat = D_800e9028;
    func_80041454(-arg2, &mat);
    func_80042824(&mat, &sv2, &v2);

    {
        s32 tmp = (s32)(func_80047d70((f32)v2.vy, (f32)v2.vx) * 651.89862060546875f);
        ang = ((tbl->f04 + (s16)base_rot) - tmp) & 0xFFF;
    }
    if (ang > 0x800) {
        ang -= 0x1000;
    }
    if (ang > tbl->f06) {
        ang = tbl->f06;
    }
    if (ang < tbl->f08) {
        ang = tbl->f08;
    }
    cur->rot.vz = (base_rot - ang) + (ang >> 4);
    cur->rot.vx = 0;
    cur->rot.vy = arg2;
    func_80041018(&cur->rot, m_cur);
}
