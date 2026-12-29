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
    s8 f0;
    u8 pad1;
    u8 f2;
    u8 pad3[5];
    s8 f8;
    s8 f9;
    u8 padA[2];
    s16 fC;
    u8 padE[0x13];
    u8 f21;
} S_800ebb94;

extern S_800ebb94 *D_800ebb94;

void func_8003ecb8(void) {
    if (D_800ebb94->f21 == D_800ebb94->f2) {
        S_800ebb94 *p;
        D_800ebb94->f9 = -1;
        D_800ebb94->f8 = -3;
        p = D_800ebb94;
        p->f0 = 0;
        p->fC /= 2;
    }
}
