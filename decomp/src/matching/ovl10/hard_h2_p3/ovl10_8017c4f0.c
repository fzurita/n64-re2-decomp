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

typedef struct { u8 pad0[0x1827C]; void *f1827C; u8 pad1[0x215FC - 0x18280]; s16 f215FC; } S_c76b0;
typedef struct { u8 pad[0x27C]; void *f27C; } S_off;
typedef struct { u16 f0; u16 f2; s16 f4; } S_17e700;
extern s32 func_800274f8();
extern s32 ovl10_8017c664();
extern s32 ovl10_8017c8f0();
extern S_c76b0 D_800c76b0;
extern S_17e700 ovl10_D_8017e700;
void ovl10_8017c4f0(void) {
    u8 *p;
    u8 *q;
    s16 idx;
    u32 var_a1;
    u32 off;
    idx = D_800c76b0.f215FC;
    off = 0x18000;
    q = (u8 *)((S_off *)((u8 *)&D_800c76b0 + off))->f27C;
    q = *(u8 **)(q + 0x2C);
    p = (idx * 0x28) + q;
    ovl10_8017c8f0(idx);
    ovl10_8017c664();
    if (++ovl10_D_8017e700.f4 == 0x6E) {
        func_800274f8(0x200, 0x200, 7, 3);
    }
    if (ovl10_D_8017e700.f4 >= 0xA3) {
        ovl10_D_8017e700.f2 += 1;
    }
    var_a1 = *(u16 *)(p + 0x22);
    p[4] -= (p[4] != 0);
    p[5] -= (p[5] != 0);
    p[6] -= (p[6] != 0);
    if (var_a1 >= 0x65U) {
        var_a1 -= 0x64;
    }
    *(u16 *)(p + 0x22) = var_a1;
    if (((u32)p << 1) & 1U) {
        u32 d0 = p[0], d1 = p[1], d2 = p[2];
        off = p[3];
        p[0] = d0 + d1 + d2 + off;
    }
}
