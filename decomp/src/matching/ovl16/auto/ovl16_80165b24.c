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

extern s32 func_80077d18();
extern s32 ovl16_80162ba4();
extern s32 ovl16_D_801673e8;
extern s32 ovl16_D_80167498;
void ovl16_80165b24(void *arg0, s32 arg1, s32 arg2) {
    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) >= 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
        func_80077d18(7, arg0);
        ovl16_80162ba4(arg0, (s32 *)((unsigned char *)&ovl16_D_801673e8 + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 0);
        if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 1);
            ((s32 (*)(void *, s32, s32)) (&ovl16_D_80167498)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFE);
        }
    } else {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x03000000;
    }
}
