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

extern s32 func_8007f958();
extern s32 D_8011afb8;
extern s32 D_8011b514;
void func_8007f6d8(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&D_8011b514)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        func_8007f958(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&D_8011afb8)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}
