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

extern s32 func_80033604();
extern s32 ovl30_80167374();
extern u8 ovl30_D_80167db0[];
void ovl30_801654b0(void *arg0) {
    s32 temp_s3;
    u32 var_s0;
    u32 var_s1;
    u8 temp_a1;

    temp_a1 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_a1 == 0x10) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2BF))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0x1EU;
            goto block_3;
        }
    } else {
block_3:
        temp_s3 = ((((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) & 0xFF) != 0) * 4;
        if ((temp_a1 == 0xA) || (var_s1 = 3, (temp_a1 == 0x10))) {
            var_s1 = 6;
        }
        var_s0 = 0;
        if (var_s1 != 0) {
            do {
                var_s0 += 1;
                ovl30_80167374(arg0, ovl30_D_80167db0[(temp_s3 + (func_80033604() & 0xFF)) & 7], 2);
            } while (var_s0 < var_s1);
        }
    }
}
