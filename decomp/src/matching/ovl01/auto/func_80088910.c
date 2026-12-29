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
extern s32 func_8000be60();
extern s32 func_8000db90();
extern s32 func_80088668();
extern s32 D_800c4ea0;
extern s32 D_8012bb00;
extern s32 D_8012bcc0;
extern s32 D_8012bcd8;
void func_80088910(void) {
    func_8000be60(0x96, &D_8012bcc0, &D_8012bcd8, 8);
    func_80006d60(&D_8012bb00, 9, &func_80088668, 0, &D_800c4ea0, 0x3C);
    func_8000db90(&D_8012bb00);
}
