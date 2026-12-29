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
extern s32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl12_80162f54();
void ovl12_8016472c(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        return;
    case 1:
        (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        ovl12_80162f54(arg0, 0x41, -0x140);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 2:
        func_80032b5c(arg0, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x118;
            (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 1;
            func_80077d18(3, arg0);
        }
        return;
    }
}
