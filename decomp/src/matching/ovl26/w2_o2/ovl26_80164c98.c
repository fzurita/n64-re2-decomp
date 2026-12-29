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

extern s32 func_800837ac();
extern s32 func_80089d54();
extern s32 D_800e8ce0;
void ovl26_80164c98(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000000;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        func_80089d54(arg0, arg1, arg2, 0x10040);
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 8;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
    if (func_800837ac(&D_800e8ce0, 0x5F) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}
