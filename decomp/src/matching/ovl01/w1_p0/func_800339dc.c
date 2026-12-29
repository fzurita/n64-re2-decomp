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

extern s32 D_800dfc14;
void func_800339dc(s32 **arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    s32 *var_v1;
    s32 var_t0;
    s32 var_v0;

    var_v1 = &D_800dfc14;
    var_t0 = 0x32;
    if ((*(u8 *)((s8 *)(&D_800dfc14) + (0xE))) != 0) {
        do {
            var_t0 -= 1;
            var_v1 += 0x1A;
            if (var_t0 == 0) {
                
                *arg0 = NULL;
                return;
            }
        } while ((*(u8 *)((s8 *)(var_v1) + (0xE))) != 0);
    }
    if (var_t0 == 0) {
        *arg0 = NULL;
        return;
    }
    *arg0 = var_v1;
    (*(s8 *)((s8 *)(var_v1) + (0xE))) = 5;
    (*(s32 *)((s8 *)(var_v1) + (0x14))) = arg4;
    if (arg3 != 0) {
        var_v0 = (*(u8 *)((s8 *)(var_v1) + (0x1B))) | arg3;
    } else {
        var_v0 = 0x80808000;
    }
    (*(s32 *)((s8 *)(var_v1) + (0x18))) = var_v0;
    (*(s16 *)((s8 *)(var_v1) + (2))) = (s16) (arg1 >> 0x10);
    (*(u16 *)(var_v1)) = arg1;
    (*(u16 *)((s8 *)(var_v1) + (4))) = arg2;
    (*(s16 *)((s8 *)(var_v1) + (6))) = (s16) (arg2 >> 0x10);
}
