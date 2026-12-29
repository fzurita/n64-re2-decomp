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

extern s32 func_80089d54();
extern s32 ovl12_801664d8();
extern s32 ovl12_80166b60();
extern s32 ovl12_80166ba0();
extern s32 ovl12_D_80166d98;
void ovl12_80162748(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&ovl12_D_80166d98)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    ovl12_80166b60(arg0);
    ovl12_80166ba0(arg0);
}
