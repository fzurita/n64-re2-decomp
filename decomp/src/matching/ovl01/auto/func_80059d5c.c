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

extern s32 func_800341dc();
extern s32 D_800c76b0;
void func_80059d5c(void *arg0) {
    u16 temp_v0;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x208)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (5))) = 1U;
        func_800341dc(temp_s0, D_800c76b0);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        
    case 1:
        (*(u16 *)((s8 *)(temp_s0) + (4))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (4))) + 8);
        (*(u16 *)((s8 *)(temp_s0) + (6))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (6))) + 8);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 2U;
        }
        return;
    }
}
