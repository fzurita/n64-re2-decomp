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

typedef void (*Fn3)(void *, s32, s32);
typedef void (*Fn1)(void *);
extern Fn3 D_8011afb8[];
extern Fn1 D_8011b140[];
void func_8007c100(void *arg0, s32 arg1, s32 arg2) {
    D_8011b140[*(u8 *)((u8 *)arg0 + 5)](arg0);
    D_8011afb8[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
}
