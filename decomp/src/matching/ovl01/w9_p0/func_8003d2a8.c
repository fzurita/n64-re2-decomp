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
    u8 pad0[2];
    u8 f02;
    u8 f03;
    u8 pad04[0x10];
    s32 f14;
    u8 pad18[0x1C];
    s16 f34;
    s16 f36;
    s16 f38;
} S_ebb94;

typedef struct {
    s32 f00;
    u8 pad04[4];
    u8 f08;
} HitObj;

extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern HitObj *func_80060f78(s32 *, s32, s32);
extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern s32 func_80074d64(s32, s32);
extern void func_80077adc(s32, s32 *);
extern void (*D_800eb9b0[])(void);
extern S_ebb94 *D_800ebb94;
extern s32 D_8011270c;

void func_8003d2a8(void) {
    s32 sp10[3];
    s32 v;
    HitObj *hit;

    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36;
    sp10[2] = D_800ebb94->f38;
    v = func_80074d64(D_800ebb94->f34, D_800ebb94->f38);
    if (v != 0 && v < D_800ebb94->f36) {
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    v = func_80069f1c(sp10, 2, 0x2000, 0);
    hit = func_80060f78(sp10, 0x1F4, 5);
    if (hit != NULL) {
        s32 a0 = 0x03060000;
        if (hit->f00 & 0x2000) {
            a0 = 0x03160000;
        }
        func_80077adc(a0 | 1, sp10);
        if (hit->f08 < 0x10U) {
            func_80052bd0(8, 0);
            func_80052d10(0xE, 0xB4, 0x3C, 0);
        }
    } else {
        if (v < sp10[1]) {
            D_800eb9b0[D_800ebb94->f02]();
            return;
        }
        if (D_8011270c != 0) {
            if (v != D_800ebb94->f14) {
                D_800eb9b0[D_800ebb94->f02]();
            } else {
                D_800eb9b0[D_800ebb94->f03]();
            }
        }
        D_800ebb94->f14 = v;
    }
}
