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

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern u32 D_8012bd80;
extern u32 D_8012bd84;

s32 func_8008af80(s32 arg0) {
    s32 mask;
    s32 ret;

    mask = os_disable_interrupts();
    D_8012bd84 -= arg0;
    switch (D_8012bd80) {
    case 1:
        D_8012bd84 &= ~3U;
        break;
    case 2:
        D_8012bd84 &= ~7U;
        break;
    case 3:
        D_8012bd84 &= ~14U;
        break;
    }
    ret = D_8012bd84;
    os_enable_interrupts(mask);
    return ret;
}
