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

extern s32 func_80040e58();
void func_8005c32c(void *arg0) {
    s32 temp_v1;
    u16 temp_v0;
    u16 temp_v0_2;
    void *var_a0;
    void *var_s0;

    if (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF) == 0x12) {
        temp_v1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
        var_s0 = temp_v1 + 0x1780;
        if ((*(u8 *)((s8 *)(arg0) + (8))) & 1) {
            var_s0 = temp_v1 + 0x1D60;
        }
        if ((*(s8 *)((s8 *)(var_s0) + (0x112))) == 0) {
            temp_v0 = (*(u16 *)((s8 *)(var_s0) + (0x11E))) - 8;
            (*(u16 *)((s8 *)(var_s0) + (0x11E))) = temp_v0;
            if ((s16)temp_v0 < 0) {
                (*(u16 *)((s8 *)(var_s0) + (0x11E))) = 0U;
                goto block_10;
            }
            var_a0 = (unsigned char *)(var_s0) + 0x58;
        } else {
            temp_v0_2 = (*(u16 *)((s8 *)(var_s0) + (0x11E))) + 0x20;
            (*(u16 *)((s8 *)(var_s0) + (0x11E))) = temp_v0_2;
            var_a0 = (unsigned char *)(var_s0) + 0x58;
            if ((s16) temp_v0_2 >= 0x201) {
                (*(u16 *)((s8 *)(var_s0) + (0x11E))) = 0x200U;
block_10:
                var_a0 = (unsigned char *)(var_s0) + 0x58;
            }
        }
        (*(u16 *)((s8 *)(var_s0) + (0x5A))) = (u16) ((*(u16 *)((s8 *)(var_s0) + (0x5A))) + (*(u16 *)((s8 *)(var_s0) + (0x11E))));
        func_80040e58(var_a0, (unsigned char *)(var_s0) + 8);
        (*(s8 *)((s8 *)(var_s0) + (0x112))) = 0;
    }
}
