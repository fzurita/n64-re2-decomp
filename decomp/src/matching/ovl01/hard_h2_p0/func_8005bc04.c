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
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    s32 f50;
    u8 pad54[0x124];
} Part178;

typedef struct Obj5bc04 Obj5bc04;
struct Obj5bc04 {
    u32 flags;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0xEC];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x7E];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part178 *f234;
    u8 pad238[0x18];
    Obj5bc04 *f250;
    u8 pad254[9];
    u8 f25D;
};

typedef struct {
    u8 pad0[0x1828C];
    Obj5bc04 **end;
    u8 pad18290[0x17E6];
    u8 f19A76;
} GlobalC76B0;

extern u32 func_80040bb4(s32);
extern s32 func_8006ab40(void *, VECTOR *, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern Obj5bc04 *D_800e13f0[];

s32 func_8005bc04(Obj5bc04 *arg0, u32 arg1) {
    VECTOR vec;
    Obj5bc04 **p;
    Obj5bc04 *best1;
    Obj5bc04 *best2;
    u32 min1;
    u32 min2;

    min1 = 0x7FFFFFFF;
    best1 = NULL;
    min2 = 0x7FFFFFFF;
    best2 = NULL;
    if (D_800c76b0.f19A76 == 0) {
        arg0->f250 = arg0;
        return 0;
    }
    if (arg1 != 0) {
        min1 = arg1;
    }
    p = D_800e13f0;
    do {
        Obj5bc04 *cur = *p;
        if ((cur->flags & 1) && !(cur->f1AA & 0xC000)) {
            s32 dx = arg0->x - cur->x;
            s32 dz = arg0->z - cur->z;
            u32 dist = func_80040bb4(dx * dx + dz * dz);
            vec.vx = cur->f120;
            vec.vy = cur->f234[arg0->f25D].f50;
            vec.vz = cur->f128;
            if (cur->f1F2 >= 0) {
                if (func_8006ab40(&arg0->f234[arg0->f25D].f4C, &vec, 0x80, 1) == 0) {
                    if (!(cur->f1AA & 0x2000)) {
                        if (dist < min1) {
                            min1 = dist;
                            best1 = cur;
                        }
                    } else {
                        if (dist < min2) {
                            min2 = dist;
                            best2 = cur;
                        }
                    }
                }
            }
        }
        do { p++; } while (0);
    } while (p != D_800c76b0.end);
    if (best1 != NULL) {
        arg0->f250 = best1;
    } else if (best2 != NULL) {
        arg0->f250 = best2;
    } else {
        arg0->f250 = arg0;
        return 0;
    }
    return 1;
}
