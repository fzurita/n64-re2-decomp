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

extern s32 func_80033648();
extern s32 func_80089d54();
extern void (*ovl35_D_80166724[])(void *, s32, s32);
void ovl35_80163df0(void *arg0, s32 arg1, s32 arg2) {
    ovl35_D_80166724[*(u8 *)((s8 *)(arg0) + 6)](arg0, arg1, arg2);
    func_80089d54(arg0, arg1, arg2, 0x200);
    func_80033648(arg0);
}
