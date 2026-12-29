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
extern s32 func_80032dbc();
extern s32 func_800334c8();
extern s32 func_80033604();
extern s32 func_80033680();
extern s32 func_80065628();
extern f32 func_80077d18();
extern s32 func_80089d54();
void ovl11_80162cc0(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u16 temp_v0_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((func_80033604() & 0x1F) << 0x10) + 0xF00);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((func_80033604() & 0xFF) + 0x96);
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = (u16) ((func_80033604() & 0xFF) + 0x12C);
        
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x100);
        temp_v0 = (*(s16 *)((s8 *)(arg0) + (0x1F6))) - 1;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            if (((*(u8 *)((s8 *)(arg0) + (0x2D5))) == 0) && (func_80033604() & 1)) {
                func_80077d18(0xB, arg0);
                (*(u8 *)((s8 *)(arg0) + (0x2D5))) = 0x96U;
            }
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = (u16) ((func_80033604() & 0xFF) + 0x12C);
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
            func_80033680(arg0, 0, 1);
        }
        if (((s16) (*(s16 *)((s8 *)(arg0) + (0x1F6))) == 0) && !(func_80033604() & 1)) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        if ((s16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
            if (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x1D4CU) && ((*(s16 *)((s8 *)(arg0) + (0x1F0))) & 0x800)) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            }
            if ((s16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
                goto block_25;
            }
            return;
        }
block_25:
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
        return;
    case 2:
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x2B4))) << 0x18) + 0xF00);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((func_80033604() & 0xFF) + 0x96);
        (*(s8 *)((s8 *)(arg0) + (0x2D1))) = func_80065628();
        (*(s16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(s16 *)((s8 *)(arg0) + (0x2B6))) | 0x400);
        
    case 3:
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x10);
        func_800334c8(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0);
        func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0x100);
        func_80032b5c(arg0, 0);
        temp_v0_2 = (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 0U;
            (*(s16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(s16 *)((s8 *)(arg0) + (0x2B6))) & 0xFBFF);
        }
        if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0xBB8U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(s16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(s16 *)((s8 *)(arg0) + (0x2B6))) & 0xFBFF);
        }
        if (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x1D4CU) && ((*(s16 *)((s8 *)(arg0) + (0x1F0))) & 0x800)) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(s16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(s16 *)((s8 *)(arg0) + (0x2B6))) & 0xFBFF);
        }
        break;
    }
}
