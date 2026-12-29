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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
} S_800c76b0;

typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    u8 *f234;
} WorkObj;

extern void func_80037780(s32, s32, void *, SVECTOR *);
extern S_800c76b0 D_800c76b0;

void func_8005de80(WorkObj *arg0) {
    SVECTOR sv;
    u8 *p;

    if (arg0->f1E9 == 1) {
        p = arg0->f234;
        sv.vx = 110;
        sv.vy = 670;
        sv.vz = -10;
        p += 0x1060;
        func_80037780(0x030A1400, 0, p, &sv);
        func_80037780(0x01001D00, 0, p, &sv);
    }
    if (arg0->f1E9 == 4) {
        p = arg0->f234;
        sv.vx = 330;
        sv.vy = 50;
        sv.vz = 0;
        p += 0x1060;
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x03080900, 0, p, &sv);
        func_80037780(0x02000900, (s16)(D_800c76b0.f19AE6 + 1684), p, &sv);
    }
}
