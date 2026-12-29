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
    u8 f3;
    u8 pad4[4];
    s8 f8;
    u8 pad9[3];
    s16 fC;
    u8 padE[6];
    s32 f14;
    s16 f18;
    u8 pad1A[0x1A];
    s16 f34;
    s16 f36;
    s16 f38;
} S_ebb94;

extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern s32 func_80074d64(s32, s32);
extern void (*D_800eb9b0[])(void);
extern S_ebb94 *D_800ebb94;
extern s32 D_8011270c;

void func_8003b780(void) {
    s32 vec[3];
    s32 h;

    h = func_80074d64(D_800ebb94->f34, D_800ebb94->f38);
    if (h != 0 && h < D_800ebb94->f36) {
        D_800ebb94->f18 = D_800ebb94->f0 = 0;
    }
    if (D_800ebb94->fC < 0) {
        D_800ebb94->fC = D_800ebb94->f8 = 0;
    }
    vec[0] = D_800ebb94->f34;
    vec[1] = D_800ebb94->f36 - 900;
    vec[2] = D_800ebb94->f38;
    h = func_80069f1c(vec, 2, 0x2000, 0);
    vec[1] += 900;
    if (h < vec[1]) {
        D_800eb9b0[D_800ebb94->f2]();
        return;
    }
    if (D_8011270c != 0) {
        if (h != D_800ebb94->f14) {
            D_800eb9b0[D_800ebb94->f2]();
        } else {
            D_800eb9b0[D_800ebb94->f3]();
        }
    }
    D_800ebb94->f14 = h;
}
