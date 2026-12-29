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

extern s32 D_8011b54c;
extern s32 D_8011b550;
extern u16 D_8011b562;
void func_8007c3e0(void *arg0) {
    s32 var_a1;
    u16 temp_v1;
    u16 t;

    var_a1 = D_8011b54c;
    if ((*(u8 *)((s8 *)(arg0) + (0x2C6))) == 0) {
        if ((var_a1 != 0) && ((*(s16 *)((s8 *)(var_a1) + (0x1F2))) >= 0)) {
            temp_v1 = (*(u16 *)((s8 *)(var_a1) + (0x1AA)));
            if (temp_v1 & 0x2000) {
                if ((temp_v1 & 1) && ((*(s32 *)(var_a1)) & 0x04000000)) {
                    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
                    (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
                    (*(u16 *)((s8 *)(arg0) + (0x1F0))) = (u16) (((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x2000);
                }
                goto block_8;
            }
            goto block_12;
        }
block_8:
        var_a1 = D_8011b550;
        t = D_8011b562;
        if ((var_a1 != 0) && ((*(s16 *)((s8 *)(var_a1) + (0x1F2))) >= 0) && !((*(u16 *)((s8 *)(var_a1) + (0x1AA))) & 0x2000) && (t < 0xBB8U)) {
block_12:
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
            (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
            (*(u16 *)((s8 *)(arg0) + (0x1F0))) = (u16) (((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x4000);
        }
    }
}
