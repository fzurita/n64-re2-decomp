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
extern s32 func_80089d54();
extern s32 ovl35_801623ac();
extern u8 ovl35_D_801666a4[];
extern u8 ovl35_D_801666ac[];
void ovl35_80162228(void *arg0, s32 arg1, s32 arg2) {
    s32 var_v1;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (0x2B4))) != 0) {
        var_v1 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_v1 = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    if (var_v1 >= 0x2711) {
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 0;
        (*(u8 *)((s8 *)(arg0) + (5))) = ovl35_D_801666a4[func_80033604() & 7];
        if (!((*(u8 *)((s8 *)(temp_s0) + (9))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 9U;
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 0;
    } else if ((var_v1 >= 0x1771) || ((*(u8 *)((s8 *)(temp_s0) + (0x14))) != 0)) {
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 1;
        (*(u8 *)((s8 *)(arg0) + (5))) = ovl35_D_801666a4[func_80033604() & 7];
        if (!((*(u8 *)((s8 *)(temp_s0) + (9))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 9U;
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 0;
    } else {
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = 2;
        (*(u8 *)((s8 *)(arg0) + (5))) = 4U;
        if ((*(u8 *)((s8 *)(temp_s0) + (9))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (5))) = ovl35_D_801666ac[func_80033604() & 7];
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 0;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 1;
    }
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    ovl35_801623ac(arg0);
    func_80089d54(arg0, arg1, arg2, 0x100);
}
