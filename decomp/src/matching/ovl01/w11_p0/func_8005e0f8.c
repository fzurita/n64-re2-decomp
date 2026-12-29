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
} SVECTOR;

typedef struct {
    u8 pad0[0x28];
    s32 f28[3];
    u8 pad34[0x1B5];
    u8 f1E9;
    u8 pad1EA[0x2A];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
} Arg5e0f8;

typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
} GlobalC76B0;

extern void func_80037780(s32, s16, void *, SVECTOR *);
extern void func_80077adc(u32, void *);
extern GlobalC76B0 D_800c76b0;

void func_8005e0f8(Arg5e0f8 *arg0) {
    SVECTOR sv;
    u8 *p;
    u32 flags;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 0x96;
        sv.vy = 0x514;
        sv.vz = 0;
        p += 0x1060;
        func_80037780(0x01001D00, 0, p, &sv);
        func_80037780(0x01041000, 0, p, &sv);
        func_80037780(0x030C1800, 0, p, &sv);
        sv.vy = 0x708;
        func_80037780(0x030E1000, 0, p, &sv);
        func_80037780(0x01025000, 0, p, &sv);
        sv.vy = 0x8FC;
        func_80037780(0x030E1D00, 0, p, &sv);
    }
    if (arg0->f1E9 == 26) {
        p = arg0->f234;
        sv.vx = 0xB8;
        sv.vy = 0x22E;
        sv.vz = -0x50;
        p += 0x1060;
        func_80037780(0x03080D00, 0, p, &sv);
        func_80037780(0x02020900, (s16)(D_800c76b0.f19AE6 + 0x514), p, &sv);
    }
    if (arg0->f1E9 == 27) {
        u8 *q = arg0->f234;
        sv.vx = 0xB8;
        sv.vy = 0x21A;
        sv.vz = -0x50;
        func_80037780(0x03080D00, 0, q + 0x1060, &sv);
    }
    flags = *arg0->f214;
    if (flags & 0x100000) {
        func_80077adc((flags & 0xF0000) | 0x01000001, arg0->f28);
    }
}
