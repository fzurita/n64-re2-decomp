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

extern s32 func_80033604();
extern s32 func_80037780();
void ovl31_80167628(void *arg0) {
    s32 temp_s2;
    s32 temp_s2_10;
    s32 temp_s2_11;
    s32 temp_s2_12;
    s32 temp_s2_13;
    s32 temp_s2_14;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;
    s32 temp_s2_9;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x46B0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0xEE8, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x3AF8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2388) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1640, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x790, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x1B0, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x1060, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x3AF8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x2668, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x2200, 0);
    temp_s2_9 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_9 + 0x1D98, 0);
    temp_s2_10 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_10 + 0x328, 0);
    temp_s2_11 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_11 + 0x38, 0);
    temp_s2_12 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_12 + 0x1640, 0);
    temp_s2_13 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_13 + 0x618, 0);
    temp_s2_14 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_14 + 0x2668, 0);
}
