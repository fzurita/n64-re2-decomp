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
extern s32 ovl26_80166b98();
extern u8 ovl26_D_80167230[];
void ovl26_80165310(s32 arg0, s32 arg1, u32 arg2) {
    u32 var_s0;
    s32 temp_s2;

    var_s0 = 0;
    temp_s2 = func_80033604() & 7;
    if (arg2 != 0) {
        do {
            ovl26_80166b98(arg0, ovl26_D_80167230[temp_s2 + var_s0], arg1 & 0xFF);
            var_s0 += 1;
        } while (var_s0 < arg2);
    }
}
