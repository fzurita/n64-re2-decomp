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
    s16 f0;
    s16 f2;
    u16 f4;
    u16 f6;
} S6a880;

s32 func_8006a880(s32 arg0, S6a880 *arg1) {
    switch (arg0) {
    case 0:
        return arg1->f0 + arg1->f4;
    case 1:
        return arg1->f2;
    case 2:
        return arg1->f0;
    case 3:
        return arg1->f2 + arg1->f6;
    }
}
