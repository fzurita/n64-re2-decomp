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

extern s32 func_80032bd8();
extern s32 func_80032dbc();
extern s32 func_80089d54();
void ovl13_801630f0(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000700;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        
    case 1:
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0;
        if (temp_v0 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0xFU;
        }
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        func_80032bd8(arg0, 0, 0);
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0x12C) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1E0))) + 1);
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        return;
    }
}
