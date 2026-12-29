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
extern s32 func_80032dbc();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern void ovl13_80165c58();
extern void ovl13_80166294();
void ovl13_80165284(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            ovl13_80166294(arg0, 0x32);
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x12C;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x14;
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 3U;
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            func_80077d18(1, arg0);
            return;
        }
        return;
    case 1:
        func_80032dbc(arg0, -0x30D4, -0x3234, 0x60);
        func_80032bd8(arg0, 0, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0;
        if (temp_v0 == 0xFF) {
            func_80077d18(1, arg0);
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0x3CU;
            (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 5;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            return;
        }
        break;
    case 2:
        func_80032dbc(arg0, -0xF4F, -0x3000, 0x60);
        func_80032bd8(arg0, 0, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        temp_v0_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0_2;
        if (temp_v0_2 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2BC))) = 0xFF;
            (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0;
            ovl13_80166294(arg0, 0x15E);
            ovl13_80165c58(arg0, 1, 4);
        }
        break;
    }
}
