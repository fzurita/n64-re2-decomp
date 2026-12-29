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

extern s32 func_800b2098();
extern u8 D_80119e73;
extern u8 D_80119e74;
void func_800793a4(s16 arg0) {
    func_800b2098(((s32) (D_80119e73 * arg0) >> 7) & 0xFF, 0, 0, 1);
    func_800b2098(((s32) (D_80119e74 * arg0) >> 7) & 0xFF, 0, 1, 0);
}
