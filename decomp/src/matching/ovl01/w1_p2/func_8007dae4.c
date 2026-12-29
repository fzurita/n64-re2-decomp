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

extern void func_80033680(void *, s32, s32);
extern void func_8007db38(void *, s32, s32);
void func_8007dae4(void *arg0) {
    func_8007db38(arg0, (*(s32 *)((s8 *)(arg0) + (0x21C))), (*(s32 *)((s8 *)(arg0) + (0x220))));
    if (((*(u8 *)((s8 *)(arg0) + (6))) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0)) {
        func_80033680(arg0, 0, 1);
    }
}
