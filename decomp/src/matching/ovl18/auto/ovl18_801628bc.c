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

extern s32 func_80074d64();
extern s32 ovl18_80162938();
extern s32 ovl18_801629d0();
void ovl18_801628bc(void *arg0, s32 arg1, s32 arg2) {
    if ((func_80074d64((*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30)))) >= (*(s16 *)((s8 *)(arg0) + (0x25E)))) || ((*(u8 *)((s8 *)(arg0) + (0x2BE))) != 0)) {
        ovl18_80162938(arg0, arg1, arg2);
        return;
    }
    ovl18_801629d0(arg0, arg1, arg2);
}
