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
    u8 a;
    u8 b;
} Pair2;

typedef struct {
    s32 f0;
    s32 f1;
    s32 f2;
    s32 f3;
    s32 f4;
    s32 f5;
    s32 f6;
    s32 f7;
    s32 f8;
} Entry36;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} S_80119ecc;

extern s32 D_800c52dc;
extern u8 D_80119e70;
extern u8 D_80119e71;
extern s32 D_80119e7c;
extern s32 D_80119e80;
extern s32 D_80119e84;
extern s32 D_80119e88;
extern s8 D_80119ea8[8];
extern S_80119ecc D_80119ecc;
extern Pair2 D_80119efc[24];
extern u8 D_80119f2c[];
extern s32 D_8011a2b0[24];

void func_80075dbc(void) {
    s32 i;

    D_80119e70 = 0;
    D_80119e71 = 0;
    D_80119e7c = 0x7F007F;
    D_80119e80 = 0x400040;
    D_80119e84 = 0x400040;
    D_80119e88 = 0x7F007F;
    D_80119ea8[7] = -1;
    D_80119ea8[6] = -1;
    D_80119ea8[5] = -1;
    D_80119ea8[4] = -1;
    D_80119ea8[3] = -1;
    D_80119ea8[2] = -1;
    D_80119ea8[1] = -1;
    D_80119ea8[0] = -1;
    for (i = 24; i != 0; ) {
        i--;
        D_80119efc[i].a = 0;
        D_80119efc[i].b = 0;
        D_8011a2b0[i] = 0;
        *(s32 *)(D_80119f2c + i * 36 + 0) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 4) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 8) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 12) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 16) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 20) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 24) = 0;
        *(s32 *)(D_80119f2c + i * 36 + 28) = 0;
    }
    D_80119ecc.f14 = 0;
    D_80119ecc.fC = 0;
    D_80119ecc.f8 = 0;
    D_80119ecc.f0 = D_800c52dc + 0x3000;
    D_80119ecc.f4 = D_800c52dc + 0x3100;
}
