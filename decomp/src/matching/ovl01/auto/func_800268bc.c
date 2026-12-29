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

extern s32 func_8006bf48();
extern u8 D_800c56f4;
extern s32 D_8010b6e0;
extern s32 D_8010b6e4;
extern s32 D_801127e0;
extern s32 D_801127e8;
void func_800268bc(void) {
    s32 var_a0;

    if (D_801127e0 == D_801127e8) {
        if (D_800c56f4 == 0) {
            var_a0 = D_8010b6e4;
        } else {
            var_a0 = D_8010b6e0;
        }
        func_8006bf48(var_a0);
    }
}
