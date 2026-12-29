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
    u8 f00;
    u8 f01;
    u16 f02;
    u16 f04;
    s16 f06;
    u16 f08;
} S52e58;

u8 func_80052e58(S52e58 *arg0) {
    u8 max_val = 0;
    u32 i;

    for (i = 0; i < 32; i++, arg0++) {
        if (arg0->f00 != 0) {
            if (arg0->f02 != 0) {
                arg0->f02--;
            } else {
                arg0->f04--;
                if (arg0->f04 == 0) {
                    arg0->f00 = 0;
                }
                if (arg0->f06 != 0) {
                    arg0->f08 += arg0->f06;
                    arg0->f01 = arg0->f08 >> 7;
                }
                if (max_val < arg0->f01) {
                    max_val = arg0->f01;
                }
            }
        }
    }
    return max_val;
}
