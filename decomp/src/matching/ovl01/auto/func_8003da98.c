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

extern s32 func_80033604();
extern s32 func_80039c34();
extern s32 D_800ebb94;
void func_8003da98(void) {
    func_80039c34();
    (*(s8 *)((s8 *)(D_800ebb94) + (0x1B))) = 2;
    (*(s16 *)((s8 *)(D_800ebb94) + (0x42))) = (s16) ((func_80033604() & 3) + 0xA);
}
