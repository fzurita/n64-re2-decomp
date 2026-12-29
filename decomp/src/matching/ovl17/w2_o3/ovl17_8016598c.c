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

extern s32 func_80032bd8();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl17_80165a88();
extern s32 ovl17_8016703c();
extern s32 ovl17_801679f4();
void ovl17_8016598c(void *arg0, s32 arg1, s32 arg2) {
    s32 var_a1;
    u8 temp_v1;
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    func_80089d54(arg0, arg1, arg2, 0x200);
    func_80032bd8(arg0, 0, 0);
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
    if (ovl17_801679f4(arg0, 0, 0, 0) != 0) {
        (*(s8 *)((s8 *)(arg0) + (6))) = 2;
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xE7FFFFFF) | 0x04000000);
        (*(s8 *)((s8 *)(temp_s1) + (0xA))) = 0;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x42);
        var_a1 = 5;
        if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
            var_a1 = 6;
        }
        func_80077d18(var_a1, arg0);
        ovl17_80165a88(arg0);
        if ((*(s8 *)((s8 *)(temp_s1) + (0x22))) < 0) {
            switch ((*(u8 *)((s8 *)(temp_s1) + (0x24)))) {
            case 9:
            case 10:
            case 16:
                ovl17_8016703c(arg0, 0, 7);
                break;
            }
        }
    }
}
