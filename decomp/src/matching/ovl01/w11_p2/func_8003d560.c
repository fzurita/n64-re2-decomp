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
    u8 pad18[6];
    u8 f1E;
    u8 pad1F[0x15];
    s16 f34;
    s16 f36;
    s16 f38;
} S_ebb94;

typedef struct {
    u8 pad0[8];
    u8 f08;
} HitObj;

typedef struct {
    u8 pad0[0x19CEF];
    u8 f19CEF;
    u8 pad19CF0[0x44];
    s16 f19D34;
    s8 f19D36;
    u8 pad19D37[0x7C28];
    u8 f2195F;
} GlobalC76B0;

extern void func_80038a20(s32, s32, void *, s16 *);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern HitObj *func_80060f78(s32 *, s32, s32);
extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern s32 func_80074d64(s32, s32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e9028;
extern void (*D_800eb9b0[])(void);
extern S_ebb94 *D_800ebb94;
extern s32 D_8011270c;

void func_8003d560(void) {
    s32 sp10[3];
    s32 pad[1];
    HitObj *hit;
    s32 y;
    (void)&pad;

    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36;
    sp10[2] = D_800ebb94->f38;
    hit = func_80060f78(sp10, 0x258, 0x14);
    if (hit != NULL) {
        if (hit->f08 < 0x10U) {
            if (D_800ebb94->f1E & 8) {
                D_800c76b0.f19D34 = 0x1518;
                D_800c76b0.f19D36 = 0x1E;
                D_800c76b0.f19CEF |= 0x80;
            }
            func_80052bd0(8, 0);
            func_80052d10(0xE, 0xB4, 0x3C, 0);
        } else if (D_800ebb94->f1E & 8) {
            D_800c76b0.f2195F |= 1;
        }
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    y = func_80074d64(D_800ebb94->f34, D_800ebb94->f38);
    if (y != 0 && y < D_800ebb94->f36) {
        func_80038a20(0x030F2800, 0, &D_800e9028, &D_800ebb94->f34);
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36 + 700;
    sp10[2] = D_800ebb94->f38;
    y = func_80069f1c(sp10, 2, 0x2000, 0);
    if (y < sp10[1]) {
        func_80038a20(0x030F2800, 0, &D_800e9028, &D_800ebb94->f34);
        D_800eb9b0[D_800ebb94->f02]();
        return;
    }
    if (D_8011270c != 0) {
        if (y != D_800ebb94->f14) {
            D_800eb9b0[D_800ebb94->f02]();
        } else {
            D_800eb9b0[D_800ebb94->f03]();
        }
    }
    D_800ebb94->f14 = y;
}
