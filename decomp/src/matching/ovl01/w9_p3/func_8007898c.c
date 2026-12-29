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
    u8 pad0[0xC];
    u8 fC;
} S_184a8;

typedef struct {
    u8 pad0[0x184A8];
    S_184a8 *f_184a8;
} S_800c76b0;

extern void func_80004cfc(s32, s32, s32, void *);
extern s8 func_800752dc(s32, s32, s32);
extern void func_80075608(s32, s32);
extern s32 D_800b9a68;
extern s32 D_800c52dc;
extern S_800c76b0 D_800c76b0;
extern u16 D_80116000[];
extern s32 D_80116070[];
extern u16 D_8011614c[];
extern s8 D_80119ea8;
extern s32 D_80119ecc;
extern s32 *D_8011a294;
extern u16 D_8011a378;

void func_8007898c(void) {
    s32 buf;
    s32 idx;

    buf = (D_800c52dc + 0x300F) & ~0xF;
    idx = D_800c76b0.f_184a8->fC;
    if (D_80119ea8 >= 0) {
        func_80075608(0, 1);
        D_80119ea8 = -1;
        D_80119ecc = buf;
    }
    do {
        func_80004cfc(D_80116000[idx], buf, 1, &D_800b9a68);
        D_80119ea8 = func_800752dc(D_8011614c[idx], 0, 1);
        D_8011a294 = &D_80116070[idx];
    } while (D_80119ea8 == -1);
    D_8011a378 = 1;
}
