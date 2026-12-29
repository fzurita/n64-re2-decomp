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

extern s32 func_800b431c();
extern s32 func_800b43a0();
extern s32 D_80012878;
extern s32 D_80012884;
void func_80004b5c(void) {
    if (func_800b43a0(D_80012878) & 0xFF) {
        func_800b431c(D_80012878);
    }
    D_80012884 = 3;
}
