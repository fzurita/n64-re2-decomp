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

extern u32 func_80033604(void);

typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    u8 pad3[5];
    s8 f8;
    s8 f9;
    u8 padA[2];
    s16 fC;
    s16 fE;
    u8 pad10[2];
    u16 f12;
    u8 pad14[0x2E];
    s16 f42;
} S_ebb94;

extern S_ebb94 *D_800ebb94;

void func_8003c568(void) {
    D_800ebb94->fE = D_800ebb94->f2 = D_800ebb94->f9 = 0;
    D_800ebb94->f0 = 0x13;
    D_800ebb94->f1 = 0x1D;
    D_800ebb94->fC = 0xB4;
    D_800ebb94->f8 = 0xF6 - ((func_80033604() & 0xFF) % 11U);
    D_800ebb94->f42 = (func_80033604() & 7) + 0x26;
    D_800ebb94->f12 &= ~1;
}
