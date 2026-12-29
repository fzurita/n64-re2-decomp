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

typedef union {
    MATRIX m;
    s32 w[8];
} MatUnion;

typedef struct {
    s32 vx, vy, vz;
} VECTOR;

typedef struct {
    s32 a, b, c, d;
} Vec4;

typedef struct Obj88B5C {
    s32 f_0x0;
    u8 pad_04[4];
    MatUnion mat;
    u8 pad_28[0x24];
    u8 f_0x4C[0x18];
    s32 f_0x64;
    u8 pad_68[0x68];
    u8 f_0xD0[0x54];
    s16 sx;
    s16 sy;
    s16 sz;
    u8 pad_12A[2];
    struct Obj88B5C *parent;
} Obj88B5C;

typedef struct {
    u8 pad_0[0x18290];
    s32 f_0x18290;
} SysC76B0;

extern void func_80040d2c(MATRIX *, VECTOR *);
extern void func_800411b8(MATRIX *, void *);
extern void func_8004226c(MATRIX *, MATRIX *, MATRIX *);
extern void func_80042454(MATRIX *, MATRIX *);
extern void func_800424ec(s32, MATRIX *, MATRIX *);
extern void func_8004a5bc(s32, Obj88B5C *);
extern s32 func_80083d2c(void *, s32);
extern void func_8008548c(Obj88B5C *, s32, s32);
extern void func_800897d4(Obj88B5C *, MATRIX *);
extern void func_80089a98(Obj88B5C *);
extern void func_80089b7c(Obj88B5C *);
extern SysC76B0 D_800c76b0;
extern MATRIX D_800e9048;

void func_80088b5c(s32 arg0, Obj88B5C *arg1, s32 arg2, MATRIX *arg3) {
    MatUnion mat;
    VECTOR vec;
    s32 f64;
    MATRIX *am;

    f64 = arg1->f_0x64;
    am = &arg1->mat.m;
    if (arg1->parent != 0) {
        if (!(arg1->parent->f_0x0 & 1)) {
            if (arg1->parent->f_0x0 & 0x20) {
                arg1->f_0x0 = 0x20;
                return;
            }
        }
    }
    if (!(arg2 & 0x40)) {
        func_800424ec(f64, am, arg3);
    }
    if (arg2 & 0x800) {
        s32 w4, t0;
        mat.w[0] = arg1->mat.w[0];
        mat.w[1] = arg1->mat.w[1];
        {
            s32 sx = arg1->parent->sx;
            s32 w2 = arg1->mat.w[2];
            s32 tx = arg1->mat.m.t[0];
            mat.w[2] = w2;
            t0 = (tx * sx) >> 12;
        }
        mat.w[3] = arg1->mat.w[3];
        w4 = arg1->mat.w[4];
        mat.m.t[0] = t0;
        mat.m.t[1] = (arg1->mat.m.t[1] * arg1->parent->sy) >> 12;
        mat.m.t[2] = (arg1->mat.m.t[2] * arg1->parent->sz) >> 12;
        mat.w[4] = w4;
        func_800424ec(f64, &mat.m, arg3);
    }
    if (arg2 & 0x20) {
        func_800897d4(arg1, arg3);
    }
    func_80042454(arg3, &mat.m);
    if (arg2 & 0x400) {
        vec.vx = arg1->sx;
        vec.vy = arg1->sy;
        vec.vz = arg1->sz;
        func_80040d2c(&mat.m, &vec);
    }
    if (arg2 & 0x2000) {
        s16 *drow;
        s32 i, j;
        s16 *srow;
        drow = mat.m.m[0];
        vec.vx = arg1->sx;
        i = 2;
        srow = D_800e9048.m[0];
        vec.vy = arg1->sy;
        vec.vz = arg1->sz;
        do {
            s16 *dp = drow;
            j = 2;
            {
                s16 *sp = srow;
                do {
                    *dp++ = *sp++;
                } while (--j != -1);
            }
            drow += 3;
            srow += 3;
        } while (--i != -1);
        func_80040d2c(&mat.m, &vec);
        func_8004226c(&mat.m, arg3, &mat.m);
        *(Vec4 *)&mat.m.t[0] = *(Vec4 *)&arg3->t[0];
    }
    if (func_80083d2c(arg1->f_0x4C, D_800c76b0.f_0x18290) == 0) {
        arg2 |= 0x4000;
    }
    if (!(arg2 & 0x4000)) {
        if (!(arg2 & 0x18)) {
            func_800411b8(&mat.m, arg1->f_0xD0);
            func_8008548c(arg1, arg0 + 0x78, arg0);
            return;
        }
        if (arg2 & 8) {
            func_8004a5bc(arg0 + 0x78, arg1);
        }
        func_800411b8(&mat.m, arg1->f_0xD0);
        func_8008548c(arg1, arg0 + 0x78, arg0);
    }
    if (arg2 & 8) {
        func_80089a98(arg1);
    } else if (arg2 & 0x10) {
        func_80089b7c(arg1);
    }
}
