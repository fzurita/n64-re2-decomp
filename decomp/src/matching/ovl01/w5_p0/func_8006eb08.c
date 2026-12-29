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
    u8 pad0[0x19A5C];
    u32 f19A5C;
} S_800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg6eb08;

extern void func_8006ebec(s32);
extern S_800c76b0 D_800c76b0;

s32 func_8006eb08(Arg6eb08 *arg0) {
    D_800c76b0.f19A5C |= 0x100;
    func_8006ebec(arg0->f1C[1] & 0x7F);
    D_800c76b0.f19A5C |= 0x100000;
    arg0->f1C += 2;
    return 1;
}
