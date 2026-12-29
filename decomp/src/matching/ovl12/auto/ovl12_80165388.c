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
extern s32 func_80077d18();
extern s32 ovl12_80166980();
void ovl12_80165388(void *arg0) {
    s32 temp_s0;
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if ((temp_v1 == 0xF) || (temp_v1 == 0x12)) {
        (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (7))) + 3);
        if (!(func_80033604() & 3)) {
            (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (7))) + 1);
            temp_s0 = func_80033604() & 0xF;
            ovl12_80166980(arg0, temp_s0, (func_80033604() & 1) | 2);
        }
    } else {
        (*(u8 *)((s8 *)(temp_s1) + (7))) = 1U;
        ovl12_80166980(arg0, 0, 0);
        func_80077d18(1, arg0);
    }
    if (((*(u8 *)((s8 *)(temp_s1) + (0xB))) & 0x7F) == 1) {
        if ((*(u8 *)((s8 *)(temp_s1) + (1))) != 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        } else {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        }
    } else {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x301;
        if (!((*(u8 *)((s8 *)(temp_s1) + (0xB))) & 0x40)) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x1EA))) << 8) + 0x12000000);
            func_80077d18(1, arg0);
            (*(u8 *)((s8 *)(temp_s1) + (0xB))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (0xB))) | 0x40);
        }
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (8))) = 1;
    }
    (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
}
