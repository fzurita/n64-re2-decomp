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
extern s32 func_80089d54();
extern void ovl13_80165c58();
void ovl13_8016543c(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x80008);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) | 0x4000);
    case 1:
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000700;
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0x12CU;
            (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 6U;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & 0xFFF7FFFF);
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            return;
        }
        return;
    case 2:
        func_80032bd8(arg0, 0, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) - 0xA);
        temp_v1_2 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v1_2;
        if (temp_v1_2 == 0xFF) {
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
            ovl13_80165c58(arg0, 1, 4);
        }
        break;
    }
}
