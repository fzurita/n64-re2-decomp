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

void ovl27_80163b50(void *arg0) {
    s32 temp_v0;
    s32 var_a1;
    s32 var_a2;
    s32 var_t0;
    s32 var_v1;
    u32 var_t1;
    void *temp_a3;

    for (var_t1 = 0; var_t1 < 3U; var_t1++) {
        temp_a3 = (*(u8 **)((s8 *)(arg0) + (0x234))) + var_t1 * 0x178;
        temp_v0 = (*(s32 *)((s8 *)(temp_a3) + (0x60)));
        var_a2 = temp_v0 & 0xFF;
        if (var_a2 != 0) {
            var_a2 -= 1;
        }
        var_a1 = temp_v0 & 0xFF00;
        if (var_a1 != 0) {
            var_a1 -= 0x100;
        }
        var_v1 = temp_v0 & 0xFF0000;
        if (var_v1 & 0xFF0000) {
            var_v1 += 0xFFFF0000;
        }
        (*(s32 *)((s8 *)(temp_a3) + (0x60))) = (s32) (var_v1 | var_a1 | var_a2);
    }
}
