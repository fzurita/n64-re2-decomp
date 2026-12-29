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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
} S_18288;

typedef struct {
    u8 pad0[0x18288];
    S_18288 *f18288;
    u8 pad1828C[0x181E];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
    u8 pad19AB4[0x32];
    s16 f19AE6;
} S_800c76b0;

extern u32 func_80040bb4(s32);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern S_800c76b0 D_800c76b0;

u32 func_800805fc(s16 arg0, s32 arg1, s32 arg2, SVECTOR *arg3) {
    MATRIX mtx;
    SVECTOR rot;
    SVECTOR in;
    SVECTOR out1;
    SVECTOR out2;
    s16 dx, dz;
    u32 d1, d2;

    rot.vz = 0;
    rot.vx = 0;
    rot.vy = D_800c76b0.f19AE6 + arg1;
    func_80040e58(&rot, &mtx);
    in.vx = arg0;
    in.vz = 0;
    in.vy = 0;
    func_8004276c(&mtx, &in, &out1);
    dx = D_800c76b0.f18288->f2A - (D_800c76b0.f19AAA + out1.vx);
    dz = D_800c76b0.f18288->f32 - (D_800c76b0.f19AB2 + out1.vz);
    d1 = func_80040bb4(dx * dx + dz * dz);

    rot.vy = D_800c76b0.f19AE6 + arg2;
    func_80040e58(&rot, &mtx);
    func_8004276c(&mtx, &in, &out2);
    dx = D_800c76b0.f18288->f2A - (D_800c76b0.f19AAA + out2.vx);
    dz = D_800c76b0.f18288->f32 - (D_800c76b0.f19AB2 + out2.vz);
    d2 = func_80040bb4(dx * dx + dz * dz);

    arg3->vx = D_800c76b0.f19AAA + out1.vx;
    arg3->vz = D_800c76b0.f19AB2 + out1.vz;
    if (d2 < d1) {
        arg3->vx = D_800c76b0.f19AAA + out2.vx;
        d1 = d2;
        arg3->vz = D_800c76b0.f19AB2 + out2.vz;
    }
    return d1;
}
