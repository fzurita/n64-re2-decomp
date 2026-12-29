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
    s8 f00;
    s8 f01;
    u8 pad02[2];
    u16 f04;
    u16 f06;
    u8 pad08[1];
    s8 f09;
    u8 pad0A[4];
    s16 f0E;
    u8 pad10[0x24];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3A;
} S_ebb94;

extern void func_8003d200(void);
extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern s32 func_80074d64(s32, s32);
extern S_ebb94 *D_800ebb94;

void func_8003d79c(void) {
    s32 sp10[3];
    s32 pad[1];
    s32 v;
    (void)&pad;

    v = func_80074d64(D_800ebb94->f34, D_800ebb94->f38);
    if (v != 0 && v < D_800ebb94->f36) {
        D_800ebb94->f09 = 0;
        D_800ebb94->f0E = 0;
        D_800ebb94->f36 = v;
    }
    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36;
    sp10[2] = D_800ebb94->f38;
    if (func_80069f1c(sp10, 2, 0x2000, 0) < sp10[1]) {
        D_800ebb94->f09 = 0;
        D_800ebb94->f0E = 0;
    }
    if (D_800ebb94->f06 >= 0x1001U) {
        S_ebb94 *p;
        s32 v4;
        s32 v6;
        D_800ebb94->f00 = 0;
        D_800ebb94->f01 = 0x39;
        p = D_800ebb94;
        v4 = p->f04;
        v6 = p->f06;
        p->f04 = v4 + v4 / 10;
        p->f06 = v6 - (v6 * 300) / 1000;
    } else {
        S_ebb94 *p = D_800ebb94;
        s32 v3a = p->f3A;
        p->f04 = 0x1100;
        p->f06 = 0xA00;
        p->f3A = v3a + (v3a * 30) / 100;
        func_8003d200();
    }
}
