typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[8];
    MATRIX mat;
    u8 pad28[0x26];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad00[0x14];
    MATRIX mat;
    u8 pad34[0x30];
    s16 f64;
    u8 pad66[0x17A];
    s16 f1E0;
    u8 pad1E2[0x52];
    Part *parts;
    u8 pad238[0x84];
    u8 f2BC;
} Work;

extern s32 func_80040bb4(s32);
extern void func_80040e58(void *, MATRIX *);
extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);

void ovl17_801669f8(Work *arg0, s8 arg1) {
    MATRIX m;
    MATRIX *m0;
    Part *p;
    s16 dx;
    s16 dz;
    u8 a;

    m0 = &arg0->mat;
    p = arg0->parts;
    func_80040e58(&arg0->f64, m0);
    func_800424ec(m0, &p->mat, &m);
    a = arg1;
    p = &p[(a << 3) + 4];
    if ((arg0->f2BC >> (u8)(arg1 << 2)) & 1) {
        arg0->f1E0 = 0;
        return;
    }
    func_800424ec(&m, &(p - 1)->mat, &m);
    func_800424ec(&m, &p->mat, &m);
    dx = (s16)m.t[0] - p->f4E;
    dz = (s16)m.t[2] - p->f56;
    arg0->f1E0 = func_80040bb4(dx * dx + dz * dz);
}
