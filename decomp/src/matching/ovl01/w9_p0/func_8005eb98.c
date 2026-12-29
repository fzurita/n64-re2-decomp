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
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} Arg5eb98;

extern void func_80037780(s32, s16, void *, SVECTOR *);
extern void func_80037c50(s32, s16, void *, SVECTOR *, SVECTOR *);

void func_8005eb98(Arg5eb98 *arg0) {
    SVECTOR sv1;
    SVECTOR sv2;
    u8 *p;

    if (arg0->f1E9 == 2) {
        p = arg0->f234 + 0x1060;
        sv1.vx = 0x82;
        sv1.vy = 0x2DA;
        sv1.vz = 0;
        func_80037780(0x01001000, 0, p, &sv1);
        sv1.vy = 0x118;
        func_80037780(0x01041000, 0, p, &sv1);
        func_80037780(0x01061000, (s16)(arg0->f66 + 0x800), p, &sv1);
        func_80037780(0x030A0C00, 0, p, &sv1);
        sv1.vy = 0x33E;
        func_80037780(0x030C1000, 0, p, &sv1);
        sv1.vy = 0x38E;
        sv2.vz = 0x400;
        sv2.vx = 0;
        sv2.vy = 0;
        func_80037c50(0x01073000, 0, p, &sv1, &sv2);
    }
}
