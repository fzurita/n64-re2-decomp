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

extern void func_80088548(void *, s32);
extern void *func_8008af80(s32);
extern void func_800b1fc0(void *);
extern void *D_800c7638;
extern s32 D_8012bac0;

void func_8008857c(void) {
    void **p = &D_800c7638;
    void *t = func_8008af80(0x50000);
    *p = t;
    func_80088548(t, 0x50000);
    func_800b1fc0(&D_8012bac0);
}
