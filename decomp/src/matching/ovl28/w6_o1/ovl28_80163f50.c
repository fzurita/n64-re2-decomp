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
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GlobalC76B0;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x284];
    u32 f28C;
} Obj_ovl28_80163f50;

extern s32 func_80032e74(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;

void ovl28_80163f50(Obj_ovl28_80163f50 *arg0) {
    s32 pad[14];
    u32 dist = arg0->f28C;

    func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x5F4);
    func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x338);
    if ((s16)func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400) == 0) {
        if (dist >= 0x9C5U) {
            arg0->f4 = 0x01010000;
        }
    }
}
