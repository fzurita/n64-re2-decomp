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

extern void func_80032ef4();
extern s32 func_80033144();
extern u8 D_800e1130[];
void ovl23_80162d3c(void *arg0) {
    u8 *pl;

    pl = D_800e1130;
    (*(s32 *)(pl + 4)) = 0x05010000;
    if (func_80033144(arg0, pl) & 0xFF) {
        func_80032ef4(pl, (*(s16 *)((s8 *)(arg0) + (0x66))), 0x200);
        (*(u8 *)(pl + 5))++;
    } else {
        func_80032ef4(pl, (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x66))) - 0x800), 0x200);
    }
    (*(void **)(pl + 0x250)) = arg0;
    (*(s32 *)(pl + 0x224)) = (*(s32 *)((s8 *)(arg0) + (0x224)));
    (*(s32 *)(pl + 0x228)) = (*(s32 *)((s8 *)(arg0) + (0x228)));
}
