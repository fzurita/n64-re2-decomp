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
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    u8 f64[0xC];
    void *f70;
    u8 pad74[4];
    u8 f78[0x12B];
    u8 f1A3;
    u8 pad1A4[0x6E];
    s16 f212;
} Obj88990;

typedef struct {
    u32 f0;
    u8 pad4[0x34];
    u8 f38[0x14];
    u8 f4C[0x12C];
} Part88990;

typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
} S_c76b0;

extern void func_80040d2c(MATRIX *, VECTOR *);
extern void func_80040e58(void *, MATRIX *);
extern void func_8004226c(void *, MATRIX *, MATRIX *);
extern void func_800424ec(void *, MATRIX *, MATRIX *);
extern void func_80083200(void *, void *);
extern s32 func_80083d2c(s32, s32);
extern void func_80088b5c(Obj88990 *, Part88990 *, u32, void *);
extern void func_80088e34(Obj88990 *, Part88990 *, u32, void *);
extern S_c76b0 D_800c76b0;

void func_80088990(Obj88990 *arg0, Part88990 *arg1, u32 arg2, s32 arg3) {
    VECTOR vec;
    MATRIX mat;
    u8 cnt;

    if (arg2 & 0x02000000) {
        func_80040e58(arg0->f64, &mat);
        if (arg2 & 0x01000000) {
            mat.t[0] = arg0->f14.t[0];
            mat.t[1] = arg0->f14.t[1];
            mat.t[2] = arg0->f14.t[2];
            func_800424ec(arg0->f70, &mat, &arg0->f14);
        } else {
            func_8004226c(arg0->f70, &mat, &arg0->f14);
        }
    } else {
        func_80040e58(arg0->f64, &arg0->f14);
    }
    if (arg2 & 0x800) {
        vec.vx = arg0->f212;
        vec.vy = arg0->f212;
        vec.vz = arg0->f212;
        func_80040d2c(&arg0->f14, &vec);
    }
    func_80083200(arg0->f78, arg1->f4C);
    cnt = arg0->f1A3;
    if (func_80083d2c(arg3, D_800c76b0.f18290) != 0 && !(arg2 & 0x80000)) {
        do {
            if (arg1->f0 & 1) {
                func_80088b5c(arg0, arg1, arg1->f0, arg1->f38);
            }
            arg1++;
        } while (--cnt != 0);
    } else {
        do {
            if (arg1->f0 & 0x9000) {
                if (arg1->f0 & 1) {
                    func_80088b5c(arg0, arg1, arg1->f0, arg1->f38);
                }
            } else {
                if (arg1->f0 & 1) {
                    func_80088e34(arg0, arg1, arg1->f0, arg1->f38);
                }
            }
            arg1++;
        } while (--cnt != 0);
    }
    if (((u32)arg0 << 1) & 1U) {
        arg0->f1A3 = (u8)(arg0->f78[0] + arg0->f78[1] + arg0->f78[2] + arg0->f78[3] + arg0->f78[4] + arg0->f78[5] + arg0->f78[6]);
    }
}
