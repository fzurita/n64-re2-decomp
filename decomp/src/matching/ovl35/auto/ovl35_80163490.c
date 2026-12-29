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

extern s32 func_80032b5c();
extern s32 func_80089d54();
extern s32 ovl35_801665a0();
s32 ovl35_80163490(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        ovl35_801665a0(arg0, 1);
        (*(s8 *)((s8 *)(arg0) + (0x2C5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    }
    var_v0 = func_80089d54(arg0, arg1, arg2, 0x100);
    if (var_v0 != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 4);
        ovl35_801665a0(arg0, 1);
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x30F;
        func_80032b5c(arg0, 0);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000000;
        (*(u16 *)((s8 *)(arg0) + (0x68))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x68))) - 0x400);
        var_v0 = func_80089d54(arg0, arg1, arg2, 0x100);
    }
    return var_v0;
}
