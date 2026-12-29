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
    u8 pad[0x2C];
    u8 *f2c;
} Sub9b138;

typedef struct {
    u8 pad0[0x1827C];
    Sub9b138 *f1827c;
    u8 pad1[0x937C];
    s16 f215fc;
} G800c76b0;

extern void func_80082474(void *, void *, s32);
extern G800c76b0 D_800c76b0;
extern u8 D_80131788[];

void func_8009b138(void) {
    u8 *p;
    func_80082474(D_800c76b0.f1827c->f2c + D_800c76b0.f215fc * 0x28, D_80131788, 0x28);
    p = D_80131788 - 8;
    if (p[2] >= 2) {
        p[1] = 0;
        p[2] = 0;
    }
}
