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

extern s32 func_800339dc();
extern s32 func_80089d54();
s32 ovl37_80161d50(s32 arg0) {
    s32 temp_v0;

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x02000000;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
    func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0);
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 0;
    func_800339dc(arg0 + 0x208, 0, 0, 0,  (arg0 + 0x28));
    (*(s8 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x208)))) + (0xE))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2B4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2B8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2BC))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C0))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2C8))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2CC))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2D0))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2D4))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x2D8))) = 0;
    temp_v0 = (*(s32 *)(arg0)) | 0xA;
    (*(s32 *)(arg0)) = temp_v0;
    (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) | 0x4000);
    return temp_v0;
}
