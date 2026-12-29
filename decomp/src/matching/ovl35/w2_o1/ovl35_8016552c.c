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
extern s32 ovl35_801651c0();
extern s32 ovl35_801663a4();
void ovl35_8016552c(void *arg0, s32 arg1, s32 arg2) {
    s32 var_v1;
    u32 var_s0;
    s32 col;

    if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) & 1) {
        var_s0 = 0;
        do {
            var_s0 += 1;
            ovl35_801663a4(arg0, 4, func_80033604() & 7);
            ovl35_801663a4(arg0, 3, func_80033604() & 7);
        } while (var_s0 < 4U);
    }
    var_s0 = 0;
    do {
        ovl35_801663a4(arg0, 4, var_s0 + 0xC);
        var_s0 += 1;
    } while (var_s0 < 4U);
    var_s0 = 0;
    col = 0x3F3F3F;
    var_v1 = 0;
    do {
        var_s0 += 1;
        (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + var_v1)) + (0x60))) = col;
        var_v1 += 0x178;
    } while (var_s0 < 0xDU);
    ovl35_801651c0(arg0, arg1, arg2);
}
