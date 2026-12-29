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

extern void (*ovl12_D_80166eec[])(void *);
extern void (*ovl12_D_80166f38[])(void *);

void ovl12_80165ae8(void *arg0) {
    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        ovl12_D_80166eec[*(u8 *)((u8 *)arg0 + 5) - 1](arg0);
    } else {
        ovl12_D_80166f38[*(u8 *)((u8 *)arg0 + 6)](arg0);
    }
}
