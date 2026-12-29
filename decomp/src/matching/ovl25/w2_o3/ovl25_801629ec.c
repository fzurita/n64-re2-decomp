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
extern s32 func_80033604();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl25_80162d8c();
void ovl25_801629ec(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        func_80077d18(6, arg0);
        
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((func_80033604() & 0x1F) + 0x1E);
            ovl25_80162d8c(arg0, (*(u8 *)((s8 *)(arg0) + (0x1AB))) & 1, 0);
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01070000;
            (*(s16 *)((s8 *)(arg0) + (0x1F2))) = -1;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        }
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x1E;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        func_80032b5c(arg0, 0x800);
        return;
    }
}
