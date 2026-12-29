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

extern s32 func_8007acc0();
extern s32 func_8007ad14();
void func_800795c8(void *arg0, void *arg1) {
    u16 temp_v1;
    void *temp_a0;
    void *temp_v1_2;
    void *var_a1;

    var_a1 = arg1;
    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x800) {
        var_a1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xF7FF);
        temp_a0 = (unsigned char *)(var_a1) + 0x1608;
        temp_v1_2 = (unsigned char *)(var_a1) + 0x1028;
        (*(s32 *)((s8 *)(temp_v1_2) + (0xA8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xA8)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xAC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xAC)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xB0))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB0)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xB4))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xB4)));
        (*(u16 *)((s8 *)(temp_v1_2) + (0xC4))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC4)));
        (*(u16 *)((s8 *)(temp_v1_2) + (0xC6))) = (u16) (*(u16 *)((s8 *)(temp_a0) + (0xC6)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xCC))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xCC)));
        (*(s32 *)((s8 *)(temp_v1_2) + (0xC8))) = (s32) (*(s32 *)((s8 *)(temp_a0) + (0xC8)));
        (*(s32 *)((s8 *)(var_a1) + (0x1028))) = 1;
        (*(s32 *)((s8 *)(var_a1) + (0x1608))) = 0;
    }
    func_8007acc0(arg0, var_a1);
    func_8007ad14(arg0);
}
