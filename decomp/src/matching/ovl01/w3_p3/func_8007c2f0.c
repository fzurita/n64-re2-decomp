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

extern s32 func_80080c68();
extern s32 func_80080d64();
extern s32 D_8011b54c;
void func_8007c2f0(void *arg0, s32 arg1) {
    s32 var_a1;
    u16 temp_v1;

    var_a1 = D_8011b54c;
    if ((*(u8 *)((s8 *)(arg0) + (0x2C6))) == 0) {
        if ((arg1 & 0xF) == 0xA) {
            var_a1 = func_80080c68(arg0, var_a1);
            if (var_a1 == 0) {
                return;
            }
            if (((*(s16 *)((s8 *)(var_a1) + (0x1F2))) < 0) || ((*(u16 *)((s8 *)(var_a1) + (0x1AA))) & 0x2000)) {
                var_a1 = func_80080d64(arg0, (void *) var_a1);
            }
        }
        if ((var_a1 != 0) && ((*(s16 *)((s8 *)(var_a1) + (0x1F2))) >= 0)) {
            temp_v1 = (*(u16 *)((s8 *)(var_a1) + (0x1AA)));
            if (!(temp_v1 & 0x2000)) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
                (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
                (*(u16 *)((s8 *)(arg0) + (0x1F0))) = ((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x4000;
            } else if ((temp_v1 & 1) && ((*(s32 *)(var_a1)) & 0x04000000)) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
                (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
                (*(u16 *)((s8 *)(arg0) + (0x1F0))) = ((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x2000;
            }
        }
    }
}
