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
    u8 pad0[0x2D3];
    u8 f2D3;
} Obj_ovl17_80166e18;

extern s32 func_8006a880(s32);
extern GlobalC76B0 D_800c76b0;
extern PosObj D_800e1130;

s32 ovl17_80166e18(Obj_ovl17_80166e18 *arg0, s32 arg1, s32 arg2) {
    PosObj *target;
    s32 val;

    if (arg0->f2D3 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    val = func_8006a880((s16)arg2);
    if (arg2 & 1) {
        s32 d = target->f30 - val;
        if (d < 0) {
            d = -d;
        }
        if (d < 0xBB8) {
            return 1;
        }
    } else {
        s32 d = target->f28 - val;
        if (d < 0) {
            d = -d;
        }
        if (d < 0xBB8) {
            return 1;
        }
    }
    return 0;
}
