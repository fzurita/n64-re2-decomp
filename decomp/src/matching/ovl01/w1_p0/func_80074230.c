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
    u8 pad0[0x20F5F];
    u8 f20F5F;
    u8 pad1[0xE];
    s8 f20F6E;
    u8 pad2[0x21278 - 0x20F6F];
    void *f21278;
} Unk74230;
typedef struct {
    u8 pad[0xD];
    u8 fD;
    u8 fE;
    u8 fF;
} Sub74230;
extern s32 func_80074274();
extern Unk74230 D_800c76b0;
extern Sub74230 *D_801152cc;
extern u8 D_8012bfac;
s32 func_80074230(void) {
    D_800c76b0.f20F5F = D_801152cc->fD;
    D_8012bfac = D_801152cc->fF;
    D_800c76b0.f21278 = &func_80074274;
    D_800c76b0.f20F6E = 0;
    return 0;
}
