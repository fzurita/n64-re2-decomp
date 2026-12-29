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
    u8 pad0[4];
    u8 f4;
    u8 pad5[0x23];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    s16 f34;
    u8 pad36[2];
    s16 f38;
    u8 pad3A[0x16A];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x4C];
    void (*f2BC)(void *);
    u16 f2C0;
    s16 f2C2;
    u8 pad2C4[2];
    u8 f2C6;
    u8 f2C7;
    u8 f2C8;
    u8 f2C9;
} Work;

typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
} GlobalC76B0;

extern void func_80033648(void *);
extern s32 func_80040bb4(s32);
extern void func_8004db5c(void *);
extern void func_8004dcb8(void *, s32);
extern void func_800653d0(void *, void *, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1158;
extern void (*ovl22_D_8016682c[])(void *, s32, s32);

void ovl22_80162c1c(Work *arg0) {
    s32 dx;
    s32 dz;

    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        ovl22_D_8016682c[arg0->f4](arg0, arg0->f1A4, arg0->f218);
        if (arg0->f2C6 != 0) {
            arg0->f2C6--;
        }
        if (arg0->f2C7 != 0) {
            arg0->f2C7--;
        }
        if (arg0->f2C8 != 0) {
            arg0->f2C8--;
        }
        if (arg0->f2C9 != 0) {
            arg0->f2C9--;
        }
        if (arg0->f2BC != NULL) {
            arg0->f2BC(arg0);
        }
        if (!(arg0->f2C0 & 0x80)) {
            func_80033648(arg0);
        }
        func_8004db5c(arg0);
        func_8004dcb8(arg0, 0x400);
        dx = arg0->f28 - arg0->f34;
        dz = arg0->f30 - arg0->f38;
        arg0->f2C2 = func_80040bb4(dx * dx + dz * dz);
    }
}
