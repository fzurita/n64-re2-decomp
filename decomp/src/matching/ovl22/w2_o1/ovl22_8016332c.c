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

extern s32 func_80036c44();
extern void (*ovl22_D_8016684c[])(void *, s32, s32);
extern void (*ovl22_D_80166894[])(void *, s32, s32);
void ovl22_8016332c(void *arg0, s32 arg1, s32 arg2) {
    ovl22_D_8016684c[*(u8 *)((s8 *)(arg0) + 5)](arg0, arg1, arg2);
    ovl22_D_80166894[*(u8 *)((s8 *)(arg0) + 5)](arg0, arg1, arg2);
    func_80036c44(arg0, (*(s32 *)((s8 *)(arg0) + (0x2B4))));
    (*(s32 *)((s8 *)(arg0) + (0x2B4))) = (s32) (*(s32 *)((s8 *)(arg0) + (4)));
}
