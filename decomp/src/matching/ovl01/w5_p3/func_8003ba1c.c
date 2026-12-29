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
    u8 pad0[0x1B];
    s8 f1b;
    u8 pad1[2];
    u8 f1e;
    u8 pad2[0x42 - 0x1F];
    s16 f42;
} S3ba1c;

extern u32 func_80033604(void);
extern void func_80039c34(void);
extern S3ba1c *D_800ebb94;

void func_8003ba1c(void) {
    func_80039c34();
    if (D_800ebb94->f1e == 4) {
        D_800ebb94->f1b = 2;
        D_800ebb94->f42 = (func_80033604() & 7) + 2;
    } else {
        D_800ebb94->f1b = 3;
        D_800ebb94->f42 = ((u8)(func_80033604() & 0xFF) % 6U) * 50 + 700;
    }
}
