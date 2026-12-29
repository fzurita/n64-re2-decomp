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
    u8 pad0[0x184B0];
    void *f184B0[256];
    u8 pad1[0x86A4];
    u8 f20F54;
} S_800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1C;
} Arg6efcc;

extern S_800c76b0 D_800c76b0;

s32 func_8006efcc(Arg6efcc *arg0) {
    u32 idx = arg0->f1C[1];
    if (D_800c76b0.f184B0[idx] == NULL) {
        D_800c76b0.f20F54++;
    }
    D_800c76b0.f184B0[idx] = arg0->f1C + 2;
    arg0->f1C[3] |= 0x80;
    arg0->f1C += 0x28;
    return 1;
}
