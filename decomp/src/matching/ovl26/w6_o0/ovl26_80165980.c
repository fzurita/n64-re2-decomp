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

extern s32 ovl26_8016561c();
extern s32 ovl26_80165770();
extern s32 ovl26_80166b98();
void ovl26_80165980(void *arg0) {
    s32 temp_s0;
    s32 var_s1;
    s32 var_s3;

    ovl26_8016561c(arg0);
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
    if ((((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x2D9))) != 0)) {
        var_s1 = 0xC;
        var_s3 = 0xE;
    } else {
        var_s1 = 6;
        var_s3 = 9;
    }
    temp_s0 = (var_s1 - 1) & 0xFF;
    ovl26_80166b98(arg0, temp_s0, 0);
    ovl26_80166b98(arg0, temp_s0, 3);
    ovl26_80165770(arg0, var_s1, var_s3);
}
