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
    u8 pad1[0x28 - 0xE];
    u8 f28;
} S4db5cObj;

typedef struct {
    u8 pad0[0x1828C];
    S4db5cObj **f1828c;
} S4db5cGlob;

extern void func_8004d3a0(S4db5cObj *, S4db5cObj *);
extern void func_8004da40(S4db5cObj *, void *);
extern S4db5cGlob D_800c76b0;
extern S4db5cObj *D_800e13e8[];

void func_8004db5c(S4db5cObj *arg0) {
    S4db5cObj **p;

    func_8004da40(arg0, &arg0->f28);
    arg0->f0d = 0xFF;
    for (p = D_800e13e8; p != D_800c76b0.f1828c; p++) {
        S4db5cObj *o = *p;
        if (arg0 != o && (o->f00 & 1)) {
            func_8004d3a0(o, arg0);
        }
    }
}
