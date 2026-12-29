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
    u32 f00;
    u8 pad04[0x12C];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x178 - 0x13C];
} Part178;

typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    u8 f28[0x104];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Part178 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[8];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[0x16];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    union {
        s32 w[12];
        struct {
            u8 pad00[0xE];
            s16 f0E;
        } s;
    } f2B4;
} Work;

typedef struct {
    u8 pad00[0x18324];
    void *f18324;
    u8 pad18328[0xFC];
    void *f18424;
    u8 pad18428[0x19A3C - 0x18428];
    u32 f19A3C;
} GState;

extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl30_801669f4(void);
extern void ovl30_80166c5c(void);
extern void ovl30_80167bd8(Work *, s32, s32, s32);
extern GState D_800c76b0;
extern s32 D_800e1130;
extern s8 ovl30_D_80167d60;
extern s8 ovl30_D_80167d61;
extern s16 ovl30_D_80167d62;
extern s16 ovl30_D_80167d64;
extern u16 ovl30_D_80167d66;
extern u16 ovl30_D_80167d68;
extern s8 ovl30_D_80167d6a;
extern s8 ovl30_D_80167d6b;

void ovl30_80161ec8(Work *arg0, s32 arg1, s32 arg2) {
    u32 i;
    Part178 *p;
    void *ex = &arg0->f2B4;

    arg0->f04.w = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    for (i = 0; i < 12; i++) {
        arg0->f2B4.w[i] = 0;
    }
    arg0->f1E0 = 0;
    arg0->f1E2 = 0;
    arg0->f1E4 = 0;
    arg0->f1F2 = (D_800c76b0.f19A3C & 0x20) ? 0x2EE : 0x384;
    *(s16 *)((u8 *)ex + 0xE) = 0x28;
    arg0->f00 |= 0x1C000000;
    func_800339dc(arg0->f208, 0, 0x06400640, 0, arg0->f28);
    arg0->f250 = &D_800e1130;
    arg0->f25D = 3;
    arg0->f25C = 0;
    p = &arg0->f234[3];
    p->f134 = 0x40;
    p->f136 = 0x10;
    p->f138 = 0x100;
    p->f130 = 0;
    p->f132 = 0;
    p->f13A = 0x20;
    p = arg0->f234;
    for (i = 0; i < 0x1D; i++, p++) {
        p->f00 |= 0x8000;
    }
    arg0->f284 = 1;
    arg0->f134 = -0x7D0;
    arg0->f136 = 0x44C;
    arg0->f138 = 0x44C;
    arg0->f13A = 0x7D0;
    arg0->f12C = 0x4B0;
    arg0->f12E = 0x4B0;
    arg0->f28A = 0x384;
    ovl30_D_80167d60 = 0;
    ovl30_D_80167d61 = 0;
    ovl30_D_80167d62 = 0;
    ovl30_D_80167d64 = 0;
    ovl30_D_80167d66 = 0;
    ovl30_D_80167d68 = 0;
    ovl30_D_80167d6a = 0;
    arg0->f130 = 0;
    arg0->f132 = 0;
    ovl30_D_80167d6b = 0;
    arg0->f1E8 = 0;
    func_80089d54(arg0, arg1, arg2, 0x100);
    D_800c76b0.f18324 = ovl30_801669f4;
    D_800c76b0.f18424 = ovl30_80166c5c;
    switch (arg0->f1AA) {
    case 1:
        arg0->f04.b.b1 = 1;
        break;
    case 0x6002:
        arg0->f04.w = 0x04000000;
        break;
    }
    ovl30_80167bd8(arg0, 0xB, 0, 0);
}
