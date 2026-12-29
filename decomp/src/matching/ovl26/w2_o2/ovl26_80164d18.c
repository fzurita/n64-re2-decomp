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
void ovl26_80164d18(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;
    void *temp_s2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x33;
        
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x10040) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x7F00;
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
            (*(s8 *)((s8 *)(temp_s2) + (0xD))) = 4;
            (*(s8 *)((s8 *)(temp_s2) + (0xF))) = 3;
            return;
        }
        return;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x20);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            (*(s8 *)((s8 *)(arg0) + (0x2C9))) = 0;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF);
            (*(s8 *)((s8 *)(temp_s2) + (0xA))) = 0x2D;
        }
        break;
    }
}
