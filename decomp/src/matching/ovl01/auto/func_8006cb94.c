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

extern s32 func_80006d30();
extern s32 func_80006d60();
extern s32 func_8000cc90();
extern s32 func_8000db90();
extern s32 func_8000e4c0();
extern void func_8006c0d4();
extern s32 D_800bdca0;
extern s32 D_80112a40;
extern s32 D_80139f10;
extern s32 D_80139ff0;
void func_8006cb94(void) {
    func_8000e4c0(0xFE);
    func_80006d30(&D_80139f10, &D_80139ff0, 0x14);
    func_8000cc90(4, &D_80139f10, 1);
    func_8000cc90(9, &D_80139f10, 2);
    func_8000cc90(6, &D_80139f10, 0xA);
    func_8000cc90(0xE, &D_80139f10, 8);
    func_80006d60(&D_80112a40, 1, &func_8006c0d4, 0, &D_800bdca0, 0x28);
    func_8000db90(&D_80112a40);
}
