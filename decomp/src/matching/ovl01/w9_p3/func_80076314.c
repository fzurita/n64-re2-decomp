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
    u8 pad0[6];
    u8 f6;
    u8 pad7;
    s32 f8;
} S_1827c;

typedef struct {
    u8 pad0[0x1827C];
    S_1827c *f_1827c;
    u8 pad1[0x17BC];
    u32 f_19a3c;
    u8 pad2[0x7BB8];
    s16 f_215f8;
    s16 f_215fa;
} S_800c76b0;

extern void func_8004cd88(s32);
extern s8 func_800752dc(s32, s32, s32);
extern void func_80075608(s32, s32);
extern void func_80075ef8(void);
extern void func_800762b0(void);
extern S_800c76b0 D_800c76b0;
extern s32 *D_80119754[];
extern s32 *D_80119770;
extern u16 *D_80119774[];
extern u16 *D_80119790;
extern s8 D_80119ea8[];
extern s32 D_80119ecc[];
extern u8 D_8011a28e;
extern s32 D_8011a29c[1];

void func_80076314(void) {
    func_800762b0();
    D_80119ecc[2] = D_80119ecc[5] = D_800c76b0.f_1827c->f8;
    func_80075ef8();
    func_8004cd88(1);
    if (D_80119ea8[2] >= 0) {
        func_80075608(6, 1);
        D_80119ea8[2] = -1;
    }
    if (D_80119ea8[3] >= 0) {
        func_80075608(7, 1);
        D_80119ea8[3] = -1;
    }
    if (D_800c76b0.f_19a3c & 0x200000) {
        D_8011a29c[0] = *D_80119770;
        D_80119ea8[2] = func_800752dc(*D_80119790, 6, 1);
    } else {
        D_8011a29c[0] = D_80119754[D_800c76b0.f_215f8][D_800c76b0.f_215fa];
        D_80119ea8[2] = func_800752dc(D_80119774[D_800c76b0.f_215f8][D_800c76b0.f_215fa], 6, 1);
    }
    D_8011a28e = D_800c76b0.f_1827c->f6 << 2;
}
