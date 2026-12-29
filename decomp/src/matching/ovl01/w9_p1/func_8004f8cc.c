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
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u16 fC;
    u16 fE;
    u8 pad10[0xA];
    u16 f1A;
} Sub120;

typedef struct {
    u32 flags;
    u8 pad4[0x11C];
    Sub120 sub;
    u8 pad13C[0x22C];
} Obj368;

typedef struct {
    u8 pad0[0x20F48];
    Obj368 *f20F48;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern Obj368 D_800e18f8[];

Obj368 *func_8004f8cc(Vec3 *arg0, Obj368 *arg1) {
    Obj368 *p;
    Sub120 *s1;
    s32 r0;

    if (arg1->flags & 0x40) {
        return NULL;
    }
    s1 = &arg1->sub;
    r0 = s1->fC;
    for (p = D_800e18f8; p < D_800c76b0.f20F48; p++) {
        s32 px, dy, ry, dx, dz, rx, rz;
        if (p->flags & 2) {
            continue;
        }
        px = p->sub.f0;
        dy = px - arg0->y;
        ry = s1->f1A + p->sub.f1A;
        if ((u32)(dy + ry) >= (u32)(ry * 2)) {
            continue;
        }
        dx = px - arg0->x;
        dz = p->sub.f8 - arg0->z;
        rx = r0 + p->sub.fC;
        rz = r0 + p->sub.fE;
        if ((u32)(dx + rx) < (u32)(rx * 2) && (u32)(dz + rz) < (u32)(rz * 2)) {
            return p;
        }
    }
    return NULL;
}
