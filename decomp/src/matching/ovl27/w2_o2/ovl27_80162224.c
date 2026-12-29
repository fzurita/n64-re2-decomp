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

extern s32 func_80033604();
extern s32 func_80089d54();
void ovl27_80162224(void *arg0, s32 arg1, s32 arg2) {
    s32 r;
    (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
    r = (func_80033604() & 3) + 1;
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) (((*(u8 *)((s8 *)(arg0) + (0x2B4))) * 2) + r);
    func_80089d54(arg0, arg1, arg2, 0x200);
}
