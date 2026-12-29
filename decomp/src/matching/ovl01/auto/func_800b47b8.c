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
extern s32 func_800b4540();
extern s32 D_80143fd4;
extern u8 D_8015afc0;
extern s32 D_8015b010;
extern s32 D_8015b028;
void func_800b47b8(void) {
    if (D_80143fd4 == 0) {
        func_80006d30(&D_8015b010, &D_8015b028, 1);
        D_8015afc0 = 0;
        D_80143fd4 = (s32) &func_800b4540;
    }
}
