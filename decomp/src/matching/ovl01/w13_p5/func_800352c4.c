typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    union {
        s32 xy;
        struct {
            s16 x;
            s16 y;
        } s;
    } u;
    s16 z;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 tx;
    s32 ty;
    s32 tz;
} MATRIX;

typedef struct {
    u8 pad0[0x1E];
    u16 f1E;
    u8 pad20[2];
    u16 f22;
    u8 pad24[2];
    u16 f26;
    u8 pad28[0x10];
    MATRIX mat;
    SVECTOR rot;
    u8 pad60[0xD0];
    u16 f130;
    u16 f132;
} Actor352C4;

typedef struct {
    u8 pad0[0x19CB4];
    u8 *f19CB4;
} Sys352C4;

extern s16 func_80035874(s16, s16);
extern s16 func_8003590c(s16, s16);
extern s32 func_80040968(s32);
extern void func_80041018(SVECTOR *, MATRIX *);
extern void func_80041454(s32, MATRIX *);
extern void func_80041588(s32, MATRIX *);
extern void func_800424ec(void *, void *, void *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);
extern void func_80049ff8(void *, MATRIX *, MATRIX *);

extern Sys352C4 D_800c76b0;
extern MATRIX D_800e1144;
extern MATRIX D_800e9028;

void func_800352c4(Actor352C4 *arg0, MATRIX *arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, s16 arg10, s16 arg11, s16 arg12) {
    MATRIX m1;
    SVECTOR sv;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;
    MATRIX m2;
    MATRIX m3;
    MATRIX *mat;
    s16 d;
    u8 *base;
    s16 ang1;
    s16 ang2;
    s32 tmp;

    sv.u.xy = (s32)((u16)arg0->rot.u.s.x + arg0->f132) << 16;
    sv.z = (u16)arg0->rot.z + arg0->f130;
    func_80041018(&sv, &m1);
    func_80041454(arg0->rot.u.s.y, &m1);
    mat = &arg0->mat;
    sv.u.xy = (u16)arg2;
    sv.z = 0;
    func_80042824(&m1, &sv, &v1);
    d = arg7 - arg2;
    v1.x += mat->tx;
    v2.x = v1.x + ((d * m1.m[0][1]) >> 12);
    v1.y += mat->ty;
    v2.y = v1.y + arg8 + ((d * m1.m[1][1]) >> 12);
    v1.y += arg3;
    v1.z += mat->tz;
    v2.z = v1.z + ((d * m1.m[2][1]) >> 12);
    sv.u.s.y = arg7;
    base = D_800c76b0.f19CB4;
    func_800424ec(&D_800e1144, base + 8, &m2);
    func_800424ec(&m2, base + 0xBC8, base + 0xBF8);
    m2 = D_800e9028;
    m2.tx = v1.x;
    m2.ty = v1.y;
    m2.tz = v1.z;
    func_80049ff8(base + 0xBF8, &m2, &m3);
    sv.u.s.x = arg0->f1E * 16;
    sv.u.s.y = arg0->f22 * 16;
    sv.z = arg0->f26 * 16;
    func_80042824(arg1, &sv, &v3);
    mat->tx = (v3.x >> 4) + arg1->tx;
    mat->ty = (v3.y >> 4) + arg1->ty;
    mat->tz = (v3.z >> 4) + arg1->tz;
    m1 = D_800e9028;
    func_80041454(-arg0->rot.u.s.y, &m1);
    sv.u.s.x = ((u16)mat->tx - (u16)v1.x) * 4;
    sv.u.s.y = ((u16)mat->ty - (u16)v1.y) * 4;
    sv.z = ((u16)mat->tz - (u16)v1.z) * 4;
    func_80042824(&m1, &sv, &v3);
    ang1 = func_80035874(v3.x, v3.y);
    sv.u.s.x = ((u16)mat->tx - (u16)v2.x) * 4;
    sv.u.s.x = ((u16)mat->ty - (u16)v2.y) * 4;
    sv.z = ((u16)mat->tz - (u16)v2.z) * 4;
    func_80041588(-(arg0->rot.z + (s16)arg0->f130), &m1);
    func_80042824(&m1, &sv, &v3);
    ang2 = func_8003590c(v3.z * -1, v3.y);
    {
        s32 s = func_80040968(ang1 - arg6);
        s32 q = (s16)arg0->f130 / arg5;
        s32 d1 = (arg4 * s) >> 12;
        tmp = arg0->f130 - q - d1;
    }
    arg0->f130 = tmp & 0xFFF;
    if (tmp & 0x800) {
        arg0->f130 -= 0x1000;
    }
    tmp = (arg0->f132 - ((s16)arg0->f132 / arg10)) - ((arg9 * func_80040968(ang2 - arg11)) >> 12);
    arg0->f132 = tmp & 0xFFF;
    if (tmp & 0x800) {
        arg0->f132 -= 0x1000;
    }
    arg0->rot.z = ang1;
    arg0->rot.u.xy = (s32)ang2 << 16;
    m1 = D_800e9028;
    func_80041018(&arg0->rot, mat);
    arg0->rot.u.s.y = arg12;
    func_80041454(arg12, mat);
}
