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
    u8 pad0[0x19A41];
    u8 f19A41;
    u16 f19A42;
    u16 f19A44;
    u16 f19A46;
    u8 pad1[0x14];
    s32 f19A5C;
} S_800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg0;

extern S_800c76b0 D_800c76b0;

s32 func_800731bc(Arg0 *arg0) {
    D_800c76b0.f19A5C |= 0x10000;
    D_800c76b0.f19A41 = arg0->f1C[1];
    D_800c76b0.f19A42 = *(u16 *)(arg0->f1C + 2);
    D_800c76b0.f19A46 = *(u16 *)(arg0->f1C + 4);
    D_800c76b0.f19A44 = *(u16 *)(arg0->f1C + 6);
    arg0->f1C += 8;
    return 1;
}
