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
extern void ovl26_80162678();
void ovl26_8016454c(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u16 temp_v0_2;
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (u8 *)arg0 + 0x2B4;
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x804);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 0xC) << 0x18) + 0x760000);
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s8 *)((s8 *)(temp_s1) + (0xD))) = 9;
        (*(s8 *)((s8 *)(temp_s1) + (0xF))) = 3;
        (*(s16 *)((s8 *)(temp_s1) + (6))) = 0x60;
        (*(s8 *)((s8 *)(temp_s1) + (4))) = 1;
        (*(s8 *)((s8 *)(temp_s1) + (0x25))) = 1;
        (*(u16 *)((s8 *)(arg0) + (0x212))) = 0x1000;
        break;
    case 1:
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x212))) + 4;
        (*(u16 *)((s8 *)(arg0) + (0x212))) = temp_v0;
        if ((s16) temp_v0 >= 0x1101) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x212))) = 0x1100;
        }
        break;
    case 2:
        temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x212))) - 4;
        (*(u16 *)((s8 *)(arg0) + (0x212))) = temp_v0_2;
        if ((s16) temp_v0_2 < 0x1001) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(u16 *)((s8 *)(arg0) + (0x212))) = 0x1000;
        }
        break;
    }
    (*(s8 *)((s8 *)(temp_s1) + (0x22))) = 1;
    (*(s8 *)((s8 *)(temp_s1) + (0x23))) = 1;
    ovl26_80162678(arg0);
}
