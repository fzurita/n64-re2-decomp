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
extern s32 ovl26_80166a04();
extern u8 ovl26_D_80167298[];
void ovl26_80163564(void *arg0) {
    s16 var_v1_2;
    s8 var_v1;
    void *temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    (*(u8 *)((s8 *)(temp_s2) + (8))) = (u8) ovl26_D_80167298[func_80033604() & 7];
    (*(s8 *)((s8 *)(temp_s2) + (0xA))) = (s8) (ovl26_D_80167298[func_80033604() & 7] + 0x1E);
    var_v1 = 0;
    if ((*(s8 *)((s8 *)(arg0) + (0x206))) != 0) {
        var_v1 = 0xF;
    }
    (*(s8 *)((s8 *)(temp_s2) + (9))) = var_v1;
    var_v1_2 = -0x320;
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        var_v1_2 = 0x320;
    }
    (*(s16 *)((s8 *)(arg0) + (0x130))) = var_v1_2;
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    ovl26_80166a04(arg0);
}
