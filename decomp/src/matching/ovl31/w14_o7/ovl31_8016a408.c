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
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x1AE6 - 0x1A60];
        u16 f1AE6;
    } s18000;
} GameState;

extern void func_80032b5c(void *, s32);
extern void func_80032ef4(void *, s32, s32);
extern void func_8003331c(void *, s32, s32, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, void *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077adc(s32, void *);
extern void func_80077f30(s32, s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);

extern GameState D_800c76b0;

void ovl31_8016a408(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    u8 *p;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x01000700;
        *(u8 *)(arg0 + 6) = 1;
        D_800c76b0.s18000.f1A5C |= 0x40;
        *(u8 *)(arg0 + 0x25C) = 1;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        func_80077adc(0x04010001, arg0 + 0x28);
        *(u32 *)(arg0) |= 2;
        func_80052c6c(0x1E, 0x78, 5);
        /* fallthrough */
    case 1:
        *(s32 *)(arg0 + 0x28) += (*(s16 *)(arg0 + 0x200) - *(s32 *)(arg0 + 0x28)) >> 1;
        *(s32 *)(arg0 + 0x30) += (*(s16 *)(arg0 + 0x204) - *(s32 *)(arg0 + 0x30)) >> 1;
        func_80032ef4(arg0, *(s16 *)(arg0 + 0x1F6), 0x100);
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (*(u8 *)(arg0 + 0x1E9) == 8) {
            *(u8 *)(arg0 + 6) = 2;
            *(u16 *)(arg0 + 0x66) = *(u16 *)(arg0 + 0x1F6);
            func_80077adc(0x04010001, arg0 + 0x28);
        }
        break;
    case 2:
        D_800c76b0.s18000.f1AE6 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        D_800c76b0.s18000.f1AE6 -= 0x800;
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *(u8 *)(arg0 + 6) = 3;
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x1E) {
            func_80077adc(0x04000001, arg0 + 0x28);
            p = *(u8 **)(arg0 + 0x234);
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            *(u32 *)(p) |= 0x80;
            p = *(u8 **)(arg0 + 0x234) + 0x178;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            p = *(u8 **)(arg0 + 0x234) + 0x2F0;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            p = *(u8 **)(arg0 + 0x234) + 0x758;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            p = *(u8 **)(arg0 + 0x234) + 0xBC0;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            p = *(u8 **)(arg0 + 0x234) + 0xD38;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            p = *(u8 **)(arg0 + 0x234) + 0x11A0;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
        }
        break;
    case 3:
        *(s32 *)(arg0 + 0x1E8) = 0x02000000;
        *(u8 *)(arg0 + 6) = 4;
        *(u16 *)(arg0 + 0x66) += 0x64;
        *(u32 *)(arg0) &= ~8;
        /* fallthrough */
    case 4:
        if (*(u8 *)(arg0 + 0x1E9) < 0xA) {
            sv.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
            sv.vy = 0x100 - ((func_80033604() & 0xFF) * 2);
            sv.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 2) + 0x830), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 3) {
            func_80077adc(0x04020001, arg0 + 0x28);
        }
        if (**(u32 **)(arg0 + 0x214) & 0x10000) {
            func_80077f30(2, 0, arg0);
            func_80052bd0(3, 0);
            func_80052c6c(6, 0xFA, 0);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032b5c(arg0, 0x800);
        if (*(u8 *)(arg0 + 0x1E9) == 0x23) {
            *(u8 *)(arg0 + 6) = 5;
            *(s32 *)(arg0 + 0x1E8) = 0x02550F00;
            func_80052bd0(5, 0);
            func_80052c6c(5, 0x78, 0);
            func_80052d10(0x3C, 0xFA, 0, 5);
        }
        break;
    case 5:
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        break;
    case 6:
        break;
    }
}
