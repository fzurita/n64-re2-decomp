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
    u8 pad[5];
    u8 f5;
} Unk_func_8007c1f8;

extern void (*D_8011afb8[])(Unk_func_8007c1f8 *, s32, s32);
extern void (*D_8011b1b0[])(Unk_func_8007c1f8 *);

void func_8007c1f8(Unk_func_8007c1f8 *arg0, s32 arg1, s32 arg2) {
    D_8011b1b0[arg0->f5](arg0);
    D_8011afb8[arg0->f5](arg0, arg1, arg2);
}
