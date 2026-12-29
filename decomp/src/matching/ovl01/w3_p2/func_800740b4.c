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
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad1[0x750A];
    u8 f20F6E;
    u8 pad2[0x309];
    void *f21278;
    u8 pad3[0x20F];
    u8 f2148B;
} S_800c76b0;

typedef struct {
    u8 pad[0xD];
    u8 fD;
} S_801152cc;

extern s32 func_80074110(void);
extern S_800c76b0 D_800c76b0;
extern S_801152cc *D_801152cc;
extern u32 D_801317c4;

s32 func_800740b4(void) {
    D_800c76b0.f21278 = &func_80074110;
    D_800c76b0.f20F6E = 0;
    D_800c76b0.f2148B = D_801152cc->fD;
    D_801317c4 = D_800c76b0.f19A60;
    D_800c76b0.f19A60 |= 0xFF000000;
    return 0;
}
