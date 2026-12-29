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

extern s32 func_80066288();
void ovl30_8016726c(void *arg0, void *arg1) {
    u16 temp_v0;
    u16 temp_v0_2;
    u8 temp_v1;
    void *temp_a1;

    if ((*(u8 *)((s8 *)(arg1) + (0x15))) == 0) {
        temp_v1 = (*(u8 *)((s8 *)(arg1) + (0x14)));
        switch (temp_v1) {                          
        case 0:
            (*(u8 *)((s8 *)(arg1) + (0x14))) = 1U;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = 0U;
            break;
        case 1:
            temp_v0 = (*(u16 *)((s8 *)(arg1) + (0x16))) + 0x200;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = temp_v0;
            if ((s16) temp_v0 >= 0x2801) {
                (*(u16 *)((s8 *)(arg1) + (0x16))) = 0x2800U;
                (*(u8 *)((s8 *)(arg1) + (0x14))) = 2U;
            }
            break;
        case 2:
            temp_v0_2 = (*(u16 *)((s8 *)(arg1) + (0x16))) - 0x800;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = temp_v0_2;
            if ((s16) temp_v0_2 < 0) {
                (*(u16 *)((s8 *)(arg1) + (0x16))) = 0U;
                (*(u8 *)((s8 *)(arg1) + (0x14))) = 1U;
            }
            break;
        }
        temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0;
        if ((s16) (*(u16 *)((s8 *)(arg1) + (0x16))) < 0x1000) {
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x10))) = 0;
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x14))) = (s16) (0x1000 - (*(u16 *)((s8 *)(arg1) + (0x16))));
        } else {
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x10))) = (s16) ((*(u16 *)((s8 *)(arg1) + (0x16))) - 0x1000);
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x14))) = 0;
        }
        func_80066288(arg0, temp_a1, arg0);
    }
}
