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
        u8 pad1A60[0x1D40 - 0x1A60];
        u8 *f1D40;
    } s18000;
} GameState;

extern void func_80032b5c(void *, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, void *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern s32 func_80089d54(void *, s32, s32, s32);

extern GameState D_800c76b0;

void ovl31_80169fb8(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    u8 *p;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x700;
        *(u8 *)(arg0 + 6) = 1;
        D_800c76b0.s18000.f1A5C |= 0x40;
        *(s8 *)(arg0 + 0x25C) = 1;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        if (*(u8 *)(arg0 + 5) == 0) {
            u8 *p3;
            p = *(u8 **)(arg0 + 0x234) + 0xBC0;
            sv.vx = *(s16 *)(p + 0x1E);
            sv.vy = *(s16 *)(p + 0x22);
            sv.vz = *(s16 *)(p + 0x26);
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
            func_80037780(0x21F40, *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
            func_80037780(0x21F40, (s16)(*(s16 *)(arg0 + 0x66) + 0x800), p + 0x38, &sv);
            *(s32 *)(p + 0x130) = 0x40;
            *(s32 *)(p + 0x134) = 0x30;
            *(u32 *)(p) |= 0x80;
            p3 = *(u8 **)(D_800c76b0.s18000.f1D40 + 0x234) + (0x12 - *(u8 *)(arg0 + 5) * 5) * 0x178;
            p = *(u8 **)(arg0 + 0x234) + 0xBC0;
            *(u32 *)(p) |= 0x4000;
            *(void **)(p + 0x64) = p3 + 0x38;
            *(void **)(p + 0x12C) = p3;
            *(s32 *)(p + 0x1C) = 0;
            *(s32 *)(p + 0x20) = 0x258;
            *(s32 *)(p + 0x24) = 0x12C - *(u8 *)(arg0 + 5) * 0x258;
        } else {
            u8 *base = *(u8 **)(arg0 + 0x234);
            u8 *p0 = base + 0x1B0;
            sv.vx = 0;
            sv.vy = -0x12C;
            sv.vz = 0;
            p = base + 0x178;
            func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), p0, &sv);
            func_80037780(0x21F40, *(s16 *)(arg0 + 0x66), p0, NULL);
            func_80037780(0x21F40, (s16)(*(s16 *)(arg0 + 0x66) + 0x800), p0, NULL);
            *(u32 *)(base + 0x178) |= 0x80;
            *(s32 *)(p + 0x130) = 0x40;
            *(s32 *)(p + 0x134) = 0x30;
            func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), *(u8 **)(arg0 + 0x234) + 0xBF8, NULL);
            func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), *(u8 **)(arg0 + 0x234) + 0xD70, NULL);
            func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), *(u8 **)(arg0 + 0x234) + 0x11D8, NULL);
        }
        func_80052bd0(2, 0);
        func_80052bd0(6, 0xA);
        func_80052bd0(0xA, 0x17);
        func_80052bd0(6, 0x28);
        func_80052c6c(0x1E, 0xFA, 0);
        func_80052d10(0x78, 0xFA, 0, 0x1E);
        func_80052bd0(3, 0x48);
        func_80052c6c(8, 0xFA, 0x48);
        /* fallthrough */
    case 1:
        if (*(u8 *)(arg0 + 5) == 0) {
            if (*(u8 *)(arg0 + 0x1E9) < 0x3C && (*(u8 *)(arg0 + 0x1E9) & 1)) {
                u8 *base = *(u8 **)(arg0 + 0x234);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x7D0), 0, base + 0xBF8, NULL);
                sv.vx = 0;
                sv.vy = -0x258;
                sv.vz = 0;
                p = *(u8 **)(arg0 + 0x234);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x7D0), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
            }
        } else {
            if (*(u8 *)(arg0 + 0x1E9) < 0x3C && (*(u8 *)(arg0 + 0x1E9) & 1)) {
                u8 *base = *(u8 **)(arg0 + 0x234);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0xFA0), *(s16 *)(arg0 + 0x66), base + 0x1B0, NULL);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *(u8 *)(arg0 + 6) = 2;
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        break;
    }
}
