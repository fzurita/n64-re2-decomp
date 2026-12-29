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
    u8 f00;
    u8 f01;
    u8 f02;
    u8 pad03[6];
    u8 f09;
    u8 pad0a[4];
    s16 f0e;
    u8 pad10[2];
    u16 f12;
    u8 pad14[2];
    u16 f16;
    u8 pad18[0x1e];
    u16 f36;
} S3dd8c;

extern S3dd8c *D_800ebb94;

void func_8003dd8c(void) {
    S3dd8c *p = D_800ebb94;
    p->f09 = 0;
    p->f02 = 0;
    p->f0e = 0;
    p->f36 = p->f16;
    D_800ebb94->f01 = 0;
    D_800ebb94->f12 &= 0xFFFE;
}
