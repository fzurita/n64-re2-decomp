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
    s8 f08;
    s8 f09;
    s8 f0a;
    u8 pad1[1];
    s16 f0c;
    s16 f0e;
    s16 f10;
    u8 pad2[0x3A - 0x12];
    u16 f3a;
} S3a21c;

extern void func_80039ba8(void);
extern S3a21c *D_800ebb94;

void func_8003a21c(void) {
    func_80039ba8();
    D_800ebb94->f08 = (D_800ebb94->f08 * D_800ebb94->f3a) / 3000;
    D_800ebb94->f09 = (D_800ebb94->f09 * D_800ebb94->f3a) / 3000;
    D_800ebb94->f0a = (D_800ebb94->f0a * D_800ebb94->f3a) / 3000;
    D_800ebb94->f0c = (D_800ebb94->f0c * D_800ebb94->f3a) / 3000;
    D_800ebb94->f0e = (D_800ebb94->f0e * D_800ebb94->f3a) / 3000;
    D_800ebb94->f10 = (D_800ebb94->f10 * D_800ebb94->f3a) / 3000;
}
