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
} Arg5dd40;

typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
} GlobalC76B0;

extern void func_80037780(s32, s16, void *, SVECTOR *);
extern GlobalC76B0 D_800c76b0;

void func_8005dd40(Arg5dd40 *arg0) {
    SVECTOR sv;
    u8 *p;
    u8 t;

    t = arg0->f1E9;
    if (t == 1 || t == 4 || t == 7) {
        p = arg0->f234;
        sv.vx = 0x78;
        sv.vy = 0x258;
        sv.vz = -0x8A;
        p += 0x1060;
        func_80037780(0x030A0D00, 0, p, &sv);
        func_80037780(0x01000D00, 0, p, &sv);
    }
    t = arg0->f1E9;
    if (t == 3 || t == 6 || t == 10) {
        p = arg0->f234;
        sv.vx = 0xA0;
        sv.vy = 0xC8;
        sv.vz = 0x3C;
        p += 0x1060;
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x02000700, (s16)(D_800c76b0.f19AE6 + 0x514), p, &sv);
    }
}
