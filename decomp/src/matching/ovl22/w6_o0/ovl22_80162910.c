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

extern s32 func_80037780();
extern s32 ovl22_D_801666b0;
void ovl22_80162910(void *arg0) {
    s32 temp_a0;
    s32 *temp_a3;
    s32 *var_s1;
    s32 temp_s4;
    s32 temp_v0;
    u32 var_s2;
    s32 mask;
    void *var_s0;

    var_s1 = &ovl22_D_801666b0;
    var_s2 = 0;
    mask = 0x05040000;
    var_s0 = (s32 *)((unsigned char *)&ovl22_D_801666b0 + 6);
    temp_s4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    do {
        temp_v0 = (*(s32 *)((s8 *)(var_s0) + (2)));
        temp_a0 = (*(s16 *)(var_s0));
        var_s0 += 0xC;
        temp_a3 = var_s1;
        var_s1 += 3;
        var_s2 += 1;
        func_80037780(temp_a0 | mask, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s4 + (temp_v0 * 0x178) + 0x38, temp_a3);
    } while (var_s2 < 7U);
}
