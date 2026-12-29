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
void ovl26_801643f4(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0xF;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x25D))) = 9;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFE);
        
    case 1:
        if ((func_80089d54(arg0, arg1, arg2, 0x40) != 0) || (func_80089d54(arg0, arg1, arg2, 0x40) != 0)) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000000;
            func_80089d54(arg0, arg1, arg2, 0x10040);
            (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 0x44;
            (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
            return;
        }
        return;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x10040);
        func_80089d54(arg0, arg1, arg2, 0x10040);
        if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x20000) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        }
        break;
    }
}
