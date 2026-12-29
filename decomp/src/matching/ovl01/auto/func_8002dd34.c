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

void func_8002dd34(void *arg0) {
    s32 temp_v1;
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x164)));
    temp_v1 = (*(s32 *)((s8 *)(temp_s0) + (0x14)));
    if ((temp_v1 == 0) || (temp_v1 == 2)) {
        if ((*(s32 *)((s8 *)(arg0) + (0x44))) != 0) {
            (*(s32 (**)())((s8 *)((*(s32 **)((s8 *)(arg0) + (0x188)))) + (8)))();
        }
        (*(s32 *)((s8 *)(temp_s0) + (0x14))) = 3;
        (*(s32 *)((s8 *)(temp_s0) + (0x18))) = (s32) ((*(s32 *)((s8 *)(temp_s0) + (0x18))) + 1);
        return;
    }
    (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x28;
    (*(s32 (**)())((*(s32 **)(arg0))))();
}
