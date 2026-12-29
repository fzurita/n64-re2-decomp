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

extern s32 ovl02_D_80185c5c;
extern s32 ovl02_D_80186694;
void ovl02_8017ee88(s32 arg0) {
    s32 temp_a0;
    s32 var_a2;
    u16 *var_a0;
    u16 *var_a1;
    u16 temp_v0;

    temp_a0 = arg0 << 7;
    var_a1 = temp_a0 + ((s32)&ovl02_D_80185c5c);
    var_a0 = temp_a0 + ((s32)&ovl02_D_80186694);
    var_a2 = 0;
    do {
        temp_v0 = *var_a0;
        var_a0 += 1;
        var_a2 += 1;
        *var_a1 += temp_v0;
        var_a1 += 1;
    } while (var_a2 < 0x40);
}
