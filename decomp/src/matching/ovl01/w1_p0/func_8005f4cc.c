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
extern s32 func_8005f5a0();
void func_8005f4cc(void *arg0) {
    u8 temp_v0;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        func_8005f5a0(arg0);
        temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x250)));
        if (temp_s0 != arg0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x09030F00;
            (*(u8 *)((s8 *)(arg0) + (0x207))) = 0xCU;
block_5:
            temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x250)));
            if (temp_s0 != arg0) {
                func_80032dbc(arg0, (*(s32 *)((s8 *)(temp_s0) + (0x28))), (*(s32 *)((s8 *)(temp_s0) + (0x30))), 0xD8);
            }
            if (func_80032e74(arg0, (*(s32 *)((s8 *)(temp_s0) + (0x28))), (*(s32 *)((s8 *)(temp_s0) + (0x30))), 0x10) == 0) {
                (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            }
            temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x207))) - 1;
            (*(u8 *)((s8 *)(arg0) + (0x207))) = temp_v0;
            if ((s8) temp_v0 == -1) {
                goto block_10;
            }
        } else {
block_10:
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        }
        return;
    case 1:
        goto block_5;
    }
}
