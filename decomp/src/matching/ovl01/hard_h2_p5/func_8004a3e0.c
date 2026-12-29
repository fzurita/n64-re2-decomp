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
    u8 pad0[0x28 - 4];
    u8 f28;
    u8 pad1[0x234 - 0x29];
    void *f234;
} S4a3e0Arg;

typedef struct {
    u8 pad0[0x24];
    u8 *f24;
} S4a3e0Sub;

typedef struct {
    u8 pad0[0x1827C];
    S4a3e0Sub *f1827c;
    u8 pad1[0x19A41 - 0x18280];
    u8 f19a41;
    u8 pad2[0x215FC - 0x19A42];
    s16 f215fc;
} S4a3e0Glob;

extern u8 func_8004a328(u8 *, u32, void *);
extern void func_8004a490(S4a3e0Arg *);
extern void func_80088990(S4a3e0Arg *, void *, u32, void *);
extern S4a3e0Glob D_800c76b0;
extern u32 D_80124830;

void func_8004a3e0(S4a3e0Arg *arg0) {
    s32 pad[24];
    (void)pad;

    if (D_800c76b0.f19a41 == 2 || func_8004a328(D_800c76b0.f1827c->f24 + (D_800c76b0.f215fc << 5), D_800c76b0.f19a41, &arg0->f28)) {
        func_8004a490(arg0);
        D_80124830 |= 1;
        func_80088990(arg0, arg0->f234, arg0->f00, &arg0->f28);
        D_80124830 &= ~1;
    }
}
