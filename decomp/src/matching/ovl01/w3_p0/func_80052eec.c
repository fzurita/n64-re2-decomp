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

u8 *func_80052eec(u8 *arg0) {
    u32 i;

    for (i = 0; i < 0x20U; i++) {
        if (*arg0 == 0) {
            break;
        }
        arg0 += 0xA;
    }
    return arg0;
}
