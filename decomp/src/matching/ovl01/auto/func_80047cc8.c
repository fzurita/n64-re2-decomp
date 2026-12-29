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

void func_80047cc8(void *arg0, void *arg1, u16 arg2, u16 arg3) {
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_t0;
    s32 var_v1;
    u16 *var_a2;
    u16 *var_a3;
    u16 temp_v0_2;

    temp_v1 = (*(s32 *)((s8 *)(arg0) + (4)));
    var_t0 = 0;
    temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x14)));
    var_a3 = temp_v0 + (temp_v1 * arg3) + arg2;
    var_a2 = temp_v0 + (temp_v1 * (*(s16 *)((s8 *)(arg1) + (2)))) + (*(s16 *)(arg1));
    if ((*(s16 *)((s8 *)(arg1) + (6))) > 0) {
        do {
            var_v1 = 0;
            if ((*(s16 *)((s8 *)(arg1) + (4))) > 0) {
                do {
                    temp_v0_2 = *var_a2;
                    var_a2 += 1;
                    var_v1 += 2;
                    *var_a3 = temp_v0_2;
                    var_a3 += 1;
                } while (var_v1 < (*(s16 *)((s8 *)(arg1) + (4))));
            }
            var_t0 += 1;
            temp_v1_2 = (*(s32 *)((s8 *)(arg0) + (4))) - (*(s16 *)((s8 *)(arg1) + (4)));
            var_a3 = (u16 *)((unsigned char *)var_a3 + temp_v1_2);
            var_a2 = (u16 *)((unsigned char *)var_a2 + temp_v1_2);
        } while (var_t0 < (*(s16 *)((s8 *)(arg1) + (6))));
    }
}
