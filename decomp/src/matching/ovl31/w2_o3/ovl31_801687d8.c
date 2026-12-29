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
void ovl31_801687d8(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08050700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B6))) | 0x400);
        
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B6))) & 0xFBFF);
        }
        return;
    }
}
