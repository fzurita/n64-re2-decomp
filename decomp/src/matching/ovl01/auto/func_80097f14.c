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
extern void func_800478ac();
extern void func_800479bc();
extern s32 func_80047b04();
extern s32 D_800c52dc;
extern s32 D_8012f530;
void func_80097f14(void) {
    s32 var_s0;
    s32 var_s2;
    void *var_s1;

    var_s0 = D_800c52dc + 0x3BD48;
    var_s2 = 0x23;
    var_s1 = var_s0 + 0xA;
    do {
        var_s2 -= 1;
        func_80047b04(var_s0, 0);
        func_8004786c(var_s0, 0x80, 0x80, 0x80);
        func_800478ac(var_s0, 0x50, 0x96);
        func_800479bc(var_s0, 0x30, 0x30);
        (*(s32 **)((s8 *)(var_s1) + (2))) = &D_8012f530;
        (*(s16 *)(var_s1)) = 0x200;
        var_s1 += 0x14;
        var_s0 += 0x14;
    } while (var_s2 != 0);
}
