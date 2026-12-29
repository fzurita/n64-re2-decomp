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
} Entry3C;

extern void func_800a1f40(s32);
extern u8 func_800a21a8(s32);
extern Entry3C D_8011a37c[];

void func_80078b5c(s16 arg0) {
    s32 i;

    if (D_8011a37c[arg0].f28 != 0) {
        for (i = 0; i < 4; i++) {
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            if (func_800a21a8(D_8011a37c[arg0].f4[i])) {
                func_800a1f40(D_8011a37c[arg0].f4[i]);
            }
            D_8011a37c[arg0].f4[i] = -1;
        }
        D_8011a37c[arg0].f28 = 0;
    }
}
