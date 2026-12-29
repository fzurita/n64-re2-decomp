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

extern s32 func_80032d14();
extern s32 func_80033144();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80059e00();
extern s32 ovl30_80167598();
extern s32 ovl30_801675bc();
extern s32 ovl30_801675ec();
extern s32 ovl30_8016760c();
typedef struct { u8 pad[0x2A]; s16 f2A; u8 pad2[6]; s16 f32; u8 pad3[0x1C0]; s16 f1F4; } D_Struct;
extern D_Struct D_800e1130;
s32 ovl30_801676cc(void *arg0) {
    void *temp_v0;

    if (ovl30_8016760c() != 0) {
        if (func_80059e00(0x14, 0) != 2) {
            temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x468;
            D_800e1130.f1F4 = func_80032d14((*(s16 *)((s8 *)(temp_v0) + (0x4E))), (*(s16 *)((s8 *)(temp_v0) + (0x56))), D_800e1130.f2A, D_800e1130.f32);
            if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) == 0) {
                ovl30_801675bc(arg0, 0, func_80033144(arg0, &D_800e1130) & 0xFF);
            } else {
                ovl30_80167598(func_80033144(arg0, &D_800e1130) & 0xFF);
            }
            func_80052bd0(8, 0);
            func_80052c6c(8, 0xFA, 4);
            return 1;
        }
        ovl30_801675ec();
        return -1;
    }
    return 0;
}
