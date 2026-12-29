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

void ovl07_80171320(s16 **arg0, u8 **arg1) {
    s16 *var_t0;
    u32 var_t1;
    u8 *var_a3;
    u8 temp_a0;
    u8 temp_v0;
    u8 temp_v1;
    void *var_a2;

    var_t1 = 0;
    var_a3 = *arg1;
    var_t0 = *arg0;
    var_a2 = var_a3 + 1;
    do {
        u32 b = (*(u8 *)((s8 *)(var_a2) + (1))) >> 3;
        u32 g = (*(u8 *)(var_a2)) >> 3;
        u32 r = (*var_a3) >> 3;
        var_a2 += 3;
        var_a3 += 3;
        var_t1 += 1;
        *var_t0 = ((b << 1) + (g << 6) + (r << 0xB)) | 1;
        var_t0 += 1;
    } while (var_t1 < 0x140U);
    *arg0 = var_t0;
    *arg1 = var_a3;
}
