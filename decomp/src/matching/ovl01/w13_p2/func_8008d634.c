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

extern void func_80043620(void);
extern s32 func_8008c3a0(void);
extern s32 func_80095c34(void);
extern s32 func_800969a4(void);
extern void func_80096d90(void);
extern s32 func_80097174(void);
extern s32 func_800978a4(void);
extern s32 func_80097c4c(void);
extern s32 func_800981d8();
extern u8 D_8012bf99;
extern s32 (*D_8012f914[])(void);
s32 func_8008d634(void) {
    func_80043620();
    func_80096d90();
    func_800978a4();
    func_80097c4c();
    func_800981d8(func_8008c3a0());
    func_800969a4();
    func_80097174();
    func_80095c34();
    return D_8012f914[D_8012bf99]();
}
