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
extern s32 func_80089d54();
void ovl29_801669c0(void *arg0) {
    s32 pad[12];
    u16 temp_v0_3;
    u8 temp_v1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *temp_v1_7;
    void *temp_v1_8;
    void *temp_v1_9;
    s32 r;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x700;
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x640))) = 0x404040;
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x7B8))) = 0x606060;
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0U;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 5;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            return;
        }
        return;
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0x11) {
            temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v0) + (0x5E0))) = (s32) ((*(s32 *)((s8 *)(temp_v0) + (0x5E0))) & ~0x4000);
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xE) {
            temp_v0_2 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v0_2) + (0x758))) = (s32) ((*(s32 *)((s8 *)(temp_v0_2) + (0x758))) & ~0x4000);
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xB) {
            temp_v1_2 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v1_2) + (0x8D0))) = (s32) ((*(s32 *)((s8 *)(temp_v1_2) + (0x8D0))) & ~0x4000);
            temp_v1_3 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v1_3) + (0xA48))) = (s32) ((*(s32 *)((s8 *)(temp_v1_3) + (0xA48))) & ~0x4000);
            temp_v1_4 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v1_4) + (0xBC0))) = (s32) ((*(s32 *)((s8 *)(temp_v1_4) + (0xBC0))) & ~0x4000);
        }
        if (func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x200) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0xAU;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 5;
        }
        func_80032b5c(arg0, 0);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) >= 0xBU) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) + 0x46);
            return;
        }
        break;
    case 2:
        temp_v0_3 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_3;
        if ((s16) temp_v0_3 == -1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0U;
        }
        r = func_80033604() & 0x1F;
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (*(s32 *)((s8 *)(arg0) + (0x28))) + 0x10;
        (*(s32 *)((s8 *)(arg0) + (0x28))) -= r;
        r = func_80033604() & 0x1F;
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (*(s32 *)((s8 *)(arg0) + (0x30))) + 0x10;
        (*(s32 *)((s8 *)(arg0) + (0x30))) -= r;
        return;
    case 3:
        if (func_80089d54(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x200) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
        }
        func_80032b5c(arg0, 0);
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) - 4);
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0x19) {
            temp_v1_5 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v1_5) + (0x5E0))) = (s32) ((*(s32 *)((s8 *)(temp_v1_5) + (0x5E0))) | 0x4000);
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0x1E) {
            temp_v1_6 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v1_6) + (0x758))) = (s32) ((*(s32 *)((s8 *)(temp_v1_6) + (0x758))) | 0x4000);
            return;
        }
        break;
    case 4:
        temp_v1_7 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(u8 *)((s8 *)(arg0) + (6))) = 0U;
        (*(s32 *)((s8 *)(temp_v1_7) + (0x8D0))) = (s32) ((*(s32 *)((s8 *)(temp_v1_7) + (0x8D0))) | 0x4000);
        temp_v1_8 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(s32 *)((s8 *)(temp_v1_8) + (0xA48))) = (s32) ((*(s32 *)((s8 *)(temp_v1_8) + (0xA48))) | 0x4000);
        temp_v1_9 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(s32 *)((s8 *)(temp_v1_9) + (0xBC0))) = (s32) ((*(s32 *)((s8 *)(temp_v1_9) + (0xBC0))) | 0x4000);
        break;
    default:
        return;
    }
}
