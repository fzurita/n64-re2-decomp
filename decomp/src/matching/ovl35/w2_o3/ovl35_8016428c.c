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

extern s32 func_80033648();
extern s32 func_80089d54();
extern s32 ovl35_801623ac();
extern s32 ovl35_8016304c();
void ovl35_8016428c(void *arg0, s32 arg1, s32 arg2) {
    s32 var_s1;
    u16 temp_v0;
    void *temp_a0;

    temp_a0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (0x2B4))) != 0) {
        var_s1 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_s1 = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x32;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x1C2U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
        (*(s8 *)((s8 *)(temp_a0) + (0xB))) = 0x10;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
        (*(s8 *)((s8 *)(temp_a0) + (0x2A))) = 0;
    }
    ovl35_8016304c(arg0, arg1, arg2);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if (((temp_v0 << 0x10) == 0) || (var_s1 < 0x6A4)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(u16 *)((s8 *)(arg0) + (6))) = 0;
    }
    ovl35_801623ac(arg0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}
