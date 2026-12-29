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
    u8 pad0[4];
    u16 f04;
    u16 f06;
    u8 pad08[0x13];
    s8 f1b;
} S_ebb94;

extern S_ebb94 *D_800ebb94;

void func_8003d48c(void) {
    S_ebb94 *p = D_800ebb94;
    s32 dummy[1];
    (void)&dummy;

    if (p->f1b < 20) {
        s32 v4 = p->f04;
        s32 v6;
        p->f04 = v4 - v4 / 20;
        p->f1b++;
        v6 = p->f06;
        p->f06 = v6 + (v6 * 90) / 1000;
    } else {
        s32 v4 = p->f04;
        s32 v6;
        p->f04 = v4 - v4 / 200;
        v6 = p->f06;
        p->f06 = v6 + v6 / 100;
    }
}
