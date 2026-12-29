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
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s16 f10;
    s16 f12;
} S43930;

extern void func_80043988(s32, S43930 *, s32, s32);

void func_80043930(s32 arg0, S43930 *arg1) {
    S43930 sp10;

    sp10 = *arg1;
    sp10.f12 = 8;
    sp10.f10 = 8;
    func_80043988(arg0, &sp10, 0, 0);
}
