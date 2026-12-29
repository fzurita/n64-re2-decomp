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
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} Arg5e2d8;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x86];
    u16 f19AE6;
} GlobalC76B0;

extern void func_80037780(s32, s16, void *, SVECTOR *);
extern GlobalC76B0 D_800c76b0;

void func_8005e2d8(Arg5e2d8 *arg0) {
    SVECTOR sv;
    u8 *p;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 0x30C;
        sv.vy = 0x532;
        sv.vz = 0;
        p += 0x1060;
        func_80037780(0x01002900, 0, p, &sv);
        func_80037780(0x01041600, 0, p, &sv);
        func_80037780(0x01054000, 0, p, &sv);
        func_80037780(0x030C1600, 0, p, &sv);
        sv.vx = 0x3BF;
        sv.vy = 0x65E;
        func_80037780(0x030E0E00, 0, p, &sv);
        func_80037780(0x01041800, 0, p, &sv);
        sv.vx = 0x4E5;
        sv.vy = 0x852;
        func_80037780(0x030E1600, 0, p, &sv);
        func_80037780(0x01035900, 0, p, &sv);
        func_80037780(0x01041A00, 0, p, &sv);
        sv.vx = 0x646;
        sv.vy = 0xAAA;
        func_80037780(0x030E2000, 0, p, &sv);
    }
    if (arg0->f1E9 == 5) {
        p = arg0->f234;
        sv.vx = 0xB8;
        sv.vy = 0x22E;
        sv.vz = -0x50;
        p += 0x1060;
        func_80037780(0x03080D00, 0, p, &sv);
        func_80037780(0x02020900, (s16)(D_800c76b0.f19AE6 + 0x514), p, &sv);
    }
    if (arg0->f1E9 == 6) {
        u8 *q = arg0->f234;
        sv.vx = 0xB8;
        sv.vy = 0x21A;
        sv.vz = -0x50;
        func_80037780(0x03080D00, 0, q + 0x1060, &sv);
    }
    D_800c76b0.f19A5C &= ~0x80;
}
