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

extern f32 func_80077d18();
extern s32 ovl30_80167374();
extern s32 ovl30_80167894();
s32 ovl30_80163620(arg0, arg1)
    void *arg0;
    u8 arg1;
{
    u16 temp_v1_2;
    u8 *temp_v1;

    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x01000000) {
        if (ovl30_80167894(arg0, (u8) arg1, 0x64) != 0) {
            temp_v1 = *(u8 **)((s8 *)(arg0) + (0x234)) + (((u8) arg1) * 0x178);
            temp_v1_2 = (*(u16 *)(temp_v1 + 0x56));
            if ((u32) (((*(u16 *)(temp_v1 + 0x4E)) + 0xE73) & 0xFFFF) < 0x4A9BU) {
                if ((s16) temp_v1_2 >= -0x55EF) {
                    if ((s16) temp_v1_2 < -0x2AF8) {
                        func_80077d18(5, arg0);
                        ovl30_80167374(arg0, (u8) (arg1 - 1), 6);
                        ovl30_80167374(arg0, (u8) arg1, 6);
                        ovl30_80167374(arg0, (u8) (arg1 + 1), 6);
                        return 1;
                    }
                    return 0;
                }
                return 0;
            }
        }
    }
    return 0;
}
