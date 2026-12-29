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

extern s32 D_8010b6fc;
extern s32 ovl02_D_80185460;
extern s32 ovl02_D_80185464;
extern s32 ovl02_D_80185468;
void ovl02_801800f0(void) {
    u32 var_a2;
    u32 *var_a1;

    var_a2 = 0;
    var_a1 = (u32 *)&ovl02_D_80185460;
    ovl02_D_80185464 = 0;
    ovl02_D_80185468 = 0;
    ovl02_D_80185460 = D_8010b6fc;
    do {
        u32 v = *var_a1;
        u32 rem = v & 0x3F;
        if (rem != 0) {
            v += 0x40;
            v -= rem;
        }
        *var_a1 = v;
        var_a2 += 1;
        var_a1 += 1;
    } while (var_a2 < 1);
}
