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

extern void ovl27_8016205c();
extern s32 ovl27_80162064();
void ovl27_80162024(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x1AB))) == 0) {
        ovl27_8016205c();
        return;
    }
    ovl27_80162064();
}
