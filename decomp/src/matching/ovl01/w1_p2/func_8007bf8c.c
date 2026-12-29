typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern void (*D_8011afb8[])(void *, s32, s32);
extern void (*D_8011b098[])(void *);
void func_8007bf8c(void *arg0, s32 arg1, s32 arg2) {
    D_8011b098[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    D_8011afb8[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}
