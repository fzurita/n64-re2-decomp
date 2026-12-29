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

extern s32 func_8002e640();
void func_8002e5d0(void *arg0, s32 arg1) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x170)));
    if (arg1 == 0) {
        if ((*(s32 *)((s8 *)(arg0) + (0x44))) != 0) {
            (*(s32 **)((s8 *)(temp_s0) + (4))) = &func_8002e640;
        } else {
            (*(s32 **)((s8 *)(temp_s0) + (4))) = (s32 *) (*(s32 **)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x180)))) + (4)));
        }
    } else {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 4;
        (*(s32 (**)())((*(s32 **)(arg0))))();
    }
    (*(s32 *)((s8 *)(temp_s0) + (0x18))) = 0;
    (*(s32 *)((s8 *)(temp_s0) + (0x14))) = 0;
}
