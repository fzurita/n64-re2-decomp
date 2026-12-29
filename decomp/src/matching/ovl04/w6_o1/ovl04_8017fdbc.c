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

extern void ovl04_8017f844(void);
extern s32 ovl04_8017ff0c(void);
extern s32 ovl04_8017ff88(s32);

s32 ovl04_8017fdbc(s32 arg0) {
    s32 i = 8;
    s32 prev = 0xFF;
    s32 cur;

    ovl04_8017f844();
    do {
        if (ovl04_8017ff88(arg0 << 4) != 0) {
            cur = ovl04_8017ff0c();
            if (cur == 3) {
                return 3;
            }
            if ((cur & 1) == 0 && cur == prev) {
                return cur;
            }
            prev = cur;
        }
        i--;
    } while (i != 0);
    return cur;
}
