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

extern s32 ovl07_80171484();
extern s32 ovl07_D_80171d50;
void ovl07_801714e0(s32 arg0) {
    u32 var_s1;
    void *var_s0;

    var_s1 = 0;
    var_s0 = (void *)((s32)&ovl07_D_80171d50);
    do {
        var_s1 += 1;
        if (arg0 == (*(s32 *)(var_s0))) {
            ovl07_80171484((*(s32 *)((s8 *)(var_s0) + (4))));
        }
        var_s0 += 8;
    } while (var_s1 < 3U);
}
