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
extern s32 func_80089d54();
extern s32 ovl35_801643d4();
extern s32 ovl35_801647ac();
extern s32 ovl35_80166270();
extern u8 ovl35_D_80166780[];
void ovl35_80164684(void *arg0, s32 arg1, s32 arg2) {
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    func_80077d18(3, arg0);
    (*(s8 *)((s8 *)(temp_s1) + (0x2A))) = 0;
    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x2BA))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000000;
        (*(u8 *)((s8 *)(arg0) + (0x2BD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2BD))) | 0x80);
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s8 *)((s8 *)(temp_s1) + (0x2B))) = 1;
        (*(s8 *)((s8 *)(temp_s1) + (0x14))) = 0;
        (*(u8 *)((s8 *)(temp_s1) + (0xC))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
        (*(u8 *)((s8 *)(temp_s1) + (0xD))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
        (*(u8 *)((s8 *)(temp_s1) + (0xE))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
        return;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2C5))) != 0) {
        ovl35_801643d4(arg0, arg1, arg2);
        return;
    }
    (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    if ((*(u8 *)((s8 *)(arg0) + (0x2D7))) == 0) {
        func_80077d18(3, arg0);
    }
    (*(u8 *)((s8 *)(arg0) + (0x2D7))) = 0U;
    ovl35_80166270(arg0, 0, ovl35_D_80166780[(*(u8 *)((s8 *)(arg0) + (5))) - 1]);
    ovl35_801647ac(arg0, arg1, arg2);
}
