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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x28];
    union {
        s32 l;
        struct {
            s16 hi;
            u16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 l;
        struct {
            s16 hi;
            u16 lo;
        } h;
    } f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
    u8 pad130[6];
    u16 f136;
} WorkObj;

extern void func_800837d0(s32, SVECTOR *, SVECTOR *);

s32 func_8004eb74(WorkObj *arg0, WorkObj *arg1) {
    SVECTOR sv;
    s32 dx, dz;
    s32 rx, rz;
    s32 ax, az;
    s32 tx, tz;

    sv.vx = (arg0->f136 * 135) / 100 + 128;
    sv.vz = 0;
    func_800837d0(arg0->f66, &sv, &sv);
    sv.vx += arg0->f28.h.lo;
    sv.vz += arg0->f30.h.lo;
    dx = arg1->f28.l - arg0->f28.l;
    dz = arg1->f30.l - arg0->f30.l;
    rx = arg1->f12C - 128;
    rz = arg1->f12E - 128;
    if ((u32)(dx + rx) > (u32)(rx * 2) && (u32)(dz + rz) > (u32)(rz * 2)) {
        return 0;
    }
    ax = dx;
    if (dx < 0) {
        ax = -dx;
    }
    az = dz;
    if (dz < 0) {
        az = -dz;
    }
    if (az < ax) {
        dx = sv.vx - arg1->f120;
        dz = arg0->f30.l - arg1->f128;
    } else {
        dx = arg0->f28.l - arg1->f120;
        dz = sv.vz - arg1->f128;
    }
    if ((u32)(dx + rx) > (u32)(rx * 2)) {
        return 0;
    }
    return (u32)(dz + rz) <= (u32)(rz * 2);
}
