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
    u8 pad0[8];
    s8 f8;
    s8 f9;
    s8 fa;
    u8 pad1[1];
    s16 fc;
    s16 fe;
    s16 f10;
    u8 pad2[0x3A - 0x12];
    u16 f3a;
} S3f4fc;

extern void func_80039c34(void);
extern S3f4fc *D_800ebb94;

void func_8003f4fc(void) {
    func_80039c34();
    D_800ebb94->f8 = (D_800ebb94->f8 * D_800ebb94->f3a) / 3000;
    D_800ebb94->f9 = (D_800ebb94->f9 * D_800ebb94->f3a) / 3000;
    D_800ebb94->fa = (D_800ebb94->fa * D_800ebb94->f3a) / 3000;
    D_800ebb94->fc = (D_800ebb94->fc * D_800ebb94->f3a) / 3000;
    D_800ebb94->fe = (D_800ebb94->fe * D_800ebb94->f3a) / 3000;
    D_800ebb94->f10 = (D_800ebb94->f10 * D_800ebb94->f3a) / 3000;
}
