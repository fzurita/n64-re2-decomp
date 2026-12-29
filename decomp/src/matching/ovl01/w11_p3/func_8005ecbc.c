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
    u8 pad0[0x19A88];
    u8 f19A88;
    u8 pad19A89[0x5D];
    u16 f19AE6;
} S_800c76b0;

typedef struct {
    u8 pad0[0x38];
    u8 f38;
} S_sub;

typedef struct {
    u8 pad0[0x1028];
    S_sub sub;
} S_f234;

typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 pad1EA[0x4A];
    S_f234 *f234;
} S_arg0;

extern void func_80037780(s32, s16, void *, SVECTOR *);
extern void func_8005d700(S_arg0 *);
extern S_800c76b0 D_800c76b0;

void func_8005ecbc(S_arg0 *arg0) {
    SVECTOR sv;
    S_sub *p;

    if ((u8)(arg0->f1E9 % 3) == 1) {
        p = &arg0->f234->sub;
        sv.vx = 70;
        sv.vy = 1000;
        if (D_800c76b0.f19A88 >= 4) {
            sv.vz = -100;
        } else {
            sv.vz = -60;
        }
        func_80037780(0x01011000, 0, &p->f38, &sv);
        func_80037780(0x030C1000, 0, &p->f38, &sv);
        func_8005d700(arg0);
    }
    if ((u8)(arg0->f1E9 % 6) == 1) {
        S_f234 *q = arg0->f234;
        sv.vx = 170;
        sv.vy = 280;
        sv.vz = 80;
        func_80037780(0x02010900, (s16)(D_800c76b0.f19AE6 + 0x4B0), &q->sub.f38, &sv);
    }
}
