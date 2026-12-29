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

extern s32 ovl27_80163bb8();
void ovl27_80163410(void *arg0) {
    u32 var_s0;
    u8 *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2CC))) = 1;
        for (var_s0 = 0; var_s0 < 3U; var_s0++) {
            p = (*(u8 **)((s8 *)(arg0) + (0x234))) + var_s0 * 0x178;
            (*(s32 *)(p + 0x60)) = 0x104010;
            ovl27_80163bb8(arg0, var_s0 & 0xFF, 0);
        }
    }
}
