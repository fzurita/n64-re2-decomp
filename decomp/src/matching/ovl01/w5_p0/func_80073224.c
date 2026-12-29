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
    u8 pad0[0x21962];
    u8 f21962;
} S_800c76b0;

typedef struct {
    u32 f0;
    u8 pad4[0x5C];
    u32 f60;
    u8 pad64[0xCC];
    u16 f130;
    u16 f132;
    u16 f134;
    u16 f136;
    s16 f138;
    u8 pad13A[2];
    u16 f13C;
    u8 pad13E[0x3A];
} Elem73224;

typedef struct {
    u8 pad0[0x234];
    Elem73224 *f234;
} Sub73224;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u16 f6;
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
} Cmd73224;

typedef struct {
    u8 pad0[0x1C];
    Cmd73224 *f1C;
    u8 pad20[0x134];
    Sub73224 *f154;
} Arg73224;

extern S_800c76b0 D_800c76b0;

s32 func_80073224(Arg73224 *arg0) {
    Cmd73224 *p = arg0->f1C;
    Elem73224 *e = &arg0->f154->f234[p->f2];
    u32 flags = e->f0;
    u32 col;

    if (D_800c76b0.f21962 & 8) {
        flags |= 0x4A;
    }
    e->f0 = flags;
    col = p->f3 | (p->f4 << 8) | (p->f5 << 16);
    e->f138 = 0;
    e->f60 = col;
    e->f130 = p->f6;
    e->f134 = p->f8;
    e->f13C = p->fA;
    e->f132 = p->fC;
    e->f136 = p->fE;
    arg0->f1C++;
    return 1;
}
