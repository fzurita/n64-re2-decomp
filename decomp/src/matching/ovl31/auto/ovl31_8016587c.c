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

extern s32 func_80032b5c();
extern s32 func_80032dbc();
extern s32 func_80032e74();
extern s32 func_800334c8();
extern s32 func_80089d54();
void ovl31_8016587c(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x28U;
        
    case 1:
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        if (func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x338) != 0) {
            func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        }
        func_800334c8(arg0, arg1, arg2, 1);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1EA))) >= 0x15U) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((s32) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) << 0x10) >> 0x11);
        }
        func_80089d54(arg0, arg1, arg2, 0x10080);
        func_80032b5c(arg0, 0);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        }
        return;
    }
}
