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

extern s32 func_80085398();
extern s32 D_800c52dc;
extern u8 D_8012bf99;
void func_8008d6b4(void) {
    func_80085398(D_800c52dc + 0x44800, D_800c52dc + 0x53E18, 0);
    D_8012bf99 = 2;
}
