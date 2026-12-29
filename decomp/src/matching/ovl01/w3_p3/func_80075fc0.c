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

extern void func_80075f54(void);
extern s32 D_80119e78;
extern u8 D_80119e9c[];
extern u32 D_80119ee4[];
extern s32 D_8011a290;
extern u16 D_8011a378;
void func_80075fc0(void) {
    s32 i;

    func_80075f54();
    D_8011a290 = 0;
    D_80119e78 = 0;
    D_80119e9c[1] = 0xFF;
    D_80119e9c[0] = 0xFF;
    i = 3;
    do {
        i--;
        D_80119ee4[i * 2] = 0xFFFFFF;
        (D_80119ee4 + 1)[i * 2] = 0x6E006E;
    } while (i != 0);
    D_8011a378 = 0;
}
