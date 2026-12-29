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

extern void ovl04_8017f844();
extern s32 ovl04_8017ff0c();
extern s32 ovl04_80180020();

s32 ovl04_8017fe54(s32 arg0) {
    s32 cnt = 3;
    s32 res;

    ovl04_8017f844();
    do {
        if (ovl04_80180020(arg0 * 16) != 0) {
            res = ovl04_8017ff0c();
            if (res == 0) {
                return 0;
            }
        }
    } while (--cnt != 0);
    return res;
}
