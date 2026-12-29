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

extern void (*ovl34_D_801628b0[][9])(void *, s32, s32, u8);
void ovl34_801621fc(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3 = (*(u8 *)((s8 *)(arg0) + (0x26E)));
    ovl34_D_801628b0[(s32)(*(u8 *)((s8 *)(arg0) + (5))) - 1][temp_a3](arg0, arg1, arg2, temp_a3);
}
