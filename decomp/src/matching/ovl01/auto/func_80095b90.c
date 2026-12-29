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

extern void func_8004786c();
extern void func_800479bc();
extern s32 func_80047b04();
extern s32 D_800c52dc;
extern s32 D_8012f584;
void func_80095b90(void) {
    s32 var_s1;
    u32 temp_v1;
    u32 var_s0;

    temp_v1 = D_800c52dc + 0x3C004;
    var_s0 = D_800c52dc + 0x3BB64;
    if (var_s0 < temp_v1) {
        var_s0 = temp_v1;
    }
    var_s1 = 0x50;
    do {
        var_s1 -= 1;
        func_80047b04((void *) var_s0, 0);
        func_8004786c((void *) var_s0, 0x80, 0x80, 0x80);
        func_800479bc((void *) var_s0, 8, 9);
        (*(s32 **)((s8 *)(var_s0) + (0xC))) = &D_8012f584;
        var_s0 += 0x14;
    } while (var_s1 != 0);
}
