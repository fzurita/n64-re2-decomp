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
    u8 pad0[0x19AAC];
    s32 f_19aac;
    u8 pad1[0x104];
    s16 f_19bb4;
} S_800c76b0;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3;
    u16 f4;
    u16 f6;
    u8 pad8[0x13];
    s8 f1B;
    u8 pad1C[0x1A];
    s16 f36;
} S_ebb94;

extern S_800c76b0 D_800c76b0;
extern void (*D_800eb9b0[])(void);
extern S_ebb94 *D_800ebb94;

void func_8003deec(void) {
    s32 pad[1];
    s32 v;

    if (D_800c76b0.f_19aac + D_800c76b0.f_19bb4 - 1000 < D_800ebb94->f36) {
        D_800eb9b0[D_800ebb94->f2]();
        return;
    }
    if (D_800ebb94->f1B < 20) {
        D_800ebb94->f4 += (D_800ebb94->f4 * 38) / 1000;
        D_800ebb94->f1B++;
    } else {
        u16 t = D_800ebb94->f4;
        if (((u32)t << 1) & 1U) {
            D_800ebb94->f4 = t;
            D_800eb9b0[0]();
        }
    }
    v = D_800ebb94->f6;
    D_800ebb94->f6 = v + v / 200;
}
