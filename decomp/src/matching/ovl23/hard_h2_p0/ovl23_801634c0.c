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
    u8 pad0[0x18304];
    void *f18304;
    u8 pad18308[0x1734];
    u32 f19A3C;
} S_800c76b0;

typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0x20];
    u8 f28[0x104];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0xAC];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x55];
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[2];
    s16 f270;
    s16 f272;
    s16 f274;
    s16 f276;
    u8 pad278[0xC];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x2C];
    s16 f2B8;
    s8 f2BA;
    u8 pad2BB[1];
    s32 f2BC;
    s32 f2C0;
    s8 f2C4;
    s8 f2C5;
    s8 f2C6;
    u8 pad2C7[9];
    s16 f2D0;
    s8 f2D2;
} Work;

extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl23_80162edc(void *);
extern void ovl23_80165758(void);
extern S_800c76b0 D_800c76b0;
extern u16 ovl23_D_8016612c;
extern u16 ovl23_D_8016612e;

void ovl23_801634c0(Work *arg0, s32 arg1, s32 arg2) {
    D_800c76b0.f18304 = (void *)ovl23_80165758;
    arg0->f4 = 0x01080000;
    arg0->f1E8 = 0;
    func_80089d54(arg0, arg1, arg2, 0x1000);
    arg0->f25D = 5;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f0 |= 0x1C000000;
    if (D_800c76b0.f19A3C & 0x20) {
        arg0->f1F2 = ovl23_D_8016612c + 20000;
    } else {
        arg0->f1F2 = ovl23_D_8016612e + 20000;
    }
    arg0->f2B8 = 2;
    arg0->f284 = 1;
    arg0->f2BA = 0;
    arg0->f134 = -1800;
    arg0->f2C4 = 0;
    arg0->f2C5 = 0;
    arg0->f2BC = 0;
    arg0->f2C0 = 0;
    arg0->f2C6 = 0;
    arg0->f2D0 = 0;
    arg0->f2D2 = 0;
    arg0->f270 = 0;
    arg0->f272 = 0;
    arg0->f274 = 0;
    arg0->f276 = 0;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f12C = 1000;
    arg0->f13A = 1800;
    arg0->f136 = 1000;
    arg0->f12E = 1000;
    arg0->f138 = 1000;
    arg0->f28A = 800;
    ovl23_80162edc(arg0);
    func_800339dc(arg0->f208, 0, 0x02EE0226, 0, arg0->f28);
}
