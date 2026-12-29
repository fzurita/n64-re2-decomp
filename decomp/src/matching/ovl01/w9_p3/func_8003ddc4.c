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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[5];
} S_70;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
    u8 pad8[3];
    u8 fB;
    u8 padC[0xC];
    u16 f18;
    u8 pad1A[6];
    u8 f20;
    u8 f21;
    u8 pad22[0x18];
    u16 f3A;
    u8 pad3C[0x34];
    S_70 *f70;
} S_ebb94;

extern u8 func_80033604(void);
extern S_ebb94 *D_800ebb94;

void func_8003ddc4(void) {
    if (D_800ebb94->f3 != 0) {
        D_800ebb94->f3--;
        if (D_800ebb94->f3 == 0) {
            D_800ebb94->f18 |= 0x2003;
            D_800ebb94->f4 = D_800ebb94->f6 = D_800ebb94->f3A - (u8)(func_80033604() % 10U) * 10;
        }
    } else if (D_800ebb94->f21 == D_800ebb94->f2) {
        D_800ebb94->f21 = D_800ebb94->fB;
        D_800ebb94->f20 = ((S_70 *)((u32)D_800ebb94->f70 + (u32)(D_800ebb94->f21 << 3)))->f2;
        D_800ebb94->f18 &= ~0x2003;
        D_800ebb94->f3 = (func_80033604() % 50U) + 50;
    }
}
