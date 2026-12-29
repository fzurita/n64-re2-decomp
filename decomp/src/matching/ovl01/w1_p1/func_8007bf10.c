typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef void (*Fn3)(void *, s32, s32);
typedef void (*Fn1)(void *);
extern Fn3 D_8011afb8[];
extern Fn1 D_8011b060[];
void func_8007bf10(void *arg0, s32 arg1, s32 arg2) {
    D_8011b060[*(u8 *)((u8 *)arg0 + 5)](arg0);
    D_8011afb8[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
}