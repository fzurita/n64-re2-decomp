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
    u8 pad[0x19A5C];
    s32 f19A5C;
} S_800c76b0;

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad1[0x19E];
    s32 f1A4;
    u8 pad2[0x70];
    s32 f218;
} Arg0;

extern S_800c76b0 D_800c76b0;
extern void (*D_8010dce8[])(void *, s32, s32);

void func_8005925c(Arg0 *arg0) {
    D_800c76b0.f19A5C |= 0x40;
    D_8010dce8[arg0->f5](arg0, arg0->f1A4, arg0->f218);
}
