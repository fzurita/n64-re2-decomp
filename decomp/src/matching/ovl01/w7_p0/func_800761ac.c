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

extern void func_80004cfc(u16, void *, s32, void *);
extern s8 func_800752dc(u16, s32, s32);
extern void func_80075608(s32, s32);
extern u8 D_800b9a38[];
extern u8 *D_800c52dc;
extern u16 D_80115df0[];
extern s32 D_80115e18[];
extern u16 D_80115e64[];
extern s8 D_80119ea8[];
extern s32 D_8011a294[];
void func_800761ac(u8 arg0) {
    u8 *buf = D_800c52dc + 0x3100;
    if (D_80119ea8[1] >= 0) {
        func_80075608(5, 1);
        D_80119ea8[1] = -1;
    }
    do {
        func_80004cfc(D_80115e64[arg0], buf, 1, D_800b9a38);
        D_80119ea8[1] = func_800752dc(D_80115df0[arg0], 5, 1);
        D_8011a294[1] = D_80115e18[arg0];
    } while (D_80119ea8[1] == -1);
}
