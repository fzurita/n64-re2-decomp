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

extern s32 func_80032dbc();
extern s32 func_80032e74();
void func_8007e170(void *arg0) {
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x09030F00;
        
    case 1:
        temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x250)));
        func_80032dbc(arg0, (*(s32 *)((s8 *)(temp_s0) + (0x28))), (*(s32 *)((s8 *)(temp_s0) + (0x30))), 0xD8);
        if (func_80032e74(arg0, (*(s32 *)((s8 *)(temp_s0) + (0x28))), (*(s32 *)((s8 *)(temp_s0) + (0x30))), 0x10) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        }
        return;
    }
}
