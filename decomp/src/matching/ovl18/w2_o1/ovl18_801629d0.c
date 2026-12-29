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

extern s32 func_8003247c();
extern s32 func_80089d54();
s32 ovl18_801629d0(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;
    s32 var_v0;

    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
    (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x2C))) + 0x1E);
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x20);
    (*(u16 *)((s8 *)(arg0) + (0x68))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x68))) + 0x40);
    func_80089d54(arg0, arg1, arg2, 0x400);
    if (((*(s16 *)((s8 *)(arg0) + (0x25E))) <= (*(s32 *)((s8 *)(arg0) + (0x2C)))) || (var_v0 = (*(s32 *)((s8 *)(arg0) + (0x2C))) < (*(s16 *)((s8 *)(arg0) + (0x1A8))), (var_v0 != 0))) {
        var_v0 = func_8003247c(arg0);
    }
    return var_v0;
}
