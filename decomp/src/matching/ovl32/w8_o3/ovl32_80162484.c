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
    u8 pad0[0x19A3C];
    s32 f_19A3C;
    u8 pad1[0x19AA8 - 0x19A40];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
    u8 pad2[0x19C72 - 0x19AB4];
    s16 f_19C72;
    u8 pad3[0x19CEF - 0x19C74];
    u8 f_19CEF;
} GlobalC76B0;

extern s16 func_80032e74();
extern void func_80059e00();
extern GlobalC76B0 D_800c76b0;

void ovl32_80162484(void *arg0) {
    u32 dist;
    s16 hit;

    dist = *(u32 *)((u8 *)arg0 + 0x28C);
    hit = func_80032e74(arg0, D_800c76b0.f_19AA8, D_800c76b0.f_19AB0, 0x80);
    if (*(s32 *)((u8 *)arg0 + 0x28) > 0x2328 && dist < 0x1770U && hit == 0 &&
        D_800c76b0.f_19CEF == 0 && D_800c76b0.f_19C72 <= 0 &&
        !(*(u16 *)((u8 *)arg0 + 0x2C2) & 4)) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01040000;
        func_80059e00(0x1F4, 0);
        D_800c76b0.f_19CEF |= 0x80;
        *(s8 *)((u8 *)arg0 + 0x2B4) = 4;
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0;
        D_800c76b0.f_19A3C |= 0x100;
    }
}
