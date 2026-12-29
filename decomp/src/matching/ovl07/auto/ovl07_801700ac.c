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

extern s32 ovl07_D_80171aac;
void ovl07_801700ac(u32 arg0, s8 arg1, u8 arg2) {
    u32 var_a3;
    void *var_v1;

    var_v1 = (void *)((s32)&ovl07_D_80171aac);
    var_a3 = 0;
    do {
        if ((arg0 >> var_a3) & 1) {
            (*(s8 *)(var_v1)) = arg1;
        } else if (arg2) {
            (*(s8 *)(var_v1)) = 0;
        }
        if ((*(u8 *)((s8 *)(var_v1) + (1))) & 0x20) {
            (*(s8 *)(var_v1)) = 0;
        }
        var_a3 += 1;
        var_v1 += 0xC;
    } while (var_a3 < 0x1FU);
}
