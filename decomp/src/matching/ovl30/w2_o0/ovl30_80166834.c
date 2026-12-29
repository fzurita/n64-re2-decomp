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

extern s32 func_80032bd8();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl30_80167c1c();
void ovl30_80166834(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x2EE;
        
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 3) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0D000F00;
        }
        break;
    case 2:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x10000) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
            (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
            (*(s8 *)((s8 *)(arg0) + (0x2BD))) = 1;
            func_80077d18(6, arg0);
        }
        break;
    case 3:
        func_80032bd8(arg0, 0, 0);
        if (((*(s8 *)((s8 *)(arg0) + (0x207))) == 0) && (func_80089d54(arg0, arg1, arg2, 0x100) != 0)) {
            (*(s8 *)((s8 *)(arg0) + (0x207))) = 1;
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x400);
        }
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) < -0x2328) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 4;
            (*(u16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
    ovl30_80167c1c(arg0);
}
