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
    u8 f0;
    u8 f1;
    u8 f2;
} S_8012bf98;

extern s32 func_8009109c(void);
extern void func_80097fd0(void);
extern S_8012bf98 D_8012bf98;
extern void (*D_8012fa18[])(void);

s32 func_80091fcc(void) {
    s32 ret;

    D_8012fa18[D_8012bf98.f1]();
    func_80097fd0();
    ret = D_8012bf98.f2;
    if (ret == 0) {
        ret = func_8009109c();
    }
    return ret;
}
