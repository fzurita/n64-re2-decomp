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

void func_8005c308(void *arg0) {
    void *var_v1;
    s32 temp_a1;

    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    var_v1 = temp_a1 + 0x1780;
    if ((*(u8 *)((s8 *)(arg0) + (8))) & 1) {
        var_v1 = temp_a1 + 0x1D60;
    }
    (*(s8 *)((s8 *)(var_v1) + (0x112))) = 1;
}
