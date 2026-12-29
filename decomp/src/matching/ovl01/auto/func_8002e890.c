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

extern s32 func_8002e810();
extern s32 func_8002e848();
extern void func_8002e86c();
extern void func_8002e874();
extern s32 func_8002e87c();
extern s32 D_800b7e58;
s32 func_8002e890(s32 arg0) {
    (*(s32 (**)(s32))(arg0)) = func_8002e810;
    (*(void (**)())((s8 *)(arg0) + (4))) = func_8002e86c;
    (*(s32 (**)(s32))((s8 *)(arg0) + (8))) = func_8002e848;
    (*(void (**)())((s8 *)(arg0) + (0xC))) = func_8002e874;
    (*(s32 (**)(s32))((s8 *)(arg0) + (0x10))) = func_8002e87c;
    (*(s32 **)((s8 *)(arg0) + (0x70))) = &D_800b7e58;
    (*(s32 *)((s8 *)(arg0) + (0x68))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x6C))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x14))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x74))) = 0x6D;
    (*(s32 *)((s8 *)(arg0) + (0x78))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x7C))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x80))) = 0;
    return arg0;
}
