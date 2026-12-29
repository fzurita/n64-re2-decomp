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

extern s32 func_80028dc0();
void func_80028e84(void *arg0, s32 arg1) {
    s32 temp_v1;
    s32 var_s0;
    void *temp_s1;

    var_s0 = arg1;
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x14)));
    if (var_s0 > 0) {
        do {
            temp_v1 = (*(s32 *)((s8 *)(temp_s1) + (4)));
            if (temp_v1 >= var_s0) {
                break;
            }
            var_s0 -= temp_v1;
            func_80028dc0(arg0);
        } while (1);
        (*(s32 *)(temp_s1)) = (s32) ((*(s32 *)(temp_s1)) + var_s0);
        (*(s32 *)((s8 *)(temp_s1) + (4))) = (s32) ((*(s32 *)((s8 *)(temp_s1) + (4))) - var_s0);
    }
}
