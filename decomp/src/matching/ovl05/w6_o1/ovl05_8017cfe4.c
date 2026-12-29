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

extern void func_80077adc(s32, s32);

typedef struct {
    u8 pad[0x18268];
    s32 f18268;
} GlobalC76B0;

typedef struct {
    u8 pad[0xCB];
    u8 fCB;
} StructE9174;

extern GlobalC76B0 D_800c76b0;
extern StructE9174 D_800e9174;
extern u8 ovl05_D_8017e5bf;
extern s8 ovl05_D_8017e5c9;
extern s8 ovl05_D_8017e5ca;
extern s8 ovl05_D_8017e5cd;
extern s32 ovl05_D_8017e5d0;

void ovl05_8017cfe4(void) {
    s32 flags = D_800c76b0.f18268;
    if (flags & 0x3000) {
        u8 tmp;
        u8 cb;
        ovl05_D_8017e5c9 = 2;
        ovl05_D_8017e5ca = 0;
        ovl05_D_8017e5d0 = 0x2C808080;
        ovl05_D_8017e5cd = 0;
        tmp = ovl05_D_8017e5bf | 8;
        cb = D_800e9174.fCB;
        ovl05_D_8017e5bf = tmp;
        D_800e9174.fCB = cb;
        if (flags & 0x1000) {
            func_80077adc(0x04060000, 0);
        } else {
            func_80077adc(0x04050000, 0);
        }
    }
}
