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
    u8 f00;
    u8 f01;
    s16 f02;
    s16 f04;
    u8 pad06[0xC];
    s16 f12;
    u8 pad14[0x10];
} S75ef8;

extern S75ef8 D_80119f2c[24];

void func_80075ef8(void) {
    s32 i;

    for (i = 24; i != 0; ) {
        i--;
    }
    for (i = 24; i != 0; ) {
        i--;
        if (D_80119f2c[i].f04 != 4 || D_80119f2c[i].f01 != 3) {
            D_80119f2c[i].f00 = 0;
            D_80119f2c[i].f12 = 0;
        }
    }
}
