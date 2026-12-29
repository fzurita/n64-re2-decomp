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

typedef struct {
    u8 pad[0x41C];
    s32 f41C;
    s32 f420;
    s32 f424;
    u8 pad2[8];
    void *f430;
    s32 f434;
} S_80186c94;

extern s32 ovl02_8017bbe8();
extern void *ovl02_8017bec8();
extern void ovl02_8017dd78();
extern u8 ovl02_D_80185560[];
extern s32 ovl02_D_80185748;
extern S_80186c94 *ovl02_D_80186c94;
void *ovl02_8017d524(void) {
    s32 temp_a0;
    void *var_s1;

    if (ovl02_D_80186c94->f41C != 0) {
        var_s1 = NULL;
        if (ovl02_D_80185748 >= 0xAF1) {
            var_s1 = ovl02_8017bec8(3);
        }
    } else {
        var_s1 = NULL;
    }
    if (ovl02_D_80186c94->f420 == 1) {
        ovl02_D_80186c94->f430 = ovl02_8017bec8(7);
    }
    temp_a0 = (s32) ovl02_8017bec8(5);
    {
        S_80186c94 *p = ovl02_D_80186c94;
        s32 v;
        if (p->f41C != 0) {
            if (p->f424 != 0) {
                v = ovl02_D_80185560[temp_a0];
            } else {
                v = temp_a0 * 2;
            }
        } else {
            v = temp_a0;
        }
        p->f434 = v;
    }
    if (ovl02_8017bec8(1) != NULL) {
        ovl02_8017bec8(1);
        ovl02_8017bbe8(7);
        ovl02_8017dd78();
    }
    return var_s1;
}
