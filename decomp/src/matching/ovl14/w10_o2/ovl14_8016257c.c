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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 r : 8;
    u32 g : 8;
    u32 b : 8;
    u32 a : 8;
} GlobalC76B0;

extern s32 func_80033604(void);
extern s32 func_80037780();
extern s32 func_80082200();
extern GlobalC76B0 D_800c76b0;

void ovl14_8016257c(void *arg0) {
    SVECTOR sp10;
    s32 a1;
    void *s0;
    void *s2;

    s0 = *(void **)((s8 *)arg0 + 0x208);
    s2 = *(void **)((s8 *)arg0 + 0x234);
    func_80082200(&sp10, 0, 8);
    switch (*(u8 *)((s8 *)arg0 + 0x2B7)) {
    case 0:
        a1 = 0x2328 - (*(s16 *)((s8 *)arg0 + 0x25E) - *(s32 *)((s8 *)s2 + 0x50));
        if (a1 < 0) {
            a1 = 0;
        }
        *(u16 *)((s8 *)s0 + 4) = (*(u16 *)((s8 *)arg0 + 0x2B8) * a1) / 9000;
        *(u16 *)((s8 *)s0 + 6) = (*(u16 *)((s8 *)arg0 + 0x2BA) * a1) / 9000;
        break;
    case 1:
        *(void **)((s8 *)s0 + 0x14) = (s8 *)s2 + 0x33C;
        *(s16 *)((s8 *)arg0 + 0x1F6) = 0;
        *(s32 *)arg0 |= 0xA;
        *(u8 *)((s8 *)arg0 + 0x2B7) += 1;
    case 2:
        if (*(s16 *)((s8 *)arg0 + 0x1F6) < 0x70) {
            *(s16 *)((s8 *)arg0 + 0x1F6) += 1;
            if (*(s16 *)((s8 *)arg0 + 0x1F6) < 0x10) {
                *(u8 *)((s8 *)s0 + 0x18) = (u32)(D_800c76b0.r * (*(s16 *)((s8 *)arg0 + 0x1F6) + 1)) >> 4;
                *(u8 *)((s8 *)s0 + 0x19) = (u32)(D_800c76b0.g * (*(s16 *)((s8 *)arg0 + 0x1F6) + 1)) >> 4;
                *(u8 *)((s8 *)s0 + 0x1A) = (u32)(D_800c76b0.b * (*(s16 *)((s8 *)arg0 + 0x1F6) + 1)) >> 4;
            }
            *(u16 *)((s8 *)s0 + 4) += 4;
            *(u16 *)((s8 *)s0 + 6) += 4;
        }
        break;
    }
    if (*(s16 *)((s8 *)arg0 + 0x1F2) > 0 && !(func_80033604() & 0x1F)) {
        func_80037780(0x150800, 0, (s8 *)s2 + 0xD70, &sp10);
    }
}
