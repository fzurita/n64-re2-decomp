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
extern s32 ovl35_80164684();
extern s32 ovl35_D_801667a8;
void ovl35_80164e84(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl35_80164684();
        (*(s8 *)((s8 *)(arg0) + (0x2CF))) = 0x14;
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&ovl35_D_801667a8)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    func_80089d54(arg0, arg1, arg2, 0x100);
}
