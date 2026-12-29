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
    s32 f0;
    s32 f4[4];
    s32 f14[4];
    s32 f24;
    s8 f28;
    u8 pad29[0x13];
} S_8011a37c;

extern u8 func_800a21a8(s32);
extern void func_800a2218(s32, u16, s32, s32);
extern S_8011a37c D_8011a37c[];

void func_80078ee4(s16 arg0, s32 arg1, s32 arg2) {
    s32 i;

    if (D_8011a37c[arg0].f28 != 0) {
        i = 0;
        arg2 <<= 4;
        while (i < 4) {
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            if (func_800a21a8(D_8011a37c[arg0].f4[i]) != 0) {
                func_800a2218(0, (u16)arg2, D_8011a37c[arg0].f4[i], 1);
                D_8011a37c[arg0].f28 = 1;
            }
            i++;
        }
    }
}
