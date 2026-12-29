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

extern s32 func_80033604();
extern u32 ovl21_D_80163b00;
u32 ovl21_8016358c(void) {
    u32 i;
    u32 r;
    u32 mask;

    for (i = 0; i < 0x20U; i++) {
        r = (u32)(func_80033604() & 0xFF) >> 3;
        mask = 1U << r;
        if (!(ovl21_D_80163b00 & mask)) {
            ovl21_D_80163b00 |= mask;
            return r;
        }
    }
    mask = 1;
    for (r = 0; r < 0x20U; r++) {
        if (!(ovl21_D_80163b00 & mask)) {
            ovl21_D_80163b00 |= r;
            return r;
        }
        mask <<= 1;
    }
}
