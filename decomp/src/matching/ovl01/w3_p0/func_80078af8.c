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

extern u8 D_80119e5c[];

s32 func_80078af8(s32 arg0) {
    s32 i;

    for (i = 0; D_80119e5c[i] != 0xFF; i++) {
        if (D_80119e5c[i] == arg0) {
            return 1;
        }
    }
    return 0;
}
