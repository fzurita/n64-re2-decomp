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
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
} Sub234;

typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s32 f28;            /* 0x028 */
    u8 pad2C[0x4C];
    s32 f78;            /* 0x078 */
    u8 pad7C[0x1B8];
    Sub234 *f234;       /* 0x234 */
} Arg0_36734;

typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x34];
    MATRIX mat;         /* 0x038 */
    u8 pad58[0x78];
    s32 fD0;            /* 0x0D0 */
    u8 padD4[0x50];
    s16 f124;           /* 0x124 */
    s16 f126;           /* 0x126 */
    s16 f128;           /* 0x128 */
} Arg1_36734;

extern void func_80040d2c(MATRIX *, VECTOR *);
extern void func_800411b8(void *, void *);
extern void func_800416bc(MATRIX *, MATRIX *);
extern void func_80042454(MATRIX *, void *);
extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);
extern void func_80083748(void *);
extern s32 func_80083d2c(void *, s32);
extern void func_8008548c(Arg1_36734 *, void *, s32);

extern GlobalC76B0 D_800c76b0;
extern MATRIX D_800e9028;

void func_80036734(Arg0_36734 *arg0, Arg1_36734 *arg1) {
    u8 m0[0x40];
    MATRIX m1;
    MATRIX m2;
    MATRIX m3;
    u8 pad_b0[0x40];
    VECTOR v;

    if (arg1->flags & 1) {
        func_80083748(&arg0->f234->f4C);
        func_80042454(&D_800e9028, m0);

        if (arg1->flags & 0x400) {
            m1 = arg1->mat;
            v.vx = arg1->f124;
            v.vy = arg1->f126;
            v.vz = arg1->f128;
            func_80040d2c(&m1, &v);
            func_800416bc(&arg1->mat, &m2);
            m2.t[0] = 0;
            m2.t[1] = 0;
            m2.t[2] = 0;
            m3 = D_800e9028;
            m3.t[0] = -m1.t[0];
            m3.t[1] = -m1.t[1];
            m3.t[2] = -m1.t[2];
            func_800424ec(&m2, &m3, &m2);
            func_800424ec(&m1, &m2, &m1);
            func_80042454(&m1, m0);
        }

        if (arg1->flags & 0x2000) {
            m1 = D_800e9028;
            m1.t[0] = arg1->mat.t[0];
            m1.t[1] = arg1->mat.t[1];
            m1.t[2] = arg1->mat.t[2];
            v.vx = arg1->f124;
            v.vy = arg1->f126;
            v.vz = arg1->f128;
            func_80040d2c(&m1, &v);
            m2 = D_800e9028;
            m2.t[0] = -m1.t[0];
            m2.t[1] = -m1.t[1];
            m2.t[2] = -m1.t[2];
            func_800424ec(&m1, &m2, &m1);
            func_80042454(&m1, m0);
        }

        if (func_80083d2c(&arg0->f28, D_800c76b0.f18290) != 0) {
            if (!(arg0->flags & 0x80000)) {
                func_800411b8(m0, &arg1->fD0);
                func_8008548c(arg1, &arg0->f78, 0);
            }
        }
    }
    (void)pad_b0;
}
