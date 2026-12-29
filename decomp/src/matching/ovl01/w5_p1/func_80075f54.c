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
    s16 f00;
    s16 f02;
    s32 f04[4];
    s32 f14[4];
    u8 f24[4];
    u8 f28;
    u8 pad[0x13];
} S75f54;

extern S75f54 D_8011a37c[15];

void func_80075f54(void) {
    u32 i;
    u32 j;

    for (i = 0; i < 15; i++) {
        D_8011a37c[i].f28 = 0;
        D_8011a37c[i].f02 = 0;
        D_8011a37c[i].f00 = 0;
        for (j = 0; j < 4; j++) {
            D_8011a37c[i].f04[j] = -1;
            D_8011a37c[i].f14[j] = 0;
            D_8011a37c[i].f24[j] = 0;
        }
    }
}
