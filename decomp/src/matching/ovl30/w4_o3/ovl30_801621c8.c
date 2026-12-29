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

extern s32 func_800334c8();
extern s32 func_80089d54();
extern s32 ovl30_80167bd8();
extern u8 ovl30_D_80167dbc[];
void ovl30_801621c8(void *arg0, s32 arg1, s32 arg2) {
    u32 i;
    u8 *temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0A000F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s8 *)((s8 *)(arg0) + (0x2C9))) = 1;
        (*(s16 *)((s8 *)(arg0) + (0x212))) = 0xD98;
        (*(s32 *)(arg0)) |= 0x800;
        for (i = 0; i < 8U; i++) {
            ovl30_80167bd8(arg0, ovl30_D_80167dbc[i], 0, 0xFFF);
        }
        for (i = 0x14; i < 0x17U; i++) {
            temp_v0 = (*(u8 **)((s8 *)(arg0) + (0x234))) + i * 0x178;
            (*(s16 *)(temp_v0 + 0x124)) = 0x1000;
            (*(s16 *)(temp_v0 + 0x126)) = 0;
            (*(s16 *)(temp_v0 + 0x128)) = 0x1000;
            (*(s32 *)(temp_v0)) |= 0x400;
        }
        ovl30_80167bd8(arg0, 0xBU, 0, 0xFFF);
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}
