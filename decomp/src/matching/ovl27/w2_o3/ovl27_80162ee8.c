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
void ovl27_80162ee8(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u8 *temp_s1;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x250))) + 0x2B4;
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((func_80033604() & 0x1F) + 0x1E);
        
    case 1:
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x033C0700;
        }
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 0U;
        }
        break;
    }
    if (((*temp_s1 != 0) && ((u32) ((*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF) < 0x3E8U)) || ((*temp_s1 == 0) && ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x3E8U))) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        }
    }
}
