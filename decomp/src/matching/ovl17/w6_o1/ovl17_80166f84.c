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
    u8 pad[0x19D3C];
    void *f19D3C;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
} PosObj;

typedef struct {
    u8 pad0[0x64];
    u16 f64;
    u16 f66;
    u16 f68;
    u8 pad6A[0x262];
    u8 f2CC;
    u8 pad2CD[6];
    u8 f2D3;
} Obj_ovl17_80166f84;

extern s32 func_80032e74(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern PosObj D_800e1130;

s16 ovl17_80166f84(Obj_ovl17_80166f84 *arg0, s16 arg1) {
    PosObj *target;
    u16 s64, s66, s68;
    s16 ret;

    if (arg0->f2D3 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    s64 = arg0->f64;
    s68 = arg0->f68;
    s66 = arg0->f66;
    arg0->f64 = 0;
    arg0->f68 = 0;
    arg0->f66 = (arg0->f2CC << 10) & 0xFFF;
    ret = func_80032e74(arg0, target->f28, target->f30, arg1);
    arg0->f64 = s64;
    arg0->f66 = s66;
    arg0->f68 = s68;
    return ret;
}
