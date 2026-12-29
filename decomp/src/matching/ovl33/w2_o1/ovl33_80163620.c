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
void ovl33_80163620(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x80);
        temp_v0 = (*(u16 *)((s8 *)(temp_s0) + (0x124))) - 0x40;
        (*(u16 *)((s8 *)(temp_s0) + (0x124))) = temp_v0;
        if ((s16)temp_v0 < 0) {
            (*(u16 *)((s8 *)(temp_s0) + (0x124))) = 0U;
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        return;
    }
}
