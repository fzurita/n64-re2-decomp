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
    s16 x;
    s16 y;
    s16 z;
} SVEC;

typedef struct {
    s32 x;
    union {
        s32 l;
        struct {
            s16 h;
            s16 l;
        } w;
    } y;
    s32 z;
} VEC;

typedef struct {
    u32 f00;
    u8 pad04[1];
    u8 f05;
    s8 f06;
    s8 f07;
    u8 f08;
    u8 f09;
    u8 pad0A[0x1E];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0xCE];
    u16 f136;
    u8 pad138[0x6A];
    u8 f1A2;
    u8 pad1A3[0xDD];
    void *f280;
    u8 pad284[0x2C];
    u16 f2B0;
    u8 pad2B2[0xB6];
} Obj368;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x2DC];
    Obj368 *f19D3C;
    u8 pad19D40[0x7208];
    Obj368 *f20F48;
} GlobalC76B0;

extern s32 func_8004f774(VEC *, Obj368 *, u16, s32);
extern s32 func_8004f814(VEC *, Obj368 *);
extern s32 func_800667d4(VEC *, s32, s32, s32);
extern s32 func_80069f1c(VEC *, u16, s32, s32);
extern void func_800837d0(s16, SVEC *, SVEC *);

extern GlobalC76B0 D_800c76b0;
extern Obj368 D_800e18f8[];
extern u16 D_8010ba78[];
extern u16 D_8010bab8[];
extern u32 D_8011270c;

s32 func_8004e774(Obj368 *arg0) {
    SVEC sv;
    VEC v;
    s16 rot;
    s32 hit;
    Obj368 *p;

    rot = (arg0->f66 + 0x200) & 0xFC00;
    if (arg0->f08 < 0x10) {
        sv.x = D_8010ba78[arg0->f08 + 0x10];
    } else {
        sv.x = D_8010ba78[arg0->f08 - 0x40];
    }
    sv.z = 0;
    func_800837d0(rot, &sv, &sv);

    v.x = sv.x + arg0->f28;
    v.y.l = arg0->f2C - 0x708;
    v.z = sv.z + arg0->f30;

    if (arg0->f08 == 0xF || arg0->f08 == 0x45 || arg0->f08 == 0x4F) {
        hit = func_800667d4(&v, 0, 1 << arg0->f1A2, 0x800);
    } else {
        hit = func_800667d4(&v, 0, 1 << arg0->f1A2, 0x1000);
    }

    if ((hit & 2) && arg0->f1A2 < 0x1F && v.y.l >= (s16)func_80069f1c(&v, arg0->f136, arg0->f09 << 8, 0) && !(D_8011270c & 1) && func_8004f814(&v, arg0) == 0) {
        if ((D_800c76b0.f19A5C & 0x10000000) && arg0 == D_800c76b0.f19D3C) {
            arg0->f05 = 8;
        } else if (arg0->f05 == 4) {
            arg0->f05 = 0x16;
        } else {
            arg0->f05 = 0x18;
        }
        arg0->f06 = 0;
        goto ret1;
    }

    if (arg0->f08 < 0x10) {
        sv.x = D_8010bab8[arg0->f08 + 0x10];
    } else {
        sv.x = D_8010bab8[arg0->f08 - 0x40];
    }
    sv.z = 0;
    func_800837d0(rot, &sv, &sv);

    v.x = sv.x + arg0->f28;
    v.z = sv.z + arg0->f30;
    v.y.l = arg0->f2C;
    v.y.l = func_80069f1c(&v, arg0->f136, arg0->f09 << 8, 0);

    if (arg0->f08 == 0xF || arg0->f08 == 0x45 || arg0->f08 == 0x4F) {
        hit = func_800667d4(&v, 0, 1 << arg0->f1A2, 0x800);
    } else {
        hit = func_800667d4(&v, 0, 1 << arg0->f1A2, 0x1000);
    }

    if (v.y.l > arg0->f2C && (hit & 4)) {
        for (p = D_800e18f8; p < D_800c76b0.f20F48; p++) {
            if (p->f00 & 1) {
                if (!(p->f00 & 2) && p != arg0->f280) {
                    s16 old_y;
                    if (func_8004f774(&v, p, arg0->f136, 1) != 0) {
                        return 0;
                    }
                    old_y = v.y.w.l;
                    v.y.l = arg0->f2C;
                    if (func_8004f774(&v, p, arg0->f136, 1) != 0) {
                        return 0;
                    }
                    v.y.l = old_y;
                }
            }
        }
        if (func_8004f814(&v, arg0) == 0) {
            if ((D_800c76b0.f19A5C & 0x10000000) && arg0 == D_800c76b0.f19D3C) {
                arg0->f05 = 8;
            } else if (arg0->f05 == 4) {
                arg0->f05 = 0x17;
            } else {
                arg0->f05 = 0x19;
            }
            arg0->f06 = 2;
ret1:
            arg0->f07 = 0;
            if (((u32)arg0 << 1) & 1U) {
                arg0->f07 = 1;
            }
            arg0->f2B0 = arg0->f66;
            return 1;
        }
    }

    return 0;
}
