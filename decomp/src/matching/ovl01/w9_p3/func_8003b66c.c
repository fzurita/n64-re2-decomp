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
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[5];
} S_70;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x12];
    s32 f14;
    u16 f18;
    u8 pad1A;
    s8 f1B;
    u8 pad1C[4];
    u8 f20;
    u8 f21;
    u8 pad22[8];
    u16 f2A;
    u8 pad2C[8];
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[8];
    s16 f42;
    u8 pad44[0x2C];
    S_70 *f70;
} S_ebb94;

extern u8 func_80033604(void);
extern s32 func_80069f1c(VECTOR *, s32, s32, s32);
extern S_ebb94 *D_800ebb94;

void func_8003b66c(void) {
    VECTOR vec;

    D_800ebb94->f18 = 0xB003;
    D_800ebb94->f2A |= 0x20;
    D_800ebb94->f21 = func_80033604() % 3U;
    D_800ebb94->f20 = ((S_70 *)((u32)D_800ebb94->f70 + (u32)(D_800ebb94->f21 << 3)))->f2;
    vec.vx = D_800ebb94->f34;
    vec.vy = D_800ebb94->f36;
    vec.vz = D_800ebb94->f38;
    D_800ebb94->f14 = func_80069f1c(&vec, 2, 0x2000, 0);
    D_800ebb94->f0 = 0x3A;
    D_800ebb94->f1 = 0x1C;
    D_800ebb94->f1B = 2;
    D_800ebb94->f42 = (u8)(func_80033604() % 3U) + 8;
}
