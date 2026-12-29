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
} Arg5df98;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x86];
    u16 f19AE6;
} GlobalC76B0;

extern void func_80037780(s32, s16, void *, SVECTOR *);
extern GlobalC76B0 D_800c76b0;

void func_8005df98(Arg5df98 *arg0) {
    SVECTOR sv;
    u8 *p;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 0x82;
        sv.vy = 0x384;
        sv.vz = -0xA;
        p += 0x1060;
        func_80037780(0x030A1800, 0, p, &sv);
        func_80037780(0x01002000, 0, p, &sv);
        sv.vy = 0x44C;
        func_80037780(0x01023000, 0, p, &sv);
    }
    if (arg0->f1E9 == 4) {
        p = arg0->f234;
        sv.vx = 0x14A;
        sv.vy = 0x32;
        sv.vz = 0;
        p += 0x1060;
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x02000900, (s16)(D_800c76b0.f19AE6 + 0x694), p, &sv);
    }
    D_800c76b0.f19A5C &= ~0x80;
}
