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

extern s32 func_80089d54();
extern s32 ovl17_80166e18();
void ovl17_80164680(void *arg0, s32 arg1, s32 arg2) {
    u32 var_v0;

    func_80089d54(arg0, arg1, arg2, 0x400);
    if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0) {
        var_v0 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_v0 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
    }
    if ((var_v0 < 0x1C20U) || (ovl17_80166e18(arg0, (*(s32 *)((s8 *)(arg0) + (0x2C4))), (*(u8 *)((s8 *)(arg0) + (0x2CC)))) != 0)) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2D3))) != 0) {
            if ((u32)((*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF) >= 0xBB8U) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 3;
            } else {
                (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            }
        } else {
            if ((u32)(*(u32 *)((s8 *)(arg0) + (0x28C))) >= 0xBB8U) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 3;
            } else {
                (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            }
        }
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}
