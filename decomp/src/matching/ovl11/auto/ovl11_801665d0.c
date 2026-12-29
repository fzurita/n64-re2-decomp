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

extern s32 func_80037780();
extern s32 func_80077d18();
extern s32 func_80089d54();
void ovl11_801665d0(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x11000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xB;
        
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xA) {
            func_80037780(0x0A001000, (*(s16 *)((s8 *)(arg0) + (0x66))), (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBF8, 0);
            func_80077d18(5, arg0);
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(s8 *)((s8 *)(arg0) + (0x2DA))) = 0x3C;
        }
        return;
    }
}
