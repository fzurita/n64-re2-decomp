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

s32 ovl30_80165e14(void *arg0, s16 arg1) {
    s16 temp_a3;
    s32 var_a2;
    s16 var_t0;
    s32 var_v0;
    u16 temp_t1;
    s32 cur;
    s32 step;

    temp_t1 = (*(u16 *)((s8 *)(arg0) + (0x66)));
    temp_a3 = (*(u16 *)((s8 *)(arg0) + (0x2B6))) - (temp_t1 & 0xFFF);
    var_t0 = temp_a3;
    var_a2 = temp_a3;
    if (temp_a3 < 0) {
        var_a2 = -temp_a3;
    }
    step = arg1;
    if (var_a2 >= step) {
        var_v0 = temp_a3;
        if (var_v0 < 0) {
            var_v0 = -var_v0;
        }
        if (var_v0 >= 0x800) {
            var_t0 = -temp_a3;
        }
        cur = (s16)temp_t1;
        if (var_t0 > 0) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = cur + step;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = cur - step;
        }
        return 0;
    }
    return 1;
}
