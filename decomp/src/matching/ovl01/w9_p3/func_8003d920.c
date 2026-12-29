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
    u8 pad1[3];
    u16 f4;
    u16 f6;
    u8 pad8[0x10];
    s16 f18;
    u8 pad1A;
    s8 f1B;
    u8 pad1C[0x26];
    s16 f42;
} S_800ebb94;

extern u8 func_80033604(void);
extern S_800ebb94 *D_800ebb94;

void func_8003d920(void) {
    switch (D_800ebb94->f1B) {
    case 0:
        D_800ebb94->f18 = D_800ebb94->f0 = 0;
        break;
    case 1:
        if (D_800ebb94->f42 != 0) {
            D_800ebb94->f42--;
            D_800ebb94->f4 = (D_800ebb94->f4 * 880) / 1000;
            D_800ebb94->f6 = (D_800ebb94->f6 * 800) / 1000;
        } else {
            D_800ebb94->f1B = 0;
        }
        break;
    case 2:
        if (D_800ebb94->f42 != 0) {
            D_800ebb94->f42--;
            D_800ebb94->f4 = (D_800ebb94->f4 * 1010) / 1000;
            D_800ebb94->f6 = (D_800ebb94->f6 * 1007) / 1000;
        } else {
            D_800ebb94->f1B = 1;
            D_800ebb94->f42 = (func_80033604() & 1) + 2;
        }
        break;
    }
}
