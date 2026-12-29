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
void ovl38_80161f84(void *arg0) {
    u8 temp_v1;
    void *temp_v1_2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    switch (temp_v1) {                              
    case 0:
        temp_v1_2 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3B0000;
        (*(s32 *)((s8 *)(temp_v1_2) + (0x198))) = 0x5E;
        (*(s32 *)((s8 *)(temp_v1_2) + (0x310))) = -0x67;
        (*(s32 *)((s8 *)(temp_v1_2) + (0x600))) = 0x70;
        (*(s32 *)((s8 *)(temp_v1_2) + (0x8F0))) = 0x70;
        (*(s32 *)((s8 *)(temp_v1_2) + (0xBE0))) = 0x70;
        (*(s32 *)((s8 *)(temp_v1_2) + (0xED0))) = 0x70;
        (*(u8 *)((s8 *)(arg0) + (5))) = (u8) ((*(u8 *)((s8 *)(arg0) + (5))) + 1);
        
    case 1:
        if (func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x02000000;
        }
        return;
    }
}
