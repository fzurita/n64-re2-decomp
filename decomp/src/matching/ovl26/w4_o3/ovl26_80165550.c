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

extern s32 func_800347b0();
extern s32 func_80035b84();
extern void (*ovl26_D_80167344[])(void *, s32, s32);
void ovl26_80165550(void *arg0, s32 arg1, s32 arg2) {
    ovl26_D_80167344[(s32)(*(u8 *)((s8 *)(arg0) + (5))) - 1](arg0, arg1, arg2);
    func_800347b0(arg0, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB)));
    func_80035b84(arg0);
}
