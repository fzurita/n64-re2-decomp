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

extern void func_80034280(void *, s32);
extern void func_8004db5c(void *);
extern void func_8004dcb8(void *, s32);
extern void func_8007ba00(void);

typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x2D8];
    void *f19D3C;
} S_800c76b0;

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[3];
    u8 f8;
    u8 pad9[0x5D];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
} Arg_79470;

extern S_800c76b0 D_800c76b0;
extern void (*D_8011a870[])(void *, s32, s32);
extern void (*D_8011a894[])(void *);

void func_80079470(Arg_79470 *arg0) {
    u8 pad[24];
    func_8007ba00();
    if (arg0 == D_800c76b0.f19D3C) {
        if (D_800c76b0.f19A60 & 0x40000000) {
            return;
        }
    } else {
        if (D_800c76b0.f19A60 & 0x20000000) {
            return;
        }
    }
    D_8011a870[arg0->f4](arg0, arg0->f1A4, arg0->f218);
    func_80034280(arg0, arg0->f66);
    D_8011a894[arg0->f8 - 0x40](arg0);
    func_8004db5c(arg0);
    if (arg0->f8 == 0x45 || arg0->f8 == 0x4F) {
        func_8004dcb8(arg0, 0x800);
    } else {
        func_8004dcb8(arg0, 0x1000);
    }
}
