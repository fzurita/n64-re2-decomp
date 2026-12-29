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

extern s32 func_80082474();
extern s32 ovl04_8017f190();
extern s32 ovl04_8017facc();
extern s32 ovl04_8017fc34();
extern s32 ovl04_8017fdbc();
extern s32 ovl04_8017fe54();
extern u8 *ovl04_D_80180770;
extern s32 ovl04_D_80180ad4;

s32 ovl04_8017f210(u8 *arg0) {
    u8 *s1;
    u32 i;
    s32 off;
    s32 res;

    s1 = ovl04_D_80180770;
    ovl04_D_80180ad4 = 6;
    ovl04_8017fc34(*s1, s1 + 0x2C, 0xFEED, 0xDEADBEEF);
    ovl04_D_80180ad4 = 7;
    ovl04_8017f190(arg0);
    ovl04_D_80180ad4 = 8;
    if (s1[0x176] != 0) {
        ovl04_D_80180ad4 = 9;
        i = 0;
        while (i < 0xFU) {
            if (arg0[i] != 0xF) {
                ovl04_D_80180ad4 = 0xA;
                res = ovl04_8017facc(s1 + 0x3F4, s1 + (arg0[i] * 0x16 + 0x2C), 0xFEED, 0xDEADBEEF, 0x80, 0x200);
                ovl04_D_80180ad4 = 0xB;
                if (res != 0) {
                    goto fail;
                }
                func_80082474(s1 + (i * 0x80 + 0x9F4), s1 + 0x3F4, 0x80);
            }
            i++;
        }
        return 0;
    }
fail:
    ovl04_D_80180ad4 = 0xC;
    res = ovl04_8017fdbc(*s1);
    ovl04_D_80180ad4 = 0xD;
    if (res != 0) {
        if (res == 3) {
            return 3;
        }
        res = ovl04_8017fe54(*s1);
        ovl04_D_80180ad4 = 0xE;
        return res;
    }
    return 0;
}
