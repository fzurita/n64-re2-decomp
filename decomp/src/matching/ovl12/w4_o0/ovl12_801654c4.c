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

extern s32 func_80032b5c();
extern s32 func_80033604();
extern s32 ovl12_80164f14();
void ovl12_801654c4(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        func_80032b5c(arg0, ((*(s16 *)((s8 *)(arg0) + (0x1F4))) + ((func_80033604() & 0xFF) * 2)) - 0x100);
        { s32 t = (func_80033604() & 0xFF) + 0xFF80; (*(u16 *)((s8 *)(arg0) + (0x66))) += t; }
    }
    ovl12_80164f14(arg0, arg1, arg2);
}
