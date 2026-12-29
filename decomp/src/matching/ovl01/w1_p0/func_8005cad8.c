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

extern s32 func_80089d54();
void func_8005cad8(void *arg0, s32 arg1, s32 arg2) {
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}
