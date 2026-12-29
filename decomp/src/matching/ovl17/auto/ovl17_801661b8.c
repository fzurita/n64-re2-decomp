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
extern s32 ovl17_80166248();
extern s32 ovl17_8016703c();
extern s32 ovl17_80167688();
s32 ovl17_801661b8(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_v0;

    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0D000700;
    func_80089d54(arg0, arg1, arg2, 0x200);
    ovl17_80167688(arg0, 0x2002, (func_80033604() & 3) + 6);
    ovl17_8016703c(arg0, 0x13, 1);
    ovl17_80166248(arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    var_v0 = (*(s32 *)(arg0)) | 0x42;
    (*(s32 *)(arg0)) = var_v0;
    if ((*(s8 *)((s8 *)(arg0) + (0x2D6))) < 0) {
        var_v0 = (*(s16 *)((s8 *)(arg0) + (0x1A8))) + 0x46;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = var_v0;
    }
    return var_v0;
}
