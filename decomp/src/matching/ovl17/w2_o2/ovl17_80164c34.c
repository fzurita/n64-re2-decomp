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
extern s32 ovl17_8016753c();
extern s32 ovl17_80167688();
s32 ovl17_80164c34(s32 arg0) {
    void *temp_v0;

    temp_v0 = (s8 *)arg0 + 0x2B4;
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x800;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
    (*(s8 *)((s8 *)(temp_v0) + (0xB))) = 1;
    (*(s16 *)((s8 *)(temp_v0) + (2))) = 0;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xE3FFFFFF);
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
    ovl17_8016753c(arg0);
    return ovl17_80167688(arg0, 0x2004, (func_80033604() & 1) + 1);
}
