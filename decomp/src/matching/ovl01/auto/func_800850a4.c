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

extern s32 func_8008456c();
extern s32 D_8011c924;
void func_800850a4(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v0 = &D_8011c924;
    var_v1 = 0x300;
    do {
        (*(s16 *)((s8 *)(var_v0) + (0x22))) = 0;
        var_v1 -= 1;
        var_v0 += 0xA;
    } while (var_v1 != 0);
    func_8008456c();
}
