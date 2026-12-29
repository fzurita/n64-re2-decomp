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

extern s32 func_8002a570();
extern s32 func_8002aac8();
extern s32 func_8002ab80();
void func_8002aa30(void *arg0, s32 arg1) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x168)));
    (*(s32 *)((s8 *)(temp_s0) + (8))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x60)));
    if (arg1 == 0) {
        if ((*(s32 *)((s8 *)(arg0) + (0x40))) == 0) {
            if ((*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x180)))) + (8))) != 0) {
                (*(s32 **)((s8 *)(temp_s0) + (4))) = &func_8002ab80;
                func_8002a570();
                (*(s32 *)((s8 *)(temp_s0) + (0x44))) = 0;
                (*(s32 *)((s8 *)(temp_s0) + (0x48))) = 0;
                (*(s32 *)((s8 *)(temp_s0) + (0x50))) = 0;
            } else {
                (*(s32 **)((s8 *)(temp_s0) + (4))) = &func_8002aac8;
            }
            (*(s32 *)((s8 *)(temp_s0) + (0x34))) = 0;
            (*(s32 *)((s8 *)(temp_s0) + (0x38))) = 0;
        }
    } else {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 4;
        (*(s32 (**)())((*(s32 **)(arg0))))();
    }
}
