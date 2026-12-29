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
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xB8];
    s32 f120;
    u8 pad124[4];
    s32 f128;
    u16 f12C;
    u16 f12E;
    u8 pad130[6];
    u16 f136;
} S_obj;

extern void func_800837d0(s16, SVECTOR *, SVECTOR *);

s32 func_8004e2cc(S_obj *arg0, S_obj *arg1) {
    SVECTOR sv;
    s32 dx, dz;
    s32 wx, wz;
    s32 adx, adz;

    sv.vx = (arg0->f136 * 120) / 100 + 128;
    sv.vz = 0;
    func_800837d0(arg0->f66, &sv, &sv);
    sv.vx += arg0->f28;
    sv.vz += arg0->f30;
    wx = arg1->f12C - 128;
    wz = arg1->f12E - 128;
    dx = arg1->f28 - arg0->f28;
    dz = arg1->f30 - arg0->f30;
    if ((u32)(dx + wx) > (u32)(wx * 2) && (u32)(dz + wz) > (u32)(wz * 2)) {
        return 0;
    }
    adx = dx < 0 ? -dx : dx;
    adz = dz < 0 ? -dz : dz;
    if (adz < adx) {
        dx = sv.vx - arg1->f120;
        dz = arg0->f30 - arg1->f128;
        wz += arg0->f12C;
    } else {
        dx = arg0->f28 - arg1->f120;
        dz = sv.vz - arg1->f128;
        wx += arg0->f12C;
    }
    if ((u32)(dx + wx) > (u32)(wx * 2)) {
        return 0;
    }
    return (u32)(dz + wz) <= (u32)(wz * 2);
}
