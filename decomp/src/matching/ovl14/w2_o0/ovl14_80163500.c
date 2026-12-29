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

extern s32 func_8008a994();
void ovl14_80163500(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if (func_8008a994(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        return;
    }
}
