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

extern s32 func_80033604();
extern s32 func_80089d54();
extern s32 ovl17_80167938();
void ovl17_80162600(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (((func_80033604() & 0xFF) + 0xA) & 0x3F);
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x18U;
        if (func_80033604() & 1) {
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = -0x18U;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) != 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) -(s32) (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        }
        
    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6))));
        func_80089d54(arg0, arg1, arg2, 0x400);
        ovl17_80167938(arg0);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        return;
    }
}
