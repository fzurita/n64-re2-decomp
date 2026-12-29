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
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[8];
    s32 f70;
} S_arg0;

extern s16 func_80032d14(s32, s32, s32, s32);
extern u32 func_8006a7ec(s32);
extern void func_8008383c(s32, s32, SVECTOR *, SVECTOR *);
extern SVECTOR D_800b86c0;

void func_800371a4(S_arg0 *arg0, s32 arg1, s16 arg2) {
    SVECTOR vec;
    s32 diff;

    vec = D_800b86c0;
    func_8008383c(arg0->f66, arg0->f70, &vec, &vec);
    switch (func_8006a7ec(arg0->f70)) {
    case 0:
        arg1 -= func_80032d14(0, 0, vec.vx, vec.vz);
        break;
    case 1:
        arg1 = func_80032d14(0, 0, vec.vx, vec.vz) - arg1;
        break;
    case 2:
        arg1 -= func_80032d14(0, 0, vec.vz, vec.vy);
        break;
    case 3:
        arg1 = func_80032d14(0, 0, vec.vz, vec.vy) - arg1;
        break;
    case 4:
        arg1 -= func_80032d14(0, 0, vec.vy, vec.vx);
        break;
    case 5:
        arg1 = func_80032d14(0, 0, vec.vy, vec.vx) - arg1;
        break;
    }
    diff = (arg1 + arg2) & 0xFFF;
    if (diff >= arg2 * 2) {
        if (diff < 0x801) {
            arg0->f66 += arg2;
        } else {
            arg0->f66 -= arg2;
        }
    }
}
