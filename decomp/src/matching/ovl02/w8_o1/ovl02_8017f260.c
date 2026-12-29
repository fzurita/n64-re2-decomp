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

extern s32 ovl02_8017f370(void);
extern s32 ovl02_8017f3b4(void);
extern s32 ovl02_8017f430(void);
extern s32 ovl02_8017f4ac(void);
extern s32 ovl02_8017f4dc(void);
extern s32 ovl02_8017f540(void);
extern s32 ovl02_8017f5bc(void);
extern s32 ovl02_8017f658(void);
extern s32 ovl02_D_8018576c;
extern s8 *ovl02_D_80186c94;

s32 ovl02_8017f260(void) {
    s32 ret;

    if (*(s32 *)(ovl02_D_80186c94 + 0x420) == 3) {
        ret = ovl02_8017f658();
    } else {
        switch (ovl02_D_8018576c) {
        case 1:
            if (*(s32 *)(ovl02_D_80186c94 + 0x42C) != 0) {
                ret = ovl02_8017f4dc();
            } else {
                ret = ovl02_8017f370();
            }
            break;
        case 2:
            if (*(s32 *)(ovl02_D_80186c94 + 0x42C) != 0) {
                ret = ovl02_8017f540();
            } else {
                ret = ovl02_8017f3b4();
            }
            break;
        case 3:
            if (*(s32 *)(ovl02_D_80186c94 + 0x42C) != 0) {
                ret = ovl02_8017f5bc();
            } else {
                ret = ovl02_8017f430();
            }
            break;
        case 4:
            ret = ovl02_8017f4ac();
            break;
        }
    }
    return ret;
}
