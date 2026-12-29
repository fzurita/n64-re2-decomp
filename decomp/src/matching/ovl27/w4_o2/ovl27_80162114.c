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
extern s32 ovl27_8016375c();
void ovl27_80162114(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((u8 *)arg0 + 6)) == 0) {
        (*(u8 *)((u8 *)arg0 + 6)) = 1;
        (*(s16 *)((u8 *)arg0 + 0x2C2)) = 0;
        (*(u16 *)((u8 *)arg0 + 0x2BC)) = (*(u16 *)((u8 *)arg0 + 0x2C0));
        (*(s32 *)((u8 *)arg0 + 0x1E8)) = ((*(u8 *)((u8 *)arg0 + 5)) << 24) + (((*(u8 *)((u8 *)arg0 + 0x2B4)) << ((*(u8 *)((u8 *)arg0 + 5)) + 2)) << 16) + 0x700;
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
    ovl27_8016375c(arg0, 0);
}
