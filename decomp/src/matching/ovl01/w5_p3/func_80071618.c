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
    u8 pad[0x1C];
    u8 *f1c;
} S71618;

extern void func_80038e98(u8, u8, s32);
extern s32 func_800717a0(s8, s8);

s32 func_80071618(S71618 *arg0) {
    s32 ret = func_800717a0((s8)arg0->f1c[3], (s8)arg0->f1c[4]);
    func_80038e98(arg0->f1c[1], arg0->f1c[2], ret);
    arg0->f1c += 5;
    return 1;
}
