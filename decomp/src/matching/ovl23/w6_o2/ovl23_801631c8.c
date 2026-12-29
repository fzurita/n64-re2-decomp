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
    u8 pad0[0x1827C];
    u8 *f1827C;
    u8 pad1[0x18538 - 0x18280];
    u8 f18538;
    u8 pad2[0x215FC - 0x18539];
    s16 f215FC;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
void ovl23_801631c8(void *arg0) {
    u8 *p;

    p = (*(u8 **)(D_800c76b0.f1827C + 0x2C)) + D_800c76b0.f215FC * 0x28;
    if (D_800c76b0.f18538 != 0) {
        p[0xA] = 0xC8;
        p[0xB] = 0x5F;
        p[0xC] = 0;
        (*(s16 *)(p + 0x26)) = 0x2710;
    } else {
        p[0xA] = 0xAA;
        p[0xB] = 0x46;
        p[0xC] = 0;
        (*(s16 *)(p + 0x26)) = 0x1B58;
    }
    p[3] = 0;
    (*(u16 *)(p + 0x1C)) = (*(u16 *)((s8 *)(arg0) + (0x2A)));
    (*(s16 *)(p + 0x1E)) = (*(u16 *)((s8 *)(arg0) + (0x2E))) - 0x1194;
    (*(u16 *)(p + 0x20)) = (*(u16 *)((s8 *)(arg0) + (0x32)));
}
