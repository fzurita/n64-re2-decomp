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
    u8 pad[0x14];
    u16 f14;
} Sub3C;

typedef struct {
    s16 f0;
    u16 f2;
    s16 f4;
    u8 pad6[0x28];
    s16 f2E;
    s32 f30;
    u8 pad34;
    u8 f35;
    u8 pad36[6];
    Sub3C *f3C;
} StructE700;

extern void ovl10_8017c664(void);
extern void ovl10_8017e20c(s32);
extern StructE700 ovl10_D_8017e700;

void ovl10_8017c288(void) {
    if (ovl10_D_8017e700.f35 == 0) {
        ovl10_8017e20c(0xC68);
        ovl10_D_8017e700.f35 = 1;
    }
    ovl10_8017c664();
    ovl10_D_8017e700.f4++;
    if (ovl10_D_8017e700.f4 > ovl10_D_8017e700.f3C->f14) {
        ovl10_D_8017e700.f30 = 0;
        ovl10_D_8017e700.f2E = 0;
        ovl10_D_8017e700.f0 = 0;
        ovl10_D_8017e700.f4 = 0;
        ovl10_D_8017e700.f2++;
    }
}
