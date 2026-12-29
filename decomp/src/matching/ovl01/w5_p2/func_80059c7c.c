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

typedef struct S59c7cObj S59c7cObj;
typedef void (*Fn59c7c)(S59c7cObj *, s32, s32);

typedef struct {
    u8 pad0[8];
    u8 f08;
} S59c7cSub;

struct S59c7cObj {
    u32 f00;
    u8 pad0[0x224 - 4];
    s32 f224;
    s32 f228;
    u8 pad1[0x250 - 0x22C];
    S59c7cSub *f250;
};

typedef struct {
    u8 pad0[0x18298];
    Fn59c7c f18298[64];
    u8 pad1[0x19A5C - 0x18298 - 64 * 4];
    u32 f19a5c;
} S59c7cGlob;

extern S59c7cGlob D_800c76b0;

void func_80059c7c(S59c7cObj *arg0) {
    D_800c76b0.f19a5c |= 0x40;
    arg0->f00 &= ~4;
    D_800c76b0.f18298[arg0->f250->f08 - 0x10](arg0, arg0->f224, arg0->f228);
}
