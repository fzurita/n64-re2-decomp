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
    u8 pad0[0xF];
    u8 fF;
    u8 f10;
} S_arg0;

typedef struct {
    u32 f0;
    u8 pad4[0x2B4];
    u16 f2B8;
} S_pl;

typedef struct {
    u8 pad0[0x184A8];
    S_arg0 *f184A8;
    u8 pad184AC[0x15B0];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x29C];
    s32 f19D00;
    u8 pad19D04[0x38];
    S_pl *f19D3C;
    u8 pad19D40[0x722D];
    s8 f20F6D;
    u8 pad20F6E[0x306];
    void *f21274;
    u8 pad21278[0x598];
    u32 f21810;
} S_800c76b0;

typedef struct {
    u8 pad0[0xD00F];
    u8 fD00F;
} S_800fe288;

extern void func_8004ac04(s32, s32, s32, s32);
extern void func_80073cf8(void);
extern void func_80077adc(s32, s32);
extern void func_80083758(void *, s32);
extern s32 func_800837ac(void *, s32);
extern s32 func_8008c51c(s32);
extern S_800c76b0 D_800c76b0;
extern S_800fe288 D_800fe288;
extern u8 D_80131780;

s32 func_80073af4(void *arg0) {
    S_800c76b0 *g = &D_800c76b0;
    S_arg0 *p;
    s32 key;
    s32 slot;

    p = (S_arg0 *)arg0;
    if (g->f19D00 != 0) {
        return 0;
    }
    if ((g->f19A5C & 0x90000000) == 0x90000000 && (g->f19D3C->f0 & 1) && (g->f19D3C->f2B8 & 0x2000)) {
        func_8004ac04(0, 0x100, 8, 0xFF000000);
        return 0;
    }
    if ((p->fF & 0x80) && func_800837ac(&g->f21810, p->fF & 0x3F) == 0) {
        key = p->f10;
        if (key == 0xFE) {
            func_8004ac04(0, 0x100, 0xA, 0xFF000000);
            func_80077adc(0x02260000, 0);
            goto set_flag;
        }
        if (key == 0xFF) {
            func_80077adc(0x02160000, 0);
            func_8004ac04(0, 0x100, 0xB, 0xFF000000);
            return 0;
        }
        slot = func_8008c51c(key);
        if (slot >= 0) {
            D_800fe288.fD00F = key;
            func_8004ac04(0, 0x100, 5, 0xFF000000);
            func_80077adc(0x02250000, 0);
            g->f21274 = &func_80073cf8;
            g->f20F6D = slot + 1;
        set_flag:
            func_80083758(&g->f21810, p->fF & 0x3F);
            return 0;
        }
        func_80077adc(0x02160000, 0);
        func_8004ac04(0, 0x100, key - 0x4C, 0xFF000000);
        return 0;
    }
    D_80131780 = 1;
    D_800c76b0.f184A8 = (S_arg0 *)arg0;
    D_800c76b0.f19A60 |= 0xFF000000;
    return 0;
}
