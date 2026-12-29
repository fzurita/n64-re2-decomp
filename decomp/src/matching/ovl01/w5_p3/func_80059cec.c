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

typedef struct S59cecArg {
    s32 f0;
    u8 pad0[0x220];
    s32 f224;
    s32 f228;
    u8 pad1[0x24];
    u8 *f250;
} S59cecArg;

typedef struct {
    u8 pad0[0x18398];
    void (*f18398[64])(S59cecArg *, s32, s32);
    u8 pad1[0x19A5C - 0x18398 - 64 * 4];
    s32 f19a5c;
} S59cec;

extern S59cec D_800c76b0;

void func_80059cec(S59cecArg *arg0) {
    D_800c76b0.f19a5c |= 0x40;
    arg0->f0 &= ~4;
    D_800c76b0.f18398[arg0->f250[8] - 0x10](arg0, arg0->f224, arg0->f228);
}
