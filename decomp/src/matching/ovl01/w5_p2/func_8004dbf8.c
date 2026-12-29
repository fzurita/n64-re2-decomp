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
    u32 f00;
    u8 pad0[0xD - 4];
    u8 f0d;
    u16 f0e;
    u8 pad1[0x28 - 0x10];
    u8 f28;
} S4dbf8Obj;

typedef struct {
    u8 pad0[0x1828C];
    S4dbf8Obj **f1828c;
} S4dbf8Glob;

extern s32 func_8004d3a0(S4dbf8Obj *, S4dbf8Obj *);
extern void func_8004da40(S4dbf8Obj *, void *);
extern S4dbf8Glob D_800c76b0;
extern S4dbf8Obj *D_800e13e8[];

void func_8004dbf8(S4dbf8Obj *arg0) {
    S4dbf8Obj **p;
    u32 bit;
    u16 flags;

    func_8004da40(arg0, &arg0->f28);
    bit = 0x8000;
    arg0->f0d = 0xFF;
    flags = 0;
    for (p = D_800e13e8; p != D_800c76b0.f1828c; p++) {
        S4dbf8Obj *o = *p;
        if (arg0 != o && (o->f00 & 1) && func_8004d3a0(o, arg0) != 0) {
            flags |= bit;
        }
        bit >>= 1;
    }
    arg0->f0e = flags;
}
