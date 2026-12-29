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

extern u8 func_80033604();
extern s32 ovl26_801656c0();
extern s32 ovl26_80165980();

void ovl26_80165908(void *arg0, s32 arg1, s32 arg2) {
    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        ovl26_80165980(arg0, arg1, arg2);
        *(s8 *)((u8 *)arg0 + 0x2C1) = 0x46;
        *(u8 *)((u8 *)arg0 + 0x2C3) = (u8)((func_80033604() % 3U) | 0x80);
        return;
    }
    ovl26_801656c0(arg0);
}
