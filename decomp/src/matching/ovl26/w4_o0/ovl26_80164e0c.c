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
extern s32 ovl26_80166584();
extern s32 ovl26_80166978();
extern s32 ovl26_80166a44();
extern void (*ovl26_D_801672f0[])(void *);
void ovl26_80164e0c(void *arg0) {
    s32 idx = (*(u8 *)((s8 *)(arg0) + (5))) - 1;
    ovl26_D_801672f0[idx](arg0);
    ovl26_80166a44(arg0);
    ovl26_80166584(arg0);
    func_800347b0(arg0, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB)));
    ovl26_80166978(arg0);
}
