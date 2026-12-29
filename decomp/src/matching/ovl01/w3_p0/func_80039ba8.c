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
    u8 f0[2];
    u8 f2;
    u8 f3[5];
} Sub8;

typedef struct {
    u8 f0[0x18];
} Sub18;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad1[8];
    u8 fB;
    u8 pad2[6];
    u16 f12;
    u16 f14;
    u8 pad3[2];
    u16 f18;
    u8 pad4[5];
    u8 f1F;
    u8 f20;
    u8 f21;
    u8 pad5[8];
    u16 f2A;
    u8 pad6[0x44];
    Sub8 *f70;
    u8 pad7[4];
    Sub18 *f78;
} S39ba8;

extern void func_80039aa0(S39ba8 *, Sub18 *);
extern S39ba8 *D_800ebb94;

void func_80039ba8(void) {
    u32 off;
    Sub8 *base;

    D_800ebb94->f18 = D_800ebb94->f12;
    D_800ebb94->f2A |= D_800ebb94->f14;
    D_800ebb94->f21 = D_800ebb94->f2;
    off = D_800ebb94->f21 * 8;
    base = D_800ebb94->f70;
    D_800ebb94->f20 = ((Sub8 *)((u8 *)base + off))->f2;
    D_800ebb94->f1F += D_800ebb94->fB;
    func_80039aa0(D_800ebb94, &D_800ebb94->f78[D_800ebb94->f1F]);
}
