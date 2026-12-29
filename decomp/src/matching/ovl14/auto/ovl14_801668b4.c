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

extern s32 func_80036d14();
extern s32 func_80036f64();
void ovl14_801668b4(void *arg0) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
        (*(s8 *)((s8 *)(arg0) + (0x2CC))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1F4))) + 1);
        func_80036f64(arg0, (*(s32 *)((s8 *)(arg0) + (0x2C4))) + 0x28, 0x40);
        func_80036d14(arg0, 0, 0xF, 0);
        if (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x9C4U) || ((s16) (*(u16 *)((s8 *)(arg0) + (0x1F4))) >= 0x100)) {
            (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 2;
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010B0000;
        }
        return;
    }
}
