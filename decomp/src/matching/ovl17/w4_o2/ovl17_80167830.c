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
    u8 pad[0x19D3C];
    u8 *f19D3C;
} S_c76b0;
extern S_c76b0 D_800c76b0;
extern u8 D_800e1130[];
void ovl17_80167830(s32 arg0, s32 arg1) {
    u8 *p;
    if (arg0 != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = D_800e1130;
    }
    p[4] = 2;
    p[5] = arg1 + 2;
    p[6] = 0;
    p[7] = 0;
    p[0x26F] |= 0x80;
}
