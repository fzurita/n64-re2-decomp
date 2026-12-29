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

typedef struct {
    u8 pad[0x19A78];
    u16 f19A78;
} S_800c76b0;

extern s32 func_80089d54();
extern S_800c76b0 D_800c76b0;
void ovl26_80164b98(void *arg0, s32 arg1, s32 arg2) {
    void *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 0xB) << 0x18) + 0x3F00);
        (*(u8 *)((s8 *)(temp_s1) + (4))) = (*(u8 *)((s8 *)(temp_s1) + (0xC)));
    }
    if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (8))) = 0x1E;
        (*(s8 *)((s8 *)(temp_s1) + (0xA))) = 0x1E;
        (*(s8 *)((s8 *)(temp_s1) + (9))) = 0x2D;
        D_800c76b0.f19A78 &= 0xFF7F;
        (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 0;
        (*(s32 *)(arg0)) &= ~0x42;
    }
}
