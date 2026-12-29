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

s32 func_80082308(u8 *arg0, u8 *arg1) {
    s32 diff = *arg0 - *arg1;

    if (diff == 0) {
        while (*arg0 != 0 && *arg1 != 0) {
            diff = *arg0++ - *arg1++;
            if (diff != 0) {
                break;
            }
        }
        if (diff == 0) {
            if (*arg0 != 0) {
                return *arg0;
            }
            if (*arg1 != 0) {
                return -*arg1;
            }
            return 0;
        }
    }
    return diff;
}
