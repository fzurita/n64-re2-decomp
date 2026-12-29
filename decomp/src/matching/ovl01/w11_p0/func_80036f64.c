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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[2];
    s16 f2E;
    u8 pad30[2];
    s16 f32;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[8];
    s32 f70;
} Obj36f64;

typedef struct {
    u8 pad0[2];
    s16 f02;
    u8 pad04[2];
    s16 f06;
    u8 pad08[2];
    s16 f0A;
} Arg136f64;

extern s16 func_80032d14(s32, s32, s32, s32);
extern u32 func_8006a7ec(s32);
extern void func_8008383c(s32, s32, SVECTOR *, SVECTOR *);
extern SVECTOR D_800b86c0;

void func_80036f64(Obj36f64 *arg0, Arg136f64 *arg1, s16 arg2) {
    SVECTOR sv;
    s32 diff;
    s32 ang;

    sv = D_800b86c0;
    func_8008383c(arg0->f66, arg0->f70, &sv, &sv);
    switch (func_8006a7ec(arg0->f70)) {
    case 0:
        diff = func_80032d14(arg0->f2A, arg0->f32, arg1->f02, arg1->f0A);
        diff -= func_80032d14(0, 0, sv.vx, sv.vz);
        break;
    case 1:
        diff = -func_80032d14(arg0->f2A, arg0->f32, arg1->f02, arg1->f0A);
        diff += func_80032d14(0, 0, sv.vx, sv.vz);
        break;
    case 2:
        diff = func_80032d14(arg0->f32, arg0->f2E, arg1->f0A, arg1->f06);
        diff -= func_80032d14(0, 0, sv.vz, sv.vy);
        break;
    case 3:
        diff = -func_80032d14(arg0->f32, arg0->f2E, arg1->f0A, arg1->f06);
        diff += func_80032d14(0, 0, sv.vz, sv.vy);
        break;
    case 4:
        diff = func_80032d14(arg0->f2E, arg0->f2A, arg1->f06, arg1->f02);
        diff -= func_80032d14(0, 0, sv.vy, sv.vx);
        break;
    case 5:
        diff = -func_80032d14(arg0->f2E, arg0->f2A, arg1->f06, arg1->f02);
        diff += func_80032d14(0, 0, sv.vy, sv.vx);
        break;
    }
    ang = (diff + arg2) & 0xFFF;
    if (ang >= arg2 * 2) {
        if (ang < 0x801) {
            arg0->f66 += arg2;
        } else {
            arg0->f66 -= arg2;
        }
    }
}
