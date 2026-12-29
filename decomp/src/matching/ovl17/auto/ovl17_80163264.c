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
extern s32 ovl17_80166b04();
extern s32 ovl17_801671ec();
extern s32 ovl17_80167938();
s32 ovl17_80163264(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;
    u16 temp_v0_3;
    u16 temp_v0_5;
    u8 temp_v0_4;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        
    case 1:
        temp_v0 = func_80089d54(arg0, arg1, arg2, 0x400);
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + temp_v0);
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000300;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((func_80033604() & 0x1F) + 0x2D);
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
        
    case 3:
        temp_v0_2 = ovl17_80166b04(arg0, 0x40);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_v0_2);
        func_80089d54(arg0, arg1, arg2, 0x400);
        if ((temp_v0_2 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
        }
        temp_v0_3 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_3;
        if ((s16) temp_v0_3 == -1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
        }
        break;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((func_80033604() & 0x1F) + 0xA);
        (*(u8 *)((s8 *)(arg0) + (0x206))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x12C;
        
    case 5:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ovl17_80166b04(arg0, 0x10));
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        func_80089d54(arg0, arg1, arg2, 0x400);
        temp_v0_4 = (*(u8 *)((s8 *)(arg0) + (0x206))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x206))) = temp_v0_4;
        if ((temp_v0_4 << 0x18) == 0) {
            func_80077d18(3, arg0);
            ovl17_801671ec(arg0, 0x8A, (s16) (*(u16 *)((s8 *)(arg0) + (0x66))));
            (*(u8 *)((s8 *)(arg0) + (0x206))) = 0xCU;
        }
        temp_v0_5 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_5;
        var_s0 = 0;
        if (((s16) temp_v0_5 == -1) || ((ovl17_80166b04(arg0, 0x200) << 0x10) != 0)) {
            var_s0 = 1;
        }
        if ((var_s0 != 0) || ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) || ((*(u8 *)((s8 *)(arg0) + (0xD))) != 0xFF)) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
        }
        break;
    case 6:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x07000300;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(u8 *)((s8 *)(arg0) + (6))) = 7U;
        
    case 7:
        func_80032b5c(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x2B6))));
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x400));
        break;
    case 8:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s16 *)((s8 *)(arg0) + (0x2B4))) = 0x3C;
        break;
    }
    return ovl17_80167938(arg0);
}
