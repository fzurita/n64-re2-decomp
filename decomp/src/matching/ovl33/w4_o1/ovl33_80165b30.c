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

extern void (*ovl33_D_801672b4[])(void *, s32, s32, s32);

void ovl33_80165b30(void *arg0, s32 arg1, s32 arg2) {
    s32 row = *(u8 *)((u8 *)arg0 + 5) - 1;
    s32 col = *(u8 *)((u8 *)arg0 + 0x26E);

    ovl33_D_801672b4[row * 9 + col](arg0, arg1, arg2, col);
}
