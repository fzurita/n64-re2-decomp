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
    u8 pad0[4];
    u16 f4;
    u16 f6;
    u8 pad8[0xC];
    void *f14;
    u8 f18;
    u8 f19;
    u8 f1A;
} Sub208;

typedef struct {
    u8 pad0[0x50];
    s32 f50;
} Sub234;

typedef struct {
    u32 f0;
    u8 pad4[0x1EE];
    s16 f1F2;
    u8 pad1F4[2];
    s16 f1F6;
    u8 pad1F8[0x10];
    Sub208 *f208;
    u8 pad20C[0x28];
    Sub234 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x57];
    u8 f2B7;
    u16 f2B8;
    u16 f2BA;
} Work;

typedef struct {
    u32 r : 8;
    u32 g : 8;
    u32 b : 8;
    u32 a : 8;
} GlobalC76B0;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80082200(void *, s32, s32);
extern GlobalC76B0 D_800c76b0;

void ovl16_8016257c(Work *arg0) {
    SVECTOR sv;
    Sub208 *s0 = arg0->f208;
    Sub234 *s2 = arg0->f234;
    s32 d;

    func_80082200(&sv, 0, sizeof(SVECTOR));
    switch (arg0->f2B7) {
    case 0:
        d = 9000 - (arg0->f25E - s2->f50);
        if (d < 0) {
            d = 0;
        }
        s0->f4 = (arg0->f2B8 * d) / 9000;
        s0->f6 = (arg0->f2BA * d) / 9000;
        break;
    case 1:
        s0->f14 = (u8 *)s2 + 0x33C;
        arg0->f1F6 = 0;
        arg0->f0 |= 0xA;
        arg0->f2B7++;
    case 2:
        if (arg0->f1F6 < 0x70) {
            arg0->f1F6++;
            if (arg0->f1F6 < 0x10) {
                s0->f18 = (u32)(D_800c76b0.r * (arg0->f1F6 + 1)) >> 4;
                s0->f19 = (u32)(D_800c76b0.g * (arg0->f1F6 + 1)) >> 4;
                s0->f1A = (u32)(D_800c76b0.b * (arg0->f1F6 + 1)) >> 4;
            }
            s0->f4 += 4;
            s0->f6 += 4;
        }
        break;
    }
    if (arg0->f1F2 > 0 && !(func_80033604() & 0x1F)) {
        func_80037780(0x150800, 0, (u8 *)s2 + 0xD70, &sv);
    }
}
