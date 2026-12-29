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
    u8 pad02[0x16];
    s16 f18;
    u8 pad1a[0x1a];
    s16 f34;
    s16 f36;
    s16 f38;
    u16 f3a;
} S404d8;

extern s32 func_80038a20();
extern s32 D_800e9028;
extern S404d8 *D_800ebb94;

void func_800404d8(void) {
    S404d8 *p = D_800ebb94;
    p->f01 = 0;
    p->f00 = 0;
    p->f18 = 0;
    func_80038a20(D_800ebb94->f3a | 0x14000000, 0, &D_800e9028, &D_800ebb94->f34);
}
