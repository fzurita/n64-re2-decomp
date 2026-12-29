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
    void *unk_19D3C;
} GlobalC76B0;

extern s32 func_80032fac();
extern s32 func_80033144();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

s32 ovl12_801665e8(void *arg0) {
    u8 *s2;
    void *s0;
    s32 dist;

    s2 = (u8 *)arg0 + 0x2B4;
    if (s2[0xF] != 0) {
        s0 = D_800c76b0.unk_19D3C;
    } else {
        s0 = &D_800e1130;
    }
    if (*(s16 *)((s8 *)s0 + 0x1F2) < 0) {
        return -2;
    }
    if (s2[0xF] != 0) {
        dist = *(s32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF;
    } else {
        dist = *(s32 *)((s8 *)arg0 + 0x28C);
    }
    if (dist >= 0xFA0) {
        return 0;
    }
    if (*(u8 *)((s8 *)s0 + 0x1A2) != *(u8 *)((s8 *)arg0 + 0x1A2)) {
        return 0;
    }
    if (func_80032fac((s8 *)arg0 + 0x28, (s8 *)s0 + 0x28, *(s16 *)((s8 *)arg0 + 0x66), 0x100) != 0) {
        return -1;
    }
    if (*(u8 *)((s8 *)s0 + 0x26F) & 0x80) {
        return -4;
    }
    if (*(s16 *)((s8 *)s0 + 0x1F2) < 0x15) {
        if ((func_80033144(arg0, s0) & 0xFF) == 0) {
            return 1;
        }
        if (*(s16 *)(s2 + 2) < 0x258) {
            return -2;
        }
    }
    return 1;
}
