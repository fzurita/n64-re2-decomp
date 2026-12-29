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
    u8 pad[0x18270];
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } f18270;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;

s32 func_80033604(void) {
    u8 pad[4];
    u32 v0 = D_800c76b0.f18270.h.lo;
    u32 v1 = (v0 >> 7) & 0xFF;

    (void)pad;
    do {
        v0 = ((v0 + v1) & 0xFF) | (v1 << 8);
    } while (0);
    D_800c76b0.f18270.w = v0;
    return v0 & 0xFF;
}
