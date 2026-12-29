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

extern s32 func_80038a20();
extern s32 func_80039ba8();
extern s32 D_800ebb94;
extern s32 D_800ebda8;
void func_8003f978(void) {
    u32 temp_a0;
    u32 temp_a0_2;
    void *temp_v1;
    void *temp_v1_2;

    func_80039ba8();
    (*(s16 *)((s8 *)(D_800ebb94) + (0x46))) = 0x800;
    (*(s16 *)((s8 *)(D_800ebb94) + (0x48))) = 0x82;
    temp_a0 = func_80038a20(((*(u8 *)((s8 *)(D_800ebb94) + (0x1C))) << 0x18) | ((*(u8 *)((s8 *)(D_800ebb94) + (0x1E))) << 0x10) | (*(u16 *)((s8 *)(D_800ebb94) + (0x3A))), (*(s16 *)((s8 *)(D_800ebb94) + (0x22))), (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C) & 0xFF;
    if (temp_a0 < 0xFFU) {
        temp_v1 = (s32 *)((unsigned char *)&D_800ebda8 + (temp_a0 * 0x7C));
        (*(s8 *)(temp_v1)) = 1;
        (*(s8 *)((s8 *)(temp_v1) + (0x1B))) = 1;
        (*(s16 *)((s8 *)(temp_v1) + (0x44))) = 0x400;
        (*(s16 *)((s8 *)(temp_v1) + (0x46))) = 0x768;
        (*(s16 *)((s8 *)(temp_v1) + (0x48))) = 0xFC4;
    }
    temp_a0_2 = func_80038a20(((*(u8 *)((s8 *)(D_800ebb94) + (0x1C))) << 0x18) | ((*(u8 *)((s8 *)(D_800ebb94) + (0x1E))) << 0x10) | (*(u16 *)((s8 *)(D_800ebb94) + (0x3A))), (*(s16 *)((s8 *)(D_800ebb94) + (0x22))), (*(s32 *)((s8 *)(D_800ebb94) + (0x6C))), D_800ebb94 + 0x2C) & 0xFF;
    if (temp_a0_2 < 0xFFU) {
        temp_v1_2 = (s32 *)((unsigned char *)&D_800ebda8 + (temp_a0_2 * 0x7C));
        (*(s8 *)(temp_v1_2)) = 1;
        (*(s8 *)((s8 *)(temp_v1_2) + (0x1B))) = 2;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x44))) = 0xC00;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x46))) = 0x898;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x48))) = 0xFC4;
    }
}
