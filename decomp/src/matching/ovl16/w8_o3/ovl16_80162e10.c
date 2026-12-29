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
    u8 pad0[0x19C2A];
    u16 f_19C2A;
} GlobalC76B0;

extern GlobalC76B0 D_800c76b0;

void ovl16_80162e10(s32 *arg0, u32 arg1) {
    switch (arg1) {
    case 0:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x10000000;
        break;
    case 1:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x18000000;
        break;
    case 2:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x08000000;
        break;
    case 3:
        *arg0 = (*arg0 & 0xE3FFFFFF) | 0x0C000000;
        break;
    case 4:
        if ((u16)(D_800c76b0.f_19C2A - 7) < 2U) {
            *arg0 = (*arg0 & 0xE3FFFFFF) | 0x0C000000;
        } else {
            *arg0 = (*arg0 & 0xE3FFFFFF) | 0x04000000;
        }
        break;
    case 5:
        *arg0 &= 0xE3FFFFFF;
        break;
    }
}
