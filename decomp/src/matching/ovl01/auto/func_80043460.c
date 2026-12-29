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

extern s16 D_80139a80;
extern s16 D_80139a88;
extern s16 D_80139a90;
void func_80043460(s32 *arg0, s32 *arg1, s32 *arg2) {
    *arg0 = ((*(s16 *)(&D_80139a80)) << 0x10) | (*(u16 *)((s8 *)(&D_80139a80) + (2)));
    *arg1 = ((*(s16 *)(&D_80139a88)) << 0x10) | (*(u16 *)((s8 *)(&D_80139a88) + (2)));
    *arg2 = ((*(s16 *)(&D_80139a90)) << 0x10) | (*(u16 *)((s8 *)(&D_80139a90) + (2)));
}
