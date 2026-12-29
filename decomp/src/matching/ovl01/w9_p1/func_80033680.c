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
    u8 pad0[8];
    MATRIX mat;
    u8 pad28[0x24];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part376;

typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    s16 f64[3];
    u8 pad6A[0x176];
    s16 f1E0;
    u8 pad1E2[0x52];
    Part376 *f234;
} WorkObj;

extern s32 func_80040bb4(s32);
extern void func_80040e58(s16 *, MATRIX *);
extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);

void func_80033680(WorkObj *arg0, s32 arg1, s32 arg2) {
    MATRIX mat;
    Part376 *parts = arg0->f234;

    func_80040e58(arg0->f64, &arg0->f14);
    func_800424ec(&arg0->f14, &parts[0].mat, &mat);
    func_800424ec(&mat, &parts[1].mat, &mat);
    parts = &parts[arg2 * 3 + 4];
    func_800424ec(&mat, &parts[-2].mat, &mat);
    func_800424ec(&mat, &parts[-1].mat, &mat);
    func_800424ec(&mat, &parts[0].mat, &mat);
    if (arg1 == 0) {
        arg0->f14.t[0] -= mat.t[0] - parts->f4C;
        arg0->f14.t[2] -= mat.t[2] - parts->f54;
    } else {
        s32 dx = mat.t[0] - parts->f4C;
        s32 dz = mat.t[2] - parts->f54;
        arg0->f1E0 = func_80040bb4(dx * dx + dz * dz);
    }
}
