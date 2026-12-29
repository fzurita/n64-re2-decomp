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
    u32 f0;
    u8 pad4[0x11C];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
    u8 pad130[0xA];
    u16 f13A;
    u8 pad13C[0x22C];
} Obj_368;

typedef struct {
    u8 pad0[0x20F48];
    Obj_368 *f20F48;
} S_800c76b0;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x250];
    Obj_368 *f280;
} Arg0_4f54c;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u16 fC;
} Arg1_4f54c;

extern S_800c76b0 D_800c76b0;
extern Obj_368 D_800e18f8[];

Obj_368 *func_8004f54c(Arg0_4f54c *arg0, Arg1_4f54c *arg1) {
    Obj_368 *p;
    s32 r, rx, flags;

    for (p = D_800e18f8; p < D_800c76b0.f20F48; p++) {
        if ((p->f0 & 0x101) != 0x101) {
            continue;
        }
        if (p->f0 & 2) {
            continue;
        }
        if (arg0->f2C != p->f124 - p->f13A) {
            continue;
        }
        r = -(s32)(arg1->fC >> 1);
        rx = r + p->f12C;
        r += p->f12E;
        flags = ((u32)((p->f120 - arg1->f0) + rx) > (u32)(rx * 2));
        if ((u32)((p->f128 - arg1->f8) + r) > (u32)(r * 2)) {
            flags |= 2;
        }
        if (flags == 0) {
            return p;
        }
    }
    return arg0->f280;
}
