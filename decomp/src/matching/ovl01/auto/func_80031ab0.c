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

extern s32 func_80004cfc();
extern s32 D_800ea290;
void func_80031ab0(void) {
    func_80004cfc(0xFD6, &D_800ea290, 0, 0);
}
