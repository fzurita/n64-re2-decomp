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

extern s32 ovl31_D_8016c498;
void ovl31_8016abe8(void *arg0, void *arg1) {
    u8 temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2C5)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x2C3))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x2C6))) = 0x78;
        
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C3))) == 0x3F) {
            (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 2U;
        }
        temp_v1_2 = (*(s32 **)((s8 *)(arg1) + (0x120)));
        (*(u16 *)((s8 *)(temp_v1_2) + (0x10))) = (u16) ((s32) ((*(u16 *)((s8 *)(temp_v1_2) + (0x10))) << 0x10) >> 0x11);
        temp_v1_3 = (*(s32 **)((s8 *)(arg1) + (0x120)));
        (*(u16 *)((s8 *)(temp_v1_3) + (0x14))) = (u16) ((s32) ((*(u16 *)((s8 *)(temp_v1_3) + (0x14))) << 0x10) >> 0x11);
        (*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x120)))) + (0x18))) = (s16) ((*(s8 *)((((s32)&ovl31_D_8016c498) + (*(u8 *)((s8 *)(arg0) + (0x2C3)))))) * 0x10);
        break;
    case 2:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C3))) == 0x3F) {
            (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 3U;
        }
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x120)))) + (0x10))) = (u16) ((*(s8 *)((((s32)&ovl31_D_8016c498) + (s32) (void *) (*(u8 *)((s8 *)(arg0) + (0x2C3)))))) * 0x10);
        break;
    case 3:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C3))) == 0x3F) {
            (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 1U;
        }
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x120)))) + (0x14))) = (u16) ((*(s8 *)((((s32)&ovl31_D_8016c498) + (*(u8 *)((s8 *)(arg0) + (0x2C3)))))) * 0x10);
        break;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C3))) = (u8) (((*(u8 *)((s8 *)(arg0) + (0x2C3))) + 1) & 0x3F);
}
