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
    u8 pad02[0x16];
    s16 f18;
    u8 pad1a[4];
    u8 f1e;
    u8 pad1f[3];
    s16 f22;
    u8 pad24[8];
    u16 f2c;
    u8 pad2e[0xC];
    u16 f3a;
    u8 pad3c[0x30];
    s32 f6c;
} S_ebb94;

extern u32 func_80033604(void);
extern void func_80038a20(u32, s16, s32, void *);
extern S_ebb94 *D_800ebb94;

void func_8003ed0c(void) {
    s32 i = 10;
    u32 flags;
    S_ebb94 *p;

    flags = (D_800ebb94->f1e & 0xF8) << 16;
    do {
        u8 r;
        S_ebb94 *q;
        u32 a0;
        i--;
        p = D_800ebb94;
        do {
        } while (0);
        r = (func_80033604() & 0xFF) % 30U;
        q = D_800ebb94;
        a0 = q->f3a | 0x1A000000;
        func_80038a20(
            flags | a0,
            q->f22 + (s16)(r * 400),
            q->f6c,
            &q->f2c
        );
    } while (i != 0);
    p = D_800ebb94;
    p->f01 = 0;
    p->f00 = 0;
    p->f18 = 0;
}
