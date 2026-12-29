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
    u8 f2;
    u8 pad3[5];
} Sub3c3c0;

typedef struct {
    s8 f0;
    s8 f1;
    u8 pad2[0x14];
    u16 f16;
    u16 f18;
    u8 pad1A[6];
    u8 f20;
    u8 f21;
    u8 pad22[0x14];
    u16 f36;
    u8 pad38[0x38];
    Sub3c3c0 *f70;
} Unk3c3c0;

extern Unk3c3c0 *D_800ebb94;
void func_8003c3c0(void) {
    Sub3c3c0 *p;

    D_800ebb94->f0 = 0;
    D_800ebb94->f1 = 0;
    D_800ebb94->f36 = D_800ebb94->f16;
    D_800ebb94->f21 = 0x1E;
    p = D_800ebb94->f70;
    p += D_800ebb94->f21;
    D_800ebb94->f20 = p->f2;
    D_800ebb94->f18 &= ~2;
}
