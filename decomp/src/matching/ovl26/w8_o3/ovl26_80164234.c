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
    u8 pad0[0x19D3C];
    void *f_19D3C;
} GlobalC76B0;

extern s32 func_80032d14();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

void ovl26_80164234(void *arg0) {
    void *target;

    if (*(u8 *)((u8 *)arg0 + 0x2B4) != 0) {
        target = D_800c76b0.f_19D3C;
    } else {
        target = &D_800e1130;
    }
    *(s8 *)((u8 *)arg0 + 0x25C) = 1;
    *(s8 *)((u8 *)arg0 + 0x25D) = 0;
    if (*(u16 *)((u8 *)arg0 + 0x1AA) == 0x6005) {
        if (*(s16 *)((u8 *)arg0 + 0x270) != 0) {
            *(s16 *)((u8 *)arg0 + 6) = 0x100;
        }
    } else if ((*(u8 *)((u8 *)arg0 + 0x2B4) != 0 && (*(u32 *)((u8 *)arg0 + 0x290) & 0x3FFFFFFF) < 0xFA0U) ||
               (*(u8 *)((u8 *)arg0 + 0x2B4) == 0 && *(u32 *)((u8 *)arg0 + 0x28C) < 0xFA0U)) {
        if (*(s16 *)((u8 *)target + 0x1F2) >= 0) {
            *(s16 *)((u8 *)arg0 + 6) = 0x100;
        }
    }
    *(s16 *)((u8 *)arg0 + 0x66) = func_80032d14(*(s16 *)((u8 *)arg0 + 0x2A), *(s16 *)((u8 *)arg0 + 0x32),
                                                *(s16 *)((u8 *)target + 0x2A), *(s16 *)((u8 *)target + 0x32));
    *(s8 *)((u8 *)arg0 + 0x2C1) = 8;
    *(s8 *)((u8 *)arg0 + 0x2C3) = 3;
}
