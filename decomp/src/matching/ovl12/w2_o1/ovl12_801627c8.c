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
extern s32 func_80036ed8();
extern s32 func_80065628();
extern u16 ovl12_D_80166da8[];
void ovl12_801627c8(void *arg0) {
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
    (*(s8 *)((s8 *)(temp_s0) + (0x14))) = 0;
    (*(s8 *)((s8 *)(temp_s0) + (1))) = 0;
    (*(s8 *)((s8 *)(temp_s0) + (0x15))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x0C000000);
    (*(u16 *)((s8 *)(temp_s0) + (0xC))) = 0x60U;
    if (func_80036ed8(arg0, 0, 0x20, 0) != 0) {
        (*(u16 *)((s8 *)(temp_s0) + (0xC))) = ovl12_D_80166da8[func_80033604() & 7];
    }
    if ((*(u8 *)((s8 *)(temp_s0) + (0x16))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        (*(s8 *)((s8 *)(arg0) + (0x2B4))) = func_80065628();
        (*(s8 *)((s8 *)(temp_s0) + (0x14))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x18))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
    }
}
