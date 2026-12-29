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

extern s32 func_80033604(void);
extern void ovl30_80167374();
extern u8 ovl30_D_80167d98[];
extern u8 ovl30_D_80167db0[];
void ovl30_80165424(void *arg0) {
    u8 *p = ovl30_D_80167db0;
    u32 r = func_80033604() & 3;
    u32 idx = ((u8)((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) * 4) + r;
    ovl30_80167374(
        arg0,
        p[idx],
        ovl30_D_80167d98[(*(u8 *)((s8 *)(arg0) + (5))) - 1]
    );
}
