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
    u8 pad0[0x19D38];
    void *unk_19D38[8];
} GlobalC76B0;

extern s32 func_8004d3a0();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;

void ovl33_801668ec(void *arg0) {
    SVECTOR sp10;
    void *s0;
    u8 *v1;
    u8 *a1;

    s0 = D_800c76b0.unk_19D38[*(u8 *)((s8 *)arg0 + 0x2B4) - 1];
    v1 = *(u8 **)((s8 *)s0 + 0x234);
    a1 = v1 + 0x468;
    *(s32 *)((s8 *)arg0 + 0x120) = *(s32 *)(a1 + 0x4C);
    *(s32 *)((s8 *)arg0 + 0x124) = *(s32 *)(a1 + 0x50);
    *(s32 *)((s8 *)arg0 + 0x128) = *(s32 *)(a1 + 0x54);
    a1 = v1 + 0x2F0;
    *(s32 *)((s8 *)arg0 + 0x140) = *(s32 *)(a1 + 0x4C);
    *(s32 *)((s8 *)arg0 + 0x144) = *(s32 *)(a1 + 0x50);
    *(s32 *)((s8 *)arg0 + 0x148) = *(s32 *)(a1 + 0x54);
    a1 = v1 + 0x178;
    *(s32 *)((s8 *)arg0 + 0x160) = *(s32 *)(a1 + 0x4C);
    *(s32 *)((s8 *)arg0 + 0x164) = *(s32 *)(a1 + 0x50);
    *(s32 *)((s8 *)arg0 + 0x168) = *(s32 *)(a1 + 0x54);
    sp10.vx = *(s16 *)((s8 *)arg0 + 0x142) - *(s16 *)((s8 *)arg0 + 0x162);
    sp10.vy = *(s16 *)((s8 *)arg0 + 0x146) - *(s16 *)((s8 *)arg0 + 0x166);
    sp10.vz = *(s16 *)((s8 *)arg0 + 0x14A) - *(s16 *)((s8 *)arg0 + 0x16A);
    *(s32 *)((s8 *)arg0 + 0x180) = *(s32 *)((s8 *)arg0 + 0x160) + (sp10.vx >> 1);
    *(s32 *)((s8 *)arg0 + 0x184) = *(s32 *)((s8 *)arg0 + 0x164) + (sp10.vy >> 1);
    *(s32 *)((s8 *)arg0 + 0x188) = *(s32 *)((s8 *)arg0 + 0x168) + (sp10.vz >> 1);
    *(u8 *)((s8 *)arg0 + 0xD) = 0xFF;
    *(u16 *)((s8 *)s0 + 0x2BC) &= 0xFFF9;
    *(u16 *)((s8 *)s0 + 0x2BC) |= func_8004d3a0(arg0, &D_800e1130) * 6;
}
