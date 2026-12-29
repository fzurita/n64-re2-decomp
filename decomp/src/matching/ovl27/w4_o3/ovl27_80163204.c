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
extern s32 ovl27_8016375c();
void ovl27_80163204(void *arg0, s32 arg1, s32 arg2) {
    s16 temp_v0;
    u8 temp_v1;
    void *temp_a0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_a0 = (unsigned char *)(arg0) + 0x2B4;
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(temp_a0) + (0xE))) = 0x400U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x2B4))) << 0x13) + 0xF00);
    case 1:
        temp_v0 = (*(s16 *)((s8 *)(temp_a0) + (0xE))) - 0x20;
        (*(s16 *)((s8 *)(temp_a0) + (0xE))) = temp_v0;
        if (temp_v0 < 0) {
            (*(u16 *)((s8 *)(temp_a0) + (0xE))) = 0U;
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl27_8016375c(arg0, 0);
}
