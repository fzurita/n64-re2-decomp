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

extern s32 func_8002fd38();
extern s32 func_80030edc();

void func_80030324(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void *temp_s3;
    void *temp_v0;

    temp_s3 = (*(s32 **)((s8 *)(arg0) + (4)));
    if (arg1 != 1) {
        do {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0xB;
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x18))) = arg1;
            (*(s32 (**)())((*(s32 **)(arg0))))();
        } while (0);
    }
    arg3 = func_80030edc(arg3, arg4);
    temp_v0 = (void *)func_8002fd38(arg0, arg1, 0x74);
    (*(s32 *)(temp_v0)) = 0;
    (*(s32 *)((s8 *)(temp_v0) + (4))) = arg3;
    (*(s32 *)((s8 *)(temp_v0) + (8))) = arg2;
    (*(s32 *)((s8 *)(temp_v0) + (0xC))) = arg4;
    (*(s32 *)((s8 *)(temp_v0) + (0x20))) = 0;
    (*(s32 **)((s8 *)(temp_v0) + (0x24))) = (void *) (*(s32 **)((s8 *)(temp_s3) + (0x44)));
    (*(s32 **)((s8 *)(temp_s3) + (0x44))) = temp_v0;
}
