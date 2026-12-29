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

extern s32 func_80006d60();
extern s32 func_8000db90();
extern s32 func_8004d190();
extern s32 D_800c36a0;
extern s32 D_8010b700;
void func_8004d344(void) {
    func_80006d60(&D_8010b700, 7, &func_8004d190, 0, &D_800c36a0, 0);
    func_8000db90(&D_8010b700);
}
